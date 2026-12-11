#ifndef SCENARIO_SCENARIO_CUTSCENE_TITLE_TYPES_H
#define SCENARIO_SCENARIO_CUTSCENE_TITLE_TYPES_H

#include <stddef.h>
#include "math/real_math_types.h"

struct s_scenario_cutscene_title
{
    long name;
    rectangle2d bounds;
    short justification;
    short vertical_justification;
    short font;
    short pad12;
    unsigned long text_color;
    unsigned long shadow_color;
    float fade_in_time;
    float start_time;
    float duration;
};
static_assert(sizeof(s_scenario_cutscene_title) == 0x28, "scenario_cutscene_title_size");
static_assert(offsetof(s_scenario_cutscene_title, start_time) == 0x20, "scenario_cutscene_title_start_offset");
#endif
