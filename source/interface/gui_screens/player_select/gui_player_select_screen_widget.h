#ifndef INTERFACE_GUI_SCREENS_PLAYER_SELECT_GUI_PLAYER_SELECT_SCREEN_WIDGET_H
#define INTERFACE_GUI_SCREENS_PLAYER_SELECT_GUI_PLAYER_SELECT_SCREEN_WIDGET_H

#include "tag_files/string_id_defines.h"

#include "cseries/cseries_unicode.h"
#include "interface/gui_data.h"
#include "interface/c_gui_screen_widget.h"
#include "game/player_configuration.h"
#include "game/player_types.h"

#include "shell/shell.h"

class c_controller_input_message;
class c_game_results;
class c_gui_list_item_widget;
class c_gui_ordered_data;
class c_gui_screen_widget;
struct s_player_identifier;
struct s_player_configuration;
class c_player_select_actions_datasource;

// String ids the player select screens name their widgets, datasource columns, actions and dialogs by.
enum e_player_select_string_id
{
    _player_select_string_masterchief = STRING_ID(global, masterchief),
    _player_select_string_dervish = STRING_ID(global, dervish),
    _player_select_string_enabled = STRING_ID(global, enabled),
    _player_select_string_mute = STRING_ID(global, mute),
    _player_select_string_unmute = STRING_ID(global, unmute),
    _player_select_string_boot_from_squad = STRING_ID(global, boot_from_squad),
    _player_select_string_abdicate_leadership = STRING_ID(global, abdicate_leadership),
    _player_select_string_difficulty = STRING_ID(global, difficulty),
    _player_select_string_name = STRING_ID(global, name),
    _player_select_string_image = STRING_ID(global, image),
    _player_select_string_count = STRING_ID(global, count),
    _player_select_string_medal_image = STRING_ID(global, medal_image),
    _player_select_string_medal_name = STRING_ID(global, medal_name),
    _player_select_string_medal_description = STRING_ID(global, medal_description),
    _player_select_string_extermination_description = STRING_ID(global, extermination_description),
    _player_select_string_perfection_description = STRING_ID(global, perfection_description),
    _player_select_string_multiple_kill_2_description = STRING_ID(global, multiple_kill_2_description),
    _player_select_string_multiple_kill_3_description = STRING_ID(global, multiple_kill_3_description),
    _player_select_string_multiple_kill_4_description = STRING_ID(global, multiple_kill_4_description),
    _player_select_string_multiple_kill_5_description = STRING_ID(global, multiple_kill_5_description),
    _player_select_string_multiple_kill_6_description = STRING_ID(global, multiple_kill_6_description),
    _player_select_string_multiple_kill_7_description = STRING_ID(global, multiple_kill_7_description),
    _player_select_string_multiple_kill_8_description = STRING_ID(global, multiple_kill_8_description),
    _player_select_string_multiple_kill_9_description = STRING_ID(global, multiple_kill_9_description),
    _player_select_string_multiple_kill_10_description = STRING_ID(global, multiple_kill_10_description),
    _player_select_string_5_kills_in_a_row_description = STRING_ID(global, 5_kills_in_a_row_description),
    _player_select_string_10_kills_in_a_row_description = STRING_ID(global, 10_kills_in_a_row_description),
    _player_select_string_15_kills_in_a_row_description = STRING_ID(global, 15_kills_in_a_row_description),
    _player_select_string_20_kills_in_a_row_description = STRING_ID(global, 20_kills_in_a_row_description),
    _player_select_string_25_kills_in_a_row_description = STRING_ID(global, 25_kills_in_a_row_description),
    _player_select_string_30_kills_in_a_row_description = STRING_ID(global, 30_kills_in_a_row_description),
    _player_select_string_sniper_kill_5_description = STRING_ID(global, sniper_kill_5_description),
    _player_select_string_sniper_kill_10_description = STRING_ID(global, sniper_kill_10_description),
    _player_select_string_shotgun_kill_5_description = STRING_ID(global, shotgun_kill_5_description),
    _player_select_string_shotgun_kill_10_description = STRING_ID(global, shotgun_kill_10_description),
    _player_select_string_collision_kill_5_description = STRING_ID(global, collision_kill_5_description),
    _player_select_string_collision_kill_10_description = STRING_ID(global, collision_kill_10_description),
    _player_select_string_sword_kill_5_description = STRING_ID(global, sword_kill_5_description),
    _player_select_string_sword_kill_10_description = STRING_ID(global, sword_kill_10_description),
    _player_select_string_juggernaut_kill_5_description = STRING_ID(global, juggernaut_kill_5_description),
    _player_select_string_juggernaut_kill_10_description = STRING_ID(global, juggernaut_kill_10_description),
    _player_select_string_zombie_kill_human_5_description = STRING_ID(global, zombie_kill_human_5_description),
    _player_select_string_zombie_kill_human_10_description = STRING_ID(global, zombie_kill_human_10_description),
    _player_select_string_human_kill_zombie_5_description = STRING_ID(global, human_kill_zombie_5_description),
    _player_select_string_human_kill_zombie_10_description = STRING_ID(global, human_kill_zombie_10_description),
    _player_select_string_human_kill_zombie_15_description = STRING_ID(global, human_kill_zombie_15_description),
    _player_select_string_koth_kill_defence_5_description = STRING_ID(global, koth_kill_defence_5_description),
    _player_select_string_shotgun_kill_sword_description = STRING_ID(global, shotgun_kill_sword_description),
    _player_select_string_vehicle_impact_kill_description = STRING_ID(global, vehicle_impact_kill_description),
    _player_select_string_vehicle_hijack_description = STRING_ID(global, vehicle_hijack_description),
    _player_select_string_aircraft_hijack_description = STRING_ID(global, aircraft_hijack_description),
    _player_select_string_deadplayer_kill_description = STRING_ID(global, deadplayer_kill_description),
    _player_select_string_player_kill_spreeplayer_description = STRING_ID(global, player_kill_spreeplayer_description),
    _player_select_string_spartanlaser_kill_description = STRING_ID(global, spartanlaser_kill_description),
    _player_select_string_stickygrenade_kill_description = STRING_ID(global, stickygrenade_kill_description),
    _player_select_string_sniper_kill_description = STRING_ID(global, sniper_kill_description),
    _player_select_string_bashbehind_kill_description = STRING_ID(global, bashbehind_kill_description),
    _player_select_string_bash_kill_description = STRING_ID(global, bash_kill_description),
    _player_select_string_flame_kill_description = STRING_ID(global, flame_kill_description),
    _player_select_string_driver_assist_gunner_description = STRING_ID(global, driver_assist_gunner_description),
    _player_select_string_assault_bomb_planted_description = STRING_ID(global, assault_bomb_planted_description),
    _player_select_string_assault_player_kill_carrier_description =
        STRING_ID(global, assault_player_kill_carrier_description),
    _player_select_string_vip_player_kill_vip_description = STRING_ID(global, vip_player_kill_vip_description),
    _player_select_string_juggernaut_player_kill_juggernaut_description =
        STRING_ID(global, juggernaut_player_kill_juggernaut_description),
    _player_select_string_oddball_carrier_kill_player_description =
        STRING_ID(global, oddball_carrier_kill_player_description),
    _player_select_string_ctf_flag_captured_description = STRING_ID(global, ctf_flag_captured_description),
    _player_select_string_ctf_flag_player_kill_carrier_description =
        STRING_ID(global, ctf_flag_player_kill_carrier_description),
    _player_select_string_ctf_flag_carrier_kill_player_description =
        STRING_ID(global, ctf_flag_carrier_kill_player_description),
    _player_select_string_infection_survive_description = STRING_ID(global, infection_survive_description),
    _player_select_string_unused1_description = STRING_ID(global, unused1_description),
    _player_select_string_unused2_description = STRING_ID(global, unused2_description),
    _player_select_string_unused3_description = STRING_ID(global, unused3_description),
    _player_select_string_spinner = STRING_ID(gui, spinner),
    _player_select_string_player_index = STRING_ID(gui, player_index),
    _player_select_string_gamercard = STRING_ID(gui, gamercard),
    _player_select_string_service_record = STRING_ID(gui, service_record),
    _player_select_string_player_list = STRING_ID(gui, player_list),
    _player_select_string_next_player = STRING_ID(gui, next_player),
    _player_select_string_player_select = STRING_ID(gui, player_select),
    _player_select_string_carnage_report_player_details = STRING_ID(gui, carnage_report_player_details),
    _player_select_string_scoreboard = STRING_ID(gui, scoreboard),
    _player_select_string_medals_list = STRING_ID(gui, medals_list),
    _player_select_string_implement_image = STRING_ID(gui, implement_image),
    _player_select_string_implement = STRING_ID(gui, implement),
    _player_select_string_implement_name = STRING_ID(gui, implement_name),
    _player_select_string_campaign_completion = STRING_ID(gui, campaign_completion),
    _player_select_string_campaign_completion_none = STRING_ID(gui, campaign_completion_none),
    _player_select_string_campaign_completion_partial = STRING_ID(gui, campaign_completion_partial),
    _player_select_string_campaign_completion_complete = STRING_ID(gui, campaign_completion_complete),
    _player_select_string_campaign_settings = STRING_ID(gui, campaign_settings),
    _player_select_string_base_color = STRING_ID(gui, base_color),
    _player_select_string_achievements = STRING_ID(gui, achievements),
    _player_select_string_shared_files = STRING_ID(gui, shared_files),
    _player_select_string_caption_column = STRING_ID(gui, caption_column),
    _player_select_string_value_column = STRING_ID(gui, value_column),
    _player_select_string_game_browser = STRING_ID(gui, game_browser),
    _player_select_string_roster = STRING_ID(gui, roster),
    _player_select_string_player_rank = STRING_ID(gui, player_rank),
    _player_select_string_player_grade = STRING_ID(gui, player_grade),
    _player_select_string_base_color_hilite = STRING_ID(gui, base_color_hilite),
    _player_select_string_experience = STRING_ID(gui, experience),
    _player_select_string_add_friend = STRING_ID(gui, add_friend),
    _player_select_string_submit_review = STRING_ID(gui, submit_review),
    _player_select_string_service_tag = STRING_ID(gui, service_tag),
    _player_select_string_status_assembling_summary_ranked_party =
        STRING_ID(gui, status_assembling_summary_ranked_party),
    _player_select_string_timer_next_match = STRING_ID(gui, timer_next_match),
    _player_select_string_primary_skulls = STRING_ID(gui, primary_skulls),
    _player_select_string_primary_skull_image = STRING_ID(gui, primary_skull_image),
    _player_select_string_primary_skull_state = STRING_ID(gui, primary_skull_state),
    _player_select_string_secondary_skulls = STRING_ID(gui, secondary_skulls),
    _player_select_string_secondary_skull_image = STRING_ID(gui, secondary_skull_image),
    _player_select_string_secondary_skull_state = STRING_ID(gui, secondary_skull_state),
    _player_select_string_skull_status = STRING_ID(gui, skull_status),
    _player_select_string_skull_description = STRING_ID(gui, skull_description),
    _player_select_string_skull_name = STRING_ID(gui, skull_name),
    _player_select_string_main_skull = STRING_ID(gui, main_skull),
    _player_select_string_primary_status = STRING_ID(gui, primary_status),
    _player_select_string_primary_skull_description = STRING_ID(gui, primary_skull_description),
    _player_select_string_primary_skull_name = STRING_ID(gui, primary_skull_name),
    _player_select_string_secondary_status = STRING_ID(gui, secondary_status),
    _player_select_string_secondary_skull_description = STRING_ID(gui, secondary_skull_description),
    _player_select_string_secondary_skull_name = STRING_ID(gui, secondary_skull_name),
    _player_select_string_scoring_description = STRING_ID(gui, scoring_description),
    _player_select_string_scoring_name = STRING_ID(gui, scoring_name),
    _player_select_string_scoring_option = STRING_ID(gui, scoring_option),
    _player_select_string_status_on = STRING_ID(gui, status_on),
    _player_select_string_status_off = STRING_ID(gui, status_off),
    _player_select_string_skulls_locked = STRING_ID(gui, skulls_locked),
    _player_select_string_skulls_locked_title = STRING_ID(gui, skulls_locked_title),
    _player_select_string_killed = STRING_ID(gui, killed),
    _player_select_string_killed_emblem = STRING_ID(gui, killed_emblem),
    _player_select_string_killed_image = STRING_ID(gui, killed_image),
    _player_select_string_killed_count = STRING_ID(gui, killed_count),
    _player_select_string_killed_most_name = STRING_ID(gui, killed_most_name),
    _player_select_string_killed_by = STRING_ID(gui, killed_by),
    _player_select_string_killed_by_emblem = STRING_ID(gui, killed_by_emblem),
    _player_select_string_killed_by_image = STRING_ID(gui, killed_by_image),
    _player_select_string_killed_by_count = STRING_ID(gui, killed_by_count),
    _player_select_string_killed_most_by_name = STRING_ID(gui, killed_most_by_name),
    _player_select_string_confirm_boot_from_squad = STRING_ID(gui_dialog, confirm_boot_from_squad),
    _player_select_string_need_to_select_storage_device_to_save =
        STRING_ID(gui_dialog, need_to_select_storage_device_to_save),
    _player_select_string_campaign_changing_setting_will_delete_saved_game =
        STRING_ID(gui_dialog, campaign_changing_setting_will_delete_saved_game),
};

