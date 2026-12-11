#ifndef INTERFACE_GUI_SCREEN_SAVED_FILM_CONTROL_PAD_H
#define INTERFACE_GUI_SCREEN_SAVED_FILM_CONTROL_PAD_H

#include "tag_files/string_id_defines.h"

#include "interface/c_gui_screen_widget.h"

class c_saved_film_control_pad : public c_gui_screen_widget
{
public:
    __forceinline c_saved_film_control_pad(long name) : c_gui_screen_widget(name), m_previous_state(0) {}
    virtual ~c_saved_film_control_pad() {}
    virtual void post_initialize();
    void refresh_button_keys();
    virtual void update(unsigned long current_milliseconds);
    virtual bool handle_list_item_chosen(const c_controller_input_message *message, long list_name,
                                         c_gui_list_item_widget *list_item_widget, c_gui_data *datasource);
    virtual bool handle_controller_input_message(const c_controller_input_message *message);
    virtual bool handle_dialog_result(const c_dialog_result_message *message);
    long m_previous_state;
};
static_assert(sizeof(void *) != 4 || ((sizeof(c_saved_film_control_pad) == 0x1a90)), "saved_film_control_pad_size");

// Control and dialog string IDs used by the film control pad.
enum e_saved_film_control_pad_string_id
{
    _film_control_skip_back = STRING_ID(gui, skip_back),
    _film_control_skip_forward = STRING_ID(gui, skip_forward),
    _film_control_save_primary = STRING_ID(gui, take_screenshot),
    _film_control_save_secondary = STRING_ID(gui, take_screenshot_upload),
    _film_control_start_recording = STRING_ID(gui, record_clip),
    _film_control_play = STRING_ID(gui, play_film),
    _film_control_pause = STRING_ID(gui, pause_film),
    _film_control_set_start = STRING_ID(gui, stop_recording),
    _film_control_exit = STRING_ID(gui, eject),
    _film_control_reset_speed = STRING_ID(gui, replay_film),
    _film_control_set_end = STRING_ID(gui, end_preview),
    _film_control_hilite = STRING_ID(gui, hilite),
    _film_control_exit_dialog = STRING_ID(gui_dialog, in_game_exit_film_playback),
    _film_control_need_to_select_storage_device_to_save = STRING_ID(gui_dialog, need_to_select_storage_device_to_save),
    _film_control_upload_exit_dialog = STRING_ID(gui_dialog, screenshot_uploading_end_session),
};

#endif
