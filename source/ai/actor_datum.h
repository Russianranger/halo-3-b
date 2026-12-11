#ifndef AI_ACTOR_DATUM_H
#define AI_ACTOR_DATUM_H

#include <stddef.h>

#include "math/real_math_types.h"
#include "objects/object_reference_types.h"
#include "ai/sector_ref.h"
#include "ai/ai_point3d.h"
#include "ai/ai_direction.h"
#include "ai/ai_actions.h"
#include "ai/actor_moving.h"
#include "ai/recent_obstacle.h"
#include "ai/interaction_target.h"
#include "ai/joint_behavior_types.h"
#include "ai/hint_ref.h"
#include "ai/firing_position_ref.h"
#include "ai/path_types.h"

// Six-byte remembered firing-position entry; actor_flush_position_indices visits four entries.
struct actor_firing_position_entry
{
    union
    {
        short ticks;
        struct
        {
            unsigned char temporary;
            char unused;
        };
    };
    firing_position_ref reference;
};

struct s_actors_unit_index
{
    long value;
};

struct actor_persistent_movement
{
    union
    {
        real_plane3d plane;
        struct
        {
            real_vector3d direction;
            float offset;
        };
    };
    union
    {
        float tolerance;
        float speed;
    };
    short ticks;
};

struct actor_dialogue_entry
{
    long index;
    long time;
};

struct s_stimulus
{
    long type;
    short time;
    short priority;
};

// Sampled body pose of an actor's unit (actor_input_sample_position fills it; actor_datum + 0x34c).
struct actor_position_data
{
    real_point3d head; // unit_get_head_position
    real_point3d body; // object_get_origin
    real_vector3d forward;
    s_location location;
    real_vector3d velocity;
};

// The danger the actor is currently reacting to (actor_datum + 0x4c4), filled by the assess_*_danger functions.
struct actor_danger_zone
{
    short danger_type;
    short state;
    bool evade;
    bool active;
    char pad6;
    bool forced;
    long object_index;
    long parent_index;
    long pref_index; // prop ref index
    float radius;
    real_point3d position;
    real_vector3d velocity;
    real_point3d projected_position;
    float distance;
    float midpoint_distance_squared;
    float extent;
    real_point3d midpoint;
    short ticks;
};

// One 28-byte step of an actor's path (actor_path + 0x40).
struct actor_path_point
{
    short frame_index; // (-1 when absolute)
    short flags;
    c_sector_ref sector;
    c_hint_ref hint;
    c_ai_point3d point;
};

// The path the actor is following (actor_datum + 0x72c).
struct actor_path
{
    bool valid;
    bool final_point; // (path_result: reaches the requested destination)
    bool failed;
    c_ai_point3d start_point;
    c_ai_point3d destination;
    real_vector3d destination_vector; // (c_path_destination::vector)
    c_sector_ref destination_sector;
    float destination_distance; // (c_path_destination distance)
    long obstacle_object_index;
    union
    {
        short result_value;
        c_flags_no_init<long, short, 8> obstacle_flags;
    };
    signed char point_count;
    signed char point_index;
    actor_path_point points[4];
};

// One candidate turn of a ground vehicle (generate_turns / rate_turn / test_turn), and the turn a directional ground
// vehicle is following (actor_datum + 0x85c).
struct turn_info
{
    bool left; // (debug_warthog_turn_info prints LEFT/RIGHT)
    bool reverse; // (debug_warthog_turn_info prints (REV))
    float angle;
    float rating;
    real_vector2d direction;
    float facing_angle;
    short index;
    float throttle;
    float previous_throttle;
    float previous_steering;
    float steering_scale;
    float steering;
    bool valid;
};

// Steering history of a nondirectional ground vehicle or a giant (actor_datum + 0x85c).
struct ground_steering_state
{
    float previous_steering;
    float previous_throttle;
    float steering;
    float throttle;
    short direct; // 1 when driving straight along the path, 0 when moving freely
};

struct actor_morph_data
{
    long last_morph_time;
    short morph_delay_ticks;
    short distance_damage_ticks;
    unsigned short distance_damage_reset_ticks;
    short current_form;
    signed char morph_locked;
    bool immediate_morph;
    bool force_morph;
    short pending_form;
    short pending_form_priority;
    short turtle_timer;
};

struct actor_situation
{
    unsigned char prop_count;
    short best_prop_class;
    long best_prop_index;
    bool close_enemy;
};

static_assert(sizeof(actor_morph_data) == 0x18, "actor_morph_data_size");
static_assert(sizeof(actor_situation) == 0xc, "actor_situation_size");
static_assert(offsetof(actor_situation, close_enemy) == 8, "actor_situation_close_enemy_offset");

