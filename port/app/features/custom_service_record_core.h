// port/app/features/custom_service_record_core.h: the bookkeeping behind the custom games Service Record
// (custom_service_record.cpp), kept free of the game's headers so a host test builds it alone
// (port/tools/service_record_test.cpp).
//
// What is kept, per profile and per game type (Halo 3's game engines: Capture the Flag, Slayer, Oddball, King of the
// Hill, VIP, Juggernaut, Territories, Assault, Infection; Forge is never counted):
//   - the totals a stat card shows: games, wins, losses, ties, quits, kills, deaths, assists, betrayals, suicides, the
//     best killing spree, score, time alive, the game type's own statistics (flag captures, time on the hill, ...) and
//     every medal;
//   - a skill estimate (TrueSkill: a mean and a deviation on a 0..50 scale) and the skill level shown, 1..50, which
//     moves by at most one level per game, up after a game that raised the estimate and down after one that lowered it,
//     towards the estimate's conservative value (mean - 3 deviations), as Halo 3's ranked playlists did;
//   - experience (EXP): one per game won;
//   - the last game counted, for its card.
// A rank (Recruit .. General and grades) follows from EXP and the highest skill reached, by the game's own thresholds
// (multiplayer_game_hopper_compute_experience_rank); the caller supplies that computation (rank_function).
//
// Skill updates (record): the player's performance is the estimate plus noise (beta); the other players' estimates are
// fixed (bots: their difficulty's skill, custom_service_record.cpp; players the record does not know: the prior). A
// team game compares the player's team (the player plus teammates) with every other team, a free-for-all the player with
// every other player, by place: won, drawn or lost each comparison. The posterior is matched to a normal by integrating
// over the player's performance numerically (the likelihood depends on it alone, given the others are fixed), which is
// exact for one unknown player, where TrueSkill's message passing approximates. Quitting is a loss to everyone.
//
// The file (serialize / parse): a 24-byte header as the port's other profile stores have (port/sdk/online/
// xlive_offline.cpp: magic "H3SR", version 1, record count, payload size, the payload's FNV-1a hash, 4 reserved bytes),
// then records of 8 bytes, little-endian: a 16-bit key (section << 8 | field), a 16-bit index and a 32-bit value.
// Sections 1..10 are the game types (e_game_engine_type), section 32 the last game. Values that are zero are not
// written; records a version does not know are skipped, so fields can be added without a new version.
#ifndef PORT_APP_FEATURES_CUSTOM_SERVICE_RECORD_CORE_H
#define PORT_APP_FEATURES_CUSTOM_SERVICE_RECORD_CORE_H

#include <math.h>
#include <string.h>

