#ifndef PHYSICS_COLLISION_BSP_TYPES_H
#define PHYSICS_COLLISION_BSP_TYPES_H

#include <stddef.h>
#include "tag_files/tag_types.h"
#include "math/real_math_types.h"

struct collision_bsp
{
    s_tag_block bsp3d_nodes;
    s_tag_block planes;
    s_tag_block leaves;
    s_tag_block bsp2d_references;
    s_tag_block bsp2d_nodes;
    s_tag_block surfaces;
    s_tag_block edges;
    s_tag_block vertices;
};

struct collision_surface
{
    short plane;
    unsigned short first_edge;
    short material;
    short breakable_surface_bit;
    short breakable_surface;
    unsigned char flags;
    unsigned char best_plane_calculation_vertex_index;
};

struct collision_edge
{
    unsigned short vertices[2];
    unsigned short edges[2];
    short surfaces[2];
};

struct collision_vertex
{
    real_point3d point;
    unsigned short first_edge;
    unsigned short sink;
};

#if !defined(_WIN64) && !defined(__LP64__)
static_assert(sizeof(collision_bsp) == 0x60, "collision_bsp_size");
static_assert(offsetof(collision_bsp, surfaces) == 0x3c, "collision_bsp_surfaces_offset");
static_assert(offsetof(collision_bsp, edges) == 0x48, "collision_bsp_edges_offset");
static_assert(offsetof(collision_bsp, vertices) == 0x54, "collision_bsp_vertices_offset");
#endif
static_assert(sizeof(collision_surface) == 12, "collision_surface_size");
static_assert(offsetof(collision_surface, breakable_surface_bit) == 6, "collision_surface_breakable_bit_offset");
static_assert(offsetof(collision_surface, breakable_surface) == 8, "collision_surface_breakable_offset");
static_assert(offsetof(collision_surface, flags) == 10, "collision_surface_flags_offset");
static_assert(offsetof(collision_surface, best_plane_calculation_vertex_index) == 11,
              "collision_surface_best_vertex_offset");
static_assert(sizeof(collision_edge) == 12, "collision_edge_size");
static_assert(sizeof(collision_vertex) == 16, "collision_vertex_size");

#endif // PHYSICS_COLLISION_BSP_TYPES_H
