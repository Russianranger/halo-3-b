#ifndef GAME_GAME_ENGINE_ASSAULT_GLOBALS_H
#define GAME_GAME_ENGINE_ASSAULT_GLOBALS_H

#include "game/game_engine_scoring_globals.h"

__forceinline c_area_set<c_area, 3> *s_game_engine_globals::assault_team_areas()
{
    return assault_goal_areas.begin();
}

static_assert(offsetof(s_game_engine_globals, assault_goal_areas) == 0xe18c, "assault_goal_areas_offset");
static_assert(offsetof(s_game_engine_globals, assault_bomb_spawn_areas) == 0xeca8, "assault_bomb_spawn_areas_offset");
static_assert(offsetof(s_game_engine_globals, assault_bomb_exploded) == 0xf7c4, "assault_assault_bomb_exploded_offset");
static_assert(offsetof(s_game_engine_globals, defensive_team) == 0xf7c8, "assault_defensive_team_offset");
static_assert(offsetof(s_game_engine_globals, assault_helper_flags) == 0xf7d4, "assault_assault_helper_flags_offset");
static_assert(offsetof(s_game_engine_globals, bomb_arming_timers) == 0xf7d8, "assault_bomb_arming_timers_offset");
static_assert(offsetof(s_game_engine_globals, bomb_reset_timers) == 0xf7fc, "assault_bomb_reset_timers_offset");
static_assert(offsetof(s_game_engine_globals, bomb_weapon_flags) == 0xf80e, "assault_bomb_weapon_flags_offset");
static_assert(offsetof(s_game_engine_globals, player_that_placed_bombs) == 0xf818,
              "assault_player_that_placed_bombs_offset");
static_assert(offsetof(s_game_engine_globals, timeout_return_second_counter) == 0xf83c,
              "assault_timeout_return_second_counter_offset");

class c_game_engine_assault_variant;
extern "C"
{
    extern c_game_engine_assault_variant *g_assault_variant;
}

#endif
