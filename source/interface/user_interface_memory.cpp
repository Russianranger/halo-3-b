#include <xtl.h>
#include "multithreading/synchronization.h"
#include "interface/user_interface_memory.h"
#include "interface/user_interface_memory_allocation.h"
#include "memory/memory_pool.h"
#include "memory/memory_pool_types.h"
#include "memory/physical_memory_allocation.h"
#include "multithreading/synchronization_types.h"
#include "interface/user_interface_memory_globals.h"
#include "memory/memory_pool_inline.h"
#include "cseries/crt_xdk.h"
extern "C"
{

    bool g_user_interface_memory_allocation_failed;
    const char k_user_interface_memory_pool_name[] = "ui memory pool";
    s_memory_pool *g_user_interface_memory_pool;
    unsigned int g_user_interface_memory_pool_size;
}

c_physical_memory_allocation g_user_interface_memory_allocator = c_physical_memory_allocation((memory_stage)4);
#ifdef HALO3_64BIT
namespace
{
// Allocate the PC UI memory pool outside the fixed 423.5 MiB Xbox physical stage window so HD map icons never
// shrink the tag/resource streaming page cache in multiplayer, theater, or campaign.
class c_pc_ui_memory_allocation : public c_allocation_base
{
public:
    virtual void *allocate(unsigned int size, const char *) override
    {
        return XPhysicalAlloc(size ? size : 4096u, ~0ul, 65536u, PAGE_READWRITE);
    }
    virtual void deallocate(void *allocation) override
    {
        if (allocation)
            XPhysicalFree(allocation);
    }
};
static c_pc_ui_memory_allocation g_pc_ui_memory_allocator;
} // namespace
#endif
namespace
{
class c_user_interface_memory_scope
{
public:
    __forceinline c_user_interface_memory_scope() { internal_critical_section_enter(19); }
    __forceinline ~c_user_interface_memory_scope()
    {
        s_critical_section_handle *section = &g_synch_globals.critical_sections[19];
        _InterlockedDecrement(&section->lock_count.value);
        RtlLeaveCriticalSection(&section->critical_section);
    }
};
static __forceinline void user_interface_memory_allocation_failed(unsigned int size, const char *file, long line)
{
    if (!g_user_interface_memory_allocation_failed)
        g_user_interface_memory_allocation_failed = true;
}
} // namespace
void *c_user_interface_allocation::allocate(unsigned int size, const char *name)
{
    return user_interface_malloc_tracked(size, 0, 0);
}
void c_user_interface_allocation::deallocate(void *pointer)
{
    user_interface_free(pointer);
}
extern "C" void user_interface_memory_initialize(e_map_memory_configuration configuration)
{
    bool use_small_pool;
    int pool_size;
    s_memory_pool *pool;
#ifdef HALO3_64BIT
#ifdef __ANDROID__
    pool_size = 0x2000000; // 32 MB demand-paged guest pool on Android
#else
    pool_size = 0x4000000; // 64 MB demand-paged guest pool on 64-bit PC for 4K HD map icons
#endif
#else
    pool_size = (configuration == 1) ? 0x2000000 : 0xd00000;
#endif
    use_small_pool = (configuration == 4) || (configuration == 5) || (configuration == 6);
    if (use_small_pool)
    {
#ifdef HALO3_64BIT
#ifdef __ANDROID__
        pool_size = 0x1000000;
#else
        pool_size = 0x2000000;
#endif
#else
        pool_size = (configuration == 6) ? 0x80000 : 0x100000;
#endif
    }
#ifdef HALO3_64BIT
    pool = memory_pool_new(k_user_interface_memory_pool_name, pool_size, 0, (unsigned int *)&g_pc_ui_memory_allocator);
#else
    pool = memory_pool_new(k_user_interface_memory_pool_name, pool_size, 0,
                           (unsigned int *)&g_user_interface_memory_allocator);
#endif
    g_user_interface_memory_pool = pool;
    g_user_interface_memory_pool_size = pool_size + sizeof(s_memory_pool);
    if (pool != 0)
    {
        pool->reference_tracking_disabled = true;
        pool->allocation_from_anywhere = true;
    }
}
void user_interface_memory_dispose()
{
    if (g_user_interface_memory_pool)
    {
        memory_pool_dispose(g_user_interface_memory_pool);
        g_user_interface_memory_pool = 0;
    }
}
void *user_interface_malloc_tracked(unsigned int size, const char *file, long line)
{
    c_user_interface_memory_scope lock;
    void *pointer;
    if (!memory_pool_block_allocate(g_user_interface_memory_pool, &pointer, size, file, line) &&
        !memory_pool_block_allocate(g_user_interface_memory_pool, &pointer, size, file, line))
    {
        user_interface_memory_allocation_failed(size, file, line);
        pointer = 0;
    }
    return pointer;
}
void user_interface_free(const void *pointer)
{
    c_user_interface_memory_scope lock;
    void **reference = (void **)&pointer;
    memory_pool_block_free(g_user_interface_memory_pool, reference);
}
