#ifndef RENDER_SHADER_EXTERN_INFO_TYPES_H
#define RENDER_SHADER_EXTERN_INFO_TYPES_H

#include <stddef.h>
#include "geometry/geometry_sampling_types.h"
#include "cubemaps/cubemap_sample.h"
#include "render/render_lighting_types.h"
#include "render/shader_reference_types.h"

// Shared by default shader setup, mesh submission, and cached object lighting.
struct s_shader_extern_info
{
    long object_index;
    float (*function_value_simple_callback)(long, long, long);
    long skinning_offset;
    unsigned long frame_index;
    union
    {
        render_lighting lighting;
        struct
        {
            real_vector3d down;
            s_geometry_sample lightprobe_sample;
            c_dynamic_cubemap_sample cubemap_sample;
            long instance_index;
        };
    };
    s_shader_reference change_colors;
    unsigned char change_color_count;
    bool override_material;
    unsigned char camouflage;
    unsigned char shield;
    unsigned char shield_damage;
    real_vector4d bounding_sphere;
};

static_assert(sizeof(void *) != 4 || ((offsetof(s_shader_extern_info, lighting) == 0x10)),
              "shader_extern_lighting_offset");

static_assert(sizeof(void *) != 4 || ((sizeof(s_shader_extern_info) == 0x250)), "shader_extern_info_size");
static_assert(sizeof(void *) != 4 || ((offsetof(s_shader_extern_info, down) == 0x10)),
              "shader_extern_info_down_offset");
static_assert(sizeof(void *) != 4 || ((offsetof(s_shader_extern_info, lightprobe_sample) == 0x1c)),
              "shader_extern_info_lightprobe_offset");
static_assert(sizeof(void *) != 4 || ((offsetof(s_shader_extern_info, cubemap_sample) == 0x214)),
              "shader_extern_info_cubemap_offset");
static_assert(sizeof(void *) != 4 || ((offsetof(s_shader_extern_info, change_colors) == 0x228)),
              "shader_extern_info_change_colors_offset");

static_assert(sizeof(void *) != 4 || ((offsetof(s_shader_extern_info, camouflage) == 0x23a)),
              "shader_extern_info_camouflage_offset");
static_assert(sizeof(void *) != 4 || ((offsetof(s_shader_extern_info, bounding_sphere) == 0x240)),
              "shader_extern_info_sphere_offset");

#endif // RENDER_SHADER_EXTERN_INFO_TYPES_H
