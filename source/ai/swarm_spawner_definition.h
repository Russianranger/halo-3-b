#ifndef AI_SWARM_SPAWNER_DEFINITION_H
#define AI_SWARM_SPAWNER_DEFINITION_H

#include "ai/swarm_spawner_types.h"

// Complete swarm spawner definition passed when spawning swarms.
struct swarms_spawner_definition
{
    s_swarm_spawner_reference reference;
    const real_matrix4x3 *matrix;
    short node_index;
    short count;
    float values[8];
    float minimum_delay;
    float maximum_delay;
};

static_assert(sizeof(void *) != 4 || sizeof(swarms_spawner_definition) == 0x3c, "swarm_spawner_definition_size");
static_assert(sizeof(void *) != 4 || offsetof(swarms_spawner_definition, values) == 0x14,
              "swarm_spawner_definition_values_offset");

#endif // AI_SWARM_SPAWNER_DEFINITION_H
