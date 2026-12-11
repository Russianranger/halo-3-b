#ifndef RASTERIZER_RASTERIZER_SHADER_TAG_TYPES_H
#define RASTERIZER_RASTERIZER_SHADER_TAG_TYPES_H

#include <stddef.h>
#include "tag_files/tag_types.h"

struct s_rasterizer_global_shader_entry_point
{
    s_tag_block category_dependency;
    long shader_index;
};
static_assert(sizeof(s_rasterizer_global_shader_entry_point) == 0x10, "global_shader_entry_point_size");
static_assert(offsetof(s_rasterizer_global_shader_entry_point, shader_index) == 0xc,
              "global_shader_entry_point_index_offset");

struct s_rasterizer_global_pixel_shader_definition
{
    s_tag_block entry_points;
    unsigned long version;
    s_tag_block shaders;
};
struct s_rasterizer_global_vertex_shader_definition
{
    s_tag_block vertex_types;
    unsigned long version;
    s_tag_block shaders;
};
static_assert(sizeof(s_rasterizer_global_pixel_shader_definition) == 0x1c, "global_pixel_shader_definition_size");
static_assert(sizeof(s_rasterizer_global_vertex_shader_definition) == 0x1c, "global_vertex_shader_definition_size");
static_assert(offsetof(s_rasterizer_global_pixel_shader_definition, shaders) == 0x10,
              "global_pixel_shader_block_offset");
static_assert(offsetof(s_rasterizer_global_vertex_shader_definition, shaders) == 0x10,
              "global_vertex_shader_block_offset");

#endif
