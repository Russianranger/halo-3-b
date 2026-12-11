#include "phys/phys_dynamics.h"

phys_spring_damper_motor::phys_spring_damper_motor() : phys_limited_force_motor()
{
    m_motor_kind = motor_kind_spring_damper;
    set_max_force(1e6f);
    m_spring_stiffness = 0.0f;
    m_spring_damp = 0.0f;
}

phys_spring_damper_motor::phys_spring_damper_motor(float spring_constant, float spring_damping, float maximum_force) :
    phys_limited_force_motor()
{
    m_motor_kind = motor_kind_spring_damper;
    set_max_force(maximum_force);
    m_spring_stiffness = spring_constant;
    m_spring_damp = spring_damping;
}

phys_motor *phys_spring_damper_motor::clone() const
{
    phys_spring_damper_motor *motor = new phys_spring_damper_motor(*this);
    return motor;
}

void fixup_loaded_spring_damper_motor(void *p)
{
    phys_fixup_tag flag;
    flag.m_fixup_finishing = 1;
    new (p) phys_spring_damper_motor(flag);
}

void destroy_loaded_spring_damper_motor(void *p)
{
    static_cast<phys_spring_damper_motor *>(p)->~phys_spring_damper_motor();
}

const void *get_spring_damper_motor_vtable()
{
    union
    {
        __declspec(align(16)) void *ptr;
        char buf[sizeof(phys_spring_damper_motor)];
    } u;
    phys_fixup_tag flag;
    new (u.buf) phys_spring_damper_motor(flag);
    return u.ptr;
}
