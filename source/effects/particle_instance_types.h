#ifndef EFFECTS_PARTICLE_INSTANCE_TYPES_H
#define EFFECTS_PARTICLE_INSTANCE_TYPES_H

#include <stddef.h>

// Particle instance record.
struct s_particle_instance
{
    long identifier, next, gpu_index, definition_index, location_index, flags;
    float length, offset, density, profile_length;
    unsigned long random_seed;
    float random_values[2];
};

static_assert(sizeof(s_particle_instance) == 0x34, "particle_instance_size");
static_assert(offsetof(s_particle_instance, location_index) == 0x10, "particle_instance_location_offset");
static_assert(offsetof(s_particle_instance, length) == 0x18, "particle_instance_length_offset");

#endif