// Actor state stored in the actor_data pool.
struct actor_datum
{
    short identifier; // datum salt
    struct
    { // March actor->meta
        short type;
        bool update_valid;
        bool swarm;
        signed char actively_controlled;
        bool active;
        bool squadless;
        bool force_active;
        union
        {
            unsigned char disposable;
            unsigned char spawn_flags;
        };
        bool deleted;
        bool perception_timeslice;
        float weight;
        union
        {
            long unit_index;
            s_actors_unit_index unit_index_value;
        };
        long swarm_index;
        long next_squad_actor_index;
        short team;
        bool seeking_squad;
        long original_squad_index;
        short squad_seek_ticks;
        short squad_seek_attempts;
        short outside_bsp_ticks; // (actor_general_update)
        short equipment_condition_flags; // (actor_new drop conditions)
        long squad_index;
        long starting_location_data;
        short cell_index;
        short starting_location_index;
        signed char uncovering;
        bool tracking_timeslice;
        short pathfinding_ticks_a;
        short pathfinding_ticks_b;
        long creation_time;
        long activation_ticks;
        long deactivation_ticks;
        long attach_time; // squadless_attach_actor stores game time
        long erase_time;
        short highest_status_refresh_ticks;
        short highest_state_refresh_ticks;
        union
        {
            long character_index;
            long character_definition_index;
        };
        long equipment_index; // (actor_new selects equipment)
        long first_prop_ref_index;
        float track_threshold;
        long clump_index;
        long next_clump_actor_index;
    };
    char behavior_state_data[0x200];
    short state_offsets[8];
    short layer_count;
    invitation_data invitations[4];
    long child_test_times[14]; // behavior cooldown timestamps
    short behavior_mode;
    union
    {
        short combat_status;
        short weapon_state_ticks;
    };
    long combat_status_time;
    s_stimulus stimuli[5];
    unsigned long stimulus_flags;
    bool search_allowed;
    bool search_flag;
    unsigned char search_active;
    bool blind;
    unsigned char deaf;
    union
    {
        bool use_object;
        bool combat_flag339;
    };
    bool deployed_turret;
    bool combat_active; // actor_combat_status_update latches combat status >= 7
    bool weapon_lowered;
    union
    {
        bool weapon_up;
        bool lower_weapon_blocked_a;
    }; // ai_scripting_set_weapon_up (March stb 818)
    bool avoidance_disabled;
    bool searching;
    union
    {
        bool suppress_combat;
        bool uses_clump;
    };
    bool broken;
    bool berserking;
    union
    {
        signed char cover_flags;
        // covered is the low two bits (actor_set_covered: cover_flags |= 1, &= ~2; retail 0x825308e0 rlwimi r6,r7,0,30,31);
        // the console allocates bit-fields from the most significant bit, x86 from the least.
        struct
        {
            signed char covered : 2;
            signed char rest : 6;
        };
    };
    bool pending_berserking;
    bool weapon_stowed;
    signed char danger_ticks;
    short berserk_ticks;
    short cover_index;
    actor_position_data position;
    union
    {
        bool airborne;
        bool combat_flag380;
    };
    union
    {
        bool underwater;
        bool combat_flag381;
    };
    bool variable_up;
    bool driver;
    union
    {
        bool passenger;
        bool combat_flag384;
    };
    union
    {
        bool controlling_other_unit;
        bool gun_uses_parent;
    };
    bool vehicle_style_disabled;
    bool friendly_player_in_vehicle;
    union
    {
        long root_vehicle_index;
        long vehicle_index;
    };
    short vehicle_driver_type;
    unsigned short vehicle_state;
    union
    {
        long controlled_unit_index;
        long gun_unit_index;
    };
    bool movement_3d;
    bool sector_valid;
    c_ai_point3d pathfinding_point;
    c_sector_ref pathfinding_sector;
    union
    {
        real_vector3d facing_vector;
        real_vector3d combat_direction;
    };
    real_vector3d aiming_vector;
    real_vector3d looking_vector;
    real_vector3d left_vector;
    real_vector3d up_vector;
    float inherent_scariness;
    float body_vitality;
    float shield_vitality;
    float body_damage;
    float shield_damage;
    bool player_weight_valid; // ai_dialogue caches dialogue_player_weighting here; actors clears it every update
    float player_weight; // ai_dialogue: the cached weight
    c_recent_obstacle recent_obstacles[3];
    c_interaction_target interaction_target;
    long peer_death_time;
    short ticks_since_combat;
    long last_damage_dialogue_time;
    short dialogue_type;
    actor_dialogue_entry dialogue_entries[4];
    long dialogue_object_index; // actor_handle_deleted_object_directions clears this pair
    float dialogue_object_distance;
    long postcombat_time;
    c_sector_ref dialogue_sector;
    c_ai_point3d dialogue_point;
    bool pathfinding_location_invalid; // actor_find_pathfinding_location: no valid sector (else it copies it above)
    short pending_vocalization; // actors name; ai_dialogue stores the speech item's vocalization
    short vocalization_delay_ticks; // actors name; ai_dialogue stores a random delay in ticks
    signed char
        vocalization_pitch_range; // unit_dialogue_sound_permutation.pitch_range (actors passes &0x47a to the vocalize call)
    signed char vocalization_permutation; // unit_dialogue_sound_permutation.permutation
    bool had_shield; // (actor_input_update observes shield loss)
    short throttle_ticks;
    actor_morph_data morph;
    actor_situation situation;
    union
    {
        short target_flags;
        unsigned short targeting_flags;
    };
    short prefer_target_team; // ai_scripting_prefer_target_team
    long
        scripted_target_index; // an ai_index set by script (hs_function 0x2c5da0); perception matches prop owners against it
    union
    {
        long target_prop_index;
        long combat_target_prop_index;
    };
    union
    {
        long target_marker_name;
        long targeting_marker;
    };
    union
    {
        unsigned long handle;
        long target_actor_index;
    };
    long target_object_index;
    long target_age; // ticks: perception counts it up, reset on a new target
    union
    {
        unsigned short encounter_index; // perception compares the unsigned identifier
        short target_ticks; // No target uses the signed -1 sentinel.
    };
    // perception: salience of an unowned prop when encounter_index is set; actors clears it
    union
    {
        unsigned char unowned_target_salient;
        unsigned char unowned_target_salient_raw;
    };
    actor_danger_zone danger_zone;
    short surprise_level;
    long surprise_prop_index;
    bool stunned;
    float stun_scale;
    real_vector3d stun_direction;
    long cover_friend_actor_index;
    unsigned short cover_friend_behavior;
    short cover_friend_timer;
    long danger_zone_tracking_start_time; // (March 0x534)
    long danger_zone_tracking_last_time; // (March 0x538)
    short activity_index; // March assert actor->activity.activity_index
    short activity_variant;
    short activity_parameter;
    bool activity_flag;
    long attached_vehicle_index;
    long destination_unit_index;
    float reserved_distance; // (ai_vehicles reservation score)
    short vehicle_entry_flags; // seat reservation/entry bits (actors, ai_vehicles, behavior)
    union
    {
        unsigned short destination_seat_index;
        short vehicle_seat_index;
    };
    short vehicle_desire; // Vehicle entry preference.
    short attach_timer;
    short reserved_timer;
    short exit_timer;
    short reserved_ticks;
    long exited_vehicle_index;
    short exited_seat_index;
    short detach_timer;
    short seat_reentry_timer; // ai_vehicles name; actor_stimulus sets 15 s on vehicle eviction
    short seat_attach_timer; // (actor_handle_seat_attach 10-second delay)
    long turtle_time;
    unsigned char player_visible;
    unsigned char player_visible_last;
    short charge_timer;
    short player_visibility_ticks;
    unsigned char boarding_dialogue_active; // ai_player_update_boarding_dialogue
    bool player_seen; // actor_perception_player_state_refresh latches a close player
    short boarding_dialogue_ticks;
    short boarding_dialogue_player_index;
    float nearest_object_distance;
    union
    {
        unsigned short pickup_player;
        short pickup_player_signed;
    };
    short pickup_wait_ticks;
    short pickup_state; // (ai_vehicles pickup state machine)
    float activity_scariness;
    float danger;
    bool pathfinding_type;
    long charge_deactivate_time;
    struct
    { // March actor->firing_positions
        bool firing_position_locked;
        bool flying;
        bool goal_area_valid;
        short goal_status;
        long dynamic_firing_set_index;
        long support_object_index;
        short support_index;
        short last_discarded_firing_position;
        actor_firing_position_entry firing_positions[4];
        union
        {
            int firing_position;
            firing_position_ref firing_position_reference;
        };
        c_ai_point3d current_firing_position_point;
        bool discarded_position_valid;
    };
    short look_mode;
    c_ai_direction look_direction;
    union
    {
        short aim_mode;
        short combat_look_mode;
    };
    c_ai_direction aim_direction;
    bool lower_weapon_forced;
    struct
    { // control state from flee_control on (4-byte aligned)
        bool flee_control;
        bool flee_movement; // behavior_flee_control; actor_get_movement_type selects 145
        bool force_movement_71; // actor_get_movement_type's higher-priority movement override
        bool path_aim;
        bool blind_panic_control_active;
        bool speed_override_valid; // Enables the movement speed override.
        long control_type;
        union
        {
            real_point3d control_point;
            real_vector3d control_vector;
        };
        float speed_override; // Requested movement speed.
        bool leap_requested;
        bool leap_active;
        bool jump_boosted;
        bool leap_target_valid;
        union
        {
            real_point2d leap_target;
            real_vector2d leap_direction;
        };
        float leap_speed;
        float leap_height;
        long leap_prop_index;
        float urgency_override;
        bool ignore_obstacles; // cs_ignore_obstacles (ai_atoms copies the command script's flag)
        bool destroying_obstacle;
        bool zigzag;
        bool boost_allowed;
        bool throttle_close;
        bool pose_allowed;
        bool wandering; // set only by behavior_wander_control
        bool combat_jump_allowed;
        bool crouch;
        bool moving_crouch;
        bool suppress_player_visibility;
        bool throttle_override_valid; // scripted vehicle throttle (ai_vehicles, actor_moving, vehicle movement)
        float throttle_override;
        bool lower_weapon_blocked_b;
        bool combat_flag665;
        bool suppress_burst_aiming;
        bool ready;
        union
        {
            long move_target_type;
            long fire_target_type;
        };
        union
        {
            c_ai_point3d move_target_point;
            c_ai_point3d fire_target_point;
            long fire_target_prop_index;
            long move_target_prop_index;
        };
        bool allow_unseen_target_fire;
        bool bypass;
        union
        {
            bool direction_dirty;
            bool lower_weapon_alternate;
        };
        bool lower_weapon_blocked_c;
        unsigned char secondary_control_mode;
        unsigned char secondary_control_flags;
        long secondary_control_target;
    };
    c_ai_action action;
    long flags;
    c_destination_orders destination_orders; // March actor->control.path.destination_orders
    union
    {
        short path_state;
        unsigned short combat_value724;
    }; // Signed path state.
    bool path_refresh_disabled;
    short path_refresh_failures;
    actor_path path;
    union
    {
        path_error_info path_error;
        struct
        {
            short path_result_time;
            short path_result_count;
            path_step_source failed_thresholds[3];
        };
    };
    real_point3d movement_point;
    short movement_point_ticks;
    short isolation_level; // Isolation level used by the guardian surge.
    real_vector3d throttle;
    real_vector3d steering_vector;
    union
    {
        actor_persistent_movement persistent_movement;
        struct
        {
            real_plane3d persistent_movement_plane;
            float persistent_movement_distance;
            short persistent_movement_ticks;
            short move_freeze_ticks; // ai_dialogue raises it to a tick count (behavior.cpp agrees)
        };
    };
    union
    {
        short shooting_suppression_ticks;
        short combat_ticks838;
    };
    real_vector2d jump_aim;
    float jump_horizontal_velocity;
    float jump_vertical_velocity;
    long movement_index;
    long movement_obstacle_index;
    short movement_obstacle_ticks;
    long movement_object_index;
    union
    { // 52 bytes of movement-controller state (actors clears all of it)
        struct
        {
            bool turning_in_place;
            bool holding_position;
            short movement_mode;
            union
            { // ground speed override / flying steering history
                float vehicle_speed;
                float previous_yaw;
            };
            float yaw;
            float previous_pitch;
            float pitch;
            float urgency;
            real_vector3d vehicle_throttle;
            real_vector3d previous_throttle;
        };
        turn_info vehicle_turn; // directional ground vehicles (March debug_warthog_turn_info)
        ground_steering_state ground_steering; // nondirectional ground vehicles and the giant scarab
    };
    short attention_level;
    short attention_ticks;
    c_ai_direction attention_direction;
    long attention_object_index;
    long attention_prop_index;
    long attention_actor_index;
    c_ai_direction secondary_aim_direction;
    c_ai_direction previous_aim_direction;
    long aim_object_index;
    real_vector3d forward8e0;
    real_vector3d forward8ec;
    real_vector3d forward8f8;
    union
    {
        short aim_flags;
        short zigzag_timer;
    };
    short emotion_type; // ai_dialogue sets it with the emotion of a dialogue event
    union
    {
        short weapon_flags;
        short weapon_flag908;
    };
    union
    {
        short target_state;
        short combat_aim_mode;
    }; // Signed combat aiming mode.
    union
    {
        short aim_ticks;
        short delay;
    };
    union
    {
        short aim_timer;
        short combat_ticks90e;
    };
    union
    {
        short aim_field910;
        short burst_cooldown_ticks;
    };
    union
    {
        short firing_ticks;
        short clear_line_of_fire_ticks;
    };
    short special_fire_ticks;
    union
    {
        short burst_count;
        short special_fire_situation;
    };
    union
    {
        float burst_length;
        float accuracy;
    };
    union
    {
        float aim_error;
        float firing_time;
    };
    union
    {
        long aim_target_index;
        long firing_start_time;
    };
    union
    {
        short firing_count;
        short impact_count;
    };
    union
    {
        short current_fire_target_type;
        unsigned short firing_type;
    }; // March actor->control.current_fire_target_type
    union
    {
        long current_fire_target_prop_index;
        long target_prop_ref_index;
        c_ai_point3d target_manual_point;
    };
    union
    {
        long attack_time;
        long fire_target_ticks;
    };
    short target_visibility;
    union
    {
        short attack_flags;
        short friendly_blocked_ticks;
    };
    union
    {
        long attack_object_index;
        long friendly_blocked_time;
    };
    c_ai_point3d target_point;
    float target_distance;
    union
    {
        real_vector3d attack_vector;
        real_vector3d target_aim_vector;
    };
    union
    {
        float attack_distance;
        float target_projectile_speed;
    };
    c_ai_point3d burst_target;
    real_point3d burst_target_position;
    real_vector3d burst_offset;
    real_vector3d burst_return;
    real_point3d burst_aim_point;
    float aim_field9a8;
    real_vector3d combat_aim_vector;
    float burst_aim_velocity;
    union
    {
        float damage_scale;
        float burst_aim_delay;
    }; // Scales actor damage.
    union
    {
        short grenade_timer;
        short grenade_throw_ticks;
    }; // (ai_atoms name; read as a signed short)
    union
    {
        long aim_field9c4;
        long grenade_throw_time;
    };
    union
    {
        c_ai_point3d target;
        c_ai_point3d grenade_target_point;
    };
    union
    {
        long target_unit;
        long grenade_target_type;
    };
    long grenade_target_index;
    real_vector3d grenade_velocity;
    float grenade_time;
    c_ai_point3d equipment_target;
    union
    {
        long movement_target_index;
        long last_combat_jump_time;
    };
    c_ai_point3d surge_destination;
    bool movement_target_valid;
    real_point3d movement_target;
    long output_animation_state;
    long output_weapon_index;
    real_vector2d output_animation_alignment;
    unsigned short output_aiming_speed;
    unsigned int control_flags;
    real_vector3d output_throttle;
    union
    {
        float output_primary_trigger;
        float control_trigger_primary;
    };
    union
    {
        float output_secondary_trigger;
        float control_trigger_secondary;
    };
    real_vector3d output_facing;
    real_vector3d output_aiming;
    real_vector3d output_looking;
    real_point3d output_gaze;
    long command_index;
    long command_script_index;
    short command_script_layer;
};
static_assert(offsetof(actor_datum, speed_override_valid) == 0x621, "actor_datum_off_speed_override_valid");
static_assert(offsetof(actor_datum, speed_override) == 0x634, "actor_datum_off_speed_override");
static_assert(offsetof(actor_datum, zigzag) == 0x656, "actor_datum_off_zigzag");
static_assert(offsetof(actor_datum, damage_scale) == 0x9bc, "actor_datum_off_damage_scale");
static_assert(offsetof(actor_datum, zigzag_timer) == 0x904, "actor_datum_off_zigzag_timer");
static_assert(offsetof(actor_datum, last_combat_jump_time) == 0xa00, "actor_datum_off_last_combat_jump_time");
static_assert(offsetof(actor_datum, suppress_burst_aiming) == 0x666, "actor_datum_suppress_burst_aiming_offset");
typedef actor_datum s_actor_datum;

