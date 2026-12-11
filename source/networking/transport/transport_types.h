#ifndef NETWORKING_TRANSPORT_TRANSPORT_TYPES_H
#define NETWORKING_TRANSPORT_TRANSPORT_TYPES_H

#include <stddef.h>

typedef void (*transport_transition_function_t)(void *);

// Transport globals hold init state, a function count, and transition tables.
// register/reset routines attest the count and four eight-entry tables.
struct s_transport_globals
{
    bool initialized;
    bool started;
    bool network_available;
    long transition_function_count;
    transport_transition_function_t startup_functions[8];
    transport_transition_function_t shutdown_functions[8];
    transport_transition_function_t reset_functions[8];
    void *callback_datas[8];
};

static_assert(offsetof(s_transport_globals, initialized) == 0, "transport_globals_initialized_offset");
static_assert(offsetof(s_transport_globals, started) == 1, "transport_globals_started_offset");
static_assert(offsetof(s_transport_globals, network_available) == 2, "transport_globals_network_available_offset");
static_assert(offsetof(s_transport_globals, transition_function_count) == 4, "transport_globals_count_offset");
#if !defined(_WIN64)
static_assert(offsetof(s_transport_globals, startup_functions) == 8, "transport_globals_startup_offset");
static_assert(offsetof(s_transport_globals, shutdown_functions) == 0x28, "transport_globals_shutdown_offset");
static_assert(offsetof(s_transport_globals, reset_functions) == 0x48, "transport_globals_reset_offset");
static_assert(offsetof(s_transport_globals, callback_datas) == 0x68, "transport_globals_context_offset");
static_assert(sizeof(s_transport_globals) == 0x88, "transport_globals_size");
#endif

#endif // NETWORKING_TRANSPORT_TRANSPORT_TYPES_H
