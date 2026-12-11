#ifndef PHYSICS_PHYSICS_VARIABLE_TYPES_H
#define PHYSICS_PHYSICS_VARIABLE_TYPES_H

struct physics_variable_speed
{
    float positive_limit;
    float negative_limit;
    float away_rate;
    float toward_rate;
};

struct physics_variable_position
{
    float upper_bound;
    float lower_bound;
};

static_assert(sizeof(physics_variable_speed) == 16, "physics_variable_speed_size");
static_assert(sizeof(physics_variable_position) == 8, "physics_variable_position_size");

#endif // PHYSICS_PHYSICS_VARIABLE_TYPES_H