static_assert(offsetof(actor_datum, control_vector) == 0x628, "actor_datum_off_control_vector");

static_assert(sizeof(actor_firing_position_entry) == 6, "actor_firing_position_entry_size");
static_assert(offsetof(actor_datum, firing_positions) + offsetof(actor_firing_position_entry, reference) == 0x5ba,
              "actor_datum_off_firing_positions");
static_assert(offsetof(actor_datum, look_mode) == 0x5e8, "actor_datum_off_control");
static_assert(offsetof(actor_datum, action) - offsetof(actor_datum, look_mode) == 0xa0, "actor_datum_control_span");
static_assert(offsetof(actor_datum, dialogue_object_index) == 0x454, "actor_datum_off_dialogue_object");
static_assert(offsetof(actor_datum, dialogue_object_distance) == 0x458, "actor_datum_off_dialogue_distance");
static_assert(offsetof(actor_datum, aim_field910) == 0x910, "actor_datum_off_aim_910");
static_assert(offsetof(actor_datum, aim_field9a8) == 0x9a8, "actor_datum_off_aim_9a8");
static_assert(offsetof(actor_datum, aim_field9c4) == 0x9c4, "actor_datum_off_aim_9c4");
static_assert(offsetof(actor_datum, grenade_target_index) == 0x9dc, "actor_datum_off_9dc");
static_assert(offsetof(actor_datum, output_aiming_speed) == 0xa34, "actor_datum_off_output_speed");
static_assert(offsetof(actor_datum, output_gaze) == 0xa74, "actor_datum_off_output_gaze");

