#ifndef INTERFACE_GUI_ANIMATION_TRANSFORM_H
#define INTERFACE_GUI_ANIMATION_TRANSFORM_H

#include <stddef.h>
#include "math/real_math_types.h"

// Widget animation transform.
struct s_animation_transform
{
    s_animation_transform();
    unsigned long start_time;
    long screen_transition_start_time;
    long previous_control_start_time;
    long next_control_start_time;
    long indicator_start_time;
    unsigned __int64 animation_state_flags;
    real_argb_color color;
    real_point3d position;
    real_vector2d scale;
    real_point2d rotation_origin;
    float rotation_angle;
    float rotation_sine;
    float rotation_cosine;
    real_point2d rotation_pivot;
    real_point2d texture_offset;
    short bitmap_sequence_index;
    short bitmap_frame_index;
    long font;
};

static_assert(sizeof(s_animation_transform) == 0x70, "gui_anim_xform_size");
static_assert(offsetof(s_animation_transform, animation_state_flags) == 0x18, "gui_anim_xform_flags_offset");
static_assert(offsetof(s_animation_transform, rotation_sine) == 0x50, "gui_anim_xform_sine_offset");
static_assert(offsetof(s_animation_transform, rotation_cosine) == 0x54, "gui_anim_xform_cosine_offset");
static_assert(offsetof(s_animation_transform, rotation_pivot) == 0x58, "gui_anim_xform_pivot_offset");
static_assert(offsetof(s_animation_transform, texture_offset) == 0x60, "gui_anim_xform_texture_offset");
static_assert(offsetof(s_animation_transform, font) == 0x6c, "gui_anim_xform_font_offset");

#endif // INTERFACE_GUI_ANIMATION_TRANSFORM_H
