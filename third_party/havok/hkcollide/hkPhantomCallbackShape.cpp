#include "phys/phys_base.h"
#include "phys/phys_base_types.h"
#include "phys/phys_collide.h"
#include <vectorintrinsics.h>
#include "phys/phys_statistics_collector.h"

#include "phys/phys_volume_callback_shape.h"

void phys_volume_callback_shape::trace_ray_with_collector(const phys_ray_input &input, const phys_collision_proxy &body,
                                                          phys_ray_hit_collector &collector) const
{
}

void phys_volume_callback_shape::gather_memory_stats(phys_statistics_collector *collector) const
{
    collector->begin_stats_object("PhantomCb", phys_statistics_collector::stat_category_shared, this);
    collector->end_object();
}

void phys_volume_callback_shape::get_aabb_impl(const phys_transform &transform, float tolerance, phys_aabb &aabb) const
{
    aabb.m_min_limit.set_zero4();
    aabb.m_max_limit.set_zero4();
}

phys_bool phys_volume_callback_shape::trace_ray_impl(const phys_ray_input &input, phys_ray_output &output) const
{
    return false;
}
