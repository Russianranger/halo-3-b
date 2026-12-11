#ifndef STRUCTURES_PREPLACED_DECAL_TYPES_H
#define STRUCTURES_PREPLACED_DECAL_TYPES_H

#include <stddef.h>
#include "math/real_math_types.h"

struct s_preplaced_decal
{
    short palette_index;
    real_orientation orientation;
};

static_assert(offsetof(s_preplaced_decal, orientation) == 4, "preplaced_decal_orientation_offset");
static_assert(sizeof(s_preplaced_decal) == 0x24, "preplaced_decal_size");

#endif
