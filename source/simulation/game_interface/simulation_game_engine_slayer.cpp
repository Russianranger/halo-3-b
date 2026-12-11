#include "networking/simulation/simulation_entity_database.h"
#include "networking/simulation/simulation_game_engine_globals.h"
#include "simulation/simulation_game_entity_definitions.h"
#include "cseries/cseries.h"
#include "simulation/simulation_priority.h"
#include "memory/bitstream.h"
#include "simulation/simulation_entity_types.h"

struct s_game_engine_state_data;

c_simulation_slayer_engine_globals_definition g_simulation_slayer_engine_globals_definition;

const char *c_simulation_slayer_engine_globals_definition::entity_type_name()
{
    return "slayer-engine-globals";
}

long c_simulation_slayer_engine_globals_definition::state_data_size()
{
    return 44;
}

e_simulation_entity_type c_simulation_slayer_engine_globals_definition::entity_type()
{
    return _simulation_entity_type_slayer_engine_globals;
}

long c_simulation_slayer_engine_globals_definition::update_flag_count()
{
    return 6;
}

bool c_simulation_slayer_engine_globals_definition::entity_state_lossy_compare(void *, void *, long)
{
    return true;
}

unsigned long c_simulation_slayer_engine_globals_definition::initial_update_mask()
{
    return 63;
}

long c_simulation_slayer_engine_globals_definition::update_minimum_required_bits(
    const s_simulation_entity *entity, const s_entity_update_data *update_data)
{
    return global_update_minimum_required_bits(update_data);
}

void c_simulation_slayer_engine_globals_definition::write_update_description_to_string(
    const s_simulation_entity *entity, const s_entity_update_data *update_data, long buffer_size, char *buffer)
{
    int period;
    float relevance;
    char name[1024];

    relevance = 0.0f;
    period = 0;
    global_update_write_description_to_string(update_data, sizeof(name), name);
    simulation_calculate_entity_update_priority(entity, update_data, &relevance, (long *)&period);
    csnzprintf(buffer, buffer_size, "slayer update: %s relevance=%5.3f: period=%d", name, relevance, period);
}

bool c_simulation_slayer_engine_globals_definition::entity_update_encode(
    bool initial, unsigned long update_mask, unsigned long *updated_mask, long state_data_size, const void *state_data,
    const s_simulation_view_telemetry_data *telemetry, c_bitstream *packet, long maximum_bits, bool use_encoding)
{
    return global_update_encode(update_mask, updated_mask, (const s_game_engine_state_data *)state_data, packet,
                                maximum_bits);
}

bool c_simulation_slayer_engine_globals_definition::entity_update_decode(bool initial, unsigned long *update_mask,
                                                                         long state_data_size, void *state_data,
                                                                         c_bitstream *packet, bool flag)
{
    unsigned long decoded_mask = 0;
    bool success = c_simulation_game_engine_globals_definition::global_update_decode(
        &decoded_mask, (s_game_engine_state_data *)state_data, packet);
    success = success && decoded_mask != 0;
    *update_mask = decoded_mask;
    return success;
}