class c_player_select_medals_datasource : public c_gui_ordered_data
{
public:
    c_player_select_medals_datasource() : m_cell_count(0) {}
    virtual long get_current_item_count_internal();
    virtual void get_column_names(string_id *const names, long *count);
    virtual bool get_integer_value(long index, long property, long *out_value);
    virtual bool get_string_id_value(long index, long property, long *out_value);

    struct s_medal_cell
    {
        short value_a;
        short value_b;
    };
    s_medal_cell m_cells[58];
    short m_cell_count;
};

// The skull lists the player-select screen offers; m_skull_states: 0 locked, 1 on, 2 off.
class c_player_select_primary_skulls_datasource : public c_gui_ordered_data
{
public:
    c_player_select_primary_skulls_datasource() { update(); }
    virtual void update();
    virtual void get_column_names(string_id *const names, long *count);
    virtual bool get_integer_value(long index, long property, long *out_value);
    virtual bool get_string_id_value(long index, long property, long *out_value);

protected:
    virtual long get_current_item_count_internal() { return 9; }

public:
    long m_skull_states[9];
};

class c_player_select_secondary_skulls_datasource : public c_gui_ordered_data
{
public:
    c_player_select_secondary_skulls_datasource() { update(); }
    virtual void update();
    virtual void get_column_names(string_id *const names, long *count);
    virtual bool get_integer_value(long index, long property, long *out_value);
    virtual bool get_string_id_value(long index, long property, long *out_value);

protected:
    virtual long get_current_item_count_internal() { return 4; }

public:
    long m_skull_states[5];
};

