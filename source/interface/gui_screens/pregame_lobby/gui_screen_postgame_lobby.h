#ifndef INTERFACE_GUI_SCREENS_PREGAME_LOBBY_GUI_SCREEN_POSTGAME_LOBBY_H
#define INTERFACE_GUI_SCREENS_PREGAME_LOBBY_GUI_SCREEN_POSTGAME_LOBBY_H

#include "tag_files/string_id_defines.h"

#include "interface/user_interface_matchmaking_progress.h"

#include "cseries/cseries.h"
#include "interface/c_gui_screen_widget.h"
#include "networking/session/network_session_parameter_matchmaking_types.h"
#include "interface/user_interface_matchmaking.h"
#include "networking/logic/network_session_interface.h"
#include "networking/logic/storage/network_http_blf_simple_downloader.h"
#include "networking/logic/storage/dynamic_matchmaking_hopper_statistics_types.h"
#include "networking/logic/life_cycle/life_cycle_matchmaking_progress.h"

struct s_hopper_information;
// String ids this screen names its widgets, lists, columns, status strings and
// dialogs by; each is named after its string in the cache string table.
enum e_postgame_lobby_string_id
{
    _postgame_lobby_string_player_index = STRING_ID(gui, player_index),
    _postgame_lobby_string_status = STRING_ID(gui, status),
    _postgame_lobby_string_progress = STRING_ID(gui, progress),
    _postgame_lobby_string_timer = STRING_ID(gui, timer),
    _postgame_lobby_string_player_select = STRING_ID(gui, player_select),
    _postgame_lobby_string_party_leader = STRING_ID(gui, party_leader),
    _postgame_lobby_string_party_leader_underline = STRING_ID(gui, party_leader_underline),
    _postgame_lobby_string_hopper_name = STRING_ID(gui, hopper_name),
    _postgame_lobby_string_roster = STRING_ID(gui, roster),
    _postgame_lobby_string_tips = STRING_ID(gui, tips),
    _postgame_lobby_string_matchmaking_postgame_status_rematch_disabled =
        STRING_ID(gui, matchmaking_postgame_status_rematch_disabled),
    _postgame_lobby_string_matchmaking_postgame_status_prepare_to_deploy =
        STRING_ID(gui, matchmaking_postgame_status_prepare_to_deploy),
    _postgame_lobby_string_matchmaking_postgame_status_party_has_voted_to_join =
        STRING_ID(gui, matchmaking_postgame_status_party_has_voted_to_join),
    _postgame_lobby_string_matchmaking_postgame_status_press_x_to_join_ranked =
        STRING_ID(gui, matchmaking_postgame_status_press_x_to_join_ranked),
    _postgame_lobby_string_matchmaking_postgame_status_press_x_to_join_unranked =
        STRING_ID(gui, matchmaking_postgame_status_press_x_to_join_unranked),
    _postgame_lobby_string_matchmaking_postgame_status_party_leader_can_join =
        STRING_ID(gui, matchmaking_postgame_status_party_leader_can_join),
    _postgame_lobby_string_matchmaking_postgame_status_preparing_for_rematch =
        STRING_ID(gui, matchmaking_postgame_status_preparing_for_rematch),
    _postgame_lobby_string_matchmaking_postgame_status_preparing_for_rematch_voted =
        STRING_ID(gui, matchmaking_postgame_status_preparing_for_rematch_voted),
    _postgame_lobby_string_matchmaking_postgame_tip_ranked_team = STRING_ID(gui, matchmaking_postgame_tip_ranked_team),
    _postgame_lobby_string_matchmaking_postgame_tip_ranked_ffa = STRING_ID(gui, matchmaking_postgame_tip_ranked_ffa),
    _postgame_lobby_string_matchmaking_postgame_tip_unranked_team =
        STRING_ID(gui, matchmaking_postgame_tip_unranked_team),
    _postgame_lobby_string_matchmaking_postgame_tip_unranked_ffa =
        STRING_ID(gui, matchmaking_postgame_tip_unranked_ffa),
    _postgame_lobby_string_timer_waiting = STRING_ID(gui, timer_waiting),
    _postgame_lobby_string_timer_next_match = STRING_ID(gui, timer_next_match),
    _postgame_lobby_string_hopper_with_population = STRING_ID(gui, hopper_with_population),
    _postgame_lobby_string_preparing_for_rematch = STRING_ID(gui, preparing_for_rematch),
    _postgame_lobby_string_leave_postgame_lobby = STRING_ID(gui_dialog, leave_postgame_lobby),
    _postgame_lobby_string_post_game_leave_voted_to_party_up = STRING_ID(gui_dialog, post_game_leave_voted_to_party_up),
    _postgame_lobby_string_need_to_select_storage_device_to_save =
        STRING_ID(gui_dialog, need_to_select_storage_device_to_save),
};

class c_gui_screen_postgame_lobby : public c_gui_screen_widget
{
public:
    __forceinline c_gui_screen_postgame_lobby(long name) :
        c_gui_screen_widget(name), m_statistics_downloader(), previous_seconds(NONE), maximum_remaining(1),
        previous_requested_player_mask(0)
    {
    }
    virtual void initialize();
    virtual void post_initialize();
    virtual c_gui_list_widget *create_list_widget(const s_list_widget_block *definition);
    virtual void update(unsigned long current_milliseconds);
    virtual e_gui_location get_gui_location() const { return _gui_location_postgame_lobby; }
    virtual void initialize_datasource();
    virtual bool handle_controller_input_message(const c_controller_input_message *message);
    virtual bool handle_dialog_result(const c_dialog_result_message *message);
    virtual bool handle_list_item_chosen(const c_controller_input_message *message, long list_name,
                                         c_gui_list_item_widget *list_item, c_gui_data *data);

protected:
    virtual e_render_data_size get_render_data_size();

public:
    __forceinline const s_matchmaking_single_hopper_statistics *get_hopper_statistics() const
    {
        const s_matchmaking_single_hopper_statistics *statistics = 0;
        if (m_hopper_identifier != 0xffff && m_hopper_identifier == network_squad_session_get_hopper())
            statistics = &m_hopper_statistics;
        return statistics;
    }

private:
    void update_status(unsigned short hopper_id, s_hopper_information *hopper,
                       s_life_cycle_matchmaking_progress *progress);
    void update_timer(unsigned long current_time, unsigned short hopper_id, s_hopper_information *hopper_information,
                      s_life_cycle_matchmaking_progress *progress);

public:
    c_http_blf_simple_downloader<s_dynamic_matchmaking_hopper_statistics> m_statistics_downloader;
    s_life_cycle_matchmaking_progress m_progress;
    long previous_seconds;
    unsigned short m_hopper_identifier;
    s_matchmaking_single_hopper_statistics m_hopper_statistics;
    long maximum_remaining;
    long previous_requested_player_mask;
};

#endif
