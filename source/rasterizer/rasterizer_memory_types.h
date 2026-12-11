#ifndef RASTERIZER_RASTERIZER_MEMORY_TYPES_H
#define RASTERIZER_RASTERIZER_MEMORY_TYPES_H

#include <stddef.h>

struct rasterizer_main_memory_globals
{
    bool initialized;
    char initialized_padding[7];
    long current_offset;
#ifdef HALO3_64BIT
    char buffer[0x100000];
#else
    char buffer[0x29000];
#endif
    long high_watermark;
    long maximum_offset;
    bool allocation_failed;
    long allocation_count;
    long allocation_bytes;
    long flags;
    char flags_padding[0x1c];
    float GPU_frontend_remaining;
};

static_assert(offsetof(rasterizer_main_memory_globals, current_offset) == 8, "rasterizer_memory_current_offset");
static_assert(sizeof(void *) != 4 || (offsetof(rasterizer_main_memory_globals, maximum_offset) == 0x29010),
              "rasterizer_memory_maximum_offset");
static_assert(sizeof(void *) != 4 || (offsetof(rasterizer_main_memory_globals, allocation_bytes) == 0x2901c),
              "rasterizer_memory_allocation_bytes_offset");
static_assert(sizeof(void *) != 4 || (offsetof(rasterizer_main_memory_globals, GPU_frontend_remaining) == 0x29040),
              "rasterizer_memory_GPU_frontend_remaining_offset");

static_assert(sizeof(void *) != 4 || (sizeof(rasterizer_main_memory_globals) == 0x29044), "rasterizer_memory_size");

#endif
