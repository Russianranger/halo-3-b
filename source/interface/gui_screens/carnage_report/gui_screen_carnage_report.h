#ifndef INTERFACE_GUI_SCREENS_CARNAGE_REPORT_GUI_SCREEN_CARNAGE_REPORT_H
#define INTERFACE_GUI_SCREENS_CARNAGE_REPORT_GUI_SCREEN_CARNAGE_REPORT_H

#include "tag_files/string_id_defines.h"

extern "C" int player_find_by_identifier(const unsigned char *identifier);
extern "C" int carnage_report_compare_teams_by_place(const void *a, const void *b);
bool parse_xml_current_page_name(void *context, wchar_t *buffer, long buffer_length);
bool parse_xml_rematch_timer(void *context, wchar_t *buffer, long buffer_length);
bool parse_xml_game_variant(void *context, wchar_t *buffer, long buffer_length);
extern "C" bool gui_screen_carnage_report_parse_map_name(void *context, wchar_t *buffer, long buffer_length);
extern "C" bool parse_xml_player_name(void *context, wchar_t *buffer, long buffer_length);
extern "C" bool parse_xml_match_outcome(void *context, wchar_t *buffer, long buffer_length);
extern "C" bool gui_screen_carnage_report_parse_campaign_difficulty(void *context, wchar_t *buffer, long buffer_length);

class c_game_results;