static_assert(sizeof(void *) != 4 || sizeof(c_player_select_primary_skulls_datasource) == 0x130,
              "player_select_primary_skulls_datasource_size");
static_assert(sizeof(void *) != 4 || sizeof(c_player_select_secondary_skulls_datasource) == 0x120,
              "player_select_secondary_skulls_datasource_size");

extern "C" void player_select_actions_datasource_rebuild(c_player_select_actions_datasource *datasource);
extern "C" void player_select_actions_datasource_set_target(c_player_select_actions_datasource *datasource,
                                                            const s_player_identifier *identifier,
                                                            const s_player_configuration *configuration);
extern "C" const long k_medal_description_string_ids[58];

short player_index_from_identifier(class c_game_results const *results, struct s_player_identifier const *identifier);
bool parse_xml_target_player_implement_count(void *context, wchar_t *out, long size);
extern "C" bool parse_xml_target_player_first_player_name(void *context, wchar_t *out, long size);
bool online_user_is_friend(e_controller_index controller_index, unsigned __int64 user_id);

// Skull title and description string ids: [0] titles, [1] descriptions.
extern "C" const long k_primary_skull_string_ids[2][9];
extern "C" const long k_secondary_skull_string_ids[2][5];
extern "C" const long k_medal_name_string_ids[58];

