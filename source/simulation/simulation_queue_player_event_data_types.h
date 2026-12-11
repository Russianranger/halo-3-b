#ifndef SIMULATION_SIMULATION_QUEUE_PLAYER_EVENT_DATA_TYPES_H
#define SIMULATION_SIMULATION_QUEUE_PLAYER_EVENT_DATA_TYPES_H

struct s_simulation_queue_player_event_data
{
    bool active;
    long respawn_target_absolute_player_index;
};

static_assert(sizeof(s_simulation_queue_player_event_data) == 8, "s_simulation_queue_player_event_data_size");

#endif // SIMULATION_SIMULATION_QUEUE_PLAYER_EVENT_DATA_TYPES_H
