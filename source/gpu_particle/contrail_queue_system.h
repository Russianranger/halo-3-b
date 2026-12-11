#ifndef GPU_PARTICLE_CONTRAIL_QUEUE_SYSTEM_H
#define GPU_PARTICLE_CONTRAIL_QUEUE_SYSTEM_H

#include "gpu_particle/contrail_gpu_types.h"
#include "gpu_particle/queued_gpu_buffer.h"

template <> s_queued_gpu_buffer<c_contrail_gpu::s_layout, 128>::s_queued_gpu_buffer();

static_assert(sizeof(void *) != 4 || ((sizeof(c_contrail_gpu::s_layout) == 0x270)), "contrail_layout_size");
static_assert(sizeof(void *) != 4 || ((offsetof(c_contrail_gpu::s_layout, position) == 0x130)),
              "contrail_layout_position_offset");
static_assert(sizeof(void *) != 4 ||
                  ((offsetof(s_queued_gpu_layout<c_contrail_gpu::s_layout>, address_group) == 0x270)),
              "contrail_queue_address_group_offset");
static_assert(sizeof(void *) != 4 || ((sizeof(s_queued_gpu_layout<c_contrail_gpu::s_layout>) == 0x2d0)),
              "contrail_queue_layout_size");
static_assert(sizeof(void *) != 4 || ((sizeof(s_queued_gpu_buffer<c_contrail_gpu::s_layout, 128>) == 0x350)),
              "contrail_queue_frame_size");
static_assert(sizeof(void *) != 4 || ((sizeof(s_queued_gpu_buffer_system<c_contrail_gpu::s_layout, 128>) == 0x6b0)),
              "contrail_queue_system_size");

#endif
