#ifndef INTERFACE_CONTROLLER_SIGNIN_CACHE_H
#define INTERFACE_CONTROLLER_SIGNIN_CACHE_H

#include <stddef.h>

struct s_controller_signin_cache_entry
{
    long key;
    long info_key;
    long global_grade;
    unsigned char valid;
};
extern "C" s_controller_signin_cache_entry g_controller_signin_cache[4];

#if defined(_XBOX)
static_assert(offsetof(s_controller_signin_cache_entry, global_grade) == 8,
              "s_controller_signin_cache_entry_grade_check");
static_assert(offsetof(s_controller_signin_cache_entry, valid) == 0xc, "s_controller_signin_cache_entry_valid_check");
static_assert(sizeof(s_controller_signin_cache_entry) == 0x10, "s_controller_signin_cache_entry_size_check");
#endif

#endif // INTERFACE_CONTROLLER_SIGNIN_CACHE_H