// Carnage report datasource column/value names (cache string table set 1).
enum e_carnage_report_string_id
{
    _carnage_report_string_timer_next_match = STRING_ID(gui, timer_next_match),
    _carnage_report_string_page_results = STRING_ID(gui, page_results),
    _carnage_report_string_page_carnage = STRING_ID(gui, page_carnage),
    _carnage_report_string_page_killbreakdown = STRING_ID(gui, page_killbreakdown),
    _carnage_report_string_page_fieldstats = STRING_ID(gui, page_fieldstats),
    _carnage_report_string_page_objectives_slayer = STRING_ID(gui, page_objectives_slayer),
    _carnage_report_string_page_objectives_ctf = STRING_ID(gui, page_objectives_ctf),
    _carnage_report_string_page_objectives_assault = STRING_ID(gui, page_objectives_assault),
    _carnage_report_string_page_objectives_vip = STRING_ID(gui, page_objectives_vip),
    _carnage_report_string_page_objectives_territories = STRING_ID(gui, page_objectives_territories),
    _carnage_report_string_page_objectives_oddball = STRING_ID(gui, page_objectives_oddball),
    _carnage_report_string_page_objectives_infection = STRING_ID(gui, page_objectives_infection),
    _carnage_report_string_page_objectives_koth = STRING_ID(gui, page_objectives_koth),
    _carnage_report_string_page_objectives_juggernaut = STRING_ID(gui, page_objectives_juggernaut),
    _carnage_report_string_results_place = STRING_ID(gui, results_place),
    _carnage_report_string_results_score = STRING_ID(gui, results_score),
    _carnage_report_string_carnage_kills = STRING_ID(gui, carnage_kills),
    _carnage_report_string_carnage_assists = STRING_ID(gui, carnage_assists),
    _carnage_report_string_carnage_deaths = STRING_ID(gui, carnage_deaths),
    _carnage_report_string_carnage_kdspread = STRING_ID(gui, carnage_kdspread),
    _carnage_report_string_killbreakdown_weapon = STRING_ID(gui, killbreakdown_weapon),
    _carnage_report_string_killbreakdown_grenade = STRING_ID(gui, killbreakdown_grenade),
    _carnage_report_string_killbreakdown_melee = STRING_ID(gui, killbreakdown_melee),
    _carnage_report_string_killbreakdown_other = STRING_ID(gui, killbreakdown_other),
    _carnage_report_string_fieldstats_headshots = STRING_ID(gui, fieldstats_headshots),
    _carnage_report_string_fieldstats_bestspree = STRING_ID(gui, fieldstats_bestspree),
    _carnage_report_string_fieldstats_averagelife = STRING_ID(gui, fieldstats_averagelife),
    _carnage_report_string_fieldstats_medals = STRING_ID(gui, fieldstats_medals),
    _carnage_report_string_objectives_1 = STRING_ID(gui, objectives_1),
    _carnage_report_string_objectives_2 = STRING_ID(gui, objectives_2),
    _carnage_report_string_objectives_3 = STRING_ID(gui, objectives_3),
    _carnage_report_string_objectives_4 = STRING_ID(gui, objectives_4),
    _carnage_report_string_page_columns = STRING_ID(gui, page_columns),
    _carnage_report_string_player_model = STRING_ID(gui, player_model),
    _carnage_report_string_campaign_results = STRING_ID(gui, campaign_results),
    _carnage_report_string_campaign_carnage = STRING_ID(gui, campaign_carnage),
    _carnage_report_string_campaign_enemies = STRING_ID(gui, campaign_enemies),
    _carnage_report_string_campaign_vehicles = STRING_ID(gui, campaign_vehicles),
    _carnage_report_string_campaign_score = STRING_ID(gui, campaign_score),
    _carnage_report_string_campaign_deaths = STRING_ID(gui, campaign_deaths),
    _carnage_report_string_campaign_betrayals = STRING_ID(gui, campaign_betrayals),
    _carnage_report_string_campaign_friendlyfire = STRING_ID(gui, campaign_friendlyfire),
    _carnage_report_string_campaign_kills = STRING_ID(gui, campaign_kills),
    _carnage_report_string_campaign_infantry = STRING_ID(gui, campaign_infantry),
    _carnage_report_string_campaign_leader = STRING_ID(gui, campaign_leader),
    _carnage_report_string_campaign_hero = STRING_ID(gui, campaign_hero),
    _carnage_report_string_campaign_specialist = STRING_ID(gui, campaign_specialist),
    _carnage_report_string_campaign_light = STRING_ID(gui, campaign_light),
    _carnage_report_string_campaign_standard = STRING_ID(gui, campaign_standard),
    _carnage_report_string_campaign_heavy = STRING_ID(gui, campaign_heavy),
    _carnage_report_string_campaign_giant = STRING_ID(gui, campaign_giant),
    _carnage_report_string_campaign_field_stats = STRING_ID(gui, campaign_field_stats),
    _carnage_report_string_campaign_medals = STRING_ID(gui, campaign_medals),
    _carnage_report_string_campaign_style = STRING_ID(gui, campaign_style),
    _carnage_report_string_campaign_kill_percent = STRING_ID(gui, campaign_kill_percent),
    _carnage_report_string_campaign_points = STRING_ID(gui, campaign_points),
    _carnage_report_string_game_summary = STRING_ID(gui, game_summary),
    _carnage_report_string_mvp = STRING_ID(gui, mvp),
    _carnage_report_string_victor = STRING_ID(gui, victor),
    _carnage_report_string_player_medal = STRING_ID(gui, player_medal),
    // Datasource, list and widget names (cache string table sets 0 and 1).
    _carnage_report_string_page = STRING_ID(gui, page),
    _carnage_report_string_teams = STRING_ID(gui, teams),
    _carnage_report_string_teams_list = STRING_ID(gui, teams_list),
    _carnage_report_string_top_medals = STRING_ID(gui, top_medals),
    _carnage_report_string_map_image = STRING_ID(gui, map_image),
    _carnage_report_string_easy = STRING_ID(global, easy),
    _carnage_report_string_normal = STRING_ID(global, normal),
    _carnage_report_string_heroic = STRING_ID(global, heroic),
    _carnage_report_string_legendary = STRING_ID(global, legendary),
    _carnage_report_string_sniper = STRING_ID(global, all),
    _carnage_report_string_colors = STRING_ID(gui, colors),
    _carnage_report_string_widget_name = STRING_ID(gui, widget_name),
    _carnage_report_string_button_key_default = STRING_ID(gui, button_key_default),
    _carnage_report_string_button_key_pgcr_user_saved_film = STRING_ID(gui, button_key_pgcr_user_saved_film),
    _carnage_report_string_film_reminder = STRING_ID(gui, film_reminder),
    _carnage_report_string_film_reminder_saved = STRING_ID(gui, film_reminder_saved),
    _carnage_report_string_difficulty_image = STRING_ID(gui, difficulty_image)
};

