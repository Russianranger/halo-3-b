#ifndef INTERFACE_GUI_SCREENS_SANDBOX_EDITOR_GUI_SCREEN_OBJECT_PROPERTIES_MENU_H
#define INTERFACE_GUI_SCREENS_SANDBOX_EDITOR_GUI_SCREEN_OBJECT_PROPERTIES_MENU_H

#include "tag_files/string_id_defines.h"

#include "interface/user_interface_data.h"
#include "interface/c_gui_screen_widget.h"
#include "memory/static_arrays.h"

struct s_variant_object_datum;
struct s_tag_block;
class c_gui_list_item_widget;
class c_controller_input_message;

// String ids the object properties screen names its lists, datasources, columns and properties by.
enum e_object_properties_string_id
{
    _object_properties_string_value = STRING_ID(global, value),
    _object_properties_string_name = STRING_ID(global, name),
    _object_properties_string_object_properties_list = STRING_ID(gui, object_properties_list),
    _object_properties_string_object_properties_datasource = STRING_ID(gui, object_properties_datasource),
    _object_properties_string_common_spinner = STRING_ID(gui, common_spinner),
    _object_properties_string_respawn_rate = STRING_ID(gui, respawn_rate),
    _object_properties_string_spare_clips = STRING_ID(gui, spare_clips),
    _object_properties_string_unique_object = STRING_ID(gui, unique_object),
    _object_properties_string_minimum_count = STRING_ID(gui, minimum_count),
    _object_properties_string_maximum_count = STRING_ID(gui, maximum_count),
    _object_properties_string_on_map_at_start = STRING_ID(gui, on_map_at_start),
    _object_properties_string_symmetry = STRING_ID(gui, symmetry),
    _object_properties_string_teleporter_channel = STRING_ID(gui, teleporter_channel),
    _object_properties_string_team_affiliation = STRING_ID(gui, team_affiliation),
    _object_properties_string_shape_type = STRING_ID(gui, shape_type),
    _object_properties_string_shape_radius = STRING_ID(gui, shape_radius),
    _object_properties_string_shape_top = STRING_ID(gui, shape_top),
    _object_properties_string_shape_bottom = STRING_ID(gui, shape_bottom),
    _object_properties_string_shape_width = STRING_ID(gui, shape_width),
    _object_properties_string_shape_depth = STRING_ID(gui, shape_depth),
    _object_properties_string_spawn_order = STRING_ID(gui, spawn_order),
};

class c_sandbox_object_properties_screen_widget : public c_gui_screen_widget
{
public:
    __forceinline c_sandbox_object_properties_screen_widget(long name) :
        c_gui_screen_widget(name), source(0), map_variant_index(-1)
    {
    }
    virtual void post_initialize();
    virtual void initialize_datasource();
    void show_only_necessary_fields(const s_variant_object_datum *variant_object);
    virtual bool handle_controller_input_message(const c_controller_input_message *message);
    virtual bool handle_list_item_chosen(const c_controller_input_message *message, long list_name,
                                         c_gui_list_item_widget *item, c_gui_data *data);
    virtual void update(unsigned long current_milliseconds);
    c_gui_data *source;
    long map_variant_index;
};

static_assert(sizeof(void *) != 4 || ((sizeof(c_sandbox_object_properties_screen_widget) == 0x1a90)),
              "sandbox_object_properties_screen_size");

class c_sandbox_object_properties_items_datasource : public c_gui_data_proxy
{
public:
    __forceinline c_sandbox_object_properties_items_datasource(c_gui_data *base_datasource,
                                                               c_sandbox_object_properties_screen_widget *screen)
    {
        m_base_datasource = base_datasource;
        owner = screen;
    }
    virtual void get_column_names(string_id *const column_names, long *column_count);
    virtual bool get_text_value(long element_handle, long value_name, c_static_wchar_string<1024> *value);
    virtual bool get_string_id_value(long element_handle, long value_name, long *value);
    c_sandbox_object_properties_screen_widget *owner;
};

extern "C" long object_properties_find_category(s_tag_block *block, long definition_index);
#endif // INTERFACE_GUI_SCREENS_SANDBOX_EDITOR_GUI_SCREEN_OBJECT_PROPERTIES_MENU_H
