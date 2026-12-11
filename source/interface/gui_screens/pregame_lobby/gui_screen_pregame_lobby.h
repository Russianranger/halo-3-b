#ifndef INTERFACE_GUI_SCREENS_PREGAME_LOBBY_GUI_SCREEN_PREGAME_LOBBY_H
#define INTERFACE_GUI_SCREENS_PREGAME_LOBBY_GUI_SCREEN_PREGAME_LOBBY_H

#include "tag_files/string_id_defines.h"

#include "cseries/cseries.h"
#include "interface/c_gui_screen_widget.h"
#include "game/game_types.h"
#include <stddef.h>

// Lobby status texts (string ids 0x5xxxx), back-out dialogs (0x3xxxx), and screen, widget, column,
// datasource and display-group names (0x0xxxx/0x1xxxx), named after the string table.
enum e_pregame_lobby_string_id
{
    _pregame_lobby_string_status_none = STRING_ID(game_start, status_none),
    _pregame_lobby_string_status_not_pregame = STRING_ID(game_start, status_not_pregame),
    _pregame_lobby_string_status_join_in_progress = STRING_ID(game_start, status_join_in_progress),
    _pregame_lobby_string_status_loading = STRING_ID(game_start, status_loading),
    _pregame_lobby_string_error_none = STRING_ID(game_start, error_none),
    _pregame_lobby_string_error_no_map_selected = STRING_ID(game_start, error_no_map_selected),
    _pregame_lobby_string_error_map_load_failure = STRING_ID(game_start, error_map_load_failure),
    _pregame_lobby_string_error_invalid_film_selected = STRING_ID(game_start, error_invalid_film_selected),
    _pregame_lobby_string_error_no_film_selected = STRING_ID(game_start, error_no_film_selected),
    _pregame_lobby_string_error_too_many_teams = STRING_ID(game_start, error_too_many_teams),
    _pregame_lobby_string_error_all_players_are_observers = STRING_ID(game_start, error_all_players_are_observers),
    _pregame_lobby_string_error_too_many_local_players_for_coop =
        STRING_ID(game_start, error_too_many_local_players_for_coop),
    _pregame_lobby_string_error_too_many_players_for_network_coop =
        STRING_ID(game_start, error_too_many_players_for_network_coop),
    _pregame_lobby_string_error_players_incompatible_for_network_coop =
        STRING_ID(game_start, error_players_incompatible_for_network_coop),
    _pregame_lobby_string_error_account_not_online_enabled = STRING_ID(game_start, error_account_not_online_enabled),
    _pregame_lobby_string_error_network_configuration_pending =
        STRING_ID(game_start, error_network_configuration_pending),
    _pregame_lobby_string_error_network_configuration_unavailable =
        STRING_ID(game_start, error_network_configuration_unavailable),
    _pregame_lobby_string_error_banhammer_pending = STRING_ID(game_start, error_banhammer_pending),
    _pregame_lobby_string_error_banhammer_unavailable = STRING_ID(game_start, error_banhammer_unavailable),
    _pregame_lobby_string_error_player_stats_pending = STRING_ID(game_start, error_player_stats_pending),
    _pregame_lobby_string_error_player_stats_unavailable = STRING_ID(game_start, error_player_stats_unavailable),
    _pregame_lobby_string_match_error_master_hopper_file_pending =
        STRING_ID(game_start, match_error_master_hopper_file_pending),
    _pregame_lobby_string_match_error_master_hopper_file_unavailable =
        STRING_ID(game_start, match_error_master_hopper_file_unavailable),
    _pregame_lobby_string_match_error_hopper_specific_file_pending =
        STRING_ID(game_start, match_error_hopper_specific_file_pending),
    _pregame_lobby_string_match_error_hopper_specific_file_unavailable =
        STRING_ID(game_start, match_error_hopper_specific_file_unavailable),
    _pregame_lobby_string_match_error_invalid_hopper = STRING_ID(game_start, match_error_invalid_hopper),
    _pregame_lobby_string_match_error_squad_too_large = STRING_ID(game_start, match_error_squad_too_large),
    _pregame_lobby_string_match_error_squad_too_small = STRING_ID(game_start, match_error_squad_too_small),
    _pregame_lobby_string_match_error_experience_too_low = STRING_ID(game_start, match_error_experience_too_low),
    _pregame_lobby_string_match_error_experience_too_high = STRING_ID(game_start, match_error_experience_too_high),
    _pregame_lobby_string_match_error_access_bit_not_set = STRING_ID(game_start, match_error_access_bit_not_set),
    _pregame_lobby_string_match_error_unpaid_in_paid_hopper = STRING_ID(game_start, match_error_unpaid_in_paid_hopper),
    _pregame_lobby_string_match_error_paid_in_unpaid_hopper = STRING_ID(game_start, match_error_paid_in_unpaid_hopper),
    _pregame_lobby_string_match_error_player_not_in_required_region =
        STRING_ID(game_start, match_error_player_not_in_required_region),
    _pregame_lobby_string_match_error_player_not_in_required_country_code =
        STRING_ID(game_start, match_error_player_not_in_required_country_code),
    _pregame_lobby_string_match_error_player_not_in_required_language =
        STRING_ID(game_start, match_error_player_not_in_required_language),
    _pregame_lobby_string_match_error_player_not_in_required_gamerzone =
        STRING_ID(game_start, match_error_player_not_in_required_gamerzone),
    _pregame_lobby_string_match_error_guest_player_when_not_allowed =
        STRING_ID(game_start, match_error_guest_player_when_not_allowed),
    _pregame_lobby_string_match_error_not_beta_player_in_beta_hopper =
        STRING_ID(game_start, match_error_not_beta_player_in_beta_hopper),
    _pregame_lobby_string_match_error_player_missing_content =
        STRING_ID(game_start, match_error_player_missing_content),
    _pregame_lobby_string_match_error_player_missing_files = STRING_ID(game_start, match_error_player_missing_files),
    _pregame_lobby_string_match_error_player_banned_from_matchmaking =
        STRING_ID(game_start, match_error_player_banned_from_matchmaking),
    _pregame_lobby_string_match_error_not_yet_start_time = STRING_ID(game_start, match_error_not_yet_start_time),
    _pregame_lobby_string_match_error_end_time_has_passed = STRING_ID(game_start, match_error_end_time_has_passed),
    _pregame_lobby_string_error_custom_games_are_disabled_for_alpha =
        STRING_ID(game_start, error_custom_games_are_disabled_for_alpha),
    _pregame_lobby_string_error_maximum_multiplayer_split_screen_exceeded =
        STRING_ID(game_start, error_maximum_multiplayer_split_screen_exceeded),
    _pregame_lobby_string_match_error_must_have_online_enabled_profiles_for_match =
        STRING_ID(game_start, match_error_must_have_online_enabled_profiles_for_match),
    _pregame_lobby_string_match_error_must_connect_to_live_for_match =
        STRING_ID(game_start, match_error_must_connect_to_live_for_match),
    _pregame_lobby_string_match_error_must_have_live_for_match =
        STRING_ID(game_start, match_error_must_have_live_for_match),
    _pregame_lobby_string_must_be_connected_to_live_in_live_lobby =
        STRING_ID(game_start, must_be_connected_to_live_in_live_lobby),
    _pregame_lobby_string_must_be_connected_to_live_for_alpha =
        STRING_ID(game_start, must_be_connected_to_live_for_alpha),
    _pregame_lobby_string_only_one_player_allowed_in_theater_for_alpha =
        STRING_ID(game_start, only_one_player_allowed_in_theater_for_alpha),
    _pregame_lobby_string_error_film_too_many_players = STRING_ID(game_start, error_film_too_many_players),
    _pregame_lobby_string_error_film_harddrive_required = STRING_ID(game_start, error_film_harddrive_required),
    _pregame_lobby_string_error_film_party_leader_requirement =
        STRING_ID(game_start, error_film_party_leader_requirement),
    _pregame_lobby_string_error_film_all_players_not_compatible =
        STRING_ID(game_start, error_film_all_players_not_compatible),
    _pregame_lobby_string_status_unknown = STRING_ID(game_start, status_unknown),
    _pregame_lobby_string_status_changing_settings_member = STRING_ID(game_start, status_changing_settings_member),
    _pregame_lobby_string_status_ready_leader = STRING_ID(game_start, status_ready_leader),
    _pregame_lobby_string_status_ready_member = STRING_ID(game_start, status_ready_member),
    _pregame_lobby_string_status_countdown_leader = STRING_ID(game_start, status_countdown_leader),
    _pregame_lobby_string_status_countdown_member = STRING_ID(game_start, status_countdown_member),
    _pregame_lobby_string_status_countdown_delayed = STRING_ID(game_start, status_countdown_delayed),
    _pregame_lobby_string_error_unknown = STRING_ID(game_start, error_unknown),
    _pregame_lobby_string_match_error_player_missing_required_maps =
        STRING_ID(game_start, match_error_player_missing_required_maps),
    _pregame_lobby_string_match_error_games_played_too_low = STRING_ID(game_start, match_error_games_played_too_low),
    _pregame_lobby_string_match_error_games_played_too_high = STRING_ID(game_start, match_error_games_played_too_high),
    _pregame_lobby_string_error_forge_too_many_players = STRING_ID(game_start, error_forge_too_many_players),
    _pregame_lobby_string_error_map_load_precaching = STRING_ID(game_start, error_map_load_precaching),
    _pregame_lobby_string_error_user_content_not_permitted = STRING_ID(game_start, error_user_content_not_permitted),
    _pregame_lobby_string_match_error_coop_player_missing_hdd =
        STRING_ID(game_start, match_error_coop_player_missing_hdd),
    _pregame_lobby_string_match_error_coop_player_hdd_mismatch =
        STRING_ID(game_start, match_error_coop_player_hdd_mismatch),
    _pregame_lobby_string_match_error_coop_player_language_mismatch =
        STRING_ID(game_start, match_error_coop_player_language_mismatch),
    _pregame_lobby_string_match_error_invalid_film_selected_language =
        STRING_ID(game_start, match_error_invalid_film_selected_language),
    _pregame_lobby_string_error_signedin_controller_detatched =
        STRING_ID(game_start, error_signedin_controller_detatched),
    _pregame_lobby_string_back_out_lobby_local_players_with_profile =
        STRING_ID(gui_dialog, back_out_lobby_local_players_with_profile),
    _pregame_lobby_string_back_out_lobby_local_players_no_profile =
        STRING_ID(gui_dialog, back_out_lobby_local_players_no_profile),
    _pregame_lobby_string_back_out_lobby_remote_players = STRING_ID(gui_dialog, back_out_lobby_remote_players),
    _pregame_lobby_string_need_to_select_storage_device_to_save =
        STRING_ID(gui_dialog, need_to_select_storage_device_to_save),
    _pregame_lobby_string_warn = STRING_ID(global, warn),
    _pregame_lobby_string_change_teams = STRING_ID(global, change_teams),
    _pregame_lobby_string_not_squad_leader = STRING_ID(global, not_squad_leader),
    _pregame_lobby_string_name = STRING_ID(global, name),
    _pregame_lobby_string_multiplayer = STRING_ID(global, multiplayer),
    _pregame_lobby_string_spinner = STRING_ID(gui, spinner),
    _pregame_lobby_string_target = STRING_ID(gui, target),
    _pregame_lobby_string_player_index = STRING_ID(gui, player_index),
    _pregame_lobby_string_fade = STRING_ID(gui, fade),
    _pregame_lobby_string_precaching = STRING_ID(gui, precaching),
    _pregame_lobby_string_pregame_lobby_offline = STRING_ID(gui, pregame_lobby_offline),
    _pregame_lobby_string_pregame_lobby_online = STRING_ID(gui, pregame_lobby_online),
    _pregame_lobby_string_pregame_lobby_offline_team_change = STRING_ID(gui, pregame_lobby_offline_team_change),
    _pregame_lobby_string_pregame_lobby_online_team_change = STRING_ID(gui, pregame_lobby_online_team_change),
    _pregame_lobby_string_matchmaking = STRING_ID(gui, matchmaking),
    _pregame_lobby_string_campaign = STRING_ID(gui, campaign),
    _pregame_lobby_string_mapeditor = STRING_ID(gui, mapeditor),
    _pregame_lobby_string_theater = STRING_ID(gui, theater),
    _pregame_lobby_string_pregame_switch_lobby = STRING_ID(gui, pregame_switch_lobby),
    _pregame_lobby_string_player_select = STRING_ID(gui, player_select),
    _pregame_lobby_string_carnage_report = STRING_ID(gui, carnage_report),
    _pregame_lobby_string_lobby_list = STRING_ID(gui, lobby_list),
    _pregame_lobby_string_switch_lobby = STRING_ID(gui, switch_lobby),
    _pregame_lobby_string_start_game = STRING_ID(gui, start_game),
    _pregame_lobby_string_lobby_status = STRING_ID(gui, lobby_status),
    _pregame_lobby_string_advanced_options = STRING_ID(gui, advanced_options),
    _pregame_lobby_string_postgame_stats = STRING_ID(gui, postgame_stats),
    _pregame_lobby_string_players_in_game = STRING_ID(gui, players_in_game),
    _pregame_lobby_string_players_in_game_singular = STRING_ID(gui, players_in_game_singular),
    _pregame_lobby_string_players_in_game_plural = STRING_ID(gui, players_in_game_plural),
    _pregame_lobby_string_players_in_game_singular_closed = STRING_ID(gui, players_in_game_singular_closed),
    _pregame_lobby_string_players_in_game_plural_closed = STRING_ID(gui, players_in_game_plural_closed),
    _pregame_lobby_string_team_change_delay = STRING_ID(gui, team_change_delay),
    _pregame_lobby_string_team_change_lying_time = STRING_ID(gui, team_change_lying_time),
    _pregame_lobby_string_map_image = STRING_ID(gui, map_image),
    _pregame_lobby_string_game_options = STRING_ID(gui, game_options),
    _pregame_lobby_string_network_mode = STRING_ID(gui, network_mode),
    _pregame_lobby_string_network_mode_offline = STRING_ID(gui, network_mode_offline),
    _pregame_lobby_string_network_mode_xbox_live_advertise_anyone =
        STRING_ID(gui, network_mode_xbox_live_advertise_anyone),
    _pregame_lobby_string_network_mode_xbox_live_advertise_friends =
        STRING_ID(gui, network_mode_xbox_live_advertise_friends),
    _pregame_lobby_string_network_mode_xbox_live_advertise_invite_only =
        STRING_ID(gui, network_mode_xbox_live_advertise_invite_only),
    _pregame_lobby_string_network_mode_system_link_advertise = STRING_ID(gui, network_mode_system_link_advertise),
    _pregame_lobby_string_roster = STRING_ID(gui, roster),
    _pregame_lobby_string_primary_skulls = STRING_ID(gui, primary_skulls),
    _pregame_lobby_string_primary_skull_state = STRING_ID(gui, primary_skull_state),
    _pregame_lobby_string_secondary_skulls = STRING_ID(gui, secondary_skulls),
    _pregame_lobby_string_secondary_skull_state = STRING_ID(gui, secondary_skull_state),
    _pregame_lobby_string_scoring_option = STRING_ID(gui, scoring_option),
};

