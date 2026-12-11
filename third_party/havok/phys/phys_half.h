#ifndef INCLUDE_PHYS_HALF_H
#define INCLUDE_PHYS_HALF_H

#include <string.h>

class phys_half
{
public:
    inline phys_half() {}
    inline phys_half &operator=(const float &f)
    {
        unsigned int bits;
        memcpy(&bits, &f, sizeof(bits));
        m_value = short(bits >> 16);
        return *this;
    }
    inline operator float() const
    {
        union
        {
            unsigned int i;
            float f;
        } u;
        u.i = static_cast<unsigned int>(m_value) << 16;
        return u.f;
    }

private:
    short m_value;
};

static_assert(sizeof(phys_half) == 2, "phys_half_size");

#endif
