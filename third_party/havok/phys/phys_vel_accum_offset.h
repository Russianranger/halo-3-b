#ifndef INCLUDE_PHYS_VEL_ACCUM_OFFSET_H
#define INCLUDE_PHYS_VEL_ACCUM_OFFSET_H

class phys_vel_accum;

class phys_vel_accum_offset
{
public:
    unsigned int m_offset;
    __forceinline phys_vel_accum_offset() {}
    __forceinline phys_vel_accum_offset(const phys_vel_accum *base, const phys_vel_accum *accumulator)
    {
        m_offset = reinterpret_cast<const char *>(accumulator) - reinterpret_cast<const char *>(base);
    }
    __forceinline phys_vel_accum &get_accumulator(phys_vel_accum *base)
    {
        return *reinterpret_cast<phys_vel_accum *>(reinterpret_cast<char *>(base) + m_offset);
    }
    __forceinline const phys_vel_accum &get_accumulator(const phys_vel_accum *base) const
    {
        return *reinterpret_cast<const phys_vel_accum *>(reinterpret_cast<const char *>(base) + m_offset);
    }
    __forceinline const phys_vel_accum &get_accumulator(const phys_vel_accum *base)
    {
        const char *bytes = reinterpret_cast<const char *>(base);
        return *reinterpret_cast<const phys_vel_accum *>(bytes + m_offset);
    }
};

static_assert(sizeof(phys_vel_accum_offset) == 4, "phys_vel_accum_offset_size");

#endif
