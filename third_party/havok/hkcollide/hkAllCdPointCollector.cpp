#define PHYS_DISABLE_VEC4_CONSTRUCTORS
#include "phys/phys_collide.h"
#include "phys/phys_algorithm_sort.h"

void phys_all_hits_collector::add_hit(const phys_hit_point &event)
{
    phys_root_hit_point &hit = m_hit_list.expand_one();
    hit.m_hit_contact = event.m_hit_contact;
    hit.m_root_collider_a = event.m_proxy_a.get_root_collider();
    hit.m_shape_key_a = event.m_proxy_a.get_shape_key();
    hit.m_root_collider_b = event.m_proxy_b.get_root_collider();
    hit.m_shape_key_b = event.m_proxy_b.get_shape_key();
}

void phys_all_hits_collector::sort_hits()
{
    phys_algorithm::quick_sort(m_hit_list.begin(), m_hit_list.getSize());
}
