#ifndef NETWORKING_LOGIC_NETWORK_BANHAMMER_REMOTE_DATA_TYPES_H
#define NETWORKING_LOGIC_NETWORK_BANHAMMER_REMOTE_DATA_TYPES_H

#include "memory/data_types.h"
#include <stddef.h>

struct s_network_banhammer_remote_data
{
    bool valid;
    unsigned __int64 xuid, identifier;
    wchar_t name[16];
    unsigned __int64 machine;
    unsigned long cheats;
    unsigned char reported;
};

static_assert(sizeof(s_network_banhammer_remote_data) == 0x48, "banhammer_remote_data_size");
static_assert(offsetof(s_network_banhammer_remote_data, xuid) == 8, "banhammer_remote_data_xuid_offset");
static_assert(offsetof(s_network_banhammer_remote_data, reported) == 0x44, "banhammer_remote_data_reported_offset");

#endif // NETWORKING_LOGIC_NETWORK_BANHAMMER_REMOTE_DATA_TYPES_H
