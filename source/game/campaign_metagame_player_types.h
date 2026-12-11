#ifndef GAME_CAMPAIGN_METAGAME_PLAYER_TYPES_H
#define GAME_CAMPAIGN_METAGAME_PLAYER_TYPES_H
#include <stddef.h>
#pragma pack(push, 1)
struct s_campaign_metagame_player_slot
{
    unsigned char key[8];
    union
    {
        struct
        {
            long deaths;
            long betrayals;
        };
        struct
        {
            long score_without_bonus;
            long bonus;
            long : 32;
        };
    };
    long score;
};
#pragma pack(pop)
static_assert(offsetof(s_campaign_metagame_player_slot, deaths) == 8, "campaign_metagame_player_slot_deaths_offset");
static_assert(offsetof(s_campaign_metagame_player_slot, betrayals) == 0xc,
              "campaign_metagame_player_slot_betrayals_offset");
static_assert(sizeof(s_campaign_metagame_player_slot) == 0x18, "campaign_metagame_player_slot_size");

struct s_campaign_metagame_player_globals
{
    long ticks;
    unsigned char active;
    char : 8;
    char : 8;
    char : 8;
    s_campaign_metagame_player_slot slots[4];
};
static_assert(sizeof(s_campaign_metagame_player_globals) == 0x68, "campaign_metagame_player_globals_size");
extern "C" s_campaign_metagame_player_globals g_campaign_metagame_player_globals;

#endif
