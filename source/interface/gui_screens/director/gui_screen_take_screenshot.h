#ifndef INTERFACE_GUI_SCREENS_DIRECTOR_GUI_SCREEN_TAKE_SCREENSHOT_H
#define INTERFACE_GUI_SCREENS_DIRECTOR_GUI_SCREEN_TAKE_SCREENSHOT_H

#include "tag_files/string_id_defines.h"

#include "cseries/cseries.h"
#include "interface/c_gui_screen_widget.h"
#include "interface/virtual_keyboard_task.h"
#include "multithreading/synchronized_value.h"
#include "saved_games/saved_film_slot_types.h"
#include "tag_files/file_reference.h"

struct s_screenshot_capture_storage;

class c_gui_screen_take_screenshot : public c_gui_screen_widget
{
public:
    __forceinline c_gui_screen_take_screenshot(long name) :
        c_gui_screen_widget(name), m_state(0),
        m_keyboard(c_virtual_keyboard_task::get_instance(
            "..\\interface\\gui_screens\\director\\gui_screen_take_screenshot.cpp", 213, _controller_index_none, 0, 0,
            0, 256, 0)),
        m_task_index(NONE)
    {
    }

    virtual void initialize();
    virtual void dispose();
    virtual void update(unsigned long time);
    virtual bool handle_list_item_chosen(const c_controller_input_message *message, long list_name,
                                         c_gui_list_item_widget *list_item_widget, c_gui_data *datasource);

private:
    void set_default_title();
    void set_default_description();

    long m_state;
    e_controller_index m_controller_index;
    c_virtual_keyboard_task *m_keyboard;
    char m_capture[256];
    wchar_t m_title[16];
    wchar_t m_description[128];
    s_file_reference m_file;
    long m_task_index;
    c_synchronized_long m_task_done;
    c_synchronized_long m_task_success;
    long m_content_item_index;
    unsigned long m_started_time;
};

static_assert(sizeof(void *) != 4 || sizeof(c_gui_screen_take_screenshot) == 0x1dd8, "gui_screen_take_screenshot_size");

class c_gui_screen_saved_film_snippet : public c_gui_screen_widget
{
public:
    __forceinline c_gui_screen_saved_film_snippet(long name) : c_gui_screen_widget(name) {}

    virtual void initialize();
    virtual void dispose();
    virtual void update(unsigned long time);
    virtual void initialize_datasource();
    virtual bool handle_list_item_chosen(const c_controller_input_message *message, long list_name,
                                         c_gui_list_item_widget *list_item_widget, c_gui_data *datasource);
    virtual bool handle_controller_input_message(const c_controller_input_message *message);
};

// String IDs used by the take-screenshot screen.
enum e_take_screenshot_string_id
{
    _take_screenshot_string_default_title_multiplayer = STRING_ID(gui, default_title_multiplayer),
    _take_screenshot_string_default_title_campaign = STRING_ID(gui, default_title_campaign),
    _take_screenshot_string_default_title_editor = STRING_ID(gui, default_title_editor),
    _take_screenshot_string_default_description_multiplayer = STRING_ID(gui, default_description_multiplayer),
    _take_screenshot_string_default_description_campaign = STRING_ID(gui, default_description_campaign),
    _take_screenshot_string_default_description_editor = STRING_ID(gui, default_description_editor),
    _take_screenshot_string_button_list = STRING_ID(gui, button_list),
    _take_screenshot_string_snippet_discard = STRING_ID(gui, snippet_discard),
    _take_screenshot_string_snippet_preview = STRING_ID(gui, snippet_preview),
    _take_screenshot_string_snippet_option_list = STRING_ID(gui, snippet_option_list),
    _take_screenshot_string_screenshot_option_list = STRING_ID(gui, screenshot_option_list),
    _take_screenshot_string_save_as = STRING_ID(gui, save_as),
    _take_screenshot_string_save_auto = STRING_ID(gui, save_auto),
    _take_screenshot_string_screenshot_title_keyboard_name = STRING_ID(gui, screenshot_title_keyboard_name),
    _take_screenshot_string_screenshot_title_keyboard_description =
        STRING_ID(gui, screenshot_title_keyboard_description),
    _take_screenshot_string_screenshot_description_keyboard_name = STRING_ID(gui, screenshot_description_keyboard_name),
    _take_screenshot_string_screenshot_description_keyboard_description =
        STRING_ID(gui, screenshot_description_keyboard_description),
};

extern "C" bool gui_screen_take_screenshot_parse_campaign_difficulty(void *context, wchar_t *buffer,
                                                                     long buffer_length);
extern "C" bool parse_xml_game_engine_type(void *context, wchar_t *buffer, long buffer_length);
extern "C" bool gui_screen_take_screenshot_parse_map_name(void *context, wchar_t *buffer, long buffer_length);
extern "C" bool gui_screen_take_screenshot_begin_capture(s_screenshot_capture_storage *, short width, short height);

extern s_screenshot_capture_storage g_screenshot_capture_storage;

extern "C" const wchar_t k_magic_string_difficulty[];

extern "C" const wchar_t k_game_details_tag_campaign_name[];

extern "C" const wchar_t k_magic_string_map_name[];

extern "C" const wchar_t k_magic_string_date[];

#endif // INTERFACE_GUI_SCREENS_DIRECTOR_GUI_SCREEN_TAKE_SCREENSHOT_H
