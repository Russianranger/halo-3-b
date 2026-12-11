#ifndef NETWORKING_LOGIC_NETWORK_ARBITRATION_GLOBALS_TYPES_H
#define NETWORKING_LOGIC_NETWORK_ARBITRATION_GLOBALS_TYPES_H

#include "memory/data_types.h"
#include "networking/online/online_arbitration_types.h"
#include <stddef.h>

struct s_network_arbitration_globals
{
    bool initialized;
    long index;
    long status;
    s_online_arbitration_result result;
};

static_assert(offsetof(s_network_arbitration_globals, result) == 16, "network_arbitration_globals_result_offset");
static_assert(sizeof(s_network_arbitration_globals) == 0x198, "network_arbitration_globals_size");

#endif // NETWORKING_LOGIC_NETWORK_ARBITRATION_GLOBALS_TYPES_H
