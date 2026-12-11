#ifndef AI_UNIT_DIALOGUE_TYPES_H
#define AI_UNIT_DIALOGUE_TYPES_H

#include <stddef.h>
#include "units/unit_speech_item.h"

struct s_unit_dialogue
{
    long dialogue_index;
    long designator;
    long playback_label; // mission_dialogue_play_line: March 82f9bddc reads +8
    unit_speech_item current; // unit_dialogue.cpp: active request begins at +0xc
    short pain_time;
    short pain_count;
    short minor_time;
    short major_time;
    long pad48;
    bool started;
    bool notified;
    bool finished;
    short duration;
    short notify_delay;
    short finish_delay;
    short pad56;
    long sound_handle;
};

static_assert(offsetof(s_unit_dialogue, playback_label) == 8, "unit_dialogue_playback_offset");

static_assert(offsetof(s_unit_dialogue, current) + offsetof(unit_speech_item, type) == 0xe,
              "unit_dialogue_current_type_offset");

static_assert(offsetof(s_unit_dialogue, duration) == 0x50, "unit_dialogue_duration_offset");
static_assert(sizeof(s_unit_dialogue) == 0x5c, "unit_dialogue_state_size");

#endif // AI_UNIT_DIALOGUE_TYPES_H
