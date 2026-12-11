#include <vectorintrinsics.h>
#include "physics/havok_halo_external.h"
#include "phys/phys_dynamics.h"

void phys_keyframed_motion::set_body_mass(float m) {}

void phys_keyframed_motion::set_inv_mass(float inv_mass_arg) {}

void phys_keyframed_motion::set_local_inertia(const phys_mat3 &inertia) {}

void phys_keyframed_motion::set_local_inv_inertia(const phys_mat3 &inv_inertia) {}

void phys_keyframed_motion::apply_lin_impulse(const phys_vec4 &body_linear_impulse) {}

void phys_keyframed_motion::apply_point_impulse(const phys_vec4 &body_linear_impulse, const phys_vec4 &p) {}

void phys_keyframed_motion::apply_ang_impulse(const phys_vec4 &body_linear_impulse) {}

void phys_keyframed_motion::apply_force(const float body_delta_time, const phys_vec4 &force) {}

void phys_keyframed_motion::apply_force(const float body_delta_time, const phys_vec4 &force, const phys_vec4 &p) {}

void phys_keyframed_motion::apply_torque(const float body_delta_time, const phys_vec4 &torque) {}

void phys_keyframed_motion::set_step_position(float position, float timestep) {}

void phys_keyframed_motion::set_stored_motion(phys_max_size_motion *motion)
{
    if (motion)
    {
        motion->add_object_reference();
    }
    if (m_saved_motion)
    {
        m_saved_motion->object_remove_ref();
    }
    m_saved_motion = motion;
}

phys_keyframed_motion::phys_keyframed_motion(const phys_vec4 &position, const phys_quat &rotation) :
    phys_motion(position, rotation, false)
{
    m_saved_motion = 0;
    m_saved_quality_idx = 0;
    m_inv_inertia_mass.set_zero4();
    m_type = MOTION_KEYFRAMED;
}
phys_keyframed_motion::~phys_keyframed_motion()
{
    if (m_saved_motion)
    {
        m_saved_motion->object_remove_ref();
    }
}

void phys_keyframed_motion::get_inertia_local(phys_mat3 &inertia) const
{
    __vector4 zero;
    zero = __vzero();
    inertia.m_column0.m_simd_quad = zero;
    inertia.m_column1.m_simd_quad = zero;
    inertia.m_column2.m_simd_quad = zero;
}

void phys_keyframed_motion::get_inertia_world(phys_mat3 &inertia) const
{
    __vector4 zero;
    zero = __vzero();
    inertia.m_column0.m_simd_quad = zero;
    inertia.m_column1.m_simd_quad = zero;
    inertia.m_column2.m_simd_quad = zero;
}

void phys_keyframed_motion::get_inv_inertia_local(phys_mat3 &inertia) const
{
    __vector4 zero;
    zero = __vzero();
    inertia.m_column0.m_simd_quad = zero;
    inertia.m_column1.m_simd_quad = zero;
    inertia.m_column2.m_simd_quad = zero;
}

void phys_keyframed_motion::get_inv_inertia_world(phys_mat3 &inertia) const
{
    __vector4 zero;
    zero = __vzero();
    inertia.m_column0.m_simd_quad = zero;
    inertia.m_column1.m_simd_quad = zero;
    inertia.m_column2.m_simd_quad = zero;
}

void fixup_loaded_keyframed_motion(void *p)
{
    phys_fixup_tag flag;
    new (p) phys_keyframed_motion(flag);
}

const void *get_keyframed_motion_vtable()
{
    __declspec(align(16)) char storage[sizeof(phys_keyframed_motion)];
    phys_fixup_tag flag;
    phys_keyframed_motion *object = new (storage) phys_keyframed_motion(flag);
    return *reinterpret_cast<const void *const *>(object);
}

void fixup_loaded_max_size_motion(void *p)
{
    phys_fixup_tag flag;
    new (p) phys_max_size_motion(flag);
}

const void *get_max_size_motion_vtable()
{
    __declspec(align(16)) char storage[sizeof(phys_max_size_motion)];
    phys_fixup_tag flag;
    phys_max_size_motion *object = new (storage) phys_max_size_motion(flag);
    return *reinterpret_cast<const void *const *>(object);
}

void destroy_loaded_keyframed_motion(void *p)
{
    static_cast<phys_keyframed_motion *>(p)->~phys_keyframed_motion();
}

void destroy_loaded_max_size_motion(void *p)
{
    static_cast<phys_max_size_motion *>(p)->~phys_max_size_motion();
}
