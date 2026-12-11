#ifndef MULTITHREADING_SEMAPHORE_DEFINITIONS_H
#define MULTITHREADING_SEMAPHORE_DEFINITIONS_H

#include <stddef.h>

// Semaphore definition: name, initial and maximum counts, and single-thread policy.
struct s_semaphore_definition
{
    const char *name;
    long initial_count;
    long maximum_count;
    signed char single_thread_reference;
};

#if defined(_M_PPCBE) || defined(_XBOX)
static_assert(sizeof(void *) != 4 || sizeof(s_semaphore_definition) == 16, "semaphore_definition_size");
static_assert(sizeof(void *) != 4 || offsetof(s_semaphore_definition, maximum_count) == 8,
              "semaphore_definition_maximum_count_offset");
#endif

#endif // MULTITHREADING_SEMAPHORE_DEFINITIONS_H
