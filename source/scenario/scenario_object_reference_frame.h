#ifndef SCENARIO_SCENARIO_OBJECT_REFERENCE_FRAME_H
#define SCENARIO_SCENARIO_OBJECT_REFERENCE_FRAME_H

#include <stddef.h>
#include "objects/object_types.h"

// Elements of scenario::object_reference_frames. March object_refresh_reference_frames
// (82ec2d68) indexes 16-byte records and compares their object identifiers.
struct s_scenario_object_reference_frame
{
    c_object_identifier identifier;
    short node_index;
    short axis;
    unsigned short flags;
};

static_assert(sizeof(s_scenario_object_reference_frame) == 0x10, "scenario_object_reference_frame_size");
static_assert(offsetof(s_scenario_object_reference_frame, node_index) == 8,
              "scenario_object_reference_frame_node_offset");
static_assert(offsetof(s_scenario_object_reference_frame, axis) == 0xa, "scenario_object_reference_frame_axis_offset");
static_assert(offsetof(s_scenario_object_reference_frame, flags) == 0xc,
              "scenario_object_reference_frame_flags_offset");

#endif // SCENARIO_SCENARIO_OBJECT_REFERENCE_FRAME_H
