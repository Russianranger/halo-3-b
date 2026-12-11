#ifndef CAMERA_CINEMATIC_SCENE_TYPES_H
#define CAMERA_CINEMATIC_SCENE_TYPES_H
#include <stddef.h>
#include "tag_files/tag_types.h"
#include "math/real_math_types.h"

enum e_scene_object_type
{
    _scene_object_type_unit = 0x756e6974,
};
struct s_cinematic_scene_object_attachment
{
    long parent_marker_name;
    char object_name[32];
    long child_marker_name;
    s_tag_reference attachment_type;
};
struct s_cinematic_scene_object
{
    char name[32];
    long identifier;
    long variant_name;
    s_tag_reference animation_graph;
    s_tag_reference object;
    long flags;
    long view_mask;
    unsigned long player_flags;
    s_tag_data import_override_creation_script;
    s_tag_block attachments;
};
static_assert(sizeof(s_cinematic_scene_object) == 0x74, "cinematic_scene_object_size");
static_assert(offsetof(s_cinematic_scene_object, flags) == 0x48, "cinematic_scene_object_flags_offset");
static_assert(offsetof(s_cinematic_scene_object, view_mask) == 0x4c, "cinematic_scene_object_view_mask_offset");
static_assert(offsetof(s_cinematic_scene_object, attachments) == 0x68, "cinematic_scene_object_attachments_offset");
static_assert(offsetof(s_cinematic_scene_object, animation_graph) == 0x28,
              "cinematic_scene_object_animation_graph_offset");

struct hs_cinematic_dialogue
{
    s_tag_reference sound;
    long frame;
    float scale;
    long lipsync_actor;
    long playback_label;
    long subtitle;
};
struct hs_cinematic_effect
{
    s_tag_reference effect;
    long frame;
    long marker_name;
    long marker_parent;
};
struct hs_cinematic_screen_effect
{
    s_tag_reference effect;
    long frame;
};
struct s_cinematics_group_source
{
    real_vector3d start;
    real_vector3d end;
    long frame0;
    long frame1;
    long count;
    TAG_POINTER(long) object_indices;
    TAG_POINTER(void) object_block_definition;
};
struct s_camera_frame;
struct s_cinematic_item_element
{
    s_tag_reference lighting;
    long handle;
    long value;
};
struct hs_cinematic_shot
{
    s_tag_data import_script_header;
    unsigned long flags;
    float exposure;
    float forced_exposure;
    long lighting_count;
    TAG_POINTER(s_cinematic_item_element) lighting;
    TAG_POINTER(void) lighting_block_definition;
    long group_count;
    TAG_POINTER(s_cinematics_group_source) groups;
    TAG_POINTER(void) group_block_definition;
    long dialogue_count;
    TAG_POINTER(hs_cinematic_dialogue) dialogue;
    TAG_POINTER(void) dialogue_block_definition;
    s_tag_block music;
    long effect_count;
    TAG_POINTER(hs_cinematic_effect) effects;
    TAG_POINTER(void) effect_block_definition;
    s_tag_block functions;
    long screen_effect_count;
    TAG_POINTER(hs_cinematic_screen_effect) screen_effects;
    TAG_POINTER(void) screen_effect_block_definition;
    s_tag_block import_scripts;
    s_tag_data import_script_footer;
    long duration;
    long frame_count;
    TAG_POINTER(s_camera_frame) frames;
    TAG_POINTER(void) camera_block_definition;
};
struct s_cinematic_scene
{
    long name_id;
    char name[32];
    short scene_type;
    short : 16;
    short type;
    short : 16;
    int : 32;
    int : 32;
    int : 32;
    int : 32;
    s_tag_block objects;
    s_tag_block shots;
    s_tag_block object_shots;
};
static_assert(offsetof(hs_cinematic_shot, exposure) == 0x18, "hs_cinematic_shot_exposure_offset");
static_assert(offsetof(hs_cinematic_shot, lighting) == 0x24, "hs_cinematic_shot_lighting_offset");
static_assert(offsetof(hs_cinematic_shot, frames) == 0x9c, "hs_cinematic_shot_frames_offset");
static_assert(offsetof(hs_cinematic_shot, music) == 0x44, "hs_cinematic_shot_music_offset");
static_assert(offsetof(hs_cinematic_shot, groups) == 0x30, "hs_cinematic_shot_groups_offset");
static_assert(offsetof(hs_cinematic_dialogue, frame) == 0x10, "hs_cinematic_dialogue_frame_offset");
static_assert(sizeof(hs_cinematic_dialogue) == 0x24, "hs_cinematic_dialogue_size");
static_assert(sizeof(hs_cinematic_effect) == 0x1c, "hs_cinematic_effect_size");
static_assert(sizeof(hs_cinematic_screen_effect) == 0x14, "hs_cinematic_screen_effect_size");
static_assert(sizeof(hs_cinematic_shot) == 0xa4, "hs_cinematic_shot_size");
static_assert(offsetof(hs_cinematic_shot, dialogue) == 0x3c, "hs_cinematic_shot_dialogue_offset");
static_assert(offsetof(hs_cinematic_shot, effects) == 0x54, "hs_cinematic_shot_effects_offset");
static_assert(offsetof(hs_cinematic_shot, screen_effects) == 0x6c, "hs_cinematic_shot_screen_effects_offset");
static_assert(offsetof(hs_cinematic_shot, frame_count) == 0x98, "hs_cinematic_shot_frame_count_offset");
static_assert(sizeof(s_cinematic_scene_object_attachment) == 0x38, "cinematic_attachment_size");
static_assert(offsetof(s_cinematic_scene_object_attachment, attachment_type) == 0x28,
              "cinematic_attachment_type_offset");
static_assert(offsetof(s_cinematic_scene_object, object) == 0x38, "cinematic_object_reference_offset");
static_assert(offsetof(s_cinematic_scene_object, import_override_creation_script) == 0x54,
              "cinematic_object_script_offset");
static_assert(sizeof(s_cinematics_group_source) == 0x2c, "cinematic_group_source_size");
static_assert(offsetof(hs_cinematic_shot, forced_exposure) == 0x1c, "cinematic_shot_forced_exposure_offset");
static_assert(offsetof(hs_cinematic_shot, functions) == 0x5c, "cinematic_shot_functions_offset");
static_assert(offsetof(hs_cinematic_shot, import_script_footer) == 0x80, "cinematic_shot_footer_offset");
static_assert(offsetof(s_cinematic_scene, objects) == 0x3c, "s_cinematic_scene_objects_offset");
static_assert(offsetof(s_cinematic_scene, shots) == 0x48, "s_cinematic_scene_shots_offset");
static_assert(offsetof(s_cinematic_scene, name) == 4, "s_cinematic_scene_name_offset");
static_assert(offsetof(s_cinematic_scene, object_shots) == 0x54, "s_cinematic_scene_object_shots_offset");
#endif