static_assert(offsetof(actor_datum, combat_active) == 0x33b, "actor_datum_off_combat_active");
static_assert(offsetof(actor_datum, player_seen) == 0x583, "actor_datum_off_player_seen");

static_assert(offsetof(actor_datum, player_visible) == 0x57c, "actor_datum_off_visible");
static_assert(offsetof(actor_datum, player_visibility_ticks) == 0x580, "actor_datum_off_visibility_ticks");
static_assert(offsetof(actor_datum, nearest_object_distance) == 0x588, "actor_datum_off_nearest_object");
static_assert(offsetof(actor_datum, jump_boosted) == 0x63a, "actor_datum_off_boosted");
static_assert(offsetof(actor_datum, pose_allowed) == 0x659, "actor_datum_off_pose_allowed");
static_assert(offsetof(actor_datum, path_refresh_disabled) == 0x726, "actor_datum_off_path_disabled");
static_assert(offsetof(actor_datum, path_refresh_failures) == 0x728, "actor_datum_off_path_failures");
static_assert(offsetof(actor_datum, persistent_movement) == 0x820, "actor_datum_off_persistent");
static_assert(offsetof(actor_datum, movement_obstacle_index) == 0x850, "actor_datum_off_obstacle");
static_assert(offsetof(actor_datum, movement_obstacle_ticks) == 0x854, "actor_datum_off_obstacle_ticks");
static_assert(offsetof(actor_path_point, hint) == 8, "actor_path_point_off_hint");
static_assert(offsetof(actor_datum, jump_aim) == 0x83c, "actor_datum_off_jump_aim");
static_assert(offsetof(actor_datum, jump_horizontal_velocity) == 0x844, "actor_datum_off_jump_horizontal");
static_assert(offsetof(actor_datum, jump_vertical_velocity) == 0x848, "actor_datum_off_jump_vertical");

