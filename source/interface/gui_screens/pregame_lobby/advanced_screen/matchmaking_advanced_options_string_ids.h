#ifndef INTERFACE_GUI_SCREENS_PREGAME_LOBBY_ADVANCED_SCREEN_MATCHMAKING_ADVANCED_OPTIONS_STRING_IDS_H
#define INTERFACE_GUI_SCREENS_PREGAME_LOBBY_ADVANCED_SCREEN_MATCHMAKING_ADVANCED_OPTIONS_STRING_IDS_H

#include "tag_files/string_id_defines.h"

// String ids the matchmaking advanced options screen names its widgets, lists, columns and
// list items by; each is named after its string in the cache string table.
enum e_matchmaking_advanced_options_string_id
{
    _matchmaking_advanced_options_string_statistics = STRING_ID(gui, statistics),
    _matchmaking_advanced_options_string_search_preference = STRING_ID(gui, search_preference),
    _matchmaking_advanced_options_string_search_preference_none = STRING_ID(gui, search_preference_none),
    _matchmaking_advanced_options_string_search_preference_none_description =
        STRING_ID(gui, search_preference_none_description),
    _matchmaking_advanced_options_string_search_preference_skill = STRING_ID(gui, search_preference_skill),
    _matchmaking_advanced_options_string_search_preference_skill_description =
        STRING_ID(gui, search_preference_skill_description),
    _matchmaking_advanced_options_string_search_preference_connection = STRING_ID(gui, search_preference_connection),
    _matchmaking_advanced_options_string_search_preference_connection_description =
        STRING_ID(gui, search_preference_connection_description),
    _matchmaking_advanced_options_string_search_preference_language = STRING_ID(gui, search_preference_language),
    _matchmaking_advanced_options_string_search_preference_language_description =
        STRING_ID(gui, search_preference_language_description),
};

#endif // INTERFACE_GUI_SCREENS_PREGAME_LOBBY_ADVANCED_SCREEN_MATCHMAKING_ADVANCED_OPTIONS_STRING_IDS_H
