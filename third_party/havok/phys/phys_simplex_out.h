#ifndef INCLUDE_PHYS_SIMPLEX_OUT_H
#define INCLUDE_PHYS_SIMPLEX_OUT_H

#include <stddef.h>

#include "phys/phys_math.h"

struct phys_simplex_out
{
    phys_vec4 m_normal_in_a;
    phys_vec4 m_point_on_a;
    phys_padded<float> m_distance;
};

static_assert(sizeof(phys_simplex_out) == 48, "havok_size_hkGskOut");
static_assert(offsetof(phys_simplex_out, m_distance) == 32, "havok_offset_hkGskOut_distance");

struct phys_extended_simplex_out : public phys_simplex_out
{
    phys_vec4 m_point_b_in_b;
    phys_vec4 m_normal_in_world;
};

static_assert(sizeof(phys_extended_simplex_out) == 80, "havok_size_hkExtendedGskOut");
static_assert(offsetof(phys_extended_simplex_out, m_point_b_in_b) == 48, "havok_offset_hkExtendedGskOut_point");
static_assert(offsetof(phys_extended_simplex_out, m_normal_in_world) == 64, "havok_offset_hkExtendedGskOut_normal");

#endif
