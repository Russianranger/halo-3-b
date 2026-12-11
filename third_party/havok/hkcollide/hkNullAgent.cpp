#define PHYS_CONFIG_SIMD 1
#define PHYS_LEGACY_COMPAT 1
#include "physics/havok_memory.h"
#include "phys/phys_pair_agent_machine.h"
#include "phys/phys_solver.h"

#include "phys/phys_null_agent.h"

phys_null_agent::phys_null_agent() : phys_agent(0) {}

phys_null_agent phys_null_agent::s_nullAgent;

void PHYS_CALL phys_null_agent::static_closest_points(const phys_collision_proxy &agent_body_a,
                                                      const phys_collision_proxy &agent_body_b,
                                                      const phys_collision_input &input,
                                                      class phys_hit_collector &collector)
{
}

void PHYS_CALL phys_null_agent::static_penetrations(const phys_collision_proxy &agent_body_a,
                                                    const phys_collision_proxy &agent_body_b,
                                                    const phys_collision_input &input,
                                                    phys_proxy_pair_collector &collector)
{
}

void PHYS_CALL phys_null_agent::static_sweep_cast(const phys_collision_proxy &agent_body_a,
                                                  const phys_collision_proxy &agent_body_b,
                                                  const phys_linear_cast_collision_input &input,
                                                  phys_hit_collector &collector, phys_hit_collector *start_collector)
{
}

phys_agent *PHYS_CALL phys_null_agent::create_null_agent(const phys_collision_proxy &agent_body_a,
                                                         const phys_collision_proxy &agent_body_b,
                                                         const phys_collision_input &input,
                                                         phys_contact_manager *pair_contact_manager)
{
    return &s_nullAgent;
}

phys_null_agent *PHYS_CALL phys_null_agent::get_null_agent()
{
    return &s_nullAgent;
}
