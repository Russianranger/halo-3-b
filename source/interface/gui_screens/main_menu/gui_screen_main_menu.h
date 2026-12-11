#ifndef INTERFACE_GUI_SCREENS_MAIN_MENU_GUI_SCREEN_MAIN_MENU_H
#define INTERFACE_GUI_SCREENS_MAIN_MENU_GUI_SCREEN_MAIN_MENU_H

#include "tag_files/string_id_defines.h"

#include "interface/c_gui_screen_widget.h"
#include "interface/controller_types.h"

// String ids the main menu screen uses, named after their cache string table entries.
enum e_main_menu_string_id
{
    _main_menu_string_leave_game = STRING_ID(global, leave_game),
    _main_menu_string_locked = STRING_ID(global, locked),
    _main_menu_string_name = STRING_ID(global, name),
    _main_menu_string_multiplayer = STRING_ID(global, multiplayer),
    _main_menu_string_top_most = STRING_ID(gui, top_most),
    _main_menu_string_main_menu_offline = STRING_ID(gui, main_menu_offline),
    _main_menu_string_main_menu_online = STRING_ID(gui, main_menu_online),
    _main_menu_string_matchmaking = STRING_ID(gui, matchmaking),
    _main_menu_string_campaign = STRING_ID(gui, campaign),
    _main_menu_string_mapeditor = STRING_ID(gui, mapeditor),
    _main_menu_string_theater = STRING_ID(gui, theater),
    _main_menu_string_main_menu = STRING_ID(gui, main_menu),
    _main_menu_string_alpha_legal = STRING_ID(gui, alpha_legal),
    _main_menu_string_alpha_locked_down = STRING_ID(gui, alpha_locked_down),
    _main_menu_string_start_new_campaign = STRING_ID(gui, start_new_campaign),
    _main_menu_string_resume_campaign = STRING_ID(gui, resume_campaign),
    _main_menu_string_back_out_main_menu_no_profile = STRING_ID(gui_dialog, back_out_main_menu_no_profile),
    _main_menu_string_need_to_select_storage_device_to_save =
        STRING_ID(gui_dialog, need_to_select_storage_device_to_save),
};

class c_main_menu_screen_widget : public c_gui_screen_widget
{
public:
    c_main_menu_screen_widget(long name);
    virtual ~c_main_menu_screen_widget() {}
    long get_signed_in_controller_count(e_controller_index *first_controller_index);
    virtual void dispose();
    virtual bool handle_dialog_result(const c_dialog_result_message *message);
    virtual bool handle_list_item_chosen(const c_controller_input_message *message, long list_name,
                                         c_gui_list_item_widget *list_item_widget, c_gui_data *data);
    virtual bool handle_controller_input_message(const c_controller_input_message *message);
    virtual void update(unsigned long time);
    virtual void post_initialize();
    virtual e_gui_location get_gui_location() const { return _gui_location_main_menu; }
    void update_main_menu();
    long mode;
    char pad1a8c;
    bool active;
    char m_catalogues_busy;
    char block[32];
    long m_1ab0;
    long m_1ab4;
};

static_assert(sizeof(void *) != 4 || ((sizeof(c_main_menu_screen_widget) == 0x1ab8)), "main_menu_screen_widget_size");

#endif // INTERFACE_GUI_SCREENS_MAIN_MENU_GUI_SCREEN_MAIN_MENU_H
