#ifndef SCENARIO_SCENARIO_INTERPOLATOR_TYPES_H
#define SCENARIO_SCENARIO_INTERPOLATOR_TYPES_H

#include <stddef.h>

struct s_scenario_interpolator_state
{
    float current;
    float start;
    float target;
    float last_time;
    float start_time;
    float end_time;
    float integrated;
    unsigned char flags;
};

struct s_scenario_interpolator_globals
{
    long name;
    s_scenario_interpolator_state states[16];
};

static_assert(sizeof(s_scenario_interpolator_state) == 32, "scenario_interpolator_state_size");
static_assert(offsetof(s_scenario_interpolator_state, flags) == 28, "scenario_interpolator_flags_offset");
static_assert(sizeof(s_scenario_interpolator_globals) == 516, "scenario_interpolator_globals_size");

#endif // SCENARIO_SCENARIO_INTERPOLATOR_TYPES_H