static_assert(sizeof(s_stimulus) == 8, "actor_datum_size_stim");
static_assert(sizeof(actor_position_data) == 0x34, "actor_datum_size_position");
static_assert(sizeof(actor_danger_zone) == 0x58, "actor_datum_size_danger_zone");
static_assert(sizeof(actor_path_point) == 0x1c, "actor_datum_size_path_point");
static_assert(sizeof(actor_path) == 0xb0, "actor_datum_size_path");
static_assert(sizeof(actor_datum) == 0xa8c, "actor_datum_size_actor");
static_assert(offsetof(actor_datum, vehicle_turn) + offsetof(turn_info, index) == 0x874,
              "actor_datum_off_vehicle_turn_index");
static_assert(offsetof(actor_datum, path_error) == 0x7dc, "actor_datum_off_path_error");
static_assert(offsetof(actor_datum, failed_thresholds) == 0x7e0, "actor_datum_off_failed_thresholds");
static_assert(offsetof(actor_datum, output_animation_alignment) == 0xa2c, "actor_datum_off_output_alignment");
static_assert(offsetof(actor_datum, command_script_layer) == 0xa88, "actor_datum_off_script_layer");
static_assert(offsetof(actor_datum, boarding_dialogue_active) == 0x582, "actor_datum_off_boarding_dialogue_active");
static_assert(offsetof(actor_datum, boarding_dialogue_ticks) == 0x584, "actor_datum_off_boarding_dialogue_ticks");
static_assert(offsetof(actor_datum, boarding_dialogue_player_index) == 0x586,
              "actor_datum_off_boarding_dialogue_player_index");
