#include "cseries/crt_xdk.h"
#include "profiler/profiler_stopwatch.h"

__forceinline __int64 c_stop_watch::get_absolute_time()
{
    __int64 counter;
    if (QueryPerformanceCounter((_LARGE_INTEGER *)&counter))
        return counter;
    return GetTickCount();
}

c_stop_watch::c_stop_watch()
{
    m_accumulated = 0;
    m_start_time = get_absolute_time();
    m_paused = false;
}

__int64 c_stop_watch::start()
{
    __int64 total_elapsed = m_accumulated;
    if (!m_paused)
        total_elapsed = get_current_delta() + total_elapsed;
    if (m_paused)
    {
        m_paused = false;
        m_start_time = get_absolute_time();
    }
    return total_elapsed;
}

__int64 c_stop_watch::get_current_delta() const
{
    __int64 elapsed = get_absolute_time() - m_start_time;
    if (elapsed < 0)
        elapsed = 0;
    return elapsed;
}
