// port/app/features/custom_service_record_pages.h: the Service Record's pages for the Guide (port_guide_service_record,
// custom_service_record.cpp), built from a record (custom_service_record_core.h) and the names the caller supplies
// (the game's own strings once read, English before), free of the game's headers so a host test builds it too
// (port/tools/service_record_test.cpp).
//
// The includer defines CSR_PAGES_FORMAT(buffer, capacity, format, ...): printf into `buffer`, always terminated (the
// game: csnzprintf).
#ifndef PORT_APP_FEATURES_CUSTOM_SERVICE_RECORD_PAGES_H
#define PORT_APP_FEATURES_CUSTOM_SERVICE_RECORD_PAGES_H

#include "custom_service_record_core.h"
#include "xam/guide.h"

#ifndef CSR_PAGES_FORMAT
#error "define CSR_PAGES_FORMAT(buffer, capacity, format, ...) before including custom_service_record_pages.h"
#endif

namespace csr_pages {

// What the pages name things with.
struct s_names {
    const char *(*mode_name)(int mode);
    const char *(*medal_name)(int medal);
    void (*rank_name)(int rank, int grade, char *out, unsigned int capacity);
    const char *(*text)(const char *english); // a label in the player's language (port_l10n_text)
};

// A profile's record and what the game's thresholds make of it.
struct s_record {
    const csr::s_career *career;
    const csr::s_rank_info *overall;
    const csr::s_rank_info *modes; // [csr::k_mode_count]
};

// `text` into `out`, cut to fit `capacity` bytes (NUL included) at a whole UTF-8 character.
inline void copy_text(char *out, const char *text, unsigned int capacity)
{
    if (capacity == 0)
        return;
    if (!text)
        text = "";
    unsigned int n = 0;
    while (text[n] != 0 && n + 1 < capacity)
        n++;
    if (text[n] != 0) // cut: back to the start of the character it would split
        while (n > 0 && ((unsigned char)text[n] & 0xc0) == 0x80)
            n--;
    for (unsigned int i = 0; i < n; i++)
        out[i] = text[i];
    out[n] = 0;
}

inline void append_text(char *out, const char *text, unsigned int capacity)
{
    unsigned int n = 0;
    while (n < capacity && out[n] != 0)
        n++;
    if (n < capacity)
        copy_text(out + n, text, capacity - n);
}

inline const char *result_text(const s_names &names, int result)
{
    switch (result) {
    case csr::k_result_win: return names.text("Win");
    case csr::k_result_tie: return names.text("Tie");
    case csr::k_result_quit: return names.text("Quit");
    default: return names.text("Loss");
    }
}

// "1.25": hundredths, rounded (a denominator of 0 counts as 1)
inline void ratio_text(unsigned int numerator, unsigned int denominator, char *out, unsigned int capacity)
{
    const unsigned long long d = denominator ? denominator : 1;
    const unsigned long long hundredths = ((unsigned long long)numerator * 200ull + d) / (2ull * d);
    CSR_PAGES_FORMAT(out, capacity, "%u.%02u", (unsigned int)(hundredths / 100), (unsigned int)(hundredths % 100));
}

// "66.7%"
inline void percent_text(unsigned int part, unsigned int whole, char *out, unsigned int capacity)
{
    const unsigned long long tenths = whole ? ((unsigned long long)part * 2000ull + whole) / (2ull * whole) : 0;
    CSR_PAGES_FORMAT(out, capacity, "%u.%u%%", (unsigned int)(tenths / 10), (unsigned int)(tenths % 10));
}

inline void time_text(unsigned int seconds, char *out, unsigned int capacity)
{
    if (seconds >= 3600)
        CSR_PAGES_FORMAT(out, capacity, "%uh %02um", seconds / 3600, seconds / 60 % 60);
    else if (seconds >= 60)
        CSR_PAGES_FORMAT(out, capacity, "%um %02us", seconds / 60, seconds % 60);
    else
        CSR_PAGES_FORMAT(out, capacity, "%us", seconds);
}

inline void next_rank_line(const s_names &names, const csr::s_rank_info &info, char *out, unsigned int capacity)
{
    if (info.next_exp >= 0 && info.next_skill >= 0)
        CSR_PAGES_FORMAT(out, capacity, "Next rank: %d EXP, or skill %d", info.next_exp, info.next_skill);
    else if (info.next_exp >= 0)
        CSR_PAGES_FORMAT(out, capacity, "Next rank: %d EXP", info.next_exp);
    else if (info.next_skill >= 0)
        CSR_PAGES_FORMAT(out, capacity, "Next rank: skill %d", info.next_skill);
    else
        copy_text(out, names.text("The highest rank"), capacity);
}

const char *const k_about_rank = "From EXP and the highest skill level reached, by Halo 3's own rank thresholds.";
const char *const k_about_skill = "1 to 50. Moves at most one level a game: up after a game that raised your skill "
                                  "estimate, down after one that lowered it. Tougher bots count for more.";
const char *const k_about_exp = "One for each game won.";

struct s_page {
    guide_record_page *out;
    const s_names *names;

