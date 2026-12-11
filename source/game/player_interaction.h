#ifndef GAME_PLAYER_INTERACTION_H
#define GAME_PLAYER_INTERACTION_H

#include <stddef.h>

struct s_player_interaction
{
    unsigned short type;
    union
    {
        short seat_index;
        unsigned char weapon_flags;
    };
    long object_index;
};

struct s_player_action_context
{
    s_player_interaction interaction;
    long melee_target_unit;
};

static_assert(sizeof(s_player_interaction) == 8, "player_interaction_size");
static_assert(offsetof(s_player_interaction, object_index) == 4, "player_interaction_object_offset");
static_assert(sizeof(s_player_action_context) == 12, "player_action_context_size");
static_assert(offsetof(s_player_action_context, melee_target_unit) == 8, "player_action_context_melee_offset");

#endif // GAME_PLAYER_INTERACTION_H
