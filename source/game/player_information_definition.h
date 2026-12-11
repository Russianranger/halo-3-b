#ifndef GAME_PLAYER_INFORMATION_DEFINITION_H
#define GAME_PLAYER_INFORMATION_DEFINITION_H

#include <stddef.h>
#include "tag_files/tag_types.h"
#include "math/real_math_types.h"

// Element of the globals tag's player information block. Field names follow the tag layout
// (https://github.com/TheGuardians/TagTool/blob/master/TagTool/Tags/Definitions/Globals.cs).
struct s_player_information_definition
{
    float walking_speed;
    float run_forward;
    float run_backward;
    float run_sideways;
    float run_acceleration;
    float sneak_forward;
    float sneak_backward;
    float sneak_sideways;
    float sneak_acceleration;
    float airborne_acceleration;
    real_point3d grenade_origin;
    float stun_movement_penalty;
    float stun_turning_penalty;
    float stun_jumping_penalty;
    float stun_penalty_minimum_time;
    float stun_penalty_maximum_time;
    real_bounds first_person_idle_time;
    float first_person_idle_skip_fraction;
    s_tag_reference respawn_countdown_sound;
    s_tag_reference respawn_final_sound;
    s_tag_reference respawn_effect;
    long zoom_level_count;
    float zoom_magnification_min;
    float zoom_magnification_max;
    s_tag_reference active_camouflage_sounds[2];
    s_tag_reference damage_response;
};

static_assert(offsetof(s_player_information_definition, run_forward) == 4, "player_information_run_forward_offset");
static_assert(offsetof(s_player_information_definition, grenade_origin) == 0x28,
              "player_information_grenade_origin_offset");
static_assert(offsetof(s_player_information_definition, stun_movement_penalty) == 0x34,
              "player_information_stun_movement_offset");
static_assert(offsetof(s_player_information_definition, stun_turning_penalty) == 0x38,
              "player_information_stun_turning_offset");

static_assert(offsetof(s_player_information_definition, respawn_countdown_sound) + offsetof(s_tag_reference, index) ==
                  0x60,
              "player_information_countdown_offset");
static_assert(offsetof(s_player_information_definition, respawn_final_sound) + offsetof(s_tag_reference, index) == 0x70,
              "player_information_final_offset");
static_assert(offsetof(s_player_information_definition, respawn_effect) + offsetof(s_tag_reference, index) == 0x80,
              "player_information_effect_offset");
static_assert(offsetof(s_player_information_definition, damage_response) + offsetof(s_tag_reference, index) == 0xbc,
              "player_information_damage_response_offset");
static_assert(sizeof(s_player_information_definition) == 0xc0, "player_information_size");

static_assert(offsetof(s_player_information_definition, stun_penalty_minimum_time) == 0x40,
              "player_information_stun_minimum_offset");
static_assert(offsetof(s_player_information_definition, stun_penalty_maximum_time) == 0x44,
              "player_information_stun_maximum_offset");
static_assert(offsetof(s_player_information_definition, zoom_level_count) == 0x84, "player_information_zoom_offset");

static_assert(offsetof(s_player_information_definition, active_camouflage_sounds) + offsetof(s_tag_reference, index) ==
                  0x9c,
              "player_information_camouflage_sound_offset");

#endif // GAME_PLAYER_INFORMATION_DEFINITION_H
