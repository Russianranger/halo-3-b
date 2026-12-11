#ifndef SIMULATION_SIMULATION_MACHINE_UPDATE_ENTRY_TYPES_H
#define SIMULATION_SIMULATION_MACHINE_UPDATE_ENTRY_TYPES_H

#include "math/matrix_math_types.h"
#include "memory/data_types.h"

struct s_simulation_camera_update
{
    long type;
    long machine_index;
    real_point3d position;
    unsigned char identifier[12];
    bool valid;
};

static_assert(sizeof(s_simulation_camera_update) == 0x24, "simulation_camera_update_size");
static_assert(offsetof(s_simulation_camera_update, position) == 0x8, "simulation_camera_update_position_offset");

#endif // SIMULATION_SIMULATION_MACHINE_UPDATE_ENTRY_TYPES_H
