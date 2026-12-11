#include <ppcintrinsics.h>
#include <math.h>
#include <stdlib.h>
#include "camera/static_camera.h"
#include "camera/authored_camera.h"
#include "math/real_math.h"

void c_static_camera::set_position(const real_point3d *position)
{
    m_position = *position;
}

void c_flying_camera::set_position(const real_point3d *position)
{
    m_position = *position;
}

void c_static_camera::set_forward(const real_vector3d *forward)
{
    m_forward = *forward;
}

void c_static_camera::update(long user_index, float elapsed_time, s_observer_command *command)
{
    command->position = m_position;
    command->focus_distance = 0.0f;
    command->forward = m_forward;
    command->up = m_up;
    command->field_of_view = m_field_of_view;
    command->flags = 1;
}

long c_authored_camera::get_target() const
{
    if (m_sub_camera_active)
        return m_camera.get_target();
    return m_target;
}