static_assert(offsetof(actor_datum, recent_obstacles) == 0x404, "actor_datum_off_recent_obstacles");
static_assert(offsetof(actor_datum, invitations) == 0x288, "actor_datum_off_invitations");
static_assert(offsetof(actor_datum, interaction_target) == 0x41c, "actor_datum_off_interaction_target");
static_assert(offsetof(actor_datum, dialogue_entries) == 0x434, "actor_datum_off_dialogue_entries");
static_assert(offsetof(actor_datum, flee_movement) == 0x61d, "actor_datum_off_flee_movement");
static_assert(offsetof(actor_datum, vehicle_throttle) == 0x874, "actor_datum_off_flying_throttle");
static_assert(offsetof(actor_datum, ignore_obstacles) == 0x654, "actor_datum_off_ignore_obstacles");
static_assert(offsetof(actor_datum, throttle_override_valid) == 0x65f, "actor_datum_off_throttle_override_valid");
static_assert(offsetof(actor_datum, throttle_override) == 0x660, "actor_datum_off_throttle_override");
static_assert(offsetof(actor_datum, vehicle_turn) == 0x85c, "actor_datum_off_vehicle_turn");
static_assert(offsetof(actor_datum, ground_steering) == 0x85c, "actor_datum_off_ground_steering");
static_assert(offsetof(actor_datum, attention_level) == 0x890, "actor_datum_off_attention_level");
static_assert(sizeof(turn_info) == 0x34, "turn_info_size");
static_assert(offsetof(turn_info, index) == 0x18, "turn_info_off_index");
static_assert(offsetof(turn_info, valid) == 0x30, "turn_info_off_valid");
static_assert(offsetof(actor_datum, previous_aim_direction) == 0x8c8, "actor_datum_off_previous_aim");
static_assert(offsetof(actor_datum, output_animation_state) == 0xa24, "actor_datum_off_output_animation");
static_assert(offsetof(actor_path, final_point) == 0x01, "actor_path_off_final_point");
static_assert(offsetof(actor_path, start_point) == 0x04, "actor_path_off_start_point");
static_assert(offsetof(actor_path, destination_vector) == 0x24, "actor_path_off_destination_vector");
static_assert(offsetof(actor_path, destination_sector) == 0x30, "actor_path_off_destination_sector");
static_assert(offsetof(actor_path, destination_distance) == 0x34, "actor_path_off_destination_distance");
static_assert(offsetof(actor_datum, outside_bsp_ticks) == 0x2c, "actor_datum_off_outside_bsp");
static_assert(offsetof(actor_datum, equipment_condition_flags) == 0x2e, "actor_datum_off_equipment_conditions");
static_assert(offsetof(actor_datum, equipment_index) == 0x60, "actor_datum_off_equipment");
static_assert(offsetof(actor_datum, child_test_times) == 0x2c8, "actor_datum_off_child_test_times");
static_assert(offsetof(actor_datum, dialogue_sector) == 0x460, "actor_datum_off_dialogue_sector");
static_assert(offsetof(actor_datum, dialogue_point) == 0x464, "actor_datum_off_dialogue_point");
static_assert(offsetof(actor_datum, had_shield) == 0x47c, "actor_datum_off_had_shield");
static_assert(offsetof(actor_datum, reserved_distance) == 0x558, "actor_datum_off_reserved_distance");
static_assert(offsetof(actor_datum, attach_timer) == 0x562, "actor_datum_off_attach_timer");
static_assert(offsetof(actor_datum, exited_vehicle_index) == 0x56c, "actor_datum_off_exited_vehicle");
static_assert(offsetof(actor_datum, detach_timer) == 0x572, "actor_datum_off_detach_timer");
static_assert(offsetof(actor_datum, seat_attach_timer) == 0x576, "actor_datum_off_seat_attach_timer");
static_assert(offsetof(actor_datum, pickup_state) == 0x590, "actor_datum_off_pickup_state");
static_assert(offsetof(actor_datum, output_throttle) == 0xa3c, "actor_datum_off_output_throttle");
static_assert(offsetof(actor_datum, output_primary_trigger) == 0xa48, "actor_datum_off_output_primary_trigger");
static_assert(offsetof(actor_datum, output_secondary_trigger) == 0xa4c, "actor_datum_off_output_secondary_trigger");
static_assert(offsetof(actor_datum, output_facing) == 0xa50, "actor_datum_off_output_facing");
static_assert(offsetof(actor_datum, output_aiming) == 0xa5c, "actor_datum_off_output_aiming");
static_assert(offsetof(actor_datum, output_looking) == 0xa68, "actor_datum_off_output_looking");
static_assert((offsetof(actor_datum, unit_index)) == 0x14, "actor_datum_offset_unit_index");
static_assert((offsetof(actor_datum, squad_index)) == 0x30, "actor_datum_offset_squad_index");
static_assert((offsetof(actor_datum, character_index)) == 0x5c, "actor_datum_offset_character_index");
static_assert((offsetof(actor_datum, behavior_state_data)) == 0x74, "actor_datum_offset_behavior_state_data");
static_assert((offsetof(actor_datum, behavior_mode)) == 0x300, "actor_datum_offset_behavior_mode");
static_assert((offsetof(actor_datum, stimuli)) == 0x308, "actor_datum_offset_stimuli");
static_assert((offsetof(actor_datum, position)) == 0x34c, "actor_datum_offset_position");
static_assert((offsetof(actor_datum, root_vehicle_index)) == 0x388, "actor_datum_offset_root_vehicle_index");
static_assert((offsetof(actor_datum, pathfinding_point)) == 0x398, "actor_datum_offset_pathfinding_point");
static_assert((offsetof(actor_datum, facing_vector)) == 0x3ac, "actor_datum_offset_facing_vector");
static_assert((offsetof(actor_datum, target_prop_index)) == 0x4ac, "actor_datum_offset_target_prop_index");
static_assert((offsetof(actor_datum, danger_zone)) == 0x4c4, "actor_datum_offset_danger_zone");
static_assert((offsetof(actor_datum, attached_vehicle_index)) == 0x550, "actor_datum_offset_attached_vehicle_index");
static_assert((offsetof(actor_datum, dynamic_firing_set_index)) == 0x5ac,
              "actor_datum_offset_dynamic_firing_set_index");