namespace csr {

enum {
    k_mode_count = 11,      // indexed by e_game_engine_type (game/game_types.h); 0 (none) and 5 (Forge) unused
    k_medal_count = 58,     // the game results' medals (g_game_results_medal_statistic_definitions)
    k_objective_count = 6,  // the game type statistics kept per game type
    k_statistic_count = 51, // k_game_results_statistic_count
    k_last_medals = 12,     // medal kinds the last game's card keeps
    k_label = 64,           // UTF-8 bytes of a name, NUL included
    k_participants = 16,
    k_skill_max = 50,
};

// The game types, in the order the Service Record lists them.
static const int k_mode_order[] = { 2, 1, 3, 4, 7, 8, 9, 10, 6 };
enum { k_mode_order_count = (int)(sizeof(k_mode_order) / sizeof(k_mode_order[0])) };

inline bool mode_valid(int mode) { return mode >= 1 && mode < k_mode_count && mode != 5; }

// English names: until the game's own (localized) strings are read.
inline const char *mode_fallback_name(int mode)
{
    static const char *const k_names[k_mode_count] = {
        "", "Capture the Flag", "Slayer", "Oddball", "King of the Hill", "Forge", "VIP", "Juggernaut", "Territories",
        "Assault", "Infection",
    };
    return mode >= 0 && mode < k_mode_count ? k_names[mode] : "";
}

// The statistics read from the game results (e_game_results_statistic, game/game_results_types.h).
enum {
    k_stat_games_completed = 1,
    k_stat_games_won = 2,
    k_stat_in_game_total_score = 7,
    k_stat_kills = 8,
    k_stat_assists = 9,
    k_stat_deaths = 10,
    k_stat_betrayals = 11,
    k_stat_suicides = 12,
    k_stat_most_kills_in_a_row = 13,
    k_stat_seconds_alive = 14,
};

// Each game type's own statistics: the e_game_results_statistic kept in objective[i] (-1: none), its label, and
// whether it counts seconds.
struct s_objective_stat {
    int statistic;
    const char *label;
    int seconds;
};

inline const s_objective_stat *objective_stats(int mode)
{
    static const s_objective_stat k_none[k_objective_count] = {
        { -1, "", 0 }, { -1, "", 0 }, { -1, "", 0 }, { -1, "", 0 }, { -1, "", 0 }, { -1, "", 0 },
    };
    static const s_objective_stat k_table[k_mode_count][k_objective_count] = {
        { { -1, "", 0 }, { -1, "", 0 }, { -1, "", 0 }, { -1, "", 0 }, { -1, "", 0 }, { -1, "", 0 } },
        // Capture the Flag
        { { 15, "Flag Captures", 0 }, { 16, "Flag Grabs", 0 }, { 17, "Flag Carriers Killed", 0 },
          { 18, "Flag Returns", 0 }, { -1, "", 0 }, { -1, "", 0 } },
        // Slayer
        { { -1, "", 0 }, { -1, "", 0 }, { -1, "", 0 }, { -1, "", 0 }, { -1, "", 0 }, { -1, "", 0 } },
        // Oddball
        { { 23, "Time with the Ball", 1 }, { 25, "Kills as Carrier", 0 }, { 26, "Ball Carriers Killed", 0 },
          { -1, "", 0 }, { -1, "", 0 }, { -1, "", 0 } },
        // King of the Hill
        { { 27, "Time on the Hill", 1 }, { 28, "Hill Control Time", 1 }, { -1, "", 0 }, { -1, "", 0 },
          { -1, "", 0 }, { -1, "", 0 } },
        // Forge
        { { -1, "", 0 }, { -1, "", 0 }, { -1, "", 0 }, { -1, "", 0 }, { -1, "", 0 }, { -1, "", 0 } },
        // VIP
        { { 34, "VIP Takedowns", 0 }, { 35, "Kills as VIP", 0 }, { 36, "Time Guarding the VIP", 1 },
          { 37, "Time as VIP", 1 }, { 38, "Lives as VIP", 0 }, { -1, "", 0 } },
        // Juggernaut
        { { 39, "Juggernauts Killed", 0 }, { 40, "Kills as Juggernaut", 0 }, { 41, "Time as Juggernaut", 1 },
          { -1, "", 0 }, { -1, "", 0 }, { -1, "", 0 } },
        // Territories
        { { 44, "Territories Owned", 0 }, { 45, "Territory Captures", 0 }, { 46, "Territory Ousts", 0 },
          { 47, "Time in Territories", 1 }, { -1, "", 0 }, { -1, "", 0 } },
        // Assault
        { { 19, "Bombs Armed", 0 }, { 20, "Bomb Grabs", 0 }, { 21, "Bombs Disarmed", 0 },
          { 22, "Bomb Detonations", 0 }, { -1, "", 0 }, { -1, "", 0 } },
        // Infection
        { { 48, "Zombies Killed", 0 }, { 49, "Infections", 0 }, { 50, "Time as Human", 1 }, { -1, "", 0 },
          { -1, "", 0 }, { -1, "", 0 } },
    };
    return mode >= 0 && mode < k_mode_count ? k_table[mode] : k_none;
}

// English medal names (g_game_results_medal_statistic_definitions' order), until the game's own strings are read.
inline const char *medal_fallback_name(int medal)
{
    static const char *const k_names[k_medal_count] = {
        "Extermination", "Perfection", "Double Kill", "Triple Kill", "Overkill", "Killtacular", "Killtrocity",
        "Killimanjaro", "Killtastrophe", "Killpocalypse", "Killionaire", "Killing Spree", "Killing Frenzy",
        "Running Riot", "Rampage", "Untouchable", "Invincible", "Sniper Spree", "Sharpshooter", "Shotgun Spree",
        "Open Season", "Splatter Spree", "Vehicular Manslaughter", "Sword Spree", "Slice 'n Dice",
        "Juggernaut Spree", "Unstoppable", "Infection Spree", "Mmmm Brains", "Zombie Killing Spree", "Hell's Janitor",
        "Zombie Killing Spree (15)", "Hail to the King", "Bulltrue", "Splatter", "Hijack", "Skyjack",
        "Kill from the Grave", "Killjoy", "Laser Kill", "Stick", "Sniper Kill", "Assassin", "Beat Down",
        "Incineration", "Wheelman", "Bomb Planted", "Bomb Carrier Kill", "VIP Kill", "Juggernaut Kill",
        "Oddball Kill", "Flag Score", "Flag Carrier Kill", "Flag Kill", "Last Man Standing", "", "", "",
    };
    return medal >= 0 && medal < k_medal_count ? k_names[medal] : "";
}

enum e_result {
    k_result_loss = 0,
    k_result_win = 1,
    k_result_tie = 2,
    k_result_quit = 3,
};

struct s_mode {
    unsigned int games; // counted: wins + losses + ties + quits
    unsigned int wins, losses, ties, quits;
    unsigned int kills, deaths, assists, betrayals, suicides;
    unsigned int best_spree; // most kills in a row in one game
    unsigned int score;      // the in-game total score statistic, summed
    unsigned int seconds_alive;
    unsigned int objective[k_objective_count];
    unsigned int medals[k_medal_count];
    unsigned int exp;  // one per win
    int skill;         // the skill level shown, 1..50; 0 before the first counted game
    int highest_skill; // the highest skill level shown
    float mu, sigma;   // the skill estimate (0 / 0 before the first counted game: the prior)
    unsigned int first_played, last_played; // unix times
    int streak;        // > 0: wins in a row; < 0: losses (and quits) in a row
};

struct s_last_game {
    int valid;
    int mode;
    int result; // e_result
    int team_game;
    int place;       // 1-based: the player's (free-for-all) or the team's (team game)
    int competitors; // players (free-for-all) or teams (team game)
    int score, kills, deaths, assists, betrayals, suicides, best_spree;
    int seconds;     // how long the game lasted
    int skill_before, skill_after;
    int exp_gained;
    int rank_before, grade_before, rank_after, grade_after;                         // the game type's rank
    int overall_rank_before, overall_grade_before, overall_rank_after, overall_grade_after; // the profile's
    unsigned int when;
    int medal_kinds;
    unsigned short medal_ids[k_last_medals], medal_counts[k_last_medals]; // most earned first
    char map[k_label];  // UTF-8
};

// Derived values (not saved): what the game's thresholds make of a game type's or the profile's EXP and skill.
struct s_rank_info {
    int rank, grade;
    int next_exp;   // the EXP of the next grade or rank reachable with the skill reached, -1 none
    int next_skill; // the skill level the next rank needs (its EXP is reached already), -1 none
};

struct s_career {
    s_mode modes[k_mode_count];
    s_last_game last;
};

// What the game's thresholds make of EXP and the highest skill (multiplayer_game_hopper_compute_experience_rank).
typedef void (*rank_function)(unsigned int exp, int highest_skill, int *rank, int *grade);

// ---- numbers ----

inline unsigned int add_saturated(unsigned int a, unsigned int b)
{
    const unsigned int sum = a + b;
    return sum < a ? 0xffffffffu : sum;
}

inline int round_to_int(double x) { return x >= 0.0 ? (int)(x + 0.5) : -(int)(-x + 0.5); }

inline int clamp_int(int x, int lo, int hi) { return x < lo ? lo : x > hi ? hi : x; }

inline bool finite_number(double x) { return x == x && x < 1e300 && x > -1e300; }

// ---- the skill estimate ----

const double k_mu0 = 25.0;
const double k_sigma0 = 25.0 / 3.0;
const double k_beta = 25.0 / 6.0;          // the performance's spread around the skill
const double k_tau = 25.0 / 300.0;         // added to the deviation before each game: skill can change
const double k_draw_z = 0.125661346855074; // Phi^-1(0.55): a 10% chance of a draw between two equal players
const double k_conservative = 3.0;         // the level shown is mean - 3 deviations
const double k_bot_sigma = 1.0;            // a bot's skill is known
const double k_bot_offset = 3.0;           // a bot of difficulty skill s plays as mean s + 3: a player who matches it
                                           // settles at a deviation near 1, so at level s too

struct s_rating {
    double mu, sigma;
};

inline s_rating prior_rating()
{
    s_rating rating = { k_mu0, k_sigma0 };
    return rating;
}

inline s_rating mode_rating(const s_mode &mode)
{
    s_rating rating = prior_rating();
    if (mode.sigma > 0.0f && finite_number(mode.mu) && finite_number(mode.sigma)) {
        rating.mu = mode.mu;
        rating.sigma = mode.sigma;
    }
    return rating;
}

inline s_rating bot_rating(int difficulty_skill)
{
    s_rating rating = { (double)clamp_int(difficulty_skill, 1, k_skill_max) + k_bot_offset, k_bot_sigma };
    return rating;
}

// log(erfc(x)) for x >= 0 (Numerical Recipes' erfcc fit, fractional error < 1.2e-7), without underflow far out.
inline double log_erfc_positive(double x)
{
    const double t = 1.0 / (1.0 + 0.5 * x);
    const double poly = -x * x - 1.26551223 +
        t * (1.00002368 + t * (0.37409196 + t * (0.09678418 + t * (-0.18628806 + t * (0.27886807 +
        t * (-1.13520398 + t * (1.48851587 + t * (-0.82215223 + t * 0.17087277))))))));
    return log(t) + poly;
}

// Phi(z), the standard normal distribution function.
inline double normal_cdf(double z)
{
    const double x = (z < 0.0 ? -z : z) * 0.70710678118654752;
    const double tail = 0.5 * exp(log_erfc_positive(x));
    return z < 0.0 ? tail : 1.0 - tail;
}

// log Phi(z)
inline double log_normal_cdf(double z)
{
    if (z < 0.0)
        return log(0.5) + log_erfc_positive(-z * 0.70710678118654752);
    return log(1.0 - 0.5 * exp(log_erfc_positive(z * 0.70710678118654752)));
}

// One comparison of the player's side with another: given the player's performance p, the other side's performance
// minus the player's teammates' is normal with mean `offset` and deviation `scale`; the player's side won (outcome 1),
// drew (0) or lost (-1) it, a draw being a difference within `epsilon`.
struct s_comparison {
    double offset, scale, epsilon;
    int outcome;
};

inline double comparison_log_likelihood(const s_comparison &c, double performance)
{
    const double d = performance - c.offset;
    if (c.outcome > 0)
        return log_normal_cdf((d - c.epsilon) / c.scale);
    if (c.outcome < 0)
        return log_normal_cdf((-d - c.epsilon) / c.scale);
    const double p = normal_cdf((c.epsilon - d) / c.scale) - normal_cdf((-c.epsilon - d) / c.scale);
    return log(p > 1e-300 ? p : 1e-300);
}

// The estimate after the comparisons (with the dynamics' tau added first): the posterior matched to a normal.
inline s_rating rating_update(s_rating rating, const s_comparison *comparisons, int count)
{
    const double skill_variance = rating.sigma * rating.sigma + k_tau * k_tau;
    if (count <= 0) {
        rating.sigma = sqrt(skill_variance);
        return rating;
    }
    const double beta2 = k_beta * k_beta;
    const double performance_variance = skill_variance + beta2;
    const double performance_sigma = sqrt(performance_variance);
    enum { k_points = 801 };
    const double lo = rating.mu - 9.0 * performance_sigma, hi = rating.mu + 9.0 * performance_sigma;
    const double step = (hi - lo) / (k_points - 1);
    // the tilted distribution of the performance: prior(p) * likelihood(p), on a grid, in logs first
    double s_log_weight[k_points];
    double peak = -1e300;
    for (int i = 0; i < k_points; i++) {
        const double p = lo + step * i;
        const double z = (p - rating.mu) / performance_sigma;
        double w = -0.5 * z * z;
        for (int c = 0; c < count; c++)
            w += comparison_log_likelihood(comparisons[c], p);
        s_log_weight[i] = w;
        if (w > peak)
            peak = w;
    }
    double total = 0.0, first = 0.0, second = 0.0;
    for (int i = 0; i < k_points; i++) {
        const double p = lo + step * i;
        const double w = exp(s_log_weight[i] - peak);
        total += w;
        first += w * p;
        second += w * p * p;
    }
    if (!(total > 0.0))
        return rating;
    const double mean = first / total;
    double variance = second / total - mean * mean;
    if (variance < 0.0)
        variance = 0.0;
    // skill given performance: mu + k (p - mu), variance skill_variance * beta2 / performance_variance
    const double k = skill_variance / performance_variance;
    s_rating result;
    result.mu = rating.mu + k * (mean - rating.mu);
    result.sigma = sqrt(skill_variance * beta2 / performance_variance + k * k * variance);
    if (!finite_number(result.mu) || !finite_number(result.sigma) || result.sigma <= 0.0)
        return rating;
    return result;
}

// The level the estimate supports: mean - 3 deviations, 1..50.
inline int skill_target(const s_rating &rating)
{
    return clamp_int(round_to_int(rating.mu - k_conservative * rating.sigma), 1, k_skill_max);
}

// The level shown after a game: one towards the target, up only after a game that raised the estimate, down only after
// one that lowered it.
inline int skill_step(int shown, int target, double mu_before, double mu_after)
{
    if (shown < 1)
        shown = 1;
    if (mu_after > mu_before + 1e-9 && target > shown)
        shown++;
    else if (mu_after < mu_before - 1e-9 && target < shown)
        shown--;
    return clamp_int(shown, 1, k_skill_max);
}

// ---- one game ----

struct s_participant {
    int exists;
    int team;     // team games: the team index, -1 none
    int standing; // free-for-all: the place, 0 first, -1 none
    s_rating rating;
};

struct s_game {
    int mode;
    int team_game;
    int quit;   // the player left before the end: a loss to every other side
    int self;   // the player's index in players
    s_participant players[k_participants];
    int team_standing[k_participants]; // team games: each team's place, 0 first, -1 none
    unsigned int stats[k_statistic_count];
    unsigned int medals[k_medal_count];
    int seconds;
    unsigned int when;
    char map[k_label];
};

// The comparisons a game makes for its player. Returns how many (0: nobody to compare with; the game does not count).
inline int game_comparisons(const s_game &game, s_comparison *out)
{
    const s_participant &self = game.players[game.self];
    int count = 0;
    const double beta2 = k_beta * k_beta;
    if (game.team_game) {
        const int team = self.team;
        if (team < 0 || team >= k_participants)
            return 0;
        double mates_mu = 0.0, mates_variance = 0.0;
        int mates = 1;
        for (int i = 0; i < k_participants; i++) {
            const s_participant &p = game.players[i];
            if (i == game.self || !p.exists || p.team != team)
                continue;
            mates_mu += p.rating.mu;
            mates_variance += p.rating.sigma * p.rating.sigma + beta2;
            mates++;
        }
        for (int other = 0; other < k_participants; other++) {
            if (other == team)
                continue;
            double mu = 0.0, variance = 0.0;
            int members = 0;
            for (int i = 0; i < k_participants; i++) {
                const s_participant &p = game.players[i];
                if (!p.exists || p.team != other)
                    continue;
                mu += p.rating.mu;
                variance += p.rating.sigma * p.rating.sigma + beta2;
                members++;
            }
            if (members == 0)
                continue;
            int outcome;
            if (game.quit) {
                outcome = -1;
            } else {
                const int mine = game.team_standing[team], theirs = game.team_standing[other];
                if (mine < 0 || theirs < 0)
                    continue;
                outcome = mine < theirs ? 1 : mine > theirs ? -1 : 0;
            }
            s_comparison &c = out[count++];
            c.offset = mu - mates_mu;
            c.scale = sqrt(mates_variance + variance);
            c.epsilon = k_draw_z * sqrt((double)(mates + members)) * k_beta;
            c.outcome = outcome;
        }
    } else {
        for (int i = 0; i < k_participants; i++) {
            const s_participant &p = game.players[i];
            if (i == game.self || !p.exists)
                continue;
            int outcome;
            if (game.quit) {
                outcome = -1;
            } else {
                if (self.standing < 0 || p.standing < 0)
                    continue;
                outcome = self.standing < p.standing ? 1 : self.standing > p.standing ? -1 : 0;
            }
            s_comparison &c = out[count++];
            c.offset = p.rating.mu;
            c.scale = sqrt(p.rating.sigma * p.rating.sigma + beta2);
            c.epsilon = k_draw_z * sqrt(2.0) * k_beta;
            c.outcome = outcome;
        }
    }
    return count;
}

// The player's result: a quit, a win (the game's own games-won statistic), a tie (first place shared) or a loss.
inline int game_result(const s_game &game, int *place, int *competitors)
{
    const s_participant &self = game.players[game.self];
    int better = 0, shared = 0, sides = 1;
    if (game.team_game) {
        bool seen[k_participants] = {};
        seen[self.team >= 0 && self.team < k_participants ? self.team : 0] = true;
        const int mine = self.team >= 0 && self.team < k_participants ? game.team_standing[self.team] : -1;
        for (int i = 0; i < k_participants; i++) {
            const s_participant &p = game.players[i];
            if (!p.exists || p.team < 0 || p.team >= k_participants || seen[p.team])
                continue;
            seen[p.team] = true;
            sides++;
            const int theirs = game.team_standing[p.team];
            if (mine >= 0 && theirs >= 0) {
                better += theirs < mine;
                shared += theirs == mine;
            }
        }
    } else {
        for (int i = 0; i < k_participants; i++) {
            const s_participant &p = game.players[i];
            if (i == game.self || !p.exists)
                continue;
            sides++;
            if (self.standing >= 0 && p.standing >= 0) {
                better += p.standing < self.standing;
                shared += p.standing == self.standing;
            }
        }
    }
    *place = better + 1;
    *competitors = sides;
    if (game.quit)
        return k_result_quit;
    if (game.stats[k_stat_games_won] != 0)
        return k_result_win;
    if (better == 0 && shared > 0)
        return k_result_tie;
    return k_result_loss;
}

struct s_record_outcome {
    int counted;
    int result;
    int skill_before, skill_after;
    int exp_gained;
    int promoted;        // the game type's rank rose
    int overall_promoted; // the profile's rank rose
};

inline void overall_progress(const s_career &career, unsigned int *exp, int *highest_skill)
{
    *exp = 0;
    *highest_skill = 0;
    for (int mode = 0; mode < k_mode_count; mode++) {
        if (!mode_valid(mode))
            continue;
        *exp = add_saturated(*exp, career.modes[mode].exp);
        if (career.modes[mode].highest_skill > *highest_skill)
            *highest_skill = career.modes[mode].highest_skill;
    }
}

inline void rank_of(rank_function ranks, unsigned int exp, int highest_skill, int *rank, int *grade)
{
    *rank = 0;
    *grade = 0;
    if (ranks)
        ranks(exp, highest_skill < 1 ? 1 : highest_skill, rank, grade);
}

// Counts `game` for its player. Returns whether it counted (a valid game type and someone to compare with).
inline bool record(s_career &career, const s_game &game, rank_function ranks, s_record_outcome *outcome)
{
    s_record_outcome local;
    if (!outcome)
        outcome = &local;
    memset(outcome, 0, sizeof(*outcome));
    if (!mode_valid(game.mode) || game.self < 0 || game.self >= k_participants || !game.players[game.self].exists)
        return false;
    s_comparison comparisons[k_participants];
    const int count = game_comparisons(game, comparisons);
    if (count == 0)
        return false;
    s_mode &mode = career.modes[game.mode];
    unsigned int overall_exp;
    int overall_skill;
    overall_progress(career, &overall_exp, &overall_skill);
    int rank_before, grade_before, overall_rank_before, overall_grade_before;
    rank_of(ranks, mode.exp, mode.highest_skill, &rank_before, &grade_before);
    rank_of(ranks, overall_exp, overall_skill, &overall_rank_before, &overall_grade_before);

    int place = 1, competitors = 1;
    const int result = game_result(game, &place, &competitors);
    const s_rating before = mode_rating(mode);
    const s_rating after = rating_update(before, comparisons, count);
    const int skill_before = mode.skill;
    const int skill_after = skill_step(mode.skill, skill_target(after), before.mu, after.mu);

    mode.games = add_saturated(mode.games, 1);
    switch (result) {
    case k_result_win:
        mode.wins = add_saturated(mode.wins, 1);
        mode.exp = add_saturated(mode.exp, 1);
        mode.streak = mode.streak > 0 ? mode.streak + 1 : 1;
        break;
    case k_result_tie:
        mode.ties = add_saturated(mode.ties, 1);
        mode.streak = 0;
        break;
    case k_result_quit:
        mode.quits = add_saturated(mode.quits, 1);
        mode.streak = mode.streak < 0 ? mode.streak - 1 : -1;
        break;
    default:
        mode.losses = add_saturated(mode.losses, 1);
        mode.streak = mode.streak < 0 ? mode.streak - 1 : -1;
        break;
    }
    mode.kills = add_saturated(mode.kills, game.stats[k_stat_kills]);
    mode.deaths = add_saturated(mode.deaths, game.stats[k_stat_deaths]);
    mode.assists = add_saturated(mode.assists, game.stats[k_stat_assists]);
    mode.betrayals = add_saturated(mode.betrayals, game.stats[k_stat_betrayals]);
    mode.suicides = add_saturated(mode.suicides, game.stats[k_stat_suicides]);
    mode.score = add_saturated(mode.score, game.stats[k_stat_in_game_total_score]);
    mode.seconds_alive = add_saturated(mode.seconds_alive, game.stats[k_stat_seconds_alive]);
    if (game.stats[k_stat_most_kills_in_a_row] > mode.best_spree)
        mode.best_spree = game.stats[k_stat_most_kills_in_a_row];
    const s_objective_stat *objectives = objective_stats(game.mode);
    for (int i = 0; i < k_objective_count; i++) {
        const int statistic = objectives[i].statistic;
        if (statistic >= 0 && statistic < k_statistic_count)
            mode.objective[i] = add_saturated(mode.objective[i], game.stats[statistic]);
    }
    for (int i = 0; i < k_medal_count; i++)
        mode.medals[i] = add_saturated(mode.medals[i], game.medals[i]);
    mode.mu = (float)after.mu;
    mode.sigma = (float)after.sigma;
    mode.skill = skill_after;
    if (skill_after > mode.highest_skill)
        mode.highest_skill = skill_after;
    if (mode.first_played == 0)
        mode.first_played = game.when;
    mode.last_played = game.when;

    overall_progress(career, &overall_exp, &overall_skill);
    int rank_after, grade_after, overall_rank_after, overall_grade_after;
    rank_of(ranks, mode.exp, mode.highest_skill, &rank_after, &grade_after);
    rank_of(ranks, overall_exp, overall_skill, &overall_rank_after, &overall_grade_after);

    s_last_game &last = career.last;
    memset(&last, 0, sizeof(last));
    last.valid = 1;
    last.mode = game.mode;
    last.result = result;
    last.team_game = game.team_game ? 1 : 0;
    last.place = place;
    last.competitors = competitors;
    last.score = (int)game.stats[k_stat_in_game_total_score];
    last.kills = (int)game.stats[k_stat_kills];
    last.deaths = (int)game.stats[k_stat_deaths];
    last.assists = (int)game.stats[k_stat_assists];
    last.betrayals = (int)game.stats[k_stat_betrayals];
    last.suicides = (int)game.stats[k_stat_suicides];
    last.best_spree = (int)game.stats[k_stat_most_kills_in_a_row];
    last.seconds = game.seconds;
    last.skill_before = skill_before;
    last.skill_after = skill_after;
    last.exp_gained = result == k_result_win ? 1 : 0;
    last.rank_before = rank_before;
    last.grade_before = grade_before;
    last.rank_after = rank_after;
    last.grade_after = grade_after;
    last.overall_rank_before = overall_rank_before;
    last.overall_grade_before = overall_grade_before;
    last.overall_rank_after = overall_rank_after;
    last.overall_grade_after = overall_grade_after;
    last.when = game.when;
    // the medals earned, most first (the game's order among equals)
    for (int pass = 0; pass < k_last_medals; pass++) {
        int best = -1;
        for (int i = 0; i < k_medal_count; i++) {
            if (game.medals[i] == 0)
                continue;
            bool taken = false;
            for (int j = 0; j < last.medal_kinds; j++)
                taken = taken || last.medal_ids[j] == i;
            if (!taken && (best < 0 || game.medals[i] > game.medals[best]))
                best = i;
        }
        if (best < 0)
            break;
        last.medal_ids[last.medal_kinds] = (unsigned short)best;
        last.medal_counts[last.medal_kinds] =
            (unsigned short)(game.medals[best] > 0xffffu ? 0xffffu : game.medals[best]);
        last.medal_kinds++;
    }
    memcpy(last.map, game.map, sizeof(last.map));
    last.map[k_label - 1] = 0;

    outcome->counted = 1;
    outcome->result = result;
    outcome->skill_before = skill_before;
    outcome->skill_after = skill_after;
    outcome->exp_gained = last.exp_gained;
    outcome->promoted = rank_after * 4 + grade_after > rank_before * 4 + grade_before;
    outcome->overall_promoted =
        overall_rank_after * 4 + overall_grade_after > overall_rank_before * 4 + overall_grade_before;
    return true;
}

// The totals of every game type together (the skill fields: the highest).
inline s_mode totals(const s_career &career)
{
    s_mode all;
    memset(&all, 0, sizeof(all));
    for (int m = 0; m < k_mode_count; m++) {
        if (!mode_valid(m))
            continue;
        const s_mode &mode = career.modes[m];
        all.games = add_saturated(all.games, mode.games);
        all.wins = add_saturated(all.wins, mode.wins);
        all.losses = add_saturated(all.losses, mode.losses);
        all.ties = add_saturated(all.ties, mode.ties);
        all.quits = add_saturated(all.quits, mode.quits);
        all.kills = add_saturated(all.kills, mode.kills);
        all.deaths = add_saturated(all.deaths, mode.deaths);
        all.assists = add_saturated(all.assists, mode.assists);
        all.betrayals = add_saturated(all.betrayals, mode.betrayals);
        all.suicides = add_saturated(all.suicides, mode.suicides);
        all.score = add_saturated(all.score, mode.score);
        all.seconds_alive = add_saturated(all.seconds_alive, mode.seconds_alive);
        all.exp = add_saturated(all.exp, mode.exp);
        if (mode.best_spree > all.best_spree)
            all.best_spree = mode.best_spree;
        if (mode.skill > all.skill)
            all.skill = mode.skill;
        if (mode.highest_skill > all.highest_skill)
            all.highest_skill = mode.highest_skill;
        for (int i = 0; i < k_medal_count; i++)
            all.medals[i] = add_saturated(all.medals[i], mode.medals[i]);
        if (mode.first_played != 0 && (all.first_played == 0 || mode.first_played < all.first_played))
            all.first_played = mode.first_played;
        if (mode.last_played > all.last_played)
            all.last_played = mode.last_played;
    }
    return all;
}

// ---- text ----

// UTF-16 (the game's wide strings) to UTF-8, cut at a character to fit `capacity` bytes, NUL-terminated.
inline void utf16_to_utf8(const unsigned short *source, int source_length, char *out, int capacity)
{
    int n = 0;
    if (capacity <= 0)
        return;
    for (int i = 0; source && i < source_length && source[i] != 0; i++) {
        unsigned int c = source[i];
        if (c >= 0xd800 && c < 0xdc00 && i + 1 < source_length && source[i + 1] >= 0xdc00 && source[i + 1] < 0xe000) {
            c = 0x10000 + ((c - 0xd800) << 10) + (source[i + 1] - 0xdc00);
            i++;
        } else if (c >= 0xd800 && c < 0xe000) {
            c = 0xfffd;
        }
        char bytes[4];
        int size;
        if (c < 0x80) {
            bytes[0] = (char)c;
            size = 1;
        } else if (c < 0x800) {
            bytes[0] = (char)(0xc0 | (c >> 6));
            bytes[1] = (char)(0x80 | (c & 0x3f));
            size = 2;
        } else if (c < 0x10000) {
            bytes[0] = (char)(0xe0 | (c >> 12));
            bytes[1] = (char)(0x80 | ((c >> 6) & 0x3f));
            bytes[2] = (char)(0x80 | (c & 0x3f));
            size = 3;
        } else {
            bytes[0] = (char)(0xf0 | (c >> 18));
            bytes[1] = (char)(0x80 | ((c >> 12) & 0x3f));
            bytes[2] = (char)(0x80 | ((c >> 6) & 0x3f));
            bytes[3] = (char)(0x80 | (c & 0x3f));
            size = 4;
        }
        if (n + size >= capacity)
            break;
        for (int k = 0; k < size; k++)
            out[n++] = bytes[k];
    }
    out[n] = 0;
}

// ---- the file ----

const unsigned int k_file_magic = 0x52533348u; // "H3SR"
const unsigned int k_file_version = 1;
const unsigned int k_file_header_size = 24;
const unsigned int k_file_capacity = 0x4000;    // the largest file written (all fields of all game types fit)

enum {
    k_section_last = 32,
    // a game type's fields
    k_field_games = 1, k_field_wins, k_field_losses, k_field_ties, k_field_quits, k_field_kills, k_field_deaths,
    k_field_assists, k_field_betrayals, k_field_suicides, k_field_best_spree, k_field_score, k_field_seconds_alive,
    k_field_objective, k_field_medal, k_field_exp, k_field_skill, k_field_highest_skill, k_field_mu, k_field_sigma,
    k_field_first_played, k_field_last_played, k_field_streak,
    // the last game's
    k_last_valid = 1, k_last_mode, k_last_result, k_last_team_game, k_last_place, k_last_competitors, k_last_score,
    k_last_kills, k_last_deaths, k_last_assists, k_last_betrayals, k_last_suicides, k_last_best_spree, k_last_seconds,
    k_last_skill_before, k_last_skill_after, k_last_exp_gained, k_last_rank_before, k_last_grade_before,
    k_last_rank_after, k_last_grade_after, k_last_overall_rank_before, k_last_overall_grade_before,
    k_last_overall_rank_after, k_last_overall_grade_after, k_last_when, k_last_medal, k_last_map,
};

inline unsigned int get32(const unsigned char *p)
{
    return (unsigned int)p[0] | (unsigned int)p[1] << 8 | (unsigned int)p[2] << 16 | (unsigned int)p[3] << 24;
}

inline void put32(unsigned char *p, unsigned int v)
{
    p[0] = (unsigned char)v;
    p[1] = (unsigned char)(v >> 8);
    p[2] = (unsigned char)(v >> 16);
    p[3] = (unsigned char)(v >> 24);
}

inline unsigned int fnv1a(const unsigned char *data, unsigned int size)
{
    unsigned int hash = 0x811c9dc5u;
    for (unsigned int i = 0; i < size; i++)
        hash = (hash ^ data[i]) * 0x01000193u;
    return hash;
}

inline unsigned int float_bits(float f)
{
    unsigned int bits;
    memcpy(&bits, &f, sizeof(bits));
    return bits;
}

inline float bits_float(unsigned int bits)
{
    float f;
    memcpy(&f, &bits, sizeof(f));
    return f;
}

struct s_writer {
    unsigned char *buffer;
    unsigned int capacity, size, count;
    bool overflow;