class c_game_variant;
class c_gui_roster_list_widget;

// Shared lobby storage from the owning unit. March's method inventory attests
// this base, which holds the countdown and widget visibility state.
class __declspec(novtable) c_gui_screen_pregame_lobby : public c_gui_screen_widget
{
public:
    __forceinline c_gui_screen_pregame_lobby(long name) :
        c_gui_screen_widget(name), m_countdown_time(NONE), m_countdown_teams_visible(false), start_visible(false),
        options_visible(false), results_visible(false)
    {
    }
    virtual bool handle_controller_input_message(const c_controller_input_message *message);
    virtual void initialize();
    virtual void post_initialize();
    virtual void dispose();
    virtual void update(unsigned long milliseconds);
    virtual void initialize_datasource();
    virtual e_gui_location get_gui_location() const { return _gui_location_pregame_lobby; }
    virtual bool handle_list_item_chosen(const c_controller_input_message *message, long list_name,
                                         c_gui_list_item_widget *list_item_widget, c_gui_data *data);
    virtual bool handle_dialog_result(const c_dialog_result_message *dialog_result_message);
    virtual void submenu_invoked(c_gui_list_widget *submenu_widget);
    virtual c_gui_bitmap_widget *create_bitmap_widget(const s_runtime_bitmap_widget_definition *definition);
    virtual c_gui_list_widget *create_list_widget(const s_list_widget_block *definition);

protected:
    virtual e_render_data_size get_render_data_size();
    virtual bool team_switching_allowed();

public:
    virtual bool advanced_options_enabled() { return true; }
    virtual long get_lobby_header() = 0;
    virtual long get_lobby_title() = 0;
    virtual long get_start_button_name() = 0;
    virtual long get_start_status_text(bool is_leader) = 0;
    virtual long get_gui_game_mode() = 0;
    virtual void start_fade_during_countdown();
    virtual void stop_fade_during_countdown();

protected:
    const c_game_variant *get_current_variant();
    e_map_id get_current_map_id();
    void load_game_options(e_controller_index controller_index);

private:
    bool handle_back_out(e_controller_index controller_index);
    void update_widget_visiblility();
    long m_countdown_time;
    bool m_countdown_teams_visible;
    bool start_visible;
    bool options_visible;
    bool results_visible;
};

