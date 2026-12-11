#ifndef SCENARIO_SCENARIO_TRIGGER_VOLUME_H
#define SCENARIO_SCENARIO_TRIGGER_VOLUME_H

#include <stddef.h>
#include "math/real_math_types.h"

struct scenario_trigger_volume
{
    long name;
    unsigned short object_slot;
    long node_name;
    real_vector3d forward;
    real_vector3d up;
    real_point3d position;
    real_point3d extents;
    float radius;
    short kill_trigger_volume_index;
};

static_assert(sizeof(scenario_trigger_volume) == 68, "scenario_trigger_volume_size");
static_assert(offsetof(scenario_trigger_volume, object_slot) == 4, "scenario_trigger_volume_object_offset");
static_assert(offsetof(scenario_trigger_volume, node_name) == 8, "scenario_trigger_volume_node_offset");
static_assert(offsetof(scenario_trigger_volume, position) == 36, "scenario_trigger_volume_position_offset");
static_assert(offsetof(scenario_trigger_volume, extents) == 48, "scenario_trigger_volume_extents_offset");
static_assert(offsetof(scenario_trigger_volume, radius) == 60, "scenario_trigger_volume_radius_offset");
static_assert(offsetof(scenario_trigger_volume, kill_trigger_volume_index) == 64,
              "scenario_trigger_volume_kill_offset");

#endif // SCENARIO_SCENARIO_TRIGGER_VOLUME_H
