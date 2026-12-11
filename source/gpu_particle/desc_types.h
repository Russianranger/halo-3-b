#ifndef GPU_PARTICLE_DESC_TYPES_H
#define GPU_PARTICLE_DESC_TYPES_H

#include "gpu_particle/constant_entry_types.h"

// The 12-byte descriptor is copied as three words before its component count is overridden.
class c_rasterizer_constant_desc : public s_constant_entry
{
public:
    union
    {
        long ownership_data;
        struct
        {
            unsigned char owned;
        };
    };
};
static_assert(sizeof(c_rasterizer_constant_desc) == 12, "gpu_constant_desc_size");

#endif // GPU_PARTICLE_DESC_TYPES_H
