#ifndef GEOMETRY_RENDER_GEOMETRY_PART_TYPES_H
#define GEOMETRY_RENDER_GEOMETRY_PART_TYPES_H
#include "cseries/cseries.h"
#include <stddef.h>
struct s_render_part
{
    short render_method_index;
    short transparent_sorting_index;
    unsigned short index_start;
    unsigned short index_count;
    unsigned short subpart_start;
    unsigned short subpart_count;
    unsigned char part_type;
    unsigned char flags[3];
};
static_assert(sizeof(s_render_part) == 0x10, "render_geometry_part_types_layout_1");
static_assert(offsetof(s_render_part, flags) == 0xd, "render_geometry_part_types_layout_2");
static_assert(offsetof(s_render_part, index_count) == 6, "render_geometry_part_types_layout_3");
#endif
