#include "tag_files/string_ids.h"
#include "shell/shell.h"
#include "interface/gui_widget_tree.h"
#include "interface/gui_widget_navigation.h"
#include "interface/gui_widget_types.h"
#include "interface/gui_data.h"
#include "interface/gui_screens/scoreboard/gui_screen_scoreboard.h"
#include "interface/user_interface_memory.h"
#include "interface/gui_screens/start_menu/start_menu_pane_screen_widget.h"
#include "interface/c_deletable.h"
#include "interface/screen_transition_types.h"
#include "interface/user_interface_messages.h"
#include "interface/gui_widget.h"
#include "interface/c_gui_list_widget.h"
#include "interface/c_gui_screen_widget.h"
#include "interface/c_gui_group_widget.h"
#include "interface/c_gui_list_item_widget.h"
#include "interface/gui_screens/start_menu/gui_screen_start_menu.h"
#include "interface/user_interface_error_manager.h"
#include "interface/gui_widget_hierarchy.h"
#include <new>
#include "interface/gui_screens/start_menu/start_menu_string_ids.h"
#include "port_start_menu_settings.h"

class c_message;

// The debug builds do not supply a name for this forwarding entry point.
extern "C" void start_menu_pane_screen_widget_handle_controller_input(c_start_menu_pane_screen_widget *screen,
                                                                      const c_controller_input_message *message)
{
    screen->c_start_menu_pane_screen_widget::handle_controller_input_message(message);
}

void c_start_menu_pane_screen_widget::update(unsigned long current_milliseconds)
{
    c_gui_list_widget *list = (c_gui_list_widget *)get_child_widget(_gui_list_widget, STRING_ID(gui, sidebar));
    if (list && list->within_focus_chain())
    {
        c_gui_data *source = list->get_data();
        long value = -1;
        if (source &&
            source->get_string_id_value(list->get_focused_element_handle(), STRING_ID(gui, display_group), &value))
            gui_screen_widget_set_display_group(this, 0, value);
    }
    if (m_automatic_button_key != -1)
    {
        c_gui_group_widget *button_key_group = m_current_display_group_widgets[_display_group_type_button_key];
        bool selected = false;
        for (c_gui_widget *column = gui_widget_find_child_by_name(this, _gui_group_widget); column && !selected;
             column = gui_widget_get_next_sibling_of_type(column, _gui_group_widget))
        {
            for (c_gui_widget *item = gui_widget_find_child_by_name(column, _gui_list_widget); item;
                 item = gui_widget_get_next_sibling_of_type(item, _gui_list_widget))
            {
                if (static_cast<c_gui_list_widget *>(item)->m_submenu_owner_list_item)
                {
                    selected = true;
                    break;
                }
            }
        }
        long shown;
        if (selected)
            shown = m_automatic_button_key;
        else
            shown = get_initial_button_key_name();
        if (button_key_group && button_key_group->get_name() != shown)
            gui_screen_widget_set_display_group(this, 1, shown);
    }
    c_gui_screen_widget::update(current_milliseconds);
}

void c_start_menu_pane_screen_widget::close_current_subpane()
{
    void *storage = user_interface_malloc_tracked(sizeof(c_xenon_message), 0, 0);
    if (storage)
    {
        e_controller_index controller = get_any_responding_controller();
        c_xenon_message *message = new (storage) c_xenon_message(0, controller, get_render_window(), -1);
        if (message)
            ::user_interface_messaging_post((c_message const *)(c_deletable *)message);
    }
}

void c_start_menu_pane_screen_widget::close_start_menu()
{
    void *storage = user_interface_malloc_tracked(sizeof(c_xenon_message), 0, 0);
    if (storage)
    {
        e_controller_index controller = get_any_responding_controller();
        c_xenon_message *message = new (storage) c_xenon_message(2, controller, get_render_window(), -1);
        if (message)
            ::user_interface_messaging_post((c_message const *)(c_deletable *)message);
    }
}

