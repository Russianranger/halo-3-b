// port/app/features/custom_service_record.cpp: a Service Record for multiplayer games played offline (custom games with
// bots, system link): stats per game type and a rank, as Halo 3's ranked playlists gave over Xbox Live.
//
// Each signed-in profile (not a guest) keeps, per game type (custom_service_record_core.h has the bookkeeping):
//   - the totals a stat card shows (games, wins, losses, ties, quits, kills, deaths, assists, K/D, sprees, medals, the
//     game type's own statistics);
//   - a skill level 1..50, from a TrueSkill estimate the games update: a bot plays at its difficulty's skill
//     (bot_lobby_get_synthetic_skill_for_xuid: Easy 5, Normal 18, Heroic 32, Legendary 42, Mythic 50), so beating
//     tougher bots raises it further; the level moves one at a time, as in Halo 3;
//   - EXP, one per win; with the highest skill it makes a rank by the game's own thresholds
//     (multiplayer_game_hopper_compute_experience_rank), per game type and for the profile.
// Saved under the profile, beside its settings and achievements: profiles/<offline XUID>/custom_service_record.bin.
//
// Where it shows:
//   - the Guide's Service Record (port/sdk/xam/guide.c, GUIDE_BLADE_SERVICE_RECORD): the profile's rank, a card per
//     game type, the last game's card (port_guide_service_record, below);
//   - Halo 3's own screens: the profile's EXP and highest skill are given to the game as its Xbox Live statistics
//     would be (the local user's s_player_configuration_from_client: global and displayed statistics), so the lobby's
//     rank insignia, the player details (games, EXP, highest skill) and the Start menu's Service Record show them.
//     Statistics the game read from Xbox Live (port_live) are left alone: only statistics this file put there, or none,
//     are replaced;
//   - a toast after each game counted, with Halo 3's promotion sound when a rank or skill level goes up.
//
// What counts: a multiplayer game of a game type other than Forge, not a film, with someone to play against, that
// lasted a minute. Its results count once they are final (game_results: finalized), on every machine for its own local
// profiles. Leaving a game early (the results never final) counts as a loss to everyone, as quitting a ranked game
// did, when the game had run a minute and had no players from other consoles (whose disconnects are not the player's
// doing). HALO3_SERVICE_RECORD=0 turns it all off.
//
// Threads: custom_service_record_update runs on the game's thread, once per UI update (update_xenon_messages); it alone
// changes the records and calls the game. The Guide reads them from any thread (port_guide_service_record), under
// g_lock; this file never calls the Guide while holding it (the Guide calls in with its own lock held).
#include <xtl.h>
#include <string.h>
#include <time.h>

#include "cseries/cseries.h"
#include "game/game_engine.h"
#include "game/game_engine_string_types.h"
#include "game/game_globals_inline.h"
#include "game/game_results.h"
#include "game/game_results_player_data.h"
#include "game/game_results_statistic_shared_types.h"
#include "game/game_results_statistics_types.h"
#include "game/game_results_storage_types.h"
#include "game/game_results_team_data_types.h"
#include "game/multiplayer_game_hopper.h"
#include "game/player_configuration.h"
#include "interface/experience_grade_types.h"
#include "interface/experience_rank_types.h"
#include "interface/user_interface.h"
#include "interface/user_interface_shared_globals.h"
#include "interface/user_interface_utilities.h"
#include "memory/static_arrays.h"
#include "networking/logic/network_session_interface.h"
#include "networking/network_globals.h"
#include "networking/transport/transport_security_globals.h"
#include "text/text_group.h"

#include "kernel/storage.h"
#include "runtime/port_l10n.h"
#include "runtime/port_runtime.h"
#include "xam/guide.h"
#include "xam/guide_ingame.h"
#include "xam/xam_profile.h"
#include "../../sdk/bots/session.h"

#if __has_include("halo3_build_stamp.h")
#include "halo3_build_stamp.h" // HALO3_BUILD_COMMIT: CMakeLists.txt's halo3_build_stamp, at every build
#endif
#ifndef HALO3_BUILD_COMMIT
#define HALO3_BUILD_COMMIT ""
#endif

#include "custom_service_record_core.h"
#define CSR_PAGES_FORMAT csnzprintf
#include "custom_service_record_pages.h"

// The carnage report's medal names (gui_screen_carnage_report.cpp), in the global strings.
extern "C" const long k_medal_name_string_ids[58];

