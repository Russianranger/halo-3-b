#ifndef INTERFACE_EVENT_MANAGER_TYPES_H
#define INTERFACE_EVENT_MANAGER_TYPES_H

#include <stddef.h>
#include "interface/controller_types.h"

struct s_event_record
{
    long type;
    e_controller_index controller;
    long component;
    short value;
};

static_assert(sizeof(s_event_record) == 0x10, "event_record_size");
static_assert(offsetof(s_event_record, value) == 0xc, "event_record_value_offset");

#endif // INTERFACE_EVENT_MANAGER_TYPES_H
