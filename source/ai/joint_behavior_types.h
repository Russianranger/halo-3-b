#ifndef AI_JOINT_BEHAVIOR_TYPES_H
#define AI_JOINT_BEHAVIOR_TYPES_H

#include <stddef.h>

// Actor invitation entry. The type field uses 0xffff for none.
struct invitation_data
{
    short type;
    short slot;
    long mode;
    long handle;
    long time;
};

static_assert(sizeof(invitation_data) == 0x10, "invitation_data_size");
static_assert((offsetof(invitation_data, slot)) == 2, "invitation_data_slot_offset");
static_assert((offsetof(invitation_data, handle)) == 8, "invitation_data_handle_offset");
static_assert((offsetof(invitation_data, time)) == 0xc, "invitation_data_time_offset");

#endif // AI_JOINT_BEHAVIOR_TYPES_H
