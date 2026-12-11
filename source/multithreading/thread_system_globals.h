#ifndef MULTITHREADING_THREAD_SYSTEM_GLOBALS_H
#define MULTITHREADING_THREAD_SYSTEM_GLOBALS_H

#include <stddef.h>

struct s_thread_system_globals
{
    void *handles[9];
    unsigned long thread_ids[9];
    void *thread_parameters[9];
};

#if defined(_M_PPCBE) || defined(_XBOX)
static_assert(sizeof(void *) != 4 || sizeof(s_thread_system_globals) == 0x6c, "thread_system_globals_size");
static_assert(sizeof(void *) != 4 || offsetof(s_thread_system_globals, thread_ids) == 0x24,
              "thread_system_globals_ids_offset");
static_assert(sizeof(void *) != 4 || offsetof(s_thread_system_globals, thread_parameters) == 0x48,
              "thread_system_globals_parameters_offset");
#endif

#endif // MULTITHREADING_THREAD_SYSTEM_GLOBALS_H
