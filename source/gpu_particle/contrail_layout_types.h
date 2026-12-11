#ifndef GPU_PARTICLE_CONTRAIL_LAYOUT_TYPES_H
#define GPU_PARTICLE_CONTRAIL_LAYOUT_TYPES_H

struct s_contrail_layout
{
    volatile int &fence;
    long &gpr_allocation;
};

#endif // GPU_PARTICLE_CONTRAIL_LAYOUT_TYPES_H
