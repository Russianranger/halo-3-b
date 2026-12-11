#include "phys/phys_base_types.h"
#include "phys/phys_box_box_manifold.h"
phys_box_box_manifold::phys_box_box_manifold()
{
    m_contact_point_count = 0;
    m_face_contact_count = 0;
    m_manifold_complete = false;
}
int phys_box_box_manifold::add_manifold_point(const phys_collision_proxy &agent_body_a,
                                              const phys_collision_proxy &agent_body_b,
                                              phys_feature_contact_point &point)
{
    unsigned int count = m_contact_point_count;
    if (count > 8)
        return -1;
    if (find_in_manifold(point))
        return -1;
    int index = count;
    if (index < 8)
    {
        m_process_contact_points[index] = point;
        ++m_contact_point_count;
        return index;
    }
    return -1;
}
void phys_box_box_manifold::bridge_remove_point(int index)
{
    m_manifold_complete = false;
    m_process_contact_points[index] = m_process_contact_points[m_contact_point_count - 1];
    --m_contact_point_count;
}
