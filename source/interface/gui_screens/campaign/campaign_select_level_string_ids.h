#ifndef INTERFACE_GUI_SCREENS_CAMPAIGN_CAMPAIGN_SELECT_LEVEL_STRING_IDS_H
#define INTERFACE_GUI_SCREENS_CAMPAIGN_CAMPAIGN_SELECT_LEVEL_STRING_IDS_H

#include "tag_files/string_id_defines.h"

// String ids the campaign select level screen names its widgets, lists, columns and
// list items by; each is named after its string in the cache string table.
enum e_campaign_select_level_string_id
{
    _campaign_select_level_string_level = STRING_ID(global, level),
    _campaign_select_level_string_solo_last_played = STRING_ID(gui, solo_last_played),
    _campaign_select_level_string_coop_last_played = STRING_ID(gui, coop_last_played),
    _campaign_select_level_string_solo_easy = STRING_ID(gui, solo_easy),
    _campaign_select_level_string_solo_normal = STRING_ID(gui, solo_normal),
    _campaign_select_level_string_solo_heroic = STRING_ID(gui, solo_heroic),
    _campaign_select_level_string_solo_legendary = STRING_ID(gui, solo_legendary),
    _campaign_select_level_string_coop_easy = STRING_ID(gui, coop_easy),
    _campaign_select_level_string_coop_normal = STRING_ID(gui, coop_normal),
    _campaign_select_level_string_coop_heroic = STRING_ID(gui, coop_heroic),
    _campaign_select_level_string_coop_legendary = STRING_ID(gui, coop_legendary),
    _campaign_select_level_string_level_image = STRING_ID(gui, level_image),
    _campaign_select_level_string_level_locked = STRING_ID(gui, level_locked),
    _campaign_select_level_string_insertion_point = STRING_ID(gui, insertion_point),
    _campaign_select_level_string_insertion_point_description = STRING_ID(gui, insertion_point_description),
    _campaign_select_level_string_insertion_point_locked = STRING_ID(gui, insertion_point_locked),
    _campaign_select_level_string_insertion_point_description_locked =
        STRING_ID(gui, insertion_point_description_locked),
    _campaign_select_level_string_campaign_changing_setting_will_delete_saved_game =
        STRING_ID(gui_dialog, campaign_changing_setting_will_delete_saved_game),
};

#endif // INTERFACE_GUI_SCREENS_CAMPAIGN_CAMPAIGN_SELECT_LEVEL_STRING_IDS_H
