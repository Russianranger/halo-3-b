#ifndef ITEMS_MULTIPLAYER_WEAPON_TRACKER_H
#define ITEMS_MULTIPLAYER_WEAPON_TRACKER_H

#include <stddef.h>

struct s_multiplayer_weapon_tracker
{
    long weapon_index;
    short id;
    short pad6;
    long carrier_unit_index;
    long carrier_player_index;
};

static_assert(sizeof(s_multiplayer_weapon_tracker) == 0x10, "mp_weapon_tracker_size");
static_assert(offsetof(s_multiplayer_weapon_tracker, carrier_unit_index) == 8, "mp_weapon_tracker_carrier_unit_offset");
static_assert(offsetof(s_multiplayer_weapon_tracker, carrier_player_index) == 0xc,
              "mp_weapon_tracker_carrier_player_offset");

#endif // ITEMS_MULTIPLAYER_WEAPON_TRACKER_H
