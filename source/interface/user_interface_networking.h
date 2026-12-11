#ifndef INTERFACE_USER_INTERFACE_NETWORKING_H
#define INTERFACE_USER_INTERFACE_NETWORKING_H

#include "tag_files/string_id_defines.h"

#include "shell/shell_types.h"
#include "interface/gui_network_session_advertisement_types.h"
#include "networking/session/network_session_class.h"

// String ids the networking UI posts alerts and dialogs by (sets 2 and 3 of the string_ids table,
// decoded from mainmenu.map; dialog names double as c_dialog_result_message dialog names).
enum e_user_interface_networking_string_id
{
    _user_interface_networking_string_alpha_sign_in_failed_no_split_screen =
        STRING_ID(gui_alert, alpha_sign_in_failed_no_split_screen),
    _user_interface_networking_string_booted_from_game = STRING_ID(gui_alert, booted_from_game),
    _user_interface_networking_string_booted_from_session = STRING_ID(gui_alert, booted_from_session),
    _user_interface_networking_string_campaign_start_failed_unknown_reason =
        STRING_ID(gui_alert, campaign_start_failed_unknown_reason),
    _user_interface_networking_string_join_failed_campaign_in_progress =
        STRING_ID(gui_alert, join_failed_campaign_in_progress),
    _user_interface_networking_string_join_failed_failed_to_find_session =
        STRING_ID(gui_alert, join_failed_failed_to_find_session),
    _user_interface_networking_string_join_failed_film_in_progress = STRING_ID(gui_alert, join_failed_film_in_progress),
    _user_interface_networking_string_join_failed_game_not_open = STRING_ID(gui_alert, join_failed_game_not_open),
    _user_interface_networking_string_join_failed_generic_error = STRING_ID(gui_alert, join_failed_generic_error),
    _user_interface_networking_string_join_failed_host_timed_out = STRING_ID(gui_alert, join_failed_host_timed_out),
    _user_interface_networking_string_join_failed_host_version_too_low =
        STRING_ID(gui_alert, join_failed_host_version_too_low),
    _user_interface_networking_string_join_failed_party_member_not_online_enabled =
        STRING_ID(gui_alert, join_failed_party_member_not_online_enabled),
    _user_interface_networking_string_join_failed_not_enough_space = STRING_ID(gui_alert, join_failed_not_enough_space),
    _user_interface_networking_string_join_failed_peer_version_too_low =
        STRING_ID(gui_alert, join_failed_peer_version_too_low),
    _user_interface_networking_string_join_failed_target_is_matchmaking =
        STRING_ID(gui_alert, join_failed_target_is_matchmaking),
    _user_interface_networking_string_join_failed_unable_to_connect_closed_nat =
        STRING_ID(gui_alert, join_failed_unable_to_connect_closed_nat),
    _user_interface_networking_string_join_failed_unable_to_connect_moderate_nat =
        STRING_ID(gui_alert, join_failed_unable_to_connect_moderate_nat),
    _user_interface_networking_string_join_failed_unable_to_connect_open_nat =
        STRING_ID(gui_alert, join_failed_unable_to_connect_open_nat),
    _user_interface_networking_string_join_failed_unable_to_connect_party_open_nat =
        STRING_ID(gui_alert, join_failed_unable_to_connect_party_strict_nat),
    _user_interface_networking_string_join_failed_unable_to_connect_party_moderate_nat =
        STRING_ID(gui_alert, join_failed_unable_to_connect_party_moderate_nat),
    _user_interface_networking_string_join_failed_unable_to_connect_party_strict_nat =
        STRING_ID(gui_alert, join_failed_unable_to_connect_party_open_nat),
    _user_interface_networking_string_no_profile_sent_to_main_menu = STRING_ID(gui_alert, no_profile_sent_to_main_menu),
    _user_interface_networking_string_file_successfully_added_to_library =
        STRING_ID(gui_alert, online_files_download_completed),
    _user_interface_networking_string_file_successfully_added_to_file_share =
        STRING_ID(gui_alert, online_files_upload_completed),
    _user_interface_networking_string_sign_in_failed_game_full = STRING_ID(gui_alert, sign_in_failed_game_full),
    _user_interface_networking_string_sign_in_failed_generic = STRING_ID(gui_alert, sign_in_failed_generic),
    _user_interface_networking_string_sign_in_game_in_campaign = STRING_ID(gui_alert, sign_in_game_in_campaign),
    _user_interface_networking_string_sign_in_game_in_matchmaking = STRING_ID(gui_alert, sign_in_game_in_matchmaking),
    _user_interface_networking_string_sign_in_game_in_theater = STRING_ID(gui_alert, sign_in_game_in_theater),
    _user_interface_networking_string_film_clip_available_in_theater =
        STRING_ID(gui_alert, toast_file_download_complete_film),
    _user_interface_networking_string_game_variant_available_in_custom_games =
        STRING_ID(gui_alert, toast_file_download_complete_game),
    _user_interface_networking_string_map_available_in_custom_games_and_forge =
        STRING_ID(gui_alert, toast_file_download_complete_map),
    _user_interface_networking_string_screenshot_available_in_screenshots =
        STRING_ID(gui_alert, toast_file_download_complete_screenshot),
    _user_interface_networking_string_film_clip_uploaded_to_file_share =
        STRING_ID(gui_alert, toast_file_upload_complete_film),
    _user_interface_networking_string_game_variant_uploaded_to_file_share =
        STRING_ID(gui_alert, toast_file_upload_complete_game),
    _user_interface_networking_string_map_uploaded_to_file_share = STRING_ID(gui_alert, toast_file_upload_complete_map),
    _user_interface_networking_string_screenshot_uploaded_to_file_share =
        STRING_ID(gui_alert, toast_file_upload_complete_screenshot),
    _user_interface_networking_string_sign_in_user_content_not_permitted =
        STRING_ID(gui_alert, sign_in_user_content_not_permitted),
    _user_interface_networking_string_join_failed_user_content_not_permitted =
        STRING_ID(gui_alert, join_failed_user_content_not_permitted),
    _user_interface_networking_string_not_signed_in_bring_up_guide =
        STRING_ID(gui_dialog, not_signed_in_bring_up_guide),
    _user_interface_networking_string_not_signed_in_bring_up_guide_or_use_temporary_account =
        STRING_ID(gui_dialog, not_signed_in_bring_up_guide_or_use_temporary_account),
    _user_interface_networking_string_confirm_the_use_of_a_temporary_account =
        STRING_ID(gui_dialog, confirm_the_use_of_a_temporary_account),
    _user_interface_networking_string_sign_in_failed_online_permissions_1_player =
        STRING_ID(gui_dialog, sign_in_failed_online_permissions_1_player),
    _user_interface_networking_string_sign_in_failed_online_permissions_2_player =
        STRING_ID(gui_dialog, sign_in_failed_online_permissions_2_player),
    _user_interface_networking_string_sign_in_failed_online_permissions_3_player =
        STRING_ID(gui_dialog, sign_in_failed_online_permissions_3_player),
    _user_interface_networking_string_sign_in_failed_online_permissions_4_player =
        STRING_ID(gui_dialog, sign_in_failed_online_permissions_4_player),
    _user_interface_networking_string_join_party_from_party_leader =
        STRING_ID(gui_dialog, join_party_from_party_leader),
    _user_interface_networking_string_join_party_from_party_member =
        STRING_ID(gui_dialog, join_party_from_party_member),
    _user_interface_networking_string_join_party_from_party_leader_in_campaign =
        STRING_ID(gui_dialog, join_party_from_party_leader_in_campaign),
    _user_interface_networking_string_join_party_from_party_member_in_campaign =
        STRING_ID(gui_dialog, join_party_from_party_member_in_campaign),
    _user_interface_networking_string_join_party_from_party_leader_in_match =
        STRING_ID(gui_dialog, join_party_from_party_leader_in_match),
    _user_interface_networking_string_join_party_from_party_member_in_match =
        STRING_ID(gui_dialog, join_party_from_party_member_in_match),
    _user_interface_networking_string_join_party_from_party_leader_in_match_lose_skill =
        STRING_ID(gui_dialog, join_party_from_party_leader_in_match_lose_skill),
    _user_interface_networking_string_join_party_from_party_member_in_match_lose_skill =
        STRING_ID(gui_dialog, join_party_from_party_member_in_match_lose_skill),
    _user_interface_networking_string_join_party_from_party_leader_in_match_lose_skill_and_xp =
        STRING_ID(gui_dialog, join_party_from_party_leader_in_match_lose_skill_and_xp),
    _user_interface_networking_string_join_party_from_party_member_in_match_lose_skill_and_xp =
        STRING_ID(gui_dialog, join_party_from_party_member_in_match_lose_skill_and_xp),
    _user_interface_networking_string_join_party_from_party_leader_in_match_lose_xp =
        STRING_ID(gui_dialog, join_party_from_party_leader_in_match_lose_xp),
    _user_interface_networking_string_join_party_from_party_member_in_match_lose_xp =
        STRING_ID(gui_dialog, join_party_from_party_member_in_match_lose_xp),
    _user_interface_networking_string_join_party_from_party_leader_in_theater =
        STRING_ID(gui_dialog, join_party_from_party_leader_in_theater),
    _user_interface_networking_string_join_party_from_party_member_in_theater =
        STRING_ID(gui_dialog, join_party_from_party_member_in_theater),
    _user_interface_networking_string_join_party_while_in_local_game =
        STRING_ID(gui_dialog, join_party_while_in_local_game),
    _user_interface_networking_string_join_party_while_in_local_campaign =
        STRING_ID(gui_dialog, join_party_while_in_local_campaign),
    _user_interface_networking_string_join_party_while_in_local_theater =
        STRING_ID(gui_dialog, join_party_while_in_local_theater),
};