static_assert((offsetof(actor_datum, look_direction)) == 0x5ec, "actor_datum_offset_look_direction");
static_assert((offsetof(actor_datum, action)) == 0x688, "actor_datum_offset_action");
static_assert((offsetof(actor_datum, path)) == 0x72c, "actor_datum_offset_path");
static_assert((offsetof(actor_datum, isolation_level)) == 0x806, "actor_datum_offset_isolation_level");
static_assert((offsetof(actor_datum, shooting_suppression_ticks)) == 0x838,
              "actor_datum_offset_shooting_suppression_ticks");
static_assert((offsetof(actor_datum, attention_direction)) == 0x894, "actor_datum_offset_attention_direction");
static_assert((offsetof(actor_datum, control_flags)) == 0xa38, "actor_datum_offset_control_flags");
static_assert((offsetof(actor_datum, command_script_index)) == 0xa84, "actor_datum_offset_command_script_index");
static_assert((offsetof(actor_datum, scripted_target_index)) == 0x4a8, "actor_datum_offset_scripted_target_index");
static_assert((offsetof(actor_datum, target_age)) == 0x4bc, "actor_datum_offset_target_age");
static_assert((offsetof(actor_datum, activity_index)) == 0x548, "actor_datum_offset_activity_index");
static_assert((offsetof(actor_datum, destination_orders)) == 0x6bc, "actor_datum_offset_destination_orders");
static_assert((offsetof(actor_datum, path_state)) == 0x724, "actor_datum_offset_path_state");
static_assert((offsetof(actor_datum, current_fire_target_type)) == 0x926,
              "actor_datum_offset_current_fire_target_type");
static_assert((offsetof(actor_datum, player_weight)) == 0x400, "actor_datum_offset_player_weight");
static_assert((offsetof(actor_datum, pending_vocalization)) == 0x476, "actor_datum_offset_pending_vocalization");
static_assert((offsetof(actor_datum, vocalization_permutation)) == 0x47b,
              "actor_datum_offset_vocalization_permutation");