static_assert(sizeof(void *) != 4 || sizeof(c_gui_screen_pregame_lobby) == 0x1a90, "pregame_lobby_base_size");

class c_gui_screen_widget;
class c_gui_widget;

extern "C" void gui_screen_pregame_lobby_update_start_widget(c_gui_screen_widget *screen);
extern "C" void gui_screen_pregame_lobby_update_count_badge(c_gui_widget *widget, long milliseconds);
extern "C" unsigned int gui_screen_pregame_lobby_get_start_label(unsigned char alternate);
extern "C" const c_game_variant *gui_pregame_lobby_get_current_variant();
extern "C" bool parse_xml_lobby_header(void *context, wchar_t *output, long capacity);
extern "C" bool parse_xml_lobby_title(void *context, wchar_t *output, long capacity);
extern "C" bool parse_xml_lobby_network(void *context, wchar_t *output, long capacity);
bool parse_xml_lobby_party_leader(void *context, wchar_t *output, long capacity);
bool parse_xml_lobby_start_button_name(void *context, wchar_t *output, long capacity);
bool parse_xml_lobby_current_players(void *context, wchar_t *output, long capacity);
bool parse_xml_lobby_max_players(void *context, wchar_t *output, long capacity);
bool parse_xml_lobby_countdown_remaining(void *context, wchar_t *output, long capacity);
extern "C" bool parse_xml_lobby_percent_loaded(void *context, wchar_t *output, long capacity);

#endif // INTERFACE_GUI_SCREENS_PREGAME_LOBBY_GUI_SCREEN_PREGAME_LOBBY_H