    void row(int link, const char *text, const char *detail, const char *about = 0)
    {
        if (out->row_count >= GUIDE_ITEMS)
            return;
        guide_record_row &r = out->rows[out->row_count++];
        r.link = link;
        copy_text(r.text, text ? text : "", sizeof(r.text));
        copy_text(r.detail, detail ? detail : "", sizeof(r.detail));
        copy_text(r.about, about ? about : "", sizeof(r.about));
    }

    // a stat: its label in the player's language, its value
    void stat(const char *label, const char *value, const char *about = 0)
    {
        row(GUIDE_RECORD_NONE, names->text(label), value, about ? names->text(about) : 0);
    }

    void number(const char *label, unsigned int value, const char *about = 0)
    {
        char text[24];
        CSR_PAGES_FORMAT(text, sizeof(text), "%u", value);
        stat(label, text, about);
    }

    void line(const char *text)
    {
        if (out->body[0] != 0)
            append_text(out->body, "\n", sizeof(out->body));
        append_text(out->body, text, sizeof(out->body));
    }
};

// The stat rows every card has.
inline void common_rows(s_page &page, const csr::s_mode &m)
{
    char text[GUIDE_LABEL];
    const unsigned int completed = m.wins + m.losses + m.ties;
    page.number("Games", m.games);
    page.number("Wins", m.wins);
    page.number("Losses", m.losses);
    page.number("Ties", m.ties);
    page.number("Quits", m.quits, "Games left before the end: each counts as a loss.");
    percent_text(m.wins, completed + m.quits, text, sizeof(text));
    page.stat("Win Rate", text);
    page.number("Kills", m.kills);
    page.number("Deaths", m.deaths);
    page.number("Assists", m.assists);
    ratio_text(m.kills, m.deaths, text, sizeof(text));
    page.stat("Kill/Death Ratio", text);
    ratio_text(csr::add_saturated(m.kills, m.assists), m.deaths, text, sizeof(text));
    page.stat("Kills + Assists per Death", text);
    if (m.games != 0) {
        ratio_text(m.kills, m.games, text, sizeof(text));
        page.stat("Kills per Game", text);
    }
    page.number("Best Killing Spree", m.best_spree);
    page.number("Betrayals", m.betrayals);
    page.number("Suicides", m.suicides);
    page.number("Score", m.score);
    time_text(m.seconds_alive, text, sizeof(text));
    page.stat("Time Alive", text);
}

// The medals earned, most first.
inline void medal_rows(s_page &page, const unsigned int *medals)
{
    unsigned int total = 0;
    for (int i = 0; i < csr::k_medal_count; i++)
        total = csr::add_saturated(total, medals[i]);
    page.number("Medals", total);
    bool shown[csr::k_medal_count] = {};
    for (;;) {
        int best = -1;
        for (int i = 0; i < csr::k_medal_count; i++)
            if (!shown[i] && medals[i] != 0 && (best < 0 || medals[i] > medals[best]))
                best = i;
        if (best < 0)
            break;
        shown[best] = true;
        const char *name = page.names->medal_name(best);
        if (!name || name[0] == 0)
            continue; // the results' unused slots
        char count[24];
        CSR_PAGES_FORMAT(count, sizeof(count), "%u", medals[best]);
        page.row(GUIDE_RECORD_NONE, name, count);
    }
}

// The blade's own page: the profile's rank, then the last game, every game type together and a row per game type.
inline void overview_page(const s_record &record, s_page &page)
{
    const s_names &names = *page.names;
    char text[GUIDE_TEXT / 4], detail[GUIDE_LABEL];
    unsigned int exp;
    int highest;
    csr::overall_progress(*record.career, &exp, &highest);
    const csr::s_mode all = csr::totals(*record.career);
    names.rank_name(record.overall->rank, record.overall->grade, text, sizeof(text));
    page.line(text);
    CSR_PAGES_FORMAT(text, sizeof(text), "%u EXP  |  Highest skill %d", exp, highest);
    page.line(text);
    if (all.games == 0) {
        page.line(names.text("Play multiplayer games, custom games with bots included, to rank up: each game type "
                             "keeps its own skill level, and every win earns EXP."));
    } else {
        next_rank_line(names, *record.overall, text, sizeof(text));
        page.line(text);
    }
    const csr::s_last_game &last = record.career->last;
    if (last.valid) {
        CSR_PAGES_FORMAT(detail, sizeof(detail), "%s  |  %s", result_text(names, last.result),
                         names.mode_name(last.mode));
        page.row(GUIDE_RECORD_LAST, names.text("Last Game"), detail, names.text("The last game counted."));
    }
    char kd[24];
    ratio_text(all.kills, all.deaths, kd, sizeof(kd));
    CSR_PAGES_FORMAT(detail, sizeof(detail), "%u games  |  K/D %s", all.games, kd);
    page.row(GUIDE_RECORD_ALL, names.text("All Game Types"), detail,
             names.text("Every game type together, and the profile's rank."));
    for (int i = 0; i < csr::k_mode_order_count; i++) {
        const int mode = csr::k_mode_order[i];
        const csr::s_mode &m = record.career->modes[mode];
        if (m.games != 0)
            CSR_PAGES_FORMAT(detail, sizeof(detail), "Skill %d", m.skill);
        else
            copy_text(detail, names.text("Not played"), sizeof(detail));
        page.row(mode, names.mode_name(mode), detail);
    }
}

inline void all_page(const s_record &record, s_page &page)
{
    const s_names &names = *page.names;
    char text[GUIDE_TEXT / 4];
    unsigned int exp;
    int highest;
    csr::overall_progress(*record.career, &exp, &highest);
    const csr::s_mode all = csr::totals(*record.career);
    copy_text(page.out->title, names.text("All Game Types"), sizeof(page.out->title));
    names.rank_name(record.overall->rank, record.overall->grade, text, sizeof(text));
    page.line(text);
    CSR_PAGES_FORMAT(text, sizeof(text), "%u EXP  |  Highest skill %d", exp, highest);
    page.line(text);
    next_rank_line(names, *record.overall, text, sizeof(text));
    page.line(text);
    names.rank_name(record.overall->rank, record.overall->grade, text, sizeof(text));
    page.stat("Rank", text, k_about_rank);
    page.number("Highest Skill", (unsigned int)highest, "The highest skill level reached in any game type.");
    page.number("EXP", exp, k_about_exp);
    common_rows(page, all);
    medal_rows(page, all.medals);
}

inline void mode_page(const s_record &record, int mode, s_page &page)
{
    const s_names &names = *page.names;
    char text[GUIDE_TEXT / 4];
    const csr::s_mode &m = record.career->modes[mode];
    const csr::s_rank_info &info = record.modes[mode];
    copy_text(page.out->title, names.mode_name(mode), sizeof(page.out->title));
    if (m.games == 0) {
        CSR_PAGES_FORMAT(text, sizeof(text), "No %s games counted yet.", names.mode_name(mode));
        page.line(text);
        return;
    }
    names.rank_name(info.rank, info.grade, text, sizeof(text));
    page.line(text);
    CSR_PAGES_FORMAT(text, sizeof(text), "Skill %d (highest %d)  |  %u EXP", m.skill, m.highest_skill, m.exp);
    page.line(text);
    next_rank_line(names, info, text, sizeof(text));
    page.line(text);
    names.rank_name(info.rank, info.grade, text, sizeof(text));
    page.stat("Rank", text, k_about_rank);
    page.number("Skill Level", (unsigned int)m.skill, k_about_skill);
    page.number("Highest Skill", (unsigned int)m.highest_skill);
    page.number("EXP", m.exp, k_about_exp);
    if (m.streak > 0)
        CSR_PAGES_FORMAT(text, sizeof(text), m.streak == 1 ? "%d win" : "%d wins", m.streak);
    else if (m.streak < 0)
        CSR_PAGES_FORMAT(text, sizeof(text), m.streak == -1 ? "%d loss" : "%d losses", -m.streak);
    else
        copy_text(text, "-", sizeof(text));
    page.stat("Streak", text);
    common_rows(page, m);
    const csr::s_objective_stat *objectives = csr::objective_stats(mode);
    for (int i = 0; i < csr::k_objective_count; i++) {
        if (objectives[i].statistic < 0)
            continue;
        if (objectives[i].seconds) {
            time_text(m.objective[i], text, sizeof(text));
            page.stat(objectives[i].label, text);
        } else {
            page.number(objectives[i].label, m.objective[i]);
        }
    }
    medal_rows(page, m.medals);
    const csr::s_rating rating = csr::mode_rating(m);
    const int mu10 = csr::round_to_int(rating.mu * 10.0), sigma10 = csr::round_to_int(rating.sigma * 10.0);
    CSR_PAGES_FORMAT(text, sizeof(text), "%s%d.%d / %d.%d", mu10 < 0 ? "-" : "", (mu10 < 0 ? -mu10 : mu10) / 10,
                     (mu10 < 0 ? -mu10 : mu10) % 10, sigma10 / 10, sigma10 % 10);
    page.stat("Skill Estimate", text, "TrueSkill mean / deviation; the level aims at the mean less three deviations.");
}

inline void last_page(const s_record &record, s_page &page)
{
    const s_names &names = *page.names;
    const csr::s_last_game &last = record.career->last;
    copy_text(page.out->title, names.text("Last Game"), sizeof(page.out->title));
    if (!last.valid) {
        page.line(names.text("No game counted yet."));
        return;
    }
    char text[GUIDE_TEXT / 4], place[GUIDE_LABEL], when[24];
    if (last.map[0] != 0)
        CSR_PAGES_FORMAT(text, sizeof(text), "%s on %s", names.mode_name(last.mode), last.map);
    else
        copy_text(text, names.mode_name(last.mode), sizeof(text));
    page.line(text);
    CSR_PAGES_FORMAT(place, sizeof(place), last.team_game ? "Team %d of %d" : "%d of %d", last.place,
                     last.competitors);
    time_text((unsigned int)(last.seconds > 0 ? last.seconds : 0), when, sizeof(when));
    CSR_PAGES_FORMAT(text, sizeof(text), "%s  |  %s  |  %s", result_text(names, last.result), place, when);
    page.line(text);
    page.stat("Result", result_text(names, last.result));
    page.stat("Place", place);
    CSR_PAGES_FORMAT(text, sizeof(text), "%d", last.score);
    page.stat("Score", text);
    page.number("Kills", (unsigned int)last.kills);
    page.number("Deaths", (unsigned int)last.deaths);
    page.number("Assists", (unsigned int)last.assists);
    ratio_text((unsigned int)last.kills, (unsigned int)last.deaths, text, sizeof(text));
    page.stat("Kill/Death Ratio", text);
    page.number("Best Killing Spree", (unsigned int)last.best_spree);
    page.number("Betrayals", (unsigned int)last.betrayals);
    page.number("Suicides", (unsigned int)last.suicides);
    CSR_PAGES_FORMAT(text, sizeof(text), "%d -> %d", last.skill_before, last.skill_after);
    page.stat("Skill Level", text, k_about_skill);
    CSR_PAGES_FORMAT(text, sizeof(text), "+%d", last.exp_gained);
    page.stat("EXP", text, k_about_exp);
    char before[GUIDE_LABEL], after[GUIDE_LABEL];
    if (last.rank_after * 4 + last.grade_after > last.rank_before * 4 + last.grade_before) {
        names.rank_name(last.rank_before, last.grade_before, before, sizeof(before));
        names.rank_name(last.rank_after, last.grade_after, after, sizeof(after));
        CSR_PAGES_FORMAT(text, sizeof(text), "%s, now %s", names.mode_name(last.mode), after);
        page.row(GUIDE_RECORD_NONE, names.text("Promoted"), text, before);
    }
    if (last.overall_rank_after * 4 + last.overall_grade_after >
        last.overall_rank_before * 4 + last.overall_grade_before) {
        names.rank_name(last.overall_rank_after, last.overall_grade_after, after, sizeof(after));
        page.stat("Profile Promoted", after);
    }
    for (int i = 0; i < last.medal_kinds && i < csr::k_last_medals; i++) {
        const char *name = names.medal_name(last.medal_ids[i]);
        if (!name || name[0] == 0)
            continue;
        CSR_PAGES_FORMAT(text, sizeof(text), "%u", (unsigned int)last.medal_counts[i]);
        page.row(GUIDE_RECORD_NONE, name, text);
    }
}

// Fills `out` (cleared first) with page `page_id` of `record`. Returns 0 for a page that does not exist.
inline int build_page(const s_record &record, const s_names &names, int page_id, guide_record_page *out)
{
    s_page page = { out, &names };
    if (page_id == GUIDE_RECORD_OVERVIEW)
        overview_page(record, page);
    else if (page_id == GUIDE_RECORD_ALL)
        all_page(record, page);
    else if (page_id == GUIDE_RECORD_LAST)
        last_page(record, page);
    else if (csr::mode_valid(page_id))
        mode_page(record, page_id, page);
    else
        return 0;
    return 1;
}

} // namespace csr_pages

#endif