static_assert((offsetof(actor_datum, situation.close_enemy)) == 0x4a0, "actor_datum_offset_close_enemy");
static_assert((offsetof(actor_datum, last_damage_dialogue_time)) == 0x42c, "actor_datum_offset_damage_dialogue");
static_assert((offsetof(actor_datum, blind)) == 0x337, "actor_datum_offset_blind");
static_assert((offsetof(actor_datum, deaf)) == 0x338, "actor_datum_offset_deaf");
static_assert((offsetof(actor_datum, morph.last_morph_time)) == 0x480, "actor_datum_offset_last_morph");
static_assert((offsetof(actor_datum, morph.morph_delay_ticks)) == 0x484, "actor_datum_offset_morph_delay");
static_assert((offsetof(actor_datum, morph.current_form)) == 0x48a, "actor_datum_offset_current_form");
static_assert((offsetof(actor_datum, morph.morph_locked)) == 0x48c, "actor_datum_offset_morph_locked");
static_assert((offsetof(actor_datum, morph.immediate_morph)) == 0x48d, "actor_datum_offset_immediate_morph");
static_assert((offsetof(actor_datum, morph.pending_form_priority)) == 0x492,
              "actor_datum_offset_pending_form_priority");
static_assert((offsetof(actor_datum, encounter_index)) == 0x4c0, "actor_datum_offset_encounter_index");
static_assert((offsetof(actor_datum, unowned_target_salient)) == 0x4c2, "actor_datum_offset_unowned_target_salient");
static_assert((offsetof(actor_datum, seat_reentry_timer)) == 0x574, "actor_datum_offset_seat_reentry_timer");
static_assert((offsetof(actor_datum, move_freeze_ticks)) == 0x836, "actor_datum_offset_move_freeze_ticks");
static_assert((offsetof(actor_datum, emotion_type)) == 0x906, "actor_datum_offset_emotion_type");

static_assert(offsetof(actor_datum, last_discarded_firing_position) == 0x5b6, "actor_datum_off_last_discarded");
static_assert(offsetof(actor_datum, current_firing_position_point) == 0x5d4, "actor_datum_off_current_firing_point");

// Combat control layout checks.

static_assert(offsetof(actor_datum, lower_weapon_forced) == 0x618, "actor_combat_off_lower_weapon_forced");

static_assert(offsetof(actor_datum, ready) == 0x667, "actor_combat_off_ready");

static_assert(offsetof(actor_datum, special_fire_ticks) == 0x914, "actor_combat_off_special_fire_ticks");

static_assert(offsetof(actor_datum, target_manual_point) == 0x928, "actor_combat_off_target_manual_point");

static_assert(offsetof(actor_datum, burst_target) == 0x968, "actor_combat_off_burst_target");

static_assert(offsetof(actor_datum, burst_aim_velocity) == 0x9b8, "actor_combat_off_burst_aim_velocity");

static_assert(offsetof(actor_datum, grenade_velocity) == 0x9e0, "actor_combat_off_grenade_velocity");

// Member boundaries around implicit alignment gaps.
static_assert(offsetof(actor_datum, flee_control) == 0x61c, "actor_datum_flee_control_layout");
static_assert(offsetof(actor_datum, layer_count) == 0x284, "actor_datum_layer_count_layout");
static_assert(offsetof(actor_datum, berserk_ticks) == 0x348, "actor_datum_berserk_ticks_layout");
static_assert(offsetof(actor_datum, ticks_since_combat) == 0x428, "actor_datum_ticks_since_combat_layout");
static_assert(offsetof(actor_datum, dialogue_entries) == 0x434, "actor_datum_dialogue_entries_layout");
static_assert(offsetof(actor_datum, throttle_ticks) == 0x47e, "actor_datum_throttle_ticks_layout");
static_assert(offsetof(actor_datum, situation.prop_count) == 0x498, "actor_datum_prop_count_layout");
static_assert(offsetof(actor_datum, situation.best_prop_class) == 0x49a, "actor_datum_best_prop_class_layout");
static_assert(offsetof(actor_datum, surprise_prop_index) == 0x520, "actor_datum_surprise_prop_index_layout");
static_assert(offsetof(actor_datum, stun_scale) == 0x528, "actor_datum_stun_scale_layout");
static_assert(offsetof(actor_datum, exited_vehicle_index) == 0x56c, "actor_datum_exited_vehicle_index_layout");
static_assert(offsetof(actor_datum, activity_scariness) == 0x594, "actor_datum_activity_scariness_layout");
static_assert(offsetof(actor_datum, charge_deactivate_time) == 0x5a0, "actor_datum_charge_deactivate_time_layout");
static_assert(offsetof(actor_datum, goal_status) == 0x5a8, "actor_datum_goal_status_layout");
static_assert(offsetof(actor_datum, control_type) == 0x624, "actor_datum_control_type_layout");
static_assert(offsetof(actor_datum, secondary_control_target) == 0x684, "actor_datum_secondary_control_target_layout");
static_assert(offsetof(actor_datum, grenade_throw_time) == 0x9c4, "actor_datum_grenade_throw_time_layout");
static_assert(offsetof(actor_datum, movement_target) == 0xa18, "actor_datum_movement_target_layout");
static_assert(offsetof(actor_path, start_point) == 4, "actor_path_start_point_layout");
static_assert(offsetof(actor_danger_zone, ticks) == 0x54, "actor_danger_zone_ticks_layout");

#endif // AI_ACTOR_DATUM_H
