#include <ppcintrinsics.h>
#include <math.h>
#include <stdlib.h>
#include "multithreading/synchronization.h"
#include "multithreading/synchronization_types.h"
#include "memory/memory_pool_types.h"
#include "cseries/async_xoverlapped_memory.h"
#include "memory/memory_pool.h"
#include "multithreading/synchronized_value.h"
#include "interface/user_interface_memory_globals.h"

struct s_memory_pool;

struct s_synchronization_globals;

struct cache_size_requirements
{
    unsigned int size_a;
    unsigned int size_b;
    unsigned int size_c;
    unsigned int size_d;
};

c_overlapped_allocation g_overlapped_allocation;

void *c_overlapped_allocation::allocate(unsigned int size, const char *name)
{
    return overlapped_malloc_tracked(size, 0, 0);
}

void c_overlapped_allocation::deallocate(void *allocation)
{
    overlapped_free(allocation);
    return;
}

void *overlapped_malloc_tracked(unsigned int allocation_size, const char *file_name, long line_number)
{
    s_memory_pool *overlapped_memory_pool;
    int block_handle;
    unsigned char allocation_succeeded;
    void *allocated_block;
    void *allocation_address_storage[2];
    internal_critical_section_enter(25);
    overlapped_memory_pool = g_overlapped_memory_pool;
    allocation_succeeded = 0;
    block_handle = memory_pool_block_allocate_handle(g_overlapped_memory_pool, 0, allocation_size, 0, 0);
    if (!((block_handle == 0)))
    {
        allocation_succeeded = 1;
        allocated_block = (char *)overlapped_memory_pool + block_handle;
    }
    else
    {
        allocated_block = allocation_address_storage[0];
    }
    if (!((((unsigned char)allocation_succeeded) != 0)))
    {
        allocated_block = 0;
    }
    _InterlockedDecrement(&g_synch_globals.critical_sections[25].lock_count.value);
    RtlLeaveCriticalSection(&g_synch_globals.critical_sections[25].critical_section);
    return allocated_block;
}

void overlapped_free(const void *block_address)
{
    s_memory_pool *overlapped_pool;
    int block_offset;
    internal_critical_section_enter(25);
    overlapped_pool = g_overlapped_memory_pool;
    block_offset = (int)((const char *)block_address - (const char *)overlapped_pool);
    if (block_address == 0)
    {
        block_offset = 0;
    }
    memory_pool_block_free(overlapped_pool, block_offset);
    _InterlockedDecrement(&g_synch_globals.critical_sections[25].lock_count.value);
    RtlLeaveCriticalSection(&g_synch_globals.critical_sections[25].critical_section);
    return;
}

void s_async_xoverlapped_memory::reset()
{
    ::memory_pool_dispose(pool);
    pool = NULL;
}

void *s_async_xoverlapped_memory::game_state_proc_handler_allocate(long index, long allocation_parameter,
                                                                   long allocation_size,
                                                                   c_game_state_proc_listener *listener)
{
    void *result = NULL;
    s_memory_pool *memory_pool = pool;

    if (memory_pool != NULL)
    {
        int handle = memory_pool_block_allocate_handle(memory_pool, 0, allocation_size, 0, 0);
        if (handle != 0)
        {
            result = (char *)memory_pool + handle;
        }
    }
    return result;
}

void s_async_xoverlapped_memory::game_state_proc_handler_release(long index, void *buffer)
{
    s_memory_pool *memory_pool = pool;
    long offset = (long)((const char *)buffer - (const char *)memory_pool);

    if (buffer == NULL)
    {
        offset = 0;
    }
    memory_pool_block_free(memory_pool, offset);
}

extern "C" void async_xoverlapped_compute_cache_sizes(const s_game_state_buffer_description *descriptions,
                                                      cache_size_requirements *requirements)
{
    unsigned int maximums[3];
    unsigned int totals[3];

    for (int i = 0; i < 3; i++)
    {
        maximums[i] = 0;
        totals[i] = 0;
    }
    for (int i = 0; i < 6; i++)
    {
        const s_game_state_buffer_description *entry = &descriptions[i];
        maximums[entry->type] = maximums[entry->type] > entry->size ? maximums[entry->type] : entry->size;
        totals[entry->type] = entry->size + totals[entry->type];
    }

    requirements->size_a = maximums[2] > maximums[1] ? maximums[2] : maximums[1];
    requirements->size_b = totals[2] + totals[1];
    requirements->size_c = maximums[0];
    requirements->size_d = totals[0];
}

void s_async_xoverlapped_memory::set_mode(long mode, s_game_state_buffer_description *descriptions)
{
    cache_size_requirements requirements;
    unsigned int size;

    async_xoverlapped_compute_cache_sizes(descriptions, &requirements);
    if (mode == 1 || mode == 6)
    {
        size = requirements.size_b + requirements.size_d;
    }
    else
    {
        size = requirements.size_a;
        if (requirements.size_a <= requirements.size_c)
        {
            size = requirements.size_c;
        }
    }
    pool = memory_pool_new("fallback optional cache memory pool", size + 0x400, 0, (unsigned int *)&allocator);
    pool->allocation_from_anywhere = true;
}