bool c_start_menu_pane_screen_widget::controller_event_should_go_to_parent(const c_controller_input_message *message)
{
    bool result = false;
    if (message->m_event_type == _event_type_button_press && message->m_component == _controller_component_button_start)
    {
        result = true;
    }
    else
    {
        c_start_menu_screen_widget *parent = (c_start_menu_screen_widget *)get_parent_screen();
        c_gui_widget *focused = get_focused_widget();
        if (parent && focused && focused->m_type == 5 && gui_widget_get_parent_list_widget(focused))
        {
            c_gui_widget *list = (c_gui_widget *)gui_widget_get_parent_list_widget(focused);
            if (list->name == _start_menu_string_start_menu_items ||
                (unsigned long)(list->name - STRING_ID(gui, foreground_emblem)) <= 1)
            {
                bool handle = false;
                long event = message->m_event_type;
                long component = message->m_component;
                if (parent->m_pane != -1)
                {
                    c_gui_widget *child = parent->get_child_widget(_gui_screen_widget, parent->m_pane);
                    if (child &&
                        ((c_start_menu_pane_screen_widget *)child)->controller_event_should_go_to_parent(message))
                        handle = parent->m_breadcrumbs.count() == 1 && (event == 2 || event == 4);
                }
                result = handle;
                result |= component == _controller_component_button_start && true;
                result |= component == 1 && true;
            }
        }
    }
    return result;
}
bool c_start_menu_pane_screen_widget::handle_list_item_chosen(const c_controller_input_message *message, long list,
                                                              c_gui_list_item_widget *item, c_gui_data *data)
{
    bool handled = false;
    if (list == STRING_ID(gui, sidebar))
    {
        long unused = -1;
        long element = item->get_element_handle();
        if (data->get_string_id_value(element, 0x29c, &unused))
        {
            long name = -1;
            if (data->get_string_id_value(element, STRING_ID(gui, target), &name) && name != -1 && name != 0)
            {
                c_start_menu_screen_widget *screen = (c_start_menu_screen_widget *)get_parent_screen();
                if (screen)
                {
                    screen->load_pane(name, false, _screen_transition_custom0, -1, -1, m_translation, m_rotation);
                    item->start_animation_at_time(_animation_state_custom0, (unsigned long)-1, true);
                }
                handled = true;
            }
            else if (data->get_string_id_value(element, STRING_ID(gui, spinner), &name) && name != -1 && name != 0 &&
                     item->get_enabled())
            {
                (gui_widget_get_parent_list_widget(item))->invoke_submenu(name, -1, false);
                handled = true;
            }
            else if (data->get_string_id_value(element, STRING_ID(gui, alert), &name) && name != -1 && name != 0 &&
                     item->get_enabled())
            {
                g_gui_error_manager.post_error_with_custom_message(name, 0, 0, message->get_controller(), false, true);
                handled = true;
            }
        }
    }
    if (!handled)
        handled = false;
    return handled;
}

bool c_start_menu_pane_screen_widget::handle_controller_input_message(const c_controller_input_message *message)
{
    bool handled = false;
    if (c_start_menu_pane_screen_widget::controller_event_should_go_to_parent(message) && get_parent_screen() &&
        get_parent_screen() != this)
        handled = get_parent_screen()->handle_controller_input_message(message);
    if (!handled)
        return c_gui_screen_widget::handle_controller_input_message(message);
    return handled;
}

extern "C" unsigned char start_menu_pane_is_valid_type(const c_gui_widget *widget)
{
    bool result = false;
    if (widget)
    {
        if (port_settings_is_pane(widget->get_name()))
            return true;
        switch (widget->get_name())
        {
        case _start_menu_string_start_menu_game_saved_film:
        case _start_menu_string_start_menu_service_record:
        case _start_menu_string_start_menu_file_share:
        case _start_menu_string_start_menu_bungie_file_share:
        case _start_menu_string_start_menu_hq_screenshots:
        case _start_menu_string_start_menu_hq_transfers:
        case _start_menu_string_start_menu_hq:
        case _start_menu_string_start_menu_settings_controls:
        case _start_menu_string_start_menu_settings_controls_button:
        case _start_menu_string_start_menu_settings_controls_thumbstick:
        case _start_menu_string_start_menu_settings_appearance:
        case _start_menu_string_start_menu_settings_appearance_model:
        case _start_menu_string_start_menu_settings_appearance_emblem:
        case _start_menu_string_start_menu_settings_appearance_colors:
        case _start_menu_string_start_menu_settings_voice:
        case _start_menu_string_start_menu_settings_camera:
        case _start_menu_string_start_menu_settings_film_autosave:
        case _start_menu_string_start_menu_settings_display:
            result = true;
            break;
        }
    }
    return result;
}
