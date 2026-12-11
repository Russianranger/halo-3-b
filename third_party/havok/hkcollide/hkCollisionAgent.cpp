#include "phys/phys_agent.h"

void phys_agent::invalidate_sweep_info(phys_collision_input &input) {}

void phys_agent::warp_time(float agent_old_time, float agent_new_time, phys_collision_input &input) {}

void phys_agent::bridge_remove_point(unsigned short bounding_contact_point_id) {}

void phys_agent::commit_potential(unsigned short bounding_contact_point_id) {}

void phys_agent::mark_zombie_entry(unsigned short bounding_contact_point_id) {}
