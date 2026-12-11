#ifndef RENDER_RENDER_LIGHTING_TYPES_H
#define RENDER_RENDER_LIGHTING_TYPES_H
#include <stddef.h>
#include "geometry/geometry_sampling_types.h"
#include "cubemaps/cubemap_sample.h"

// Shared layout used by cached lighting, interpolation and shader externs.
struct render_lighting
{
    real_vector3d down;
    s_geometry_sample sample;
    c_dynamic_cubemap_sample cubemap;
    long unknown;
};
static_assert(sizeof(render_lighting) == 0x218, "render_lighting_size");
static_assert(offsetof(render_lighting, sample) == 0xc, "render_lighting_sample_offset");
static_assert(offsetof(render_lighting, cubemap) == 0x204, "render_lighting_cubemap_offset");
#endif