class c_game_results;

bool user_interface_networking_get_closed(void);
e_gui_network_session_advertisement_mode user_interface_networking_get_session_advertisement(void);
bool user_interface_networking_build_is_compatible(long type, long version, long build);
long user_interface_networking_get_current_party_size(void);
bool user_interface_networking_set_closed(bool closed);
const c_game_results *user_interface_networking_get_final_game_results();
void user_interface_networking_join_update(void);
bool user_interface_networking_should_show_teams(void);
void user_interface_networking_start_game_when_ready_update(void);
void user_interface_network_dialogs_update();

class c_dialog_result_message;
bool user_interface_networking_handle_join_dialog_result(const c_dialog_result_message *message);

extern "C" bool user_interface_networking_is_throttled(void);
extern "C" long user_interface_networking_get_current_location(void);
extern "C" bool user_interface_networking_dialogs_handle_results(const c_dialog_result_message *message);
extern "C" bool user_interface_networking_set_session_advertisement(long advertisement);
extern "C" bool user_interface_networking_set_pre_game_state(void);
extern "C" void user_interface_initialize_coop_game_settings(int unused_context, int controller_index);
e_controller_index user_interface_networking_get_saved_game_controller(void);

struct s_transport_secure_address;
struct s_transport_secure_identifier;
struct s_transport_secure_key;

void user_interface_join_remote_session(bool from_title, e_network_session_class session_class,
                                        const s_transport_secure_identifier *session_id,
                                        const s_transport_secure_address *host_address,
                                        const s_transport_secure_key *key);

#include "networking/session/network_session_types.h"
#include "networking/session/network_session_boot_reason_types.h"
void user_interface_networking_notify_booted_from_session(e_network_session_type session_type,
                                                          e_network_session_boot_reason reason);
#endif // INTERFACE_USER_INTERFACE_NETWORKING_H
