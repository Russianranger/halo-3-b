// port/tools/service_record_test.cpp: host checks of the custom games Service Record's bookkeeping
// (port/app/features/custom_service_record_core.h): the skill update against TrueSkill's closed form, how the level
// shown climbs against bots of each difficulty, the results it reads, and the file.
//
//   c++ -std=c++17 -O2 -Wall -Wextra -Iport/sdk -o /tmp/service_record_test port/tools/service_record_test.cpp
//   /tmp/service_record_test
#include <stdio.h>
#include <stdlib.h>

#define PORT_MS_ABI
#define CSR_PAGES_FORMAT(buffer, capacity, ...) snprintf(buffer, capacity, __VA_ARGS__)
#include "../app/features/custom_service_record_core.h"
#include "../app/features/custom_service_record_pages.h"

namespace {

int g_failures = 0, g_checks = 0;

void check(bool ok, const char *what)
{
    g_checks++;
    if (!ok) {
        g_failures++;
        printf("FAIL: %s\n", what);
    }
}

bool near(double a, double b, double tolerance) { return fabs(a - b) <= tolerance; }

// The default network configuration's thresholds (source/networking/network_configuration.cpp,
// network_configuration_initialize_private) and multiplayer_game_hopper_compute_experience_rank, for the test only: the
// port uses the game's own.
void default_ranks(unsigned int exp, int highest_skill, int *rank_out, int *grade_out)
{
    static int grade_thresholds[56];
    static const int rank_skill[14] = { 0, 0, 0, 0, 0, 0, 0, 10, 20, 30, 35, 40, 45, 50 };
    static bool built = false;
    if (!built) {
        const int pairs[][2] = { { 4, 1 }, { 8, 2 }, { 9, 3 }, { 12, 5 }, { 13, 7 }, { 16, 10 }, { 17, 15 },
            { 20, 20 }, { 21, 30 }, { 22, 40 }, { 24, 50 }, { 25, 60 }, { 26, 150 }, { 27, 300 }, { 28, 70 },
            { 29, 85 }, { 30, 200 }, { 31, 400 }, { 32, 100 }, { 33, 150 }, { 34, 300 }, { 35, 600 }, { 36, 200 },
            { 37, 300 }, { 38, 600 }, { 39, 1200 }, { 40, 300 }, { 41, 450 }, { 42, 900 }, { 43, 1800 },
            { 44, 400 }, { 45, 600 }, { 46, 1200 }, { 47, 2400 }, { 48, 500 }, { 49, 1000 }, { 50, 2000 },
            { 51, 4000 }, { 52, 600 }, { 53, 1200 }, { 54, 2500 }, { 55, 5000 } };
        for (const auto &p : pairs)
            grade_thresholds[p[0]] = p[1];
        built = true;
    }
    const long difference = (long)exp;
    if (exp == 0) {
        *rank_out = *grade_out = 0;
        return;
    }
    long rank = 0;
    for (long index = 14; index-- > 0;)
        if (rank_skill[index] <= highest_skill) {
            rank = index;
            break;
        }
    long step;
    for (step = (rank << 2) | 3; step > 0; --step)
        if (grade_thresholds[step] != 0 && grade_thresholds[step] <= difference)
            break;
    *rank_out = (int)(step >> 2);
    *grade_out = (int)(step & 3);
}

double pdf(double x) { return exp(-0.5 * x * x) * 0.3989422804014327; }

// A deterministic generator for the simulations.
struct s_random {
    unsigned long long state;
    double uniform()
    {
        state = state * 6364136223846793005ull + 1442695040888963407ull;
        return ((state >> 11) + 0.5) / 9007199254740992.0;
    }
    double normal()
    {
        const double u = uniform(), v = uniform();
        return sqrt(-2.0 * log(u)) * cos(6.283185307179586 * v);
    }
};

csr::s_game empty_game(int mode, bool team_game)
{
    csr::s_game game;
    memset(&game, 0, sizeof(game));
    game.mode = mode;
    game.team_game = team_game ? 1 : 0;
    for (int i = 0; i < csr::k_participants; i++) {
        game.players[i].team = -1;
        game.players[i].standing = -1;
        game.team_standing[i] = -1;
    }
    game.when = 1700000000u;
    return game;
}

void test_normal()
{
    check(near(csr::normal_cdf(0.0), 0.5, 1e-7), "Phi(0)");
    check(near(csr::normal_cdf(1.959963985), 0.975, 1e-6), "Phi(1.96)");
    check(near(csr::normal_cdf(-1.959963985), 0.025, 1e-6), "Phi(-1.96)");
    check(near(exp(csr::log_normal_cdf(-3.0)), 0.0013498980, 1e-8), "log Phi(-3)");
    check(csr::finite_number(csr::log_normal_cdf(-40.0)) && csr::log_normal_cdf(-40.0) < -700.0, "log Phi far out");
    check(near(csr::log_normal_cdf(6.0), 0.0, 1e-8), "log Phi(6)");
}

// A free-for-all of two against a fixed opponent is TrueSkill's two-player game: the numerical update matches the
// closed form (Herbrich et al. 2007, with the draw margin's v and w).
void test_closed_form()
{
    const double opponent_mu = 32.0, opponent_sigma = 1.0;
    const double starts[][2] = { { 25.0, 25.0 / 3.0 }, { 30.0, 3.0 }, { 40.0, 1.5 }, { 10.0, 6.0 } };
    for (const auto &start : starts) {
        for (int outcome = -1; outcome <= 1; outcome += 2) {
            csr::s_rating rating = { start[0], start[1] };
            csr::s_comparison c;
            c.offset = opponent_mu;
            c.scale = sqrt(opponent_sigma * opponent_sigma + csr::k_beta * csr::k_beta);
            c.epsilon = csr::k_draw_z * sqrt(2.0) * csr::k_beta;
            c.outcome = outcome;
            const csr::s_rating after = csr::rating_update(rating, &c, 1);
            const double variance = rating.sigma * rating.sigma + csr::k_tau * csr::k_tau;
            const double cc = sqrt(variance + csr::k_beta * csr::k_beta + c.scale * c.scale);
            const double t = outcome * (rating.mu - opponent_mu) / cc, e = c.epsilon / cc;
            const double v = pdf(t - e) / csr::normal_cdf(t - e), w = v * (v + t - e);
            const double mu = rating.mu + outcome * variance / cc * v;
            const double sigma = sqrt(variance * (1.0 - variance / (cc * cc) * w));
            char what[128];
            snprintf(what, sizeof(what), "closed form mu (%.1f, %.2f, outcome %d): %.4f vs %.4f", start[0], start[1],
                outcome, after.mu, mu);
            check(near(after.mu, mu, 2e-3), what);
            snprintf(what, sizeof(what), "closed form sigma (%.1f, %.2f, outcome %d): %.4f vs %.4f", start[0], start[1],
                outcome, after.sigma, sigma);
            check(near(after.sigma, sigma, 2e-3), what);
        }
    }
    // a draw between equals moves nothing but the deviation
    csr::s_rating rating = { 32.0, 4.0 };
    csr::s_comparison c = { 32.0, sqrt(1.0 + csr::k_beta * csr::k_beta), csr::k_draw_z * sqrt(2.0) * csr::k_beta, 0 };
    const csr::s_rating after = csr::rating_update(rating, &c, 1);
    check(near(after.mu, 32.0, 1e-6) && after.sigma < 4.0, "draw between equals");
}

// How the level shown goes for a player of true skill `true_mu` against bots of difficulty skill `bot_skill`.
struct s_ladder {
    int level_after_10, level_after_50, level_after_200;
    double win_rate;
};

s_ladder ladder(double true_mu, int bot_skill, bool team_game, unsigned long long seed)
{
    csr::s_career career;
    memset(&career, 0, sizeof(career));
    s_random random = { seed };
    s_ladder out = {};
    int wins = 0;
    const int games = 200;
    for (int g = 1; g <= games; g++) {
        csr::s_game game = empty_game(2, team_game);
        const csr::s_rating bot = csr::bot_rating(bot_skill);
        double mine = 0.0, theirs = 0.0;
        if (team_game) {
            // 4 v 4: the player and three bots against four bots
            for (int i = 0; i < 8; i++) {
                game.players[i].exists = 1;
                game.players[i].team = i < 4 ? 0 : 1;
                game.players[i].rating = bot;
                const double performance = (i == 0 ? true_mu : bot.mu) + random.normal() * csr::k_beta;
                (i < 4 ? mine : theirs) += performance;
            }
            game.team_standing[0] = mine > theirs ? 0 : 1;
            game.team_standing[1] = mine > theirs ? 1 : 0;
        } else {
            // 1 v 1
            for (int i = 0; i < 2; i++) {
                game.players[i].exists = 1;
                game.players[i].rating = bot;
            }
            mine = true_mu + random.normal() * csr::k_beta;
            theirs = bot.mu + random.normal() * csr::k_beta;
            game.players[0].standing = mine > theirs ? 0 : 1;
            game.players[1].standing = mine > theirs ? 1 : 0;
        }
        game.self = 0;
        game.players[0].rating = csr::mode_rating(career.modes[2]);
        game.stats[csr::k_stat_games_won] = mine > theirs ? 1 : 0;
        game.stats[csr::k_stat_games_completed] = 1;
        wins += mine > theirs;
        csr::record(career, game, default_ranks, 0);
        if (g == 10)
            out.level_after_10 = career.modes[2].skill;
        if (g == 50)
            out.level_after_50 = career.modes[2].skill;
    }
    out.level_after_200 = career.modes[2].skill;
    out.win_rate = (double)wins / games;
    return out;
}

void test_ladders()
{
    static const int k_bot_skills[5] = { 5, 18, 32, 42, 50 }; // bot_lobby.cpp's k_diff_trueskill
    static const char *const k_names[5] = { "easy", "normal", "heroic", "legendary", "mythic" };
    printf("level shown after 10 / 50 / 200 games (win rate), 1 v 1 and 4 v 4:\n");
    for (int d = 0; d < 5; d++) {
        const csr::s_rating bot = csr::bot_rating(k_bot_skills[d]);
        // a player as good as the bots
        const s_ladder duel = ladder(bot.mu, k_bot_skills[d], false, 7 + d);
        const s_ladder team = ladder(bot.mu, k_bot_skills[d], true, 70 + d);
        printf("  even with %-9s (skill %2d): 1v1 %2d / %2d / %2d (%.2f)   4v4 %2d / %2d / %2d (%.2f)\n", k_names[d],
            k_bot_skills[d], duel.level_after_10, duel.level_after_50, duel.level_after_200, duel.win_rate,
            team.level_after_10, team.level_after_50, team.level_after_200, team.win_rate);
        char what[96];
        snprintf(what, sizeof(what), "1v1 even with %s settles near its skill", k_names[d]);
        check(abs(duel.level_after_200 - k_bot_skills[d]) <= 6 || (k_bot_skills[d] <= 6 && duel.level_after_200 <= 8),
            what);
        check(duel.level_after_10 <= 11, "at most one level per game");
    }
    // much better than the bots: the level climbs one per game, then settles above them; much worse: it stays low
    const s_ladder strong = ladder(45.0, 18, false, 99);
    const s_ladder weak = ladder(12.0, 42, false, 98);
    printf("  skill 45 vs normal bots: %d / %d / %d (%.2f); skill 12 vs legendary bots: %d / %d / %d (%.2f)\n",
        strong.level_after_10, strong.level_after_50, strong.level_after_200, strong.win_rate, weak.level_after_10,
        weak.level_after_50, weak.level_after_200, weak.win_rate);
    check(strong.level_after_10 == 11, "a winning streak climbs one level per game");
    check(strong.level_after_200 > 21 && strong.level_after_200 < 40,
        "beating normal bots does not reach legendary levels");
    check(weak.level_after_200 < 20, "losing to legendary bots keeps the level low");
}

void test_record()
{
    csr::s_career career;
    memset(&career, 0, sizeof(career));
    // free-for-all of four: second place, 12 kills, two medals
    csr::s_game game = empty_game(2, false);
    for (int i = 0; i < 4; i++) {
        game.players[i].exists = 1;
        game.players[i].standing = i == 0 ? 1 : i == 1 ? 0 : i;
        game.players[i].rating = csr::bot_rating(32);
    }
    game.players[0].rating = csr::prior_rating();
    game.stats[csr::k_stat_kills] = 12;
    game.stats[csr::k_stat_deaths] = 8;
    game.stats[csr::k_stat_assists] = 3;
    game.stats[csr::k_stat_most_kills_in_a_row] = 6;
    game.stats[csr::k_stat_in_game_total_score] = 12;
    game.stats[csr::k_stat_games_completed] = 1;
    game.medals[2] = 2;  // double kills
    game.medals[11] = 1; // killing spree
    game.seconds = 400;
    strcpy(game.map, "Guardian");
    csr::s_record_outcome outcome;
    check(csr::record(career, game, default_ranks, &outcome), "free-for-all counts");
    const csr::s_mode &slayer = career.modes[2];
    check(outcome.result == csr::k_result_loss && slayer.losses == 1 && slayer.games == 1 && slayer.exp == 0,
        "second place is a loss");
    check(career.last.place == 2 && career.last.competitors == 4, "place of four");
    check(slayer.kills == 12 && slayer.deaths == 8 && slayer.assists == 3 && slayer.best_spree == 6, "totals");
    check(slayer.medals[2] == 2 && slayer.medals[11] == 1, "medals");
    check(career.last.medal_kinds == 2 && career.last.medal_ids[0] == 2 && career.last.medal_counts[0] == 2,
        "last game's medals, most first");
    check(slayer.skill == 2 && slayer.highest_skill == 2,
        "beating two heroic bots raises the estimate: the first level up");
    check(slayer.streak == -1, "a loss streak");
    check(strcmp(career.last.map, "Guardian") == 0, "map");

    // first place: a win, EXP, Apprentice
    game.players[0].standing = 0;
    game.players[1].standing = 1;
    game.stats[csr::k_stat_games_won] = 1;
    game.players[0].rating = csr::mode_rating(career.modes[2]);
    check(csr::record(career, game, default_ranks, &outcome), "win counts");
    check(outcome.result == csr::k_result_win && slayer.wins == 1 && slayer.exp == 1 && outcome.exp_gained == 1,
        "first place is a win");
    check(outcome.promoted && career.last.rank_after == 1 && career.last.rank_before == 0, "promoted to rank 1");
    check(slayer.streak == 1, "a win streak");

    // shared first place without the game's win: a tie
    game.players[1].standing = 0;
    game.stats[csr::k_stat_games_won] = 0;
    csr::record(career, game, default_ranks, &outcome);
    check(outcome.result == csr::k_result_tie && slayer.ties == 1 && slayer.streak == 0, "shared first place is a tie");

    // quitting: a loss to everyone, the estimate drops
    const float mu_before = slayer.mu;
    game.quit = 1;
    csr::record(career, game, default_ranks, &outcome);
    check(outcome.result == csr::k_result_quit && slayer.quits == 1 && slayer.mu < mu_before, "a quit");
    check(slayer.games == 4 && slayer.games == slayer.wins + slayer.losses + slayer.ties + slayer.quits,
        "games add up");

    // nobody else: not counted
    csr::s_game alone = empty_game(2, false);
    alone.players[0].exists = 1;
    alone.players[0].standing = 0;
    check(!csr::record(career, alone, default_ranks, 0), "a game alone does not count");
    // Forge never counts
    csr::s_game forge = game;
    forge.mode = 5;
    forge.quit = 0;
    check(!csr::record(career, forge, default_ranks, 0), "Forge does not count");

    // team game: 2 v 2 v 2, the player's team second; objective statistics
    csr::s_game teams = empty_game(1, true);
    for (int i = 0; i < 6; i++) {
        teams.players[i].exists = 1;
        teams.players[i].team = i / 2;
        teams.players[i].rating = csr::bot_rating(18);
    }
    teams.players[0].rating = csr::prior_rating();
    teams.team_standing[0] = 1;
    teams.team_standing[1] = 0;
    teams.team_standing[2] = 2;
    teams.stats[15] = 2; // flag captures
    teams.stats[18] = 1; // flag returns
    teams.stats[csr::k_stat_games_completed] = 1;
    csr::s_comparison comparisons[16];
    const int count = csr::game_comparisons(teams, comparisons);
    check(count == 2, "a team game compares with each other team");
    check(count == 2 && ((comparisons[0].outcome == -1 && comparisons[1].outcome == 1) ||
                         (comparisons[0].outcome == 1 && comparisons[1].outcome == -1)), "lost to one, beat one");
    check(csr::record(career, teams, default_ranks, &outcome), "team game counts");
    check(outcome.result == csr::k_result_loss && career.last.place == 2 && career.last.competitors == 3,
        "second of three teams");
    check(career.modes[1].objective[0] == 2 && career.modes[1].objective[3] == 1, "flag captures and returns");

    const csr::s_mode all = csr::totals(career);
    check(all.games == 5 && all.kills == 48 && all.exp == 1, "totals of every game type");
    unsigned int exp;
    int skill;
    csr::overall_progress(career, &exp, &skill);
    check(exp == 1 && skill == slayer.highest_skill, "overall progress");
}

void test_file()
{
    csr::s_career career;
    memset(&career, 0, sizeof(career));
    s_random random = { 5 };
    for (int m = 0; m < csr::k_mode_count; m++) {
        if (!csr::mode_valid(m))
            continue;
        csr::s_mode &mode = career.modes[m];
        mode.games = 100 + m;
        mode.wins = 60;
        mode.losses = 30 + m;
        mode.ties = 5;
        mode.quits = 5;
        mode.kills = 4000000000u;
        mode.deaths = 1234;
        for (int i = 0; i < csr::k_objective_count; i++)
            mode.objective[i] = 7 * i + m;
        for (int i = 0; i < csr::k_medal_count; i++)
            mode.medals[i] = (unsigned int)(random.uniform() * 1000.0);
        mode.exp = 60;
        mode.skill = 30;
        mode.highest_skill = 33;
        mode.mu = 35.25f;
        mode.sigma = 1.125f;
        mode.first_played = 1690000000u;
        mode.last_played = 1700000000u;
        mode.streak = -3;
    }
    career.last.valid = 1;
    career.last.mode = 9;
    career.last.result = csr::k_result_quit;
    career.last.medal_kinds = 3;
    career.last.medal_ids[2] = 57;
    career.last.medal_counts[2] = 9;
    strcpy(career.last.map, "\xc3\x89" "d\xc3\xa9 - The Pit");
    static unsigned char buffer[csr::k_file_capacity];
    const unsigned int size = csr::serialize(career, buffer, sizeof(buffer));
    printf("file: %u bytes with every field of every game type\n", size);
    check(size > csr::k_file_header_size, "serialize");
    csr::s_career back;
    check(csr::parse(back, buffer, size), "parse");
    check(memcmp(&back.modes, &career.modes, sizeof(career.modes)) == 0, "game types round trip");
    check(memcmp(&back.last, &career.last, sizeof(career.last)) == 0, "last game round trips");
    buffer[size - 3] ^= 0x40;
    check(!csr::parse(back, buffer, size), "a damaged file is refused");
    buffer[size - 3] ^= 0x40;
    check(!csr::parse(back, buffer, size - 8), "a short file is refused");
    check(csr::serialize(career, buffer, 200) == 0, "a buffer too small writes nothing");

    // records a later version adds are skipped; impossible values are repaired
    unsigned char extra[csr::k_file_header_size + 3 * 8];
    memset(extra, 0, sizeof(extra));
    unsigned char *r = extra + csr::k_file_header_size;
    r[0] = 99; r[1] = 2; csr::put32(r + 4, 1234);              // slayer field 99
    r += 8; r[0] = csr::k_field_sigma; r[1] = 2; csr::put32(r + 4, csr::float_bits(-1.0f));
    r += 8; r[0] = csr::k_field_games; r[1] = 2; csr::put32(r + 4, 3);
    csr::put32(extra, csr::k_file_magic);
    csr::put32(extra + 4, csr::k_file_version);
    csr::put32(extra + 8, 3);
    csr::put32(extra + 12, 24);
    csr::put32(extra + 16, csr::fnv1a(extra + csr::k_file_header_size, 24));
    check(csr::parse(back, extra, sizeof(extra)), "unknown records are skipped");
    check(back.modes[2].games == 3 && back.modes[2].sigma == 0.0f, "a bad deviation falls back to the prior");

    // an empty record writes just the header
    csr::s_career empty;
    memset(&empty, 0, sizeof(empty));
    check(csr::serialize(empty, buffer, sizeof(buffer)) == csr::k_file_header_size, "empty record");
}

void test_text()
{
    const unsigned short wide[] = { 'S', 'n', 'o', 'w', 0x00e9, 0x4e16, 0xd83d, 0xde00, 0 };
    char out[64];
    csr::utf16_to_utf8(wide, 32, out, sizeof(out));
    check(strcmp(out, "Snow\xc3\xa9\xe4\xb8\x96\xf0\x9f\x98\x80") == 0, "UTF-16 to UTF-8");
    csr::utf16_to_utf8(wide, 32, out, 7);
    check(strcmp(out, "Snow\xc3\xa9") == 0, "fits exactly");
    csr::utf16_to_utf8(wide, 32, out, 6);
    check(strcmp(out, "Snow") == 0, "cut at a whole character");
    for (int m = 0; m < csr::k_mode_order_count; m++)
        check(csr::mode_valid(csr::k_mode_order[m]) && csr::mode_fallback_name(csr::k_mode_order[m])[0] != 0,
            "listed game types are named");
    for (int m = 0; m < csr::k_mode_count; m++) {
        const csr::s_objective_stat *stats = csr::objective_stats(m);
        for (int i = 0; i < csr::k_objective_count; i++)
            check(stats[i].statistic < csr::k_statistic_count && (stats[i].statistic < 0) == (stats[i].label[0] == 0),
                "objective statistics");
    }
}

// ---- the Guide's pages ----

const char *stub_mode(int mode) { return csr::mode_fallback_name(mode); }
const char *stub_medal(int medal) { return csr::medal_fallback_name(medal); }
void stub_rank(int rank, int grade, char *out, unsigned int capacity) { snprintf(out, capacity, "R%d G%d", rank, grade); }
const char *stub_text(const char *english) { return english; }
const csr_pages::s_names k_stub_names = { stub_mode, stub_medal, stub_rank, stub_text };

bool terminated(const char *text, unsigned int size)
{
    for (unsigned int i = 0; i < size; i++)
        if (text[i] == 0)
            return true;
    return false;
}

bool page_sane(const guide_record_page &page)
{
    if (page.row_count > GUIDE_ITEMS || !terminated(page.title, sizeof(page.title)) ||
        !terminated(page.body, sizeof(page.body)))
        return false;
    for (unsigned int i = 0; i < page.row_count; i++) {
        const guide_record_row &row = page.rows[i];
        if (!terminated(row.text, sizeof(row.text)) || !terminated(row.detail, sizeof(row.detail)) ||
            !terminated(row.about, sizeof(row.about)) || row.text[0] == 0)
            return false;
    }
    return true;
}

const guide_record_row *find_row(const guide_record_page &page, const char *text)
{
    for (unsigned int i = 0; i < page.row_count; i++)
        if (strcmp(page.rows[i].text, text) == 0)
            return &page.rows[i];
    return 0;
}

void test_pages()
{
    static guide_record_page page;
    csr::s_career career;
    memset(&career, 0, sizeof(career));
    csr::s_rank_info overall = {}, modes[csr::k_mode_count] = {};
    const csr_pages::s_record record = { &career, &overall, modes };

    // an empty record: the overview invites play, every game type is listed, the cards say there is nothing yet
    check(csr_pages::build_page(record, k_stub_names, GUIDE_RECORD_OVERVIEW, &page) && page_sane(page), "empty overview");
    check(page.row_count == 1 + csr::k_mode_order_count, "overview rows: all game types and each game type");
    check(page.rows[0].link == GUIDE_RECORD_ALL && page.rows[1].link == 2, "overview links");
    check(strstr(page.body, "rank up") != 0, "an empty record explains itself");
    memset(&page, 0, sizeof(page));
    check(csr_pages::build_page(record, k_stub_names, 2, &page) && page_sane(page) && page.row_count == 0 &&
              strstr(page.body, "No Slayer games") != 0, "an unplayed game type");
    memset(&page, 0, sizeof(page));
    check(csr_pages::build_page(record, k_stub_names, GUIDE_RECORD_LAST, &page) && page.row_count == 0,
        "no last game");
    const int bad_pages[] = { 0, 5, 11, -4, 1000 };
    for (int bad : bad_pages) {
        memset(&page, 0, sizeof(page));
        check(!csr_pages::build_page(record, k_stub_names, bad, &page), "no such page");
    }

    // a record with everything: every medal at its largest, every field full
    for (int m = 0; m < csr::k_mode_count; m++) {
        csr::s_mode &mode = career.modes[m];
        mode.games = mode.wins = mode.losses = mode.ties = mode.quits = 0xffffffffu;
        mode.kills = mode.deaths = mode.assists = mode.betrayals = mode.suicides = 0xffffffffu;
        mode.best_spree = mode.score = mode.seconds_alive = mode.exp = 0xffffffffu;
        for (int i = 0; i < csr::k_objective_count; i++)
            mode.objective[i] = 0xffffffffu;
        for (int i = 0; i < csr::k_medal_count; i++)
            mode.medals[i] = 0xffffffffu - (unsigned int)i;
        mode.skill = mode.highest_skill = 50;
        mode.mu = -12.34f; // shown with its sign
        mode.sigma = 99.9f;
        mode.streak = -2147483647;
        modes[m].rank = 13;
        modes[m].grade = 3;
        modes[m].next_exp = modes[m].next_skill = -1;
    }
    career.last.valid = 1;
    career.last.mode = 7;
    career.last.result = csr::k_result_win;
    career.last.rank_after = 13;
    career.last.grade_after = 3;
    career.last.overall_rank_after = 13;
    career.last.medal_kinds = csr::k_last_medals;
    for (int i = 0; i < csr::k_last_medals; i++) {
        career.last.medal_ids[i] = (unsigned short)(46 + i); // through the unused ones: skipped
        career.last.medal_counts[i] = 65535;
    }
    memset(career.last.map, 'M', sizeof(career.last.map) - 1);
    overall.rank = 13;
    overall.grade = 3;
    overall.next_exp = overall.next_skill = -1;
    int pages[] = { GUIDE_RECORD_OVERVIEW, GUIDE_RECORD_ALL, GUIDE_RECORD_LAST, 1, 2, 3, 4, 6, 7, 8, 9, 10 };
    unsigned int most = 0;
    for (int id : pages) {
        memset(&page, 0, sizeof(page));
        char what[64];
        snprintf(what, sizeof(what), "full record, page %d", id);
        check(csr_pages::build_page(record, k_stub_names, id, &page) && page_sane(page), what);
        if (page.row_count > most)
            most = page.row_count;
    }
    printf("pages: at most %u rows of %d\n", most, GUIDE_ITEMS);
    check(most < GUIDE_ITEMS, "every row fits");
    memset(&page, 0, sizeof(page));
    csr_pages::build_page(record, k_stub_names, 6, &page);
    const guide_record_row *estimate = find_row(page, "Skill Estimate");
    check(estimate && strcmp(estimate->detail, "-12.3 / 99.9") == 0, "estimate with its sign");
    const guide_record_row *takedowns = find_row(page, "VIP Takedowns");
    check(takedowns && strcmp(takedowns->detail, "4294967295") == 0, "VIP statistics on the VIP card");
    const guide_record_row *medals = find_row(page, "Medals");
    check(medals && strcmp(medals->detail, "4294967295") == 0, "the medal total saturates");
    check(find_row(page, "Extermination") && !find_row(page, ""), "medals named, the unused ones left out");
    memset(&page, 0, sizeof(page));
    csr_pages::build_page(record, k_stub_names, GUIDE_RECORD_LAST, &page);
    check(find_row(page, "Bomb Planted") && find_row(page, "Promoted") && find_row(page, "Profile Promoted"),
        "last game's medals and promotions");

    // numbers as shown
    char text[32];
    csr_pages::ratio_text(5, 4, text, sizeof(text));
    check(strcmp(text, "1.25") == 0, "ratio");
    csr_pages::ratio_text(2, 3, text, sizeof(text));
    check(strcmp(text, "0.67") == 0, "ratio rounds");
    csr_pages::ratio_text(7, 0, text, sizeof(text));
    check(strcmp(text, "7.00") == 0, "no deaths");
    csr_pages::percent_text(2, 3, text, sizeof(text));
    check(strcmp(text, "66.7%") == 0, "percent");
    csr_pages::percent_text(0, 0, text, sizeof(text));
    check(strcmp(text, "0.0%") == 0, "no games");
    csr_pages::time_text(3725, text, sizeof(text));
    check(strcmp(text, "1h 02m") == 0, "hours");
    csr_pages::time_text(125, text, sizeof(text));
    check(strcmp(text, "2m 05s") == 0, "minutes");
    // text cut to fit at a whole UTF-8 character
    char cut[8];
    csr_pages::copy_text(cut, "ab\xe4\xb8\x96\xe4\xb8\x96", sizeof(cut));
    check(strcmp(cut, "ab\xe4\xb8\x96") == 0, "cut before a split character");
    csr_pages::copy_text(cut, "abcdefghij", sizeof(cut));
    check(strcmp(cut, "abcdefg") == 0, "cut ASCII");
    char joined[12] = "abc";
    csr_pages::append_text(joined, "defghijklmn", sizeof(joined));
    check(strcmp(joined, "abcdefghijk") == 0, "append cut");
}

} // namespace

int main()
{
    test_normal();
    test_closed_form();
    test_ladders();
    test_record();
    test_file();
    test_text();
    test_pages();
    printf("%d checks, %d failed\n", g_checks, g_failures);
    return g_failures == 0 ? 0 : 1;
}
