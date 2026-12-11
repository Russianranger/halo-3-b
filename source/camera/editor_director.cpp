#include "game/player_mapping_globals.h"
#include "game/player_mapping_types.h"
#include "game/players.h"
#include "math/matrix_math_types.h"
#include "math/real_math_types.h"
#include "tag_files/tag_types.h"
#include "camera/editor_director.h"
#include "scenario/scenario_tag.h"
#include "camera/camera_types.h"
#include "math/real_math_functions.h"
#include "math/real_math_globals.h"
#include "scenario/scenario_player_starting_location.h"
#include "scenario/scenario.h"

// March editor_director_save_position and the constructor use three separate
// statics.
static bool g_editor_saved_camera_valid;
static real_point3d g_editor_saved_position;
static real_euler_angles2d g_editor_saved_angles;

c_editor_director::c_editor_director(long user_index) : c_director(user_index)
{
    set_camera_mode(_camera_mode_flying, 0.0f, 0);
    c_flying_camera *camera = static_cast<c_flying_camera *>(get_camera());
    real_vector3d forward = *global_forward3d;
    long current_user_index = m_user_index;
    if (current_user_index == inl_next_active_user(-1) && g_editor_saved_camera_valid)
    {
        vector3d_from_euler_angles2d(&forward, &g_editor_saved_angles);
        camera->set_position(&g_editor_saved_position);
        g_editor_saved_camera_valid = false;
    }
    else if (global_scenario->player_starting_locations.count != 0 &&
             global_scenario->player_starting_locations.address != 0)
    {
        s_scenario_player_starting_location *location =
            (s_scenario_player_starting_location *)global_scenario->player_starting_locations.address;
        vector3d_from_angle(&forward, location->facing);
        camera->set_position(&location->position);
    }
    camera->set_forward(&forward);
    camera->set_lock_in_xy_plane(true);
    camera->set_collision(false);
    m_unit_focus = -1;
    m_scripted = false;
    m_use_roll = false;
}

void c_editor_director::handle_deleted_object(long object_index)
{
    get_camera()->handle_deleted_object(object_index);
    if (m_unit_focus == object_index)
        m_unit_focus = -1;
}

void c_editor_director::update(float dt)
{
    c_director::update(dt);
}

struct s_memory_pool;
extern "C"
{
    short g_num_entity_iterators_in_use;
}
extern "C"
{
    s_memory_pool *g_overlapped_memory_pool;
}
