#ifndef DEVICES_DEVICE_GROUP_H
#define DEVICES_DEVICE_GROUP_H

#include <stddef.h>

struct s_device_group_datum
{
    unsigned short identifier;
    unsigned short flags;
    float actual_value;
    float desired_value;
};

static_assert(sizeof(s_device_group_datum) == 12, "device_group_datum_size");
static_assert(offsetof(s_device_group_datum, actual_value) == 4, "device_group_datum_actual_offset");
static_assert(offsetof(s_device_group_datum, desired_value) == 8, "device_group_datum_desired_offset");

#endif // DEVICES_DEVICE_GROUP_H
