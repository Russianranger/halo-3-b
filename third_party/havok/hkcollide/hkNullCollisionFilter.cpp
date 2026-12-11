#include "phys/phys_collide.h"

phys_null_collision_filter::~phys_null_collision_filter() {}

void fixup_loaded_null_filter(void *p)
{
    phys_fixup_tag flag;
    flag.m_fixup_finishing = 1;
    new (p) phys_null_collision_filter(flag);
}

void destroy_loaded_null_collision_filter(void *p)
{
    static_cast<phys_null_collision_filter *>(p)->~phys_null_collision_filter();
}

const void *get_null_collision_filter_vtable()
{
    union
    {
        __declspec(align(16)) void *ptr;
        char buf[sizeof(phys_null_collision_filter)];
    } u;
    phys_fixup_tag flag;
    new (u.buf) phys_null_collision_filter(flag);
    return u.ptr;
}