    void put(int section, int field, int index, unsigned int value)
    {
        if (value == 0)
            return;
        if (size + 8 > capacity) {
            overflow = true;
            return;
        }
        unsigned char *p = buffer + size;
        const unsigned int key = (unsigned int)(section & 0xff) << 8 | (unsigned int)(field & 0xff);
        p[0] = (unsigned char)key;
        p[1] = (unsigned char)(key >> 8);
        p[2] = (unsigned char)index;
        p[3] = (unsigned char)(index >> 8);
        put32(p + 4, value);
        size += 8;
        count++;
    }
};

// Writes the file's image. Returns its size, 0 when it does not fit `capacity`.
inline unsigned int serialize(const s_career &career, unsigned char *buffer, unsigned int capacity)
{
    if (capacity < k_file_header_size)
        return 0;
    s_writer w = { buffer, capacity, k_file_header_size, 0, false };
    for (int m = 0; m < k_mode_count; m++) {
        if (!mode_valid(m))
            continue;
        const s_mode &mode = career.modes[m];
        if (mode.games == 0)
            continue;
        w.put(m, k_field_games, 0, mode.games);
        w.put(m, k_field_wins, 0, mode.wins);
        w.put(m, k_field_losses, 0, mode.losses);
        w.put(m, k_field_ties, 0, mode.ties);
        w.put(m, k_field_quits, 0, mode.quits);
        w.put(m, k_field_kills, 0, mode.kills);
        w.put(m, k_field_deaths, 0, mode.deaths);
        w.put(m, k_field_assists, 0, mode.assists);
        w.put(m, k_field_betrayals, 0, mode.betrayals);
        w.put(m, k_field_suicides, 0, mode.suicides);
        w.put(m, k_field_best_spree, 0, mode.best_spree);
        w.put(m, k_field_score, 0, mode.score);
        w.put(m, k_field_seconds_alive, 0, mode.seconds_alive);
        for (int i = 0; i < k_objective_count; i++)
            w.put(m, k_field_objective, i, mode.objective[i]);
        for (int i = 0; i < k_medal_count; i++)
            w.put(m, k_field_medal, i, mode.medals[i]);
        w.put(m, k_field_exp, 0, mode.exp);
        w.put(m, k_field_skill, 0, (unsigned int)mode.skill);
        w.put(m, k_field_highest_skill, 0, (unsigned int)mode.highest_skill);
        w.put(m, k_field_mu, 0, float_bits(mode.mu));
        w.put(m, k_field_sigma, 0, float_bits(mode.sigma));
        w.put(m, k_field_first_played, 0, mode.first_played);
        w.put(m, k_field_last_played, 0, mode.last_played);
        w.put(m, k_field_streak, 0, (unsigned int)mode.streak);
    }
    const s_last_game &last = career.last;
    if (last.valid) {
        const int s = k_section_last;
        w.put(s, k_last_valid, 0, 1);
        w.put(s, k_last_mode, 0, (unsigned int)last.mode);
        w.put(s, k_last_result, 0, (unsigned int)last.result);
        w.put(s, k_last_team_game, 0, (unsigned int)last.team_game);
        w.put(s, k_last_place, 0, (unsigned int)last.place);
        w.put(s, k_last_competitors, 0, (unsigned int)last.competitors);
        w.put(s, k_last_score, 0, (unsigned int)last.score);
        w.put(s, k_last_kills, 0, (unsigned int)last.kills);
        w.put(s, k_last_deaths, 0, (unsigned int)last.deaths);
        w.put(s, k_last_assists, 0, (unsigned int)last.assists);
        w.put(s, k_last_betrayals, 0, (unsigned int)last.betrayals);
        w.put(s, k_last_suicides, 0, (unsigned int)last.suicides);
        w.put(s, k_last_best_spree, 0, (unsigned int)last.best_spree);
        w.put(s, k_last_seconds, 0, (unsigned int)last.seconds);
        w.put(s, k_last_skill_before, 0, (unsigned int)last.skill_before);
        w.put(s, k_last_skill_after, 0, (unsigned int)last.skill_after);
        w.put(s, k_last_exp_gained, 0, (unsigned int)last.exp_gained);
        w.put(s, k_last_rank_before, 0, (unsigned int)last.rank_before);
        w.put(s, k_last_grade_before, 0, (unsigned int)last.grade_before);
        w.put(s, k_last_rank_after, 0, (unsigned int)last.rank_after);
        w.put(s, k_last_grade_after, 0, (unsigned int)last.grade_after);
        w.put(s, k_last_overall_rank_before, 0, (unsigned int)last.overall_rank_before);
        w.put(s, k_last_overall_grade_before, 0, (unsigned int)last.overall_grade_before);
        w.put(s, k_last_overall_rank_after, 0, (unsigned int)last.overall_rank_after);
        w.put(s, k_last_overall_grade_after, 0, (unsigned int)last.overall_grade_after);
        w.put(s, k_last_when, 0, last.when);
        for (int i = 0; i < last.medal_kinds && i < k_last_medals; i++)
            w.put(s, k_last_medal, i, (unsigned int)last.medal_ids[i] | (unsigned int)last.medal_counts[i] << 16);
        for (int i = 0; i < k_label; i += 4) {
            unsigned int chunk = 0;
            for (int k = 0; k < 4; k++)
                chunk |= (unsigned int)(unsigned char)last.map[i + k] << (8 * k);
            w.put(s, k_last_map, i / 4, chunk);
        }
    }
    if (w.overflow)
        return 0;
    const unsigned int payload = w.size - k_file_header_size;
    put32(buffer, k_file_magic);
    put32(buffer + 4, k_file_version);
    put32(buffer + 8, w.count);
    put32(buffer + 12, payload);
    put32(buffer + 16, fnv1a(buffer + k_file_header_size, payload));
    put32(buffer + 20, 0);
    return w.size;
}

// Reads a file's image into `career` (cleared first). Returns false for an image that does not check out (the caller
// sets the file aside and starts from an empty record).
inline bool parse(s_career &career, const unsigned char *data, unsigned int size)
{
    memset(&career, 0, sizeof(career));
    if (size < k_file_header_size || get32(data) != k_file_magic || get32(data + 4) != k_file_version ||
        get32(data + 12) != size - k_file_header_size ||
        get32(data + 16) != fnv1a(data + k_file_header_size, size - k_file_header_size) ||
        (size - k_file_header_size) % 8 != 0 || get32(data + 8) != (size - k_file_header_size) / 8)
        return false;
    for (unsigned int at = k_file_header_size; at + 8 <= size; at += 8) {
        const unsigned char *p = data + at;
        const int section = p[1], field = p[0];
        const int index = p[2] | p[3] << 8;
        const unsigned int value = get32(p + 4);
        if (mode_valid(section)) {
            s_mode &mode = career.modes[section];
            switch (field) {
            case k_field_games: mode.games = value; break;
            case k_field_wins: mode.wins = value; break;
            case k_field_losses: mode.losses = value; break;
            case k_field_ties: mode.ties = value; break;
            case k_field_quits: mode.quits = value; break;
            case k_field_kills: mode.kills = value; break;
            case k_field_deaths: mode.deaths = value; break;
            case k_field_assists: mode.assists = value; break;
            case k_field_betrayals: mode.betrayals = value; break;
            case k_field_suicides: mode.suicides = value; break;
            case k_field_best_spree: mode.best_spree = value; break;
            case k_field_score: mode.score = value; break;
            case k_field_seconds_alive: mode.seconds_alive = value; break;
            case k_field_objective:
                if (index < k_objective_count)
                    mode.objective[index] = value;
                break;
            case k_field_medal:
                if (index < k_medal_count)
                    mode.medals[index] = value;
                break;
            case k_field_exp: mode.exp = value; break;
            case k_field_skill: mode.skill = clamp_int((int)value, 0, k_skill_max); break;
            case k_field_highest_skill: mode.highest_skill = clamp_int((int)value, 0, k_skill_max); break;
            case k_field_mu: mode.mu = bits_float(value); break;
            case k_field_sigma: mode.sigma = bits_float(value); break;
            case k_field_first_played: mode.first_played = value; break;
            case k_field_last_played: mode.last_played = value; break;
            case k_field_streak: mode.streak = (int)value; break;
            default: break;
            }
        } else if (section == k_section_last) {
            s_last_game &last = career.last;
            switch (field) {
            case k_last_valid: last.valid = value != 0; break;
            case k_last_mode: last.mode = (int)value; break;
            case k_last_result: last.result = clamp_int((int)value, 0, k_result_quit); break;
            case k_last_team_game: last.team_game = value != 0; break;
            case k_last_place: last.place = (int)value; break;
            case k_last_competitors: last.competitors = (int)value; break;
            case k_last_score: last.score = (int)value; break;
            case k_last_kills: last.kills = (int)value; break;
            case k_last_deaths: last.deaths = (int)value; break;
            case k_last_assists: last.assists = (int)value; break;
            case k_last_betrayals: last.betrayals = (int)value; break;
            case k_last_suicides: last.suicides = (int)value; break;
            case k_last_best_spree: last.best_spree = (int)value; break;
            case k_last_seconds: last.seconds = (int)value; break;
            case k_last_skill_before: last.skill_before = (int)value; break;
            case k_last_skill_after: last.skill_after = (int)value; break;
            case k_last_exp_gained: last.exp_gained = (int)value; break;
            case k_last_rank_before: last.rank_before = (int)value; break;
            case k_last_grade_before: last.grade_before = (int)value; break;
            case k_last_rank_after: last.rank_after = (int)value; break;
            case k_last_grade_after: last.grade_after = (int)value; break;
            case k_last_overall_rank_before: last.overall_rank_before = (int)value; break;
            case k_last_overall_grade_before: last.overall_grade_before = (int)value; break;
            case k_last_overall_rank_after: last.overall_rank_after = (int)value; break;
            case k_last_overall_grade_after: last.overall_grade_after = (int)value; break;
            case k_last_when: last.when = value; break;
            case k_last_medal:
                if (index < k_last_medals) {
                    last.medal_ids[index] = (unsigned short)(value & 0xffffu);
                    last.medal_counts[index] = (unsigned short)(value >> 16);
                    if (index + 1 > last.medal_kinds)
                        last.medal_kinds = index + 1;
                }
                break;
            case k_last_map:
                if (index < k_label / 4)
                    for (int k = 0; k < 4; k++)
                        last.map[index * 4 + k] = (char)((value >> (8 * k)) & 0xff);
                break;
            default: break;
            }
        }
    }
    // what a damaged or hand-edited file could hold that the code relies on
    for (int m = 0; m < k_mode_count; m++) {
        s_mode &mode = career.modes[m];
        if (!finite_number(mode.mu) || !finite_number(mode.sigma) || mode.sigma <= 0.0f || mode.sigma > 100.0f ||
            mode.mu < -200.0f || mode.mu > 300.0f) {
            mode.mu = 0.0f;
            mode.sigma = 0.0f;
        }
        if (mode.highest_skill < mode.skill)
            mode.highest_skill = mode.skill;
    }
    career.last.map[k_label - 1] = 0;
    if (!mode_valid(career.last.mode))
        career.last.valid = 0;
    for (int i = 0; i < career.last.medal_kinds; i++)
        if (career.last.medal_ids[i] >= k_medal_count)
            career.last.medal_kinds = i;
    return true;
}

} // namespace csr

#endif
