#ifndef INTERFACE_GUI_SCREENS_MATCHMAKING_GUI_SCREEN_MATCHMAKING_SEARCHING_STRING_IDS_H
#define INTERFACE_GUI_SCREENS_MATCHMAKING_GUI_SCREEN_MATCHMAKING_SEARCHING_STRING_IDS_H

#include "tag_files/string_id_defines.h"

// String ids the matchmaking searching screen names its widgets, lists and
// status strings by; each is named after its string in the cache string table.
enum e_matchmaking_searching_string_id
{
    _matchmaking_searching_string_title = STRING_ID(global, title),
    _matchmaking_searching_string_spinner = STRING_ID(gui, spinner),
    _matchmaking_searching_string_status = STRING_ID(gui, status),
    _matchmaking_searching_string_progress = STRING_ID(gui, progress),
    _matchmaking_searching_string_ping = STRING_ID(gui, ping),
    _matchmaking_searching_string_pong = STRING_ID(gui, pong),
    _matchmaking_searching_string_search_online = STRING_ID(gui, matchmaking_search_online),
    _matchmaking_searching_string_search_online_stats = STRING_ID(gui, matchmaking_search_online_stats),
    _matchmaking_searching_string_search_setting_up_match = STRING_ID(gui, matchmaking_search_setting_up_match),
    _matchmaking_searching_string_player_select = STRING_ID(gui, player_select),
    _matchmaking_searching_string_carnage_report = STRING_ID(gui, carnage_report),
    _matchmaking_searching_string_postgame_stats = STRING_ID(gui, postgame_stats),
    _matchmaking_searching_string_error_no_map_selected = STRING_ID(gui, players_in_game),
    _matchmaking_searching_string_party_leader = STRING_ID(gui, party_leader),
    _matchmaking_searching_string_party_leader_underline = STRING_ID(gui, party_leader_underline),
    _matchmaking_searching_string_hopper_name = STRING_ID(gui, hopper_name),
    _matchmaking_searching_string_roster = STRING_ID(gui, roster),
    _matchmaking_searching_string_tips = STRING_ID(gui, tips),
    _matchmaking_searching_string_tip_cycle_time = STRING_ID(gui, tip_cycle_time),
    _matchmaking_searching_string_search_preference = STRING_ID(gui, search_preference),
    _matchmaking_searching_string_search_preference_skill = STRING_ID(gui, search_preference_skill),
    _matchmaking_searching_string_search_preference_connection = STRING_ID(gui, search_preference_connection),
    _matchmaking_searching_string_search_preference_language = STRING_ID(gui, search_preference_language),
    _matchmaking_searching_string_roster_status_need_more = STRING_ID(gui, roster_status_need_more),
    _matchmaking_searching_string_roster_status_have_enough = STRING_ID(gui, roster_status_have_enough),
    _matchmaking_searching_string_title_searching_for_match = STRING_ID(gui, title_searching_for_match),
    _matchmaking_searching_string_title_players_found = STRING_ID(gui, title_players_found),
    _matchmaking_searching_string_title_game_setup = STRING_ID(gui, title_game_setup),
    _matchmaking_searching_string_search_stage = STRING_ID(gui, search_stage),
    _matchmaking_searching_string_status_search_stage = STRING_ID(gui, status_search_stage),
    _matchmaking_searching_string_status_search_stage_ideal = STRING_ID(gui, status_search_stage_ideal),
    _matchmaking_searching_string_status_search_stage_close_skill = STRING_ID(gui, status_search_stage_close_skill),
    _matchmaking_searching_string_status_search_stage_for_any = STRING_ID(gui, status_search_stage_for_any),
    _matchmaking_searching_string_status_search_stage_desperation = STRING_ID(gui, status_search_stage_desperation),
    _matchmaking_searching_string_status_search_stage_waiting_for_more_players =
        STRING_ID(gui, status_search_stage_waiting_for_more_players),
    _matchmaking_searching_string_status_search_stage_setting_up_match =
        STRING_ID(gui, status_search_stage_setting_up_match),
    _matchmaking_searching_string_status_searching_target_ranked_any =
        STRING_ID(gui, status_searching_target_ranked_any),
    _matchmaking_searching_string_status_searching_target_ranked_party =
        STRING_ID(gui, status_searching_target_ranked_party),
    _matchmaking_searching_string_status_searching_target_ranked_mixed =
        STRING_ID(gui, status_searching_target_ranked_mixed),
    _matchmaking_searching_string_status_searching_target_unranked_any =
        STRING_ID(gui, status_searching_target_unranked_any),
    _matchmaking_searching_string_status_searching_target_unranked_party =
        STRING_ID(gui, status_searching_target_unranked_party),
    _matchmaking_searching_string_status_assembling_summary_ranked_any =
        STRING_ID(gui, status_assembling_summary_ranked_any),
    _matchmaking_searching_string_status_assembling_summary_ranked_party =
        STRING_ID(gui, status_assembling_summary_ranked_party),
    _matchmaking_searching_string_status_assembling_summary_ranked_mixed =
        STRING_ID(gui, status_assembling_summary_ranked_mixed),
    _matchmaking_searching_string_status_assembling_summary_unranked_any =
        STRING_ID(gui, status_assembling_summary_unranked_any),
    _matchmaking_searching_string_status_assembling_summary_unranked_party =
        STRING_ID(gui, status_assembling_summary_unranked_party),
    _matchmaking_searching_string_status_setting_up_match = STRING_ID(gui, status_setting_up_match),
    _matchmaking_searching_string_hopper_with_population = STRING_ID(gui, hopper_with_population),
};

#endif // INTERFACE_GUI_SCREENS_MATCHMAKING_GUI_SCREEN_MATCHMAKING_SEARCHING_STRING_IDS_H
