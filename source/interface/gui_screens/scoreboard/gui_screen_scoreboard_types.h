#ifndef INTERFACE_GUI_SCREEN_SCOREBOARD_TYPES_H
#define INTERFACE_GUI_SCREEN_SCOREBOARD_TYPES_H

#include "tag_files/string_id_defines.h"

#include "cseries/cseries.h"
#include "game/player_types.h"
#include "interface/gui_data.h"
#include "interface/c_gui_screen_widget.h"
#include "interface/gui_render_data_size_types.h"

enum e_scoreboard_column
{
    _scoreboard_column_dead = STRING_ID(global, dead),
    _scoreboard_column_alternate_state = STRING_ID(global, left),
    _scoreboard_column_has_teams = STRING_ID(global, team),
    _scoreboard_column_type = STRING_ID(gui, player_row_type),
    _scoreboard_column_team = STRING_ID(gui, team_color),
    _scoreboard_column_base_color = STRING_ID(gui, base_color),
    _scoreboard_column_player_index = STRING_ID(gui, player_index),
    _scoreboard_column_session_player_index = STRING_ID(gui, network_player_index),
    _scoreboard_column_controller = STRING_ID(gui, controller_index),
    _scoreboard_column_voice = STRING_ID(gui, voice_output),
    _scoreboard_column_rating = STRING_ID(gui, connectivity_rating),
    _scoreboard_column_name = STRING_ID(global, player_name),
    _scoreboard_column_service_tag = STRING_ID(gui, service_tag),
    _scoreboard_column_place = STRING_ID(gui, place),
    _scoreboard_column_score = STRING_ID(gui, score),
    _scoreboard_column_round_score = STRING_ID(gui, round_score),
};

// String ids of the screens, widgets, button keys and busy texts the scoreboard
// screen answers (mainmenu string table: message, ring_of_light, button_key_empty,
// button_key_a_select, button_key_x_mute_a_select, button_key_x_unmute_a_select,
// scoreboard_player_select, film_snippet_preparing_title,
// film_snippet_preparing_message, team_bar, player_emblem, observer, game,
// game_film, session, session_film, scoreboard_busy_start_game,
// scoreboard_busy_end_game, scoreboard_busy_selecting_new_host,
// scoreboard_busy_connecting_new_host, back).
enum e_scoreboard_string_id
{
    _scoreboard_string_message = STRING_ID(gui, message),
    _scoreboard_string_ring_of_light = STRING_ID(gui, ring_of_light),
    _scoreboard_string_button_key_empty = STRING_ID(gui, button_key_empty),
    _scoreboard_string_button_key_a_select = STRING_ID(gui, button_key_a_select),
    _scoreboard_string_button_key_x_mute_a_select = STRING_ID(gui, button_key_x_mute_a_select),
    _scoreboard_string_button_key_x_unmute_a_select = STRING_ID(gui, button_key_x_unmute_a_select),
    _scoreboard_string_scoreboard_player_select = STRING_ID(gui, scoreboard_player_select),
    _scoreboard_string_film_snippet_preparing_title = STRING_ID(gui, film_snippet_preparing_title),
    _scoreboard_string_film_snippet_preparing_message = STRING_ID(gui, film_snippet_preparing_message),
    _scoreboard_string_team_bar = STRING_ID(gui, team_bar),
    _scoreboard_string_player_emblem = STRING_ID(gui, player_emblem),
    _scoreboard_string_observer = STRING_ID(gui, observer),
    _scoreboard_string_game = STRING_ID(gui, game),
    _scoreboard_string_game_film = STRING_ID(gui, game_film),
    _scoreboard_string_session = STRING_ID(gui, session),
    _scoreboard_string_session_film = STRING_ID(gui, session_film),
    _scoreboard_string_scoreboard_busy_start_game = STRING_ID(gui, scoreboard_busy_start_game),
    _scoreboard_string_scoreboard_busy_end_game = STRING_ID(gui, scoreboard_busy_end_game),
    _scoreboard_string_scoreboard_busy_selecting_new_host = STRING_ID(gui, scoreboard_busy_selecting_new_host),
    _scoreboard_string_scoreboard_busy_connecting_new_host = STRING_ID(gui, scoreboard_busy_connecting_new_host),
    _scoreboard_string_back = STRING_ID(global, back),
};

