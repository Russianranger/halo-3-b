#ifndef INTERFACE_GUI_SCREENS_C_GUI_SCREEN_PREGAME_SWITCH_LOBBY_H
#define INTERFACE_GUI_SCREENS_C_GUI_SCREEN_PREGAME_SWITCH_LOBBY_H

#include "tag_files/string_id_defines.h"

#include "interface/c_gui_screen_widget.h"

class c_gui_screen_pregame_switch_lobby : public c_gui_screen_widget
{
public:
    enum e_lobby_selection
    {
        _lobby_selection_campaign = STRING_ID(gui, campaign),
        _lobby_selection_matchmaking = STRING_ID(gui, matchmaking),
        _lobby_selection_custom_games = STRING_ID(global, multiplayer),
        _lobby_selection_forge = STRING_ID(gui, mapeditor),
        _lobby_selection_theater = STRING_ID(gui, theater)
    };

    __forceinline c_gui_screen_pregame_switch_lobby(long name) : c_gui_screen_widget(name) {}
    virtual void post_initialize();
    virtual bool handle_list_item_chosen(const c_controller_input_message *message, long list_name,
                                         c_gui_list_item_widget *item, c_gui_data *data);
};

static_assert(sizeof(void *) != 4 || ((sizeof(c_gui_screen_pregame_switch_lobby) == 0x1a88)),
              "c_gui_screen_pregame_switch_lobby_size");

#endif