namespace {

typedef char wide_is_utf16[sizeof(wchar_t) == 2 ? 1 : -1];
typedef char statistics_fit[sizeof(((s_game_results_player_statistics *)0)->game_statistics) /
                                    sizeof(s_game_results_statistic) ==
                                csr::k_statistic_count
                                ? 1
                                : -1];

const unsigned int k_users = 4;
const DWORD k_minimum_game_milliseconds = 60000; // shorter games, or games left sooner, are not counted
const int k_minimum_game_seconds = 60;
const DWORD k_snapshot_milliseconds = 1000;      // what a game left early counts: its results, at most this old
const DWORD k_names_retry_milliseconds = 1000;
const DWORD k_derive_milliseconds = 2000;        // the rank thresholds may come with a new network configuration
const char k_file_leaf[] = "custom_service_record.bin";

// The game types' names in the multiplayer strings (each variant's get_game_engine_name_string_id, game_options.cpp).
const long k_mode_string_ids[csr::k_mode_count] = { -1, 0x31d, 0x31f, 0x321, 0x323, 0x32f, 0x32d, 0x325, 0x327,
                                                    0x329, 0x32b };

// ---- the lock (made on first use: the Guide may ask before the game's first UI update) ----

struct s_lock {
    CRITICAL_SECTION section;
    volatile LONG ready;
};

s_lock g_lock;

void lock_enter()
{
    if (g_lock.ready != 2) {
        if (InterlockedCompareExchange(&g_lock.ready, 1, 0) == 0) {
            InitializeCriticalSection(&g_lock.section);
            InterlockedExchange(&g_lock.ready, 2);
        }
        while (g_lock.ready != 2)
            SwitchToThread();
    }
    EnterCriticalSection(&g_lock.section);
}

void lock_leave() { LeaveCriticalSection(&g_lock.section); }

struct s_locked {
    s_locked() { lock_enter(); }
    ~s_locked() { lock_leave(); }
};

// ---- state ----

enum e_slot_state {
    k_slot_none,        // nobody signed in
    k_slot_guest,       // a guest: keeps nothing
    k_slot_ready,       // the record is loaded (or there was none): games are saved
    k_slot_unavailable, // the file could not be read: this run's games are kept in memory, the file is left alone
};

struct s_slot {
    unsigned int serial; // port_profile_user_serial of the sign-in loaded, 0 none
    int state;           // e_slot_state
    bool announce;       // a toast shows the record is kept (once a sign-in, once the rank names are read)
    DWORD loaded_tick;
    unsigned long long xuid;
    csr::s_career career;
    csr::s_rank_info overall;
    csr::s_rank_info modes[csr::k_mode_count];
};

// What lobby_update last gave the game as a local user's statistics (by the session's local user index): statistics
// still equal to these are this file's to replace, any others (Xbox Live's) are left alone.
struct s_fed {
    bool valid;
    s_queried_player_global_statistics global;
};

struct s_names {
    bool modes_ready, ranks_ready, medals_ready;
    char modes[csr::k_mode_count][csr::k_label];
    char ranks[k_experience_rank_count][4][csr::k_label];
    char medals[csr::k_medal_count][csr::k_label];
};

// A game being played: what is needed to count it once it ends, or once it is left.
struct s_tracked_game {
    bool active;           // a game is followed
    bool done;             // ... counted, or found not to count
    unsigned __int64 unique_id;
    int mode;
    bool team_game;
    DWORD first_tick, snapshot_tick;
    bool snapshot_valid;
    long local_machine;    // the results' machine index of this console, -1 unknown
    s_game_results_player_data players[16];
    s_game_results_teams teams;
    s_game_results_player_statistics statistics[16];
    int bot_skill[16];     // each bot's difficulty skill, read while its lobby still has it
    unsigned short map[32];
};

bool g_enabled_read, g_enabled;
s_slot g_slots[k_users];  // by user (the controller's XUSER index), under g_lock for the Guide
s_names g_names;          // under g_lock
s_tracked_game g_game;    // the game's thread only
s_fed g_fed[k_users];     // the game's thread only
DWORD g_names_tick, g_derive_tick;
unsigned char g_file_buffer[csr::k_file_capacity];

bool enabled()
{
    if (!g_enabled_read) {
        const char *value = getenv("HALO3_SERVICE_RECORD");
        g_enabled = !(value && value[0] == '0' && value[1] == 0);
        g_enabled_read = true;
    }
    return g_enabled;
}

void log_line(const char *text)
{
    char line[256];
    csnzprintf(line, sizeof(line) - 1, "port: service record: %s\n", text);
    port_write_error(line);
}

// ---- the game's thresholds ----

void game_ranks(unsigned int exp, int highest_skill, int *rank, int *grade)
{
    long difference = 0, r = 0, g = 0;
    multiplayer_game_hopper_compute_experience_rank((long)(exp > 0x1ffffu ? 0x1ffffu : exp), 0,
                                                    (long)csr::clamp_int(highest_skill, 1, csr::k_skill_max),
                                                    &difference, &r, &g);
    *rank = csr::clamp_int((int)r, 0, k_experience_rank_count - 1);
    *grade = csr::clamp_int((int)g, 0, 3);
}

csr::s_rank_info rank_info(unsigned int exp, int highest_skill)
{
    csr::s_rank_info info;
    game_ranks(exp, highest_skill, &info.rank, &info.grade);
    const long pinned = (long)(exp > 0x1ffffu ? 0x1ffffu : exp);
    const long skill = (long)csr::clamp_int(highest_skill, 1, csr::k_skill_max);
    info.next_exp = (int)multiplayer_game_hopper_get_next_rank_experience(pinned, 0, skill);
    info.next_skill = (int)multiplayer_game_hopper_get_next_rank_skill(pinned, 0, skill);
    return info;
}

// Under g_lock (or on the game's thread alone): the derived values of a record.
void derive(s_slot &slot)
{
    unsigned int exp;
    int highest;
    csr::overall_progress(slot.career, &exp, &highest);
    slot.overall = rank_info(exp, highest);
    for (int mode = 0; mode < csr::k_mode_count; mode++) {
        const csr::s_mode &m = slot.career.modes[mode];
        slot.modes[mode] = rank_info(m.exp, m.highest_skill);
    }
}

// ---- names: the game's own (localized) strings, read once they are loaded ----

void wide_to_utf8(const wchar_t *text, char *out, int capacity)
{
    csr::utf16_to_utf8((const unsigned short *)text, 1024, out, capacity);
}

void names_refresh(DWORD now)
{
    if ((g_names.modes_ready && g_names.ranks_ready && g_names.medals_ready) ||
        (g_names_tick != 0 && now - g_names_tick < k_names_retry_milliseconds))
        return;
    g_names_tick = now != 0 ? now : 1;
    static s_names names; // built here, copied in under the lock
    names = g_names;
    if (!names.modes_ready) {
        bool all = true;
        for (int mode = 0; mode < csr::k_mode_count; mode++) {
            if (!csr::mode_valid(mode))
                continue;
            c_static_wchar_string_1024 text;
            text.string[0] = 0;
            game_engine_get_multiplayer_string(k_mode_string_ids[mode], &text);
            if (text.string[0] == 0) {
                all = false;
                break;
            }
            wide_to_utf8(text.string, names.modes[mode], csr::k_label);
        }
        names.modes_ready = all;
    }
    if (!names.ranks_ready) {
        bool all = true;
        for (int rank = 0; rank < k_experience_rank_count && all; rank++) {
            for (int grade = 0; grade < 4; grade++) {
                if (g_experience_rank_icon_element_handles[rank][grade] == -1)
                    continue; // no such grade of that rank (the thresholds never make it)
                c_static_wchar_string<1024> text;
                if (!user_interface_get_player_rank_and_grade_string((e_experience_rank)rank,
                                                                     (e_experience_grade)grade, true, &text) ||
                    text.is_empty()) {
                    all = false;
                    break;
                }
                wide_to_utf8(text.get_string(), names.ranks[rank][grade], csr::k_label);
            }
        }
        names.ranks_ready = all;
    }
    if (!names.medals_ready) {
        const s_user_interface_shared_globals *globals = ::user_interface_shared_tag_globals_try_and_get();
        if (globals && globals->global_strings.index != -1) {
            bool all = true;
            for (int medal = 0; medal < csr::k_medal_count; medal++) {
                if (csr::medal_fallback_name(medal)[0] == 0)
                    continue; // unused
                c_static_wchar_string<1024> text;
                if (!text_group_get_string(globals->global_strings.index, k_medal_name_string_ids[medal], &text) ||
                    text.is_empty()) {
                    all = false;
                    break;
                }
                wide_to_utf8(text.get_string(), names.medals[medal], csr::k_label);
            }
            names.medals_ready = all;
        }
    }
    s_locked locked;
    g_names = names;
}

// Under g_lock.
const char *mode_name(int mode)
{
    if (g_names.modes_ready && csr::mode_valid(mode) && g_names.modes[mode][0] != 0)
        return g_names.modes[mode];
    return port_l10n_text(csr::mode_fallback_name(mode));
}

const char *medal_name(int medal)
{
    if (g_names.medals_ready && medal >= 0 && medal < csr::k_medal_count && g_names.medals[medal][0] != 0)
        return g_names.medals[medal];
    return port_l10n_text(csr::medal_fallback_name(medal));
}

void rank_name(int rank, int grade, char *out, unsigned int capacity)
{
    rank = csr::clamp_int(rank, 0, k_experience_rank_count - 1);
    grade = csr::clamp_int(grade, 0, 3);
    if (g_names.ranks_ready && g_names.ranks[rank][grade][0] != 0) {
        csstrnzcpy(out, g_names.ranks[rank][grade], capacity);
        return;
    }
    if (grade == 0)
        csnzprintf(out, capacity, "Rank %d", rank + 1);
    else
        csnzprintf(out, capacity, "Rank %d, Grade %d", rank + 1, grade + 1);
}

const char *label_text(const char *english) { return port_l10n_text(english); }

// The names the Guide's pages and the toasts use (under g_lock).
const csr_pages::s_names k_names = { mode_name, medal_name, rank_name, label_text };

// ---- the files ----

void file_name(unsigned long long xuid, char name[64])
{
    char digits[17];
    for (int i = 0; i < 16; i++)
        digits[i] = "0123456789ABCDEF"[(xuid >> (60 - 4 * i)) & 15];
    digits[16] = 0;
    csnzprintf(name, 64, "profiles/%s/%s", digits, k_file_leaf);
}

// The game's thread: `slot`'s record from its file (slot.xuid set).
void load(s_slot &slot)
{
    memset(&slot.career, 0, sizeof(slot.career));
    char name[64];
    file_name(slot.xuid, name);
    unsigned int size = 0;
    const unsigned int result = port_storage_data_read(name, g_file_buffer, sizeof(g_file_buffer), &size);
    slot.state = k_slot_ready;
    if (result == ERROR_FILE_NOT_FOUND || result == ERROR_PATH_NOT_FOUND)
        return; // a new record
    char line[160];
    if (result == ERROR_SUCCESS && csr::parse(slot.career, g_file_buffer, size))
        return;
    if (result == ERROR_SUCCESS || result == ERROR_INSUFFICIENT_BUFFER) {
        memset(&slot.career, 0, sizeof(slot.career));
        const unsigned int aside = port_storage_data_set_aside(name);
        csnzprintf(line, sizeof(line), "%s does not check out: %s; starting a new record", name,
                   aside == ERROR_SUCCESS ? "set aside as .corrupt" : "could not be set aside");
        log_line(line);
        return;
    }
    slot.state = k_slot_unavailable;
    csnzprintf(line, sizeof(line), "cannot read %s (error %u): this run's games are not saved", name, result);
    log_line(line);
}

// The game's thread.
void save(const s_slot &slot)
{
    if (slot.state != k_slot_ready)
        return;
    const unsigned int size = csr::serialize(slot.career, g_file_buffer, sizeof(g_file_buffer));
    if (size == 0)
        return;
    char name[64];
    file_name(slot.xuid, name);
    const unsigned int result = port_storage_data_write(name, g_file_buffer, size);
    if (result != ERROR_SUCCESS) {
        char line[160];
        csnzprintf(line, sizeof(line), "cannot save %s (error %u)", name, result);
        log_line(line);
    }
}

// ---- sign-ins ----

// The game's thread. Returns whether a record was loaded or dropped.
bool profiles_refresh()
{
    bool changed = false;
    for (unsigned int user = 0; user < k_users; user++) {
        const unsigned int serial = port_profile_signed_in(user) ? port_profile_user_serial(user) : 0;
        if (serial == g_slots[user].serial)
            continue;
        static s_slot fresh;
        memset(&fresh, 0, sizeof(fresh));
        fresh.serial = serial;
        if (serial != 0) {
            if (port_profile_user_is_guest(user)) {
                fresh.state = k_slot_guest;
            } else {
                fresh.xuid = port_profile_user_xuid(user);
                load(fresh);
                derive(fresh);
                fresh.announce = true;
                fresh.loaded_tick = GetTickCount();
            }
        }
        s_locked locked;
        g_slots[user] = fresh;
        changed = true;
    }
    return changed;
}

bool slot_keeps_games(const s_slot &slot) { return slot.state == k_slot_ready || slot.state == k_slot_unavailable; }

// The user whose profile `xuid` is, -1 none.
int user_of_xuid(unsigned __int64 xuid)
{
    if (xuid == 0)
        return -1;
    for (unsigned int user = 0; user < k_users; user++)
        if (slot_keeps_games(g_slots[user]) && port_profile_user_owns_xuid(user, xuid))
            return (int)user;
    return -1;
}

// ---- Halo 3's own screens: the profile's statistics, as Xbox Live's would be ----

void lobby_statistics(const s_slot &slot, s_queried_player_global_statistics *global,
                      s_player_displayed_statistics *displayed)
{
    memset(global, 0, sizeof(*global));
    memset(displayed, 0, sizeof(*displayed));
    unsigned int exp;
    int highest;
    csr::overall_progress(slot.career, &exp, &highest);
    global->valid = true;
    global->experience_base = (long)(exp > 0x1ffffu ? 0x1ffffu : exp);
    global->experience_penalty = 0;
    global->highest_skill = csr::clamp_int(highest, 1, csr::k_skill_max);
    const csr::s_mode all = csr::totals(slot.career);
    const unsigned int pin = 0x1ffffu; // the 17 bits the statistics travel in
    const unsigned int completed = all.wins + all.losses + all.ties;
    displayed->valid = true;
    // every game counted is ranked here, and a custom game
    displayed->ranked_played = (long)(all.games > pin ? pin : all.games);
    displayed->ranked_completed = (long)(completed > pin ? pin : completed);
    displayed->ranked_won = (long)(all.wins > pin ? pin : all.wins);
    displayed->custom_completed = displayed->ranked_completed;
    displayed->custom_won = displayed->ranked_won;
    displayed->first_played = (long)all.first_played;
    displayed->last_played = (long)all.last_played;
}

// The game's thread: each local user's player configuration gets its profile's statistics, unless something else (Xbox
// Live's leaderboards) put valid statistics there.
void lobby_update()
{
    for (long session_user = 0; session_user < (long)k_users; session_user++) {
        e_controller_index controller;
        s_player_configuration configuration;
        unsigned long voice = 0;
        if (!network_session_interface_get_local_user_properties(session_user, &controller, &configuration, &voice))
            continue;
        const int user = user_of_xuid(configuration.client.xuid);
        if (user < 0)
            continue;
        const s_slot &slot = g_slots[user];
        s_fed &fed = g_fed[session_user];
        const bool ours =
            fed.valid && memcmp(&configuration.client.global_statistics, &fed.global, sizeof(fed.global)) == 0;
        if (configuration.client.global_statistics.valid && !ours)
            continue;
        s_queried_player_global_statistics global;
        s_player_displayed_statistics displayed;
        lobby_statistics(slot, &global, &displayed);
        s_calculated_player_statistics calculated;
        memset(&calculated, 0, sizeof(calculated));
        multiplayer_game_hopper_build_calculated_stats(&global, &configuration.client.hopper_statistics, &calculated);
        if (memcmp(&configuration.client.global_statistics, &global, sizeof(global)) == 0 &&
            memcmp(&configuration.client.displayed_statistics, &displayed, sizeof(displayed)) == 0 &&
            memcmp(&configuration.host.calculated_statistics, &calculated, sizeof(calculated)) == 0)
            continue;
        configuration.client.global_statistics = global;
        configuration.client.displayed_statistics = displayed;
        // the local copy's host part is what the Start menu's Service Record reads (service_record_identity_
        // initialize_from_player); the session's host computes its own from the statistics above
        configuration.host.calculated_statistics = calculated;
        network_session_interface_set_local_user_properties(session_user, controller, &configuration, voice);
        fed.valid = true;
        fed.global = global;
    }
}

// ---- games ----

int bot_skill_of(const s_game_results_player_data &player)
{
    return bot_lobby_get_synthetic_skill_for_xuid(player.configuration.client.xuid);
}

bool eligible_results(const c_game_results *results, int *mode)
{
    game_globals_storage *globals = tls_game_globals();
    // (options.game_playback: a film; the decompiled game_is_playback() is the distributed client's check instead)
    if (!globals || !globals->map_active || globals->initializing || !game_is_multiplayer() ||
        globals->options.game_playback != 0 || !results->initialized)
        return false;
    const int engine = (int)results->game_variant.get_game_engine_index();
    if (!csr::mode_valid(engine))
        return false;
    *mode = engine;
    return true;
}

void capture_bot_skills(const c_game_results *results)
{
    for (int i = 0; i < 16; i++) {
        const s_game_results_player_data &player = results->players[i];
        if (player.player_exists && player.configuration.client.bot)
            g_game.bot_skill[i] = bot_skill_of(player);
    }
}

void snapshot(const c_game_results *results, DWORD now)
{
    memcpy(g_game.players, results->players, sizeof(g_game.players));
    g_game.teams = results->teams;
    memcpy(g_game.statistics, results->statistics.player, sizeof(g_game.statistics));
    memcpy(g_game.map, results->map_name, sizeof(g_game.map));
    g_game.local_machine = results->get_machine_index(&g_transport_security_globals.local_machine_identifier);
    capture_bot_skills(results);
    g_game.snapshot_tick = now;
    g_game.snapshot_valid = true;
}

struct s_counted {
    unsigned int user;
    int player;
    csr::s_game game;
    csr::s_record_outcome outcome;
};

enum e_count_result {
    k_count_counted,      // for at least one profile
    k_count_nobody,       // no profile that keeps a record is signed in
    k_count_not_matched,  // profiles are signed in, but none is a player of the game
    k_count_no_opponents, // nobody to compare with
};

// A toast saying why a game that ended was not counted.
void toast_not_counted(const char *why)
{
    char line[160];
    csnzprintf(line, sizeof(line), "a game was not counted: %s", why);
    log_line(line);
    guide_toast_post(GUIDE_TOAST_RECORD, port_l10n_text("Service Record"), port_l10n_text("Game not counted"), "",
                     port_l10n_text(why));
}

// The game's thread: counts a game for every local profile in it. `quit`: left before its results were final.
e_count_result count_game(const s_game_results_player_data *players, const s_game_results_teams *teams,
                          const s_game_results_player_statistics *statistics, const unsigned short *map_name, int mode,
                          bool team_game, bool quit, int seconds)
{
    static s_counted counted[k_users];
    unsigned int count = 0;
    bool signed_in = false;
    const unsigned int now = (unsigned int)_time64(0);
    char map[csr::k_label];
    csr::utf16_to_utf8(map_name, 32, map, sizeof(map));
    // the games, from every player's rating before any of them changes
    for (unsigned int user = 0; user < k_users; user++) {
        if (!slot_keeps_games(g_slots[user]))
            continue;
        signed_in = true;
        int self = -1;
        for (int i = 0; i < 16 && self < 0; i++)
            if (players[i].player_exists && !players[i].configuration.client.bot &&
                port_profile_user_owns_xuid(user, players[i].configuration.client.xuid))
                self = i;
        if (self < 0)
            continue;
        s_counted &entry = counted[count];
        memset(&entry, 0, sizeof(entry));
        entry.user = user;
        entry.player = self;
        csr::s_game &game = entry.game;
        game.mode = mode;
        game.team_game = team_game ? 1 : 0;
        game.self = self;
        for (int i = 0; i < 16; i++) {
            const s_game_results_player_data &player = players[i];
            csr::s_participant &p = game.players[i];
            p.exists = player.player_exists ? 1 : 0;
            p.team = team_game ? (int)player.configuration.host.team_index : -1;
            p.standing = (int)player.standing;
            if (player.configuration.client.bot) {
                p.rating = csr::bot_rating(g_game.bot_skill[i] > 0 ? g_game.bot_skill[i] : bot_skill_of(player));
            } else {
                const int other = user_of_xuid(player.configuration.client.xuid);
                p.rating = other >= 0 ? csr::mode_rating(g_slots[other].career.modes[mode]) : csr::prior_rating();
            }
            const s_game_results_team_data &team = teams->team[i];
            game.team_standing[i] = team.team_exists ? (int)team.standing : -1;
        }
        for (int k = 0; k < csr::k_statistic_count; k++)
            game.stats[k] = statistics[self].game_statistics[k].value;
        for (int k = 0; k < csr::k_medal_count; k++)
            game.medals[k] = statistics[self].medals[k].value;
        game.quit = quit || game.stats[csr::k_stat_games_completed] == 0 ? 1 : 0;
        game.seconds = seconds;
        game.when = now;
        memcpy(game.map, map, sizeof(game.map));
        count++;
    }
    if (count == 0) {
        if (signed_in) {
            // what would match: the profiles' XUIDs against the players' (the log only)
            char line[256];
            csnzprintf(line, sizeof(line), "no profile matched: user 0 xuid %08x%08x, players:",
                       (unsigned int)(g_slots[0].xuid >> 32), (unsigned int)g_slots[0].xuid);
            for (int i = 0; i < 16; i++)
                if (players[i].player_exists && !players[i].configuration.client.bot)
                    csnzprintf(line + strlen(line), sizeof(line) - strlen(line), " %08x%08x",
                               (unsigned int)(players[i].configuration.client.xuid >> 32),
                               (unsigned int)players[i].configuration.client.xuid);
            log_line(line);
        }
        return signed_in ? k_count_not_matched : k_count_nobody;
    }
    bool any = false;
    {
        s_locked locked;
        for (unsigned int i = 0; i < count; i++) {
            s_slot &slot = g_slots[counted[i].user];
            any = csr::record(slot.career, counted[i].game, game_ranks, &counted[i].outcome) || any;
            derive(slot);
        }
    }
    // outside the lock: files, toasts, the Guide
    for (unsigned int i = 0; i < count; i++) {
        const s_counted &entry = counted[i];
        if (!entry.outcome.counted)
            continue;
        const s_slot &slot = g_slots[entry.user];
        save(slot);
        char player_name[csr::k_label];
        wide_to_utf8(players[entry.player].configuration.host.name, player_name, sizeof(player_name));
        char title[GUIDE_LABEL], text[GUIDE_LABEL * 2], detail[GUIDE_LABEL], hint[GUIDE_LABEL];
        int kind = GUIDE_TOAST_RECORD;
        {
            s_locked locked;
            const char *name = mode_name(mode);
            if (entry.outcome.overall_promoted) {
                kind = GUIDE_TOAST_PROMOTION;
                csstrnzcpy(title, port_l10n_text("Promoted"), sizeof(title));
                rank_name(slot.overall.rank, slot.overall.grade, text, sizeof(text));
            } else if (entry.outcome.skill_after > entry.outcome.skill_before && entry.outcome.skill_before > 0) {
                kind = GUIDE_TOAST_PROMOTION;
                csstrnzcpy(title, port_l10n_text("Skill Level Up"), sizeof(title));
                csnzprintf(text, sizeof(text), "%s: skill %d", name, entry.outcome.skill_after);
            } else if (entry.outcome.promoted) {
                kind = GUIDE_TOAST_PROMOTION;
                csnzprintf(title, sizeof(title), "%s Promotion", name);
                rank_name(slot.modes[mode].rank, slot.modes[mode].grade, text, sizeof(text));
            } else {
                csstrnzcpy(title, port_l10n_text("Service Record"), sizeof(title));
                csnzprintf(text, sizeof(text), "%s: %s", name,
                           csr_pages::result_text(k_names, entry.outcome.result));
            }
            csnzprintf(detail, sizeof(detail), "Skill %d", entry.outcome.skill_after);
            if (entry.outcome.exp_gained > 0)
                csnzprintf(hint, sizeof(hint), "%s  +%d EXP", player_name, entry.outcome.exp_gained);
            else
                csstrnzcpy(hint, player_name, sizeof(hint));
        }
        guide_toast_post(kind, title, text, detail, hint);
        char line[200];
        csnzprintf(line, sizeof(line), "%s: game type %d %s, skill %d -> %d, %u EXP, %d s", player_name, mode,
                   entry.outcome.result == csr::k_result_win    ? "win"
                   : entry.outcome.result == csr::k_result_tie  ? "tie"
                   : entry.outcome.result == csr::k_result_quit ? "quit"
                                                                : "loss",
                   entry.outcome.skill_before, entry.outcome.skill_after, slot.career.modes[mode].exp, seconds);
        log_line(line);
    }
    guide_record_changed();
    return any ? k_count_counted : k_count_no_opponents;
}

// The game's thread: the results are final.
void game_finished(const c_game_results *results, DWORD now)
{
    int seconds = (int)((now - g_game.first_tick) / 1000);
    if (results->summary_valid && results->finish_valid && results->finish_value > results->end_reason)
        seconds = (int)(results->finish_value - results->end_reason);
    if (seconds < k_minimum_game_seconds) {
        toast_not_counted("The game lasted under a minute.");
        return;
    }
    capture_bot_skills(results);
    switch (count_game(results->players, &results->teams, results->statistics.player, results->map_name, g_game.mode,
                       results->teams_enabled, false, seconds)) {
    case k_count_nobody:
        toast_not_counted("No profile was signed in: sign in to keep a record.");
        break;
    case k_count_not_matched:
        toast_not_counted("The signed-in profile was not found among the players.");
        break;
    case k_count_no_opponents:
        toast_not_counted("There was nobody to play against.");
        break;
    default:
        break;
    }
}

// The game's thread: the game went away before its results were final.
void game_left(DWORD now)
{
    if (!g_game.snapshot_valid || now - g_game.first_tick < k_minimum_game_milliseconds)
        return;
    for (int i = 0; i < 16; i++) {
        const s_game_results_player_data &player = g_game.players[i];
        if (player.player_exists && !player.configuration.client.bot &&
            (g_game.local_machine < 0 || player.machine_index != g_game.local_machine))
            return; // a player from another console: their game may have ended it
    }
    count_game(g_game.players, &g_game.teams, g_game.statistics, g_game.map, g_game.mode, g_game.team_game, true,
               (int)((now - g_game.first_tick) / 1000));
}

// The game's thread: once a sign-in, once the rank names are read (or after a while without them), a toast with the
// profile's rank: the record is kept, and this is how to see it.
void announce_update(DWORD now)
{
    for (unsigned int user = 0; user < k_users; user++) {
        s_slot &slot = g_slots[user];
        if (!slot.announce || !slot_keeps_games(slot))
            continue;
        if (!g_names.ranks_ready && now - slot.loaded_tick < 10000)
            continue;
        char title[GUIDE_LABEL], text[GUIDE_LABEL * 2], detail[GUIDE_LABEL], hint[GUIDE_LABEL];
        {
            s_locked locked;
            slot.announce = false;
            const csr::s_mode all = csr::totals(slot.career);
            csstrnzcpy(title, port_l10n_text("Service Record"), sizeof(title));
            rank_name(slot.overall.rank, slot.overall.grade, text, sizeof(text));
            csnzprintf(detail, sizeof(detail), all.games == 1 ? "%u game" : "%u games", all.games);
        }
        if (HALO3_BUILD_COMMIT[0] != 0)
            csnzprintf(hint, sizeof(hint), "Open: Guide or Back + Start  |  %s", HALO3_BUILD_COMMIT);
        else
            csstrnzcpy(hint, "Open: Guide or Back + Start", sizeof(hint));
        guide_toast_post(GUIDE_TOAST_RECORD, title, text, detail, hint);
    }
}

void games_update(DWORD now)
{
    const c_game_results *results = &g_current_game_results;
    int mode = 0;
    const bool eligible = eligible_results(results, &mode);
    if (g_game.active && !g_game.done && (!eligible || results->unique_id != g_game.unique_id)) {
        game_left(now);
        g_game.done = true;
    }
    if (!eligible) {
        g_game.active = false;
        return;
    }
    if (!g_game.active || results->unique_id != g_game.unique_id) {
        memset(&g_game, 0, sizeof(g_game));
        g_game.active = true;
        g_game.unique_id = results->unique_id;
        g_game.mode = mode;
        g_game.team_game = results->teams_enabled;
        g_game.first_tick = now;
        g_game.local_machine = -1;
        g_game.done = results->finalized; // over before it was seen: not followed from its start
        return;
    }
    if (g_game.done)
        return;
    if (results->finalized) {
        game_finished(results, now);
        g_game.done = true;
        return;
    }
    if (!g_game.snapshot_valid || now - g_game.snapshot_tick >= k_snapshot_milliseconds)
        snapshot(results, now);
}

} // namespace

