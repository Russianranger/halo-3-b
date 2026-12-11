#include "cseries/crt_xdk.h"
#include "phys/phys_solver_time_date.h"

extern "C" __int64 time(__int64 *timer)
{
    return _time64(timer);
}

extern "C" __int64 phys_solver_system_clock(void)
{
    return time(0);
}
