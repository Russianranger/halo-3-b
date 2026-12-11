#include "phys/phys_base_types.h"
#include "phys/phys_flag_proxy_pair_collector.h"
void phys_flag_proxy_pair_collector::add_proxy_pair(const phys_collision_proxy &agent_body_a,
                                                    const phys_collision_proxy &agent_body_b)
{
    m_early_out = true;
}
