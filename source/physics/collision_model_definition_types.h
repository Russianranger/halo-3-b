#ifndef PHYSICS_COLLISION_MODEL_DEFINITION_TYPES_H
#define PHYSICS_COLLISION_MODEL_DEFINITION_TYPES_H
#include "physics/collision_bsp_types.h"
#include "tag_files/tag_types.h"
#include "math/real_math_types.h"

struct pathfinding_sphere
{
    short node;
    unsigned short flags;
    real_point3d center;
    float radius;
};
static_assert(sizeof(pathfinding_sphere) == 0x14, "pathfinding_sphere_size");
struct s_collision_model_bsp
{
    short node_index;
    short unused;
    collision_bsp bsp;
};
struct s_collision_model_permutation
{
    long name;
    s_tag_block bsps;
    s_tag_block physics;
    s_tag_block mopp_codes;
};
struct s_collision_model_region
{
    long name;
    s_tag_block permutations;
};
struct collision_model_definition
{
    long : 32;
    long : 32;
    long : 32;
    long : 32;
    long flags;
    long : 32;
    long : 32;
    long : 32;
    s_tag_block regions;
    s_tag_block pathfinding_spheres;
};
static_assert(sizeof(void *) != 4 || sizeof(s_collision_model_bsp) == 100, "collision_model_bsp_size");
static_assert(sizeof(void *) != 4 || sizeof(s_collision_model_permutation) == 40, "collision_model_permutation_size");
static_assert(sizeof(void *) != 4 || sizeof(s_collision_model_region) == 16, "collision_model_region_size");
static_assert(sizeof(void *) != 4 || sizeof(collision_model_definition) == 56, "collision_model_definition_size");
static_assert(offsetof(collision_model_definition, pathfinding_spheres) == 0x2c,
              "collision_model_pathfinding_spheres_offset");
static_assert(offsetof(s_collision_model_bsp, bsp) == 4, "collision_model_bsp_bsp_offset");
static_assert(offsetof(s_collision_model_permutation, physics) == 16, "collision_model_permutation_physics_offset");
static_assert(offsetof(s_collision_model_permutation, mopp_codes) == 28,
              "collision_model_permutation_mopp_codes_offset");
static_assert(offsetof(collision_model_definition, flags) == 16, "collision_model_definition_flags_offset");
static_assert(offsetof(collision_model_definition, regions) == 32, "collision_model_definition_regions_offset");

#endif
