#ifndef NETWORKING_NETWORK_TIME_TYPES_H
#define NETWORKING_NETWORK_TIME_TYPES_H

#include <stddef.h>

class c_network_session_manager;

// Network time state: March network_time.obj uses +0, +4 and +8 of one global.
// The private two-field copies omitted the session manager used by network_time.cpp.
struct s_network_time_override
{
    bool enabled;
    unsigned long time;
    c_network_session_manager *session_manager;
};

// Network time override storage at 0x828c447c (owner operations in network_globals.cpp).
extern "C" s_network_time_override g_network_time_globals;

static_assert(offsetof(s_network_time_override, enabled) == 0, "s_network_time_override_enabled_offset");
static_assert(offsetof(s_network_time_override, time) == 4, "s_network_time_override_time_offset");
static_assert(offsetof(s_network_time_override, session_manager) == 8,
              "s_network_time_override_session_manager_offset");
#if !defined(_WIN64)
static_assert(sizeof(s_network_time_override) == 12, "s_network_time_override_size");
#endif

#endif // NETWORKING_NETWORK_TIME_TYPES_H
