#ifndef INTERFACE_USER_INTERFACE_WINDOW_MANAGER_H
#define INTERFACE_USER_INTERFACE_WINDOW_MANAGER_H

#include "interface/c_window_manager.h"
#include "memory/data_types.h"
#include "shell/shell.h"
#include "main/loading.h"

class c_gui_screen_widget;

struct s_screen_handle : s_datum_header
{
    c_gui_screen_widget *screen;
};

extern "C" c_gui_screen_widget *window_manager_get_alert_screen(e_window_index window_index);
extern "C" void window_manager_play_input_sound(int override_index, int input_type, unsigned int input_component);
extern "C" void window_manager_add_widgets_to_render_list_recursive(void);

extern "C" void window_manager_close_screen_animated(c_window_manager *window_manager, c_gui_screen_widget *screen,
                                                     int animation_mode);

union rectangle2d;
struct s_window_manager_screen_render_data;
class c_gui_widget;

extern "C" void window_manager_assemble_widget_render_data(const rectangle2d *viewport_bounds, c_gui_widget *widget,
                                                           s_window_manager_screen_render_data *render_data,
                                                           long controller_index);
extern "C" void window_manager_render_window(c_window_manager *window_manager, e_window_index window_index,
                                             long user_index, const rectangle2d *window_bounds, bool is_screenshot);

// The singleton used by window-manager methods and their GUI callers.
extern "C" c_window_manager g_window_manager;
extern "C" bool window_manager_is_controller_input_suppressed(c_window_manager *window_manager,
                                                              e_controller_index controller_index);

extern "C" const char k_file_share_keyboard_task_name[];

#endif // INTERFACE_USER_INTERFACE_WINDOW_MANAGER_H
