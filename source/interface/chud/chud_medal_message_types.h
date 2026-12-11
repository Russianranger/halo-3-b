#ifndef INTERFACE_CHUD_CHUD_MEDAL_MESSAGE_TYPES_H
#define INTERFACE_CHUD_CHUD_MEDAL_MESSAGE_TYPES_H

#include <stddef.h>

struct s_chud_medal_message
{
    bool active;
    long medal_value;
    long time;
    long display_time;
    unsigned char shown;
    float target;
    float value;
    float eased;
    float alpha;
};

static_assert(sizeof(s_chud_medal_message) == 0x24, "chud_medal_message_size");
static_assert(offsetof(s_chud_medal_message, display_time) == 0xc, "chud_medal_message_display_time_offset");
static_assert(offsetof(s_chud_medal_message, alpha) == 0x20, "chud_medal_message_alpha_offset");

#endif // INTERFACE_CHUD_CHUD_MEDAL_MESSAGE_TYPES_H