struct s_gui_scoreboard_player_row
{
    long type, player_index, session_player_index;
    s_player_appearance appearance;
    c_static_wchar_string<48> text_2a;
    c_static_wchar_string<48> text_8a;
    long rank, team_index;
    unsigned char flag;
    long controller, voice, rating;
    c_static_wchar_string<48> text_104;
    c_static_wchar_string<48> text_164;
    c_static_wchar_string<48> text_1c4;
    unsigned char dead, alternate_state;
    char end[2];
};

#pragma pack(push, 4)
class c_font_cache;
class c_gui_screen_scoreboard;
class c_gui_screen_scoreboard : public c_gui_screen_widget
{
public:
    __forceinline c_gui_screen_scoreboard(long name) : c_gui_screen_widget(name), m_scoreboard_mode(0)
    {
        m_interactive = false;
        m_render_in_screenshot = true;
    }
    virtual ~c_gui_screen_scoreboard() {}
    virtual void update(unsigned long current_milliseconds);
    virtual void initialize_datasource();
    virtual void post_initialize();
    virtual bool handle_list_item_chosen(const c_controller_input_message *message, long list_name,
                                         c_gui_list_item_widget *item, c_gui_data *data);
    virtual bool handle_controller_input_message(const c_controller_input_message *message);
    virtual void update_render_state(unsigned long current_milliseconds);
    enum e_scoreboard_mode
    {
        _scoreboard_mode_none = -1,
        _scoreboard_mode_session_playing = 3,
        _scoreboard_mode_session_film = 4,
    };
    static c_gui_screen_scoreboard *get_scoreboard_screen(e_controller_index index);
    static void hide_scoreboard(e_controller_index index);
    static bool is_scoreboard_displayed(e_controller_index controller_index);
    static void show_scoreboard(e_controller_index controller_index, bool interactive);
    static float get_scoreboard_alpha(e_controller_index controller_index)
    {
        float alpha = m_scoreboard_alpha[controller_index];
        if (!(alpha > m_any_controller_scoreboard_alpha))
            alpha = m_any_controller_scoreboard_alpha;
        return alpha;
    }
    static float m_scoreboard_alpha[k_number_of_controllers];
    static float m_any_controller_scoreboard_alpha;

private:
    void set_scoreboard_mode(e_scoreboard_mode scoreboard_mode);
    void update_score_message();
    void update_player_list();
    void update_button_key();
    void translate_widget_recursive(c_gui_widget *gui_widget, long x, long y);
    bool select_player_in_scoreboard(e_controller_index controller_index, const s_player_identifier *player_identifier);

public:
    long m_scoreboard_mode;
    bool m_interactive;
    __forceinline bool screen_transitioning_out() { return transitioning_out(); }
    __forceinline bool get_is_interactive() { return m_interactive && !screen_transitioning_out(); }

protected:
    virtual e_render_data_size get_render_data_size() { return k_render_data_size_large; }
};
#pragma pack(pop)
class c_gui_scoreboard_data : public c_gui_ordered_data
{
public:
    enum e_voice_talking_state
    {
        _voice_none = 0,
        _voice_available,
        _voice_talking,
        _voice_private_chat,
        _voice_muted
    };
    c_gui_scoreboard_data(e_controller_index controller) :
        m_scoreboard_mode(0), count(0), m_controller_index(controller)
    {
    }
    void update_for_scoreboard_mode(bool teams, bool round);
    e_voice_talking_state get_voice_for_player(long player_index);
    virtual void update();
    virtual long get_current_item_count_internal();
    virtual void get_column_names(string_id *const columns, long *count);
    virtual bool get_integer_value(long index, long column, long *value);
    virtual bool get_text_value(long index, long column, c_static_wchar_string<1024> *string);
    virtual bool get_player_appearance(long element_handle, s_player_appearance *appearance);
    long m_scoreboard_mode;
    s_gui_scoreboard_player_row rows[25];
    long count;
    e_controller_index m_controller_index;
    static int scoreboard_sort_proc(const void *a, const void *b);
};

static_assert(offsetof(s_gui_scoreboard_player_row, session_player_index) == 8, "scoreboard_row_session_index_offset");
static_assert(offsetof(s_gui_scoreboard_player_row, team_index) == 0xf0, "scoreboard_row_team_index_offset");

#endif
