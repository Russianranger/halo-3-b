#ifndef AI_OBJECTIVE_DEFINITIONS_H
#define AI_OBJECTIVE_DEFINITIONS_H

#include "tag_files/tag_types.h"
#include <stddef.h>

struct squads_area_zone_set_entry
{
    short type;
    short flags;
    short firing_positions;
    short zone_index;
    short area_index;
};

static_assert(sizeof(squads_area_zone_set_entry) == 0xa, "task_area_entry_size");
static_assert(offsetof(squads_area_zone_set_entry, zone_index) == 0x6, "task_area_zone_offset");
static_assert(offsetof(squads_area_zone_set_entry, area_index) == 0x8, "task_area_index_offset");

// Scenario objective/tag task layouts shared by objectives.cpp and actors.cpp.
struct s_task
{
    union
    {
        unsigned short flags;
        short signed_flags;
    };
    short vehicle_inhibit_flags;
    short inhibit_difficulty;
    short movement;
    union
    {
        unsigned short type;
        short follow_mode;
        short signed_type;
    };
    short follow_area_index;
    float distance;
    char entry_script[32];
    char command_script[32];
    char exhaustion_script[32];
    short script_index;
    short command_script_index;
    short exhaust_script_index;
    short group_squad_index;
    short dialogue;
    unsigned short runtime_flags;
    s_tag_block pureform_distributions;
    long name;
    short priority;
    short first_child_index;
    short next_sibling_index;
    short parent_index;
    s_tag_block activation_script;
    short activation_script_index;
    short maximum_body_count;
    short filter_flags;
    short filter;
    short minimum_squad_count;
    short capacity;
    short maximum_squad_count;
    short style_index;
    float minimum_strength;
    s_tag_block areas;
    s_tag_block points;
};

struct s_objective
{
    long name;
    short zone_index;
    short first_task_index;
    s_tag_block tasks;
};

static_assert(offsetof(s_task, follow_area_index) == 0xa, "task_follow_area_index_offset");
static_assert(sizeof(s_objective) == 20, "objective_definition_size");
static_assert(sizeof(s_task) == 204, "task_definition_size");
static_assert(offsetof(s_task, command_script_index) == 0x72, "task_definition_command_script_offset");
static_assert(offsetof(s_task, entry_script) == 0x10, "task_entry_script_offset");
static_assert(offsetof(s_task, command_script) == 0x30, "task_command_script_offset");
static_assert(offsetof(s_task, exhaustion_script) == 0x50, "task_exhaustion_script_offset");
static_assert(offsetof(s_task, runtime_flags) == 0x7a, "task_runtime_flags_offset");
static_assert(offsetof(s_task, pureform_distributions) == 0x7c, "task_distribution_definition_offset");
static_assert(offsetof(s_task, activation_script) == 0x94, "task_activation_script_offset");
static_assert(offsetof(s_objective, zone_index) == 4, "objective_zone_index_offset");

#endif // AI_OBJECTIVE_DEFINITIONS_H
