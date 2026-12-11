#ifndef STRUCTURES_STRUCTURE_MARKER_TYPES_H
#define STRUCTURES_STRUCTURE_MARKER_TYPES_H

#include <stddef.h>
#include "math/real_math_types.h"

struct structure_marker
{
    char name[32];
    real_quaternion rotation;
    real_point3d position;
};

static_assert(sizeof(structure_marker) == 0x3c, "structure_marker_size");
static_assert(offsetof(structure_marker, rotation) == 0x20, "structure_marker_rotation_offset");
static_assert(offsetof(structure_marker, position) == 0x30, "structure_marker_position_offset");

#endif // STRUCTURES_STRUCTURE_MARKER_TYPES_H