// The game's thread, once per UI update (update_xenon_messages): sign-ins, games, the game's statistics.
extern "C" void custom_service_record_update(void)
{
    if (!enabled())
        return;
    const DWORD now = GetTickCount();
    names_refresh(now);
    bool changed = profiles_refresh();
    announce_update(now);
    games_update(now);
    if (g_derive_tick == 0 || now - g_derive_tick >= k_derive_milliseconds) {
        g_derive_tick = now != 0 ? now : 1;
        s_locked locked;
        for (unsigned int user = 0; user < k_users; user++)
            if (slot_keeps_games(g_slots[user]))
                derive(g_slots[user]);
    }
    lobby_update();
    if (changed)
        guide_record_changed();
}

// The Guide (any thread, its lock held): page `page` of user `user_index`'s record.
extern "C" PORT_MS_ABI int port_guide_service_record(unsigned int user_index, int page_id, guide_record_page *out)
{
    if (!out)
        return 0;
    memset(out, 0, sizeof(*out));
    csr_pages::s_page page = { out, &k_names };
    if (!enabled()) {
        page.line(port_l10n_text("The Service Record is turned off (HALO3_SERVICE_RECORD=0)."));
        return 0;
    }
    // the sign-in first: the profiles' own lock is never taken under g_lock
    const unsigned int serial =
        user_index < k_users && port_profile_signed_in(user_index) ? port_profile_user_serial(user_index) : 0;
    if (serial == 0) {
        page.line(port_l10n_text("Sign in to keep a Service Record."));
        return 0;
    }
    s_locked locked;
    const s_slot &slot = g_slots[user_index];
    if (slot.serial != serial) {
        page.line(port_l10n_text("Reading the Service Record..."));
        return 0;
    }
    if (slot.state == k_slot_guest) {
        page.line(port_l10n_text("Guests do not keep a Service Record."));
        return 0;
    }
    const csr_pages::s_record record = { &slot.career, &slot.overall, slot.modes };
    if (!csr_pages::build_page(record, k_names, page_id, out))
        return 0;
    if (page_id == GUIDE_RECORD_OVERVIEW && HALO3_BUILD_COMMIT[0] != 0) {
        char build[40];
        csnzprintf(build, sizeof(build), "Build %s", HALO3_BUILD_COMMIT);
        page.line(build);
    }
    if (slot.state == k_slot_unavailable)
        page.line(port_l10n_text("The saved record could not be read: this session's games are not saved."));
    return 1;
}
