#ifndef OBJECTS_MOVER_DATUM_H
#define OBJECTS_MOVER_DATUM_H

#include <stddef.h>
#include "objects/object_datum.h"

// mover_new allocates the three blocks through references at 0x160, 0x164 and 0x168.
struct mover_datum
{
    object_datum object;
    s_object_block_reference motor_tasks;
    s_object_block_reference motor_program;
    s_object_block_reference action;
};

static_assert(sizeof(mover_datum) == 0x16c, "mover_datum_size");
static_assert(offsetof(mover_datum, motor_tasks) == 0x160, "mover_datum_tasks_offset");
static_assert(offsetof(mover_datum, motor_program) == 0x164, "mover_datum_program_offset");
static_assert(offsetof(mover_datum, action) == 0x168, "mover_datum_action_offset");

#endif // OBJECTS_MOVER_DATUM_H
