#ifndef RENDER_METHODS_RENDER_METHOD_SHADER_DEFINITION_TYPES_H
#define RENDER_METHODS_RENDER_METHOD_SHADER_DEFINITION_TYPES_H
#include <stddef.h>
#include "tag_files/tag_types.h"

// Shared tag layout used by shader submission and the contrail shader initializers.
struct s_render_method_shader_definition
{
    unsigned char data_0000[52];
    s_tag_reference shared_pixel_shader;
    s_tag_reference shared_vertex_shader;
};
struct s_global_vertex_shader_entry_point
{
    s_tag_block category_dependency;
    long constant_index;
};
static_assert(offsetof(s_render_method_shader_definition, shared_vertex_shader) == 68,
              "render_method_shared_vertex_shader_offset");
static_assert(sizeof(s_global_vertex_shader_entry_point) == 16, "global_vertex_shader_entry_point_size");
#endif