class c_gui_player_select_screen_widget;
struct s_emblem_info;
extern "C" void player_select_update_statistics_display(c_gui_player_select_screen_widget *screen);

class c_gui_player_select_screen_widget : public c_gui_screen_widget
{
public:
    c_gui_player_select_screen_widget(long name);
    virtual void initialize();
    virtual void update(unsigned long current_milliseconds);
    virtual void update_render_state(unsigned long current_milliseconds);
    virtual void initialize_datasource();
    virtual bool handle_list_item_chosen(const c_controller_input_message *message, long list_name,
                                         c_gui_list_item_widget *list_item_widget, c_gui_data *datasource);
    virtual bool handle_controller_input_message(const c_controller_input_message *message);
    virtual bool handle_dialog_result(const c_dialog_result_message *message);
    virtual bool get_emblem_info_for_widget(c_gui_widget *widget, s_emblem_info *emblem_info);

    friend void ::player_select_update_statistics_display(c_gui_player_select_screen_widget *screen);

private:
    bool update_player_information(short player_index);
    void update_rematch_timer();

public:
    s_player_identifier m_target_player_identifier;
    s_player_identifier m_player_identifier;
    s_player_configuration m_configuration;
    bool m_valid;
    bool m_show_service_record;
    long m_implement_index;
    long m_first_player_index;
    unsigned short m_first_player_count;
    long m_second_player_index;
    unsigned short m_second_player_count;
};

static_assert(sizeof(void *) != 4 || sizeof(c_gui_player_select_screen_widget) == 7104,
              "gui_player_select_screen_widget_size");

#endif // INTERFACE_GUI_SCREENS_PLAYER_SELECT_GUI_PLAYER_SELECT_SCREEN_WIDGET_H
