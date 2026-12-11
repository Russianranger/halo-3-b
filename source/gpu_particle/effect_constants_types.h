#ifndef GPU_PARTICLE_EFFECT_CONSTANTS_TYPES_H
#define GPU_PARTICLE_EFFECT_CONSTANTS_TYPES_H

#include <stddef.h>
#include "math/real_math_types.h"

// GPU effect state: one 16-byte register per scalar/vector, then ten overrides.
struct s_effect_constants
{
    real_vector4d count;
    real_vector4d scale;
    real_vector4d offset;
    real_vector4d length_times_density;
    real_vector4d inverse_density;
    real_vector4d profile_length;
    real_point3d point;
    float point_w;
    real_vector3d vector;
    float vector_w;
    real_vector4d parameters[10];
};

struct s_handle
{
    long identifier;
    unsigned long index;
};

static_assert(sizeof(s_effect_constants) == 0x120, "effect_constants_size");
static_assert(offsetof(s_effect_constants, point) == 0x60, "effect_constants_point_offset");
static_assert(offsetof(s_effect_constants, vector) == 0x70, "effect_constants_vector_offset");
static_assert(offsetof(s_effect_constants, parameters) == 0x80, "effect_constants_parameters_offset");
static_assert(sizeof(s_handle) == 8, "effect_gpu_handle_size");
static_assert(offsetof(s_handle, identifier) == 0, "effect_gpu_handle_identifier_offset");
static_assert(offsetof(s_handle, index) == 4, "effect_gpu_handle_index_offset");

#endif // GPU_PARTICLE_EFFECT_CONSTANTS_TYPES_H