extern "C" const c_game_results *g_game_results_sort_results;

#include "interface/c_gui_screen_widget.h"
#include "interface/gui_data.h"

struct s_player_configuration;

class c_gui_game_results_data : public c_gui_ordered_data
{
public:
    c_gui_game_results_data() : player_count(0), players_sorted(false) {}
    virtual void update();
    virtual void get_column_names(string_id *const column_names, long *column_count);
    virtual bool get_integer_value(long element_index, long value_name, long *value);
    virtual bool get_text_value(long element_index, long value_name, c_static_wchar_string<1024> *value);
    virtual bool get_player_appearance(long element_index, s_player_appearance *appearance);
    virtual bool get_player_configuration(long element_index, s_player_configuration *configuration);

    long player_indices[16];
    long player_count;
    long sorted_player_indices[16];
    bool players_sorted;

protected:
    virtual long get_current_item_count_internal();
};

class c_gui_game_results_team_data : public c_gui_ordered_data
{
public:
    c_gui_game_results_team_data() : team_count(0) {}
    virtual void get_column_names(string_id *const column_names, long *column_count);
    virtual void update();
    virtual bool get_integer_value(long element_index, long value_name, long *value);
    virtual bool get_text_value(long element_index, long value_name, c_static_wchar_string<1024> *value);

    long team_indices[16];
    long team_count;

protected:
    virtual long get_current_item_count_internal() { return team_count; }
};

struct s_medal_record
{
    unsigned char player;
    unsigned char medal;
    short count;
};

class c_gui_top_medals_data : public c_gui_ordered_data
{
public:
    c_gui_top_medals_data() : medal_count(0) {}
    virtual bool initialize(long name);
    virtual void get_column_names(string_id *const column_names, long *column_count);
    virtual bool get_integer_value(long element_index, long value_name, long *value);
    virtual bool get_text_value(long element_index, long value_name, c_static_wchar_string<1024> *value);

    s_medal_record records[3];
    short medal_count;

protected:
    virtual long get_current_item_count_internal();
};

class c_gui_screen_carnage_report : public c_gui_screen_widget
{
public:
    c_gui_screen_carnage_report(long name);

    long current_value_name;
    long report_type;
    long player_index;

protected:
    void setup_pages(const c_game_results *results);

public:
    virtual void initialize();
    virtual void initialize_datasource();
    virtual void dispose();
    virtual void update_render_state(unsigned long current_milliseconds);

protected:
    void update_render_state_for_list(c_gui_list_widget *list);

public:
    long get_current_page_name();
    virtual bool handle_list_item_chosen(const c_controller_input_message *message, long list_name,
                                         c_gui_list_item_widget *list_item, c_gui_data *data);
    virtual bool handle_controller_input_message(const c_controller_input_message *message);
    virtual void update(unsigned long current_milliseconds);
    virtual c_gui_bitmap_widget *create_bitmap_widget(const s_runtime_bitmap_widget_definition *definition);

protected:
    virtual e_render_data_size get_render_data_size();
};

static_assert(sizeof(void *) != 4 || ((sizeof(c_gui_screen_carnage_report) == 0x1a98)),
              "c_gui_screen_carnage_report_size");

#endif // INTERFACE_GUI_SCREENS_CARNAGE_REPORT_GUI_SCREEN_CARNAGE_REPORT_H
