#ifndef RENDER_WATER_INTERACTION_TLS_H
#define RENDER_WATER_INTERACTION_TLS_H

#include "math/real_math_types.h"
#include "memory/static_arrays.h"

struct s_water_interaction_ripple
{
    float amplitude;
    long key;
    long start_time;
    short offset;
    short period;
};

struct s_water_interaction_data
{
    s_water_interaction_ripple ripples[32];
    float ripple_amplitudes[30];
    c_static_flags<32> active_ripples;
};

static_assert(sizeof(s_water_interaction_ripple) == 0x10, "water_interaction_ripple_size");
static_assert(sizeof(s_water_interaction_data) == 0x27c, "water_interaction_data_size");

struct s_water_interaction_event
{
    real_point3d position;
    real_vector3d direction;
    real_vector3d velocity;
    long type;
};

static_assert(sizeof(s_water_interaction_event) == 40, "water_interaction_event_size");

extern "C"
{
    extern __declspec(thread) s_water_interaction_data *g_water_interaction_data_address;
    extern __declspec(thread) s_water_interaction_event *g_water_interaction_events;
}

#endif
