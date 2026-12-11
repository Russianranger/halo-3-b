#include "phys/phys_monitor_stream.h"
#include "phys/phys_thread_memory.h"
#include "phys/phys_base_types.h"
#include "physics/havok_monitor_storage.h"

#include "phys/phys_thread_memory_allocator.h"

phys_thread_local_data<phys_monitor_stream *> phys_monitor_stream::m_instance;
void phys_monitor_stream::reset()
{
    m_end = m_start;
}
void phys_monitor_stream::quit_system()
{
    if (get_start() != 0 && is_buffer_on_heap())
        phys_free_memory(get_start());
    phys_monitor_stream_delete(m_instance.get_chain_data());
    m_instance.lock_set_data(0);
}
void phys_monitor_stream::set_static_buffer(char *buffer, int solver_buffer_size)
{
    if (is_buffer_on_heap() && m_small_capacity.val() - m_start.val() != 0)
        quit_system();
    m_heap_buffer = false;
    m_start = buffer;
    m_end = buffer;
    m_small_capacity = m_start + solver_buffer_size;
    m_capacity_minus_16 = m_small_capacity - 32;
}
void phys_monitor_stream::resize(int new_size)
{
    if (new_size == get_sector_capacity() - get_start())
        return;
    if (new_size > 0)
    {
        if (get_start() != 0 && is_buffer_on_heap())
            phys_free_memory(get_start());
        m_heap_buffer = true;
        m_start = phys_alloc<char>(new_size, PHYS_MEM_MONITOR);
        m_end = m_start;
        m_small_capacity = (char *)m_start + new_size;
        m_capacity_minus_16 = (char *)m_small_capacity - 32;
    }
    else
    {
        quit_system();
    }
}

extern "C" void *phys_monitor_stream_new(void)
{
    return &g_havok_monitor_globals.monitor_streams[g_havok_monitor_globals.monitor_stream_count++];
}

extern "C" void phys_monitor_stream_delete(void *data)
{
    g_havok_monitor_globals.monitor_stream_count--;
}

void phys_monitor_stream::init()
{
    phys_monitor_stream *instance = (phys_monitor_stream *)phys_monitor_stream_new();
    m_instance.lock_set_data(instance);
    phys_monitor_stream *stream = m_instance.get_chain_data();
    stream->m_heap_buffer = false;
    stream->m_start = 0;
    stream->m_small_capacity = 0;
    stream->m_end = 0;
    stream->m_capacity_minus_16 = 0;
}
