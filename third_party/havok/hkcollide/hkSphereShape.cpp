#include "phys/phys_base.h"
#include <vectorintrinsics.h>
#include <math.h>
#include "phys/phys_statistics_collector.h"
#include "phys/phys_aabb.h"
#include "phys/phys_collide.h"

#include "phys/phys_sphere_util.h"
#include "phys/phys_collision_proxy.h"

void destroy_loaded_sphere_shape(void *object)
{
    static_cast<phys_sphere_shape *>(object)->~phys_sphere_shape();
}

void phys_sphere_shape::gather_memory_stats(phys_statistics_collector *collector) const
{
    collector->begin_stats_object("SphereShape", phys_statistics_collector::stat_category_shared, this);
    collector->end_object();
}

int phys_sphere_shape::get_collision_sphere_count_impl() const
{
    return 1;
}

void phys_sphere_shape::get_support_vertex_impl(const phys_vec4 &direction, phys_hull_vertex &vertex) const
{
    __vector4 v = vertex.m_simd_quad;
    vertex.m_simd_quad = __vzero();
}

void phys_sphere_shape::vertex_ids_to_vertices_impl(const unsigned short *ids, int count,
                                                    phys_hull_vertex *vertices) const
{
    for (int i = count - 1; i >= 0; i--)
    {
        vertices->set_zero4();
        vertices++;
    }
}

void phys_sphere_shape::get_shape_centre_impl(phys_vec4 &shape_centre) const
{
    __vector4 v = shape_centre.m_simd_quad;
    v = __vzero();
    shape_centre.m_simd_quad = v;
}

void phys_sphere_shape::get_first_vertex(phys_vec4 &vertex) const
{
    __vector4 v = vertex.m_simd_quad;
    v = __vzero();
    vertex.m_simd_quad = v;
}

void phys_sphere_shape::get_aabb_impl(const phys_transform &transform, float tolerance, phys_aabb &out) const
{
    union
    {
        float f[4];
        __vector4 q;
    } u;
    u.f[0] = m_radius + tolerance;
    __vector4 r = __vspltw(u.q, 0);
    out.m_min_limit.m_simd_quad = __vsubfp(transform.get_translation().m_simd_quad, r);
    out.m_max_limit.m_simd_quad = __vaddfp(transform.get_translation().m_simd_quad, r);
}

const phys_sphere *phys_sphere_shape::get_collision_spheres_impl(phys_sphere *spheres) const
{
    phys_vec4 center;
    center.set(0.0f, 0.0f, 0.0f, m_radius);
    spheres->get_position_and_radius() = center;
    return spheres;
}

phys_bool phys_sphere_shape::trace_ray_impl(const phys_ray_input &input, phys_ray_output &output) const
{
    return phys_sphere_util::trace_sphere_ray(m_radius, input, output);
}

void fixup_loaded_sphere_shape(void *object)
{
    phys_fixup_tag flag;
    flag.m_fixup_finishing = 1;
    if (object)
    {
        new (object) phys_sphere_shape(flag);
    }
}

const void *get_sphere_shape_vtable()
{
    phys_fixup_tag flag;
    phys_sphere_shape sphere(flag);
    return *reinterpret_cast<const void *const *>(&sphere);
}

phys_sphere_shape::phys_sphere_shape(float radius) : phys_convex_shape(PHYS_SHAPE_SPHERE, radius) {}
