#ifndef INCLUDE_AI_ACTOR_TYPE_GRUNT_TYPES_H
#define INCLUDE_AI_ACTOR_TYPE_GRUNT_TYPES_H

#include <stddef.h>
#include "ai/behavior.h"
#include "ai/ai_point3d.h"
#include "ai/sector_ref.h"
#include "ai/firing_position_ref.h"
#include "math/real_math_types.h"
#include "objects/cluster_reference.h"

struct s_pursuit_position
{
    unsigned short pursuit_type;
    union
    {
        unsigned short cluster_index;
        s_cluster_reference cluster_reference;
        struct
        {
            unsigned char cluster_lo, cluster_hi;
        };
    };
    c_sector_ref sector;
    c_ai_point3d aim_point;
};

static_assert(sizeof(s_pursuit_position) == 0x18, "pursuit_position_size");
static_assert(offsetof(s_pursuit_position, sector) == 4, "pursuit_position_sector_offset");
static_assert(offsetof(s_pursuit_position, aim_point) == 8, "pursuit_position_point_offset");

struct joint_invitation_iterator
{
    long actor_index;
    short index;
    short type;
    bool done;
};

struct joint_member
{
    long actor_index;
    unsigned short status;
    short desire;
    float weight;
};

struct joint_vehicle_flip_data
{
    long vehicle_index;
    short ready_count;
    short actor_count;
    real_vector3d direction;
    short position_count;
};

static_assert(sizeof(joint_vehicle_flip_data) == 0x18, "joint_vehicle_flip_size");

struct joint_state_datum
{
    union
    {
        long header;
        struct
        {
            short identifier;
            short datum_padding;
        };
    };
    union
    {
        joint_member members[10];
        joint_member participants[10];
    };
    short behavior_index;
    union
    {
        short member_count;
        short participant_count;
    };
    union
    {
        // PC port: status/phase store 0..3; bool folds status==3 into 1 under Clang !range !{0, 2}.
        unsigned char active;
        unsigned char phase;
        struct
        {
            signed char status;
            long joint_type;
            long clump_index;
            short invitation_timer;
        };
    };
    union
    {
        joint_vehicle_flip_data vehicle_flip;
        struct
        {
            long time;
            short minimum_time, maximum_time;
            long target;
            bool complete;
        } presearch;
        struct
        {
            firing_position_ref firing_position;
            long actor_index;
            unsigned short unit_type;
        } huddle;
        struct
        {
            bool initialized;
            short formation;
            long target, anchor;
        } formation_data;
        struct
        {
            union
            {
                long object_index;
                long scared_actor_index;
                long flush_object_index;
                bool complete;
                bool engage;
                struct
                {
                    bool initialized;
                    bool failed;
                    short formation;
                };
            };
            union
            {
                long leader_actor_index;
                long first_point_ref;
                long target;
                long link;
                long second_leader;
                short ready_count;
            };
            union
            {
                bool leader_scared;
                long second_point_ref;
                long last_update;
                long second_point;
            };
            struct
            {
                short timer;
                float position_time;
                union
                {
                    s_pursuit_position position;
                    unsigned short state;
                };
                float facing_time;
                real_vector3d facing;
            };
        };
    };
};

static_assert(sizeof(joint_state_datum) == 204, "joint_state_datum_size");
static_assert(offsetof(joint_state_datum, members) == 4, "joint_state_members_offset");
static_assert(offsetof(joint_state_datum, member_count) == 0x7e, "joint_state_count_offset");
static_assert(offsetof(joint_state_datum, initialized) == 0x90, "joint_state_payload_offset");

static_assert(offsetof(joint_state_datum, first_point_ref) == 0x94, "joint_state_first_point_offset");
static_assert(offsetof(joint_state_datum, second_point_ref) == 0x98, "joint_state_second_point_offset");

class c_flee_state_data : public c_behavior_state
{
public:
    firing_position_ref firing_position;
    long target;
    short elapsed_ticks;
    short scream_ticks;
    short position_exposure_ticks;
    unsigned char search_mode;
    bool needs_position;
    bool firing_position_locked;
    bool unable_to_flee;
    bool done_fleeing;
    bool target_resolved;
};

static_assert(sizeof(c_flee_state_data) == 0x38, "flee_state_size");
static_assert(offsetof(c_flee_state_data, firing_position) == 0x24, "flee_state_position_offset");
static_assert(offsetof(c_flee_state_data, target) == 0x28, "flee_state_target_offset");
static_assert(offsetof(c_flee_state_data, position_exposure_ticks) == 0x30, "flee_state_exposure_offset");
static_assert(offsetof(c_flee_state_data, target_resolved) == 0x37, "flee_state_resolved_offset");

static_assert(offsetof(joint_state_datum, timer) == 0x9c, "joint_state_timer_offset");
static_assert(offsetof(joint_state_datum, position) == 0xa4, "joint_state_position_offset");
static_assert(offsetof(joint_state_datum, facing) == 0xc0, "joint_state_facing_offset");
static_assert(offsetof(joint_member, status) == 4, "joint_member_status_offset");
static_assert(offsetof(joint_state_datum, presearch.target) == 0x98, "joint_presearch_target_offset");
static_assert(offsetof(joint_state_datum, huddle.unit_type) == 0x98, "joint_huddle_unit_type_offset");
static_assert(offsetof(joint_state_datum, formation_data.anchor) == 0x98, "joint_formation_anchor_offset");
static_assert(offsetof(joint_member, desire) == 0x6, "joint_member_desire_offset");
static_assert(offsetof(joint_member, weight) == 0x8, "joint_member_weight_offset");
static_assert(offsetof(joint_state_datum, behavior_index) == 0x7c, "joint_state_behavior_offset");
static_assert(offsetof(joint_state_datum, joint_type) == 0x84, "joint_state_joint_type_offset");
static_assert(offsetof(joint_state_datum, clump_index) == 0x88, "joint_state_clump_offset");
static_assert(offsetof(joint_state_datum, invitation_timer) == 0x8c, "joint_state_invitation_timer_offset");
static_assert(offsetof(joint_state_datum, object_index) == 0x90, "joint_state_object_offset");
static_assert(offsetof(joint_state_datum, vehicle_flip) == 0x90, "joint_vehicle_flip_payload_offset");
static_assert(offsetof(joint_state_datum, vehicle_flip.direction) == 0x98, "joint_vehicle_flip_direction_offset");
static_assert(offsetof(joint_state_datum, vehicle_flip.position_count) == 0xa4,
              "joint_vehicle_flip_position_count_offset");

#endif
