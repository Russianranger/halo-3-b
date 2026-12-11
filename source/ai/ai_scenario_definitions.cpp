#include "objects/object_reference_types.h"
#include "math/real_math.h"
#include "scenario/scenario.h"
#include "ai/ai_scenario_definitions.h"
#include "cubemaps/cubemap_sample.h"

static __forceinline s_cluster_reference ai_scenario_definitions_cluster_reference_from_point(const real_point3d *point)
{
    long structure_bsp_index;
    long leaf_index = scenario_leaf_index_from_point(point, &structure_bsp_index);
    s_cluster_reference reference;
    if (leaf_index != -1)
    {
        reference = scenario_cluster_reference_from_leaf_index(structure_bsp_index, leaf_index);
    }
    else
    {
        cluster_reference_invalidate(&reference);
    }
    return reference;
}

s_cluster_reference ai_scenario_find_cluster_index(const real_point3d *point, const real_vector3d *vector)
{
    real_point3d test_point;
    point_from_line3d(point, vector, 0.1f, &test_point);
    return ai_scenario_definitions_cluster_reference_from_point(&test_point);
}
