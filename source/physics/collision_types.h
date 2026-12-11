#ifndef PHYSICS_COLLISION_TYPES_H
#define PHYSICS_COLLISION_TYPES_H

#include <stddef.h>
#include "physics/collision_test_flags.h"
#include "math/real_math_types.h"
#include "objects/object_reference_types.h"
#include "game/materials.h"

struct collision_bsp;

// Physics collision query result. March 82447ff8 constructs only global_material;
// the BSP pointer identifies which BSP the hit was found in.
// Kept in this leaf while private copies in collisions.h's held users are retired.
struct collision_result
{
    long type;
    union
    {
        float fraction;
        float t;
    };
    real_point3d point;
    s_location start_location;
    s_location location;
    const collision_bsp *bsp;
    c_global_material_type global_material;
    real_plane3d plane;
    long geometry_index;
    long instance_index;
    long object_index;
    short region_index;
    short node_index;
    unsigned long bsp_reference;
    long structure_bsp_index;
    long leaf_index;
    long surface_index;
    unsigned long plane_index;
    unsigned char flags;
    unsigned char breakable_surface_bit;
    unsigned short material_index;
    unsigned char breakable_surface;

    // Copies another collision result.
    collision_result &operator=(const collision_result &other);
};

#if !defined(_WIN64) && !defined(__LP64__)
static_assert(sizeof(collision_result) == 0x60, "collision_result_size");
static_assert(offsetof(collision_result, type) == 0x00, "collision_result_offset_00");
static_assert(offsetof(collision_result, fraction) == 0x04, "collision_result_offset_04");
static_assert(offsetof(collision_result, point) == 0x08, "collision_result_offset_08");
static_assert(offsetof(collision_result, start_location) == 0x14, "collision_result_offset_14");
static_assert(offsetof(collision_result, location) == 0x18, "collision_result_offset_18");
static_assert(offsetof(collision_result, bsp) == 0x1c, "collision_result_offset_1c");
static_assert(offsetof(collision_result, global_material) == 0x20, "collision_result_offset_20");
static_assert(offsetof(collision_result, plane) == 0x24, "collision_result_offset_24");
static_assert(offsetof(collision_result, geometry_index) == 0x34, "collision_result_offset_34");
static_assert(offsetof(collision_result, instance_index) == 0x38, "collision_result_offset_38");
static_assert(offsetof(collision_result, object_index) == 0x3c, "collision_result_offset_3c");
static_assert(offsetof(collision_result, region_index) == 0x40, "collision_result_offset_40");
static_assert(offsetof(collision_result, node_index) == 0x42, "collision_result_offset_42");
static_assert(offsetof(collision_result, bsp_reference) == 0x44, "collision_result_offset_44");
static_assert(offsetof(collision_result, structure_bsp_index) == 0x48, "collision_result_offset_48");
static_assert(offsetof(collision_result, leaf_index) == 0x4c, "collision_result_offset_4c");
static_assert(offsetof(collision_result, surface_index) == 0x50, "collision_result_offset_50");
static_assert(offsetof(collision_result, plane_index) == 0x54, "collision_result_offset_54");
static_assert(offsetof(collision_result, flags) == 0x58, "collision_result_offset_58");
static_assert(offsetof(collision_result, breakable_surface_bit) == 0x59, "collision_result_offset_59");
static_assert(offsetof(collision_result, material_index) == 0x5a, "collision_result_offset_5a");
static_assert(offsetof(collision_result, breakable_surface) == 0x5c, "collision_result_offset_5c");
#endif

#endif // PHYSICS_COLLISION_TYPES_H
