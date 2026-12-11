#include "cutscene/recorded_animation_initialize.h"
#include "cutscene/recorded_animation_playback_v1.h"
#include "math/real_math.h"
#include "units/unit_control.h"

void apply_animation_seat(unit_control_data *control, const animation_event_v1 *event, const char **stream)
{
    control->animation_state = ((const recorded_seat_event *)event)->seat;
    *stream += 6;
}

void apply_aiming_speed(unit_control_data *control, const animation_event_v1 *event, const char **stream)
{
    control->aiming_speed = ((const recorded_aiming_speed_event *)event)->speed;
    *stream += 6;
}

void apply_control_flags(unit_control_data *control, const animation_event_v1 *event, const char **stream)
{
    control->control_flags = ((const recorded_flags_event *)event)->flags;
    *stream += 6;
}

void apply_primary_weapon_index(unit_control_data *control, const animation_event_v1 *event, const char **stream)
{
    control->weapon_set_indices[0] = ((const recorded_weapon_event *)event)->index;
    *stream += 6;
}

void apply_secondary_weapon_index(unit_control_data *control, const animation_event_v1 *event, const char **stream)
{
    control->weapon_set_indices[1] = ((const recorded_weapon_event *)event)->index;
    *stream += 6;
}

void apply_throttle(unit_control_data *control, const animation_event_v1 *event, const char **stream)
{
    const char *next = *stream;
    control->throttle.i = ((const recorded_throttle_event *)event)->throttle.i;
    control->throttle.j = ((const recorded_throttle_event *)event)->throttle.j;
    control->throttle.k = 0.0f;
    *stream = next + 12;
}

void apply_facing_vector(unit_control_data *control, const animation_event_v1 *event, const char **stream)
{
    control->facing_vector = ((const recorded_vector_event *)event)->vector;
    *stream += 16;
}

void apply_aiming_vector(unit_control_data *control, const animation_event_v1 *event, const char **stream)
{
    control->aiming_vector = ((const recorded_vector_event *)event)->vector;
    *stream += 16;
}

void apply_looking_vector(unit_control_data *control, const animation_event_v1 *event, const char **stream)
{
    control->looking_vector = ((const recorded_vector_event *)event)->vector;
    *stream += 16;
}

void apply_angle_vector(unit_control_data *control, const animation_event_v1 *event, const char **stream)
{
    real_vector3d vector;
    vector3d_from_euler_angles2d(&vector, &((const recorded_angles_event *)event)->angles);
    if (((const recorded_angles_event *)event)->type != 21)
        control->facing_vector = vector;
    if (((const recorded_angles_event *)event)->type != 20)
        control->aiming_vector = vector;
    if (((const recorded_angles_event *)event)->type != 19)
        control->looking_vector = vector;
    *stream += sizeof(recorded_angles_event);
}

void apply_multi_vector(unit_control_data *control, const animation_event_v1 *event, const char **stream)
{
    if (((const recorded_vector_event *)event)->type != 14)
        control->facing_vector = ((const recorded_vector_event *)event)->vector;
    if (((const recorded_vector_event *)event)->type != 13)
        control->aiming_vector = ((const recorded_vector_event *)event)->vector;
    if (((const recorded_vector_event *)event)->type != 12)
        control->looking_vector = ((const recorded_vector_event *)event)->vector;
    *stream += sizeof(recorded_vector_event);
}

void recorded_animation_initialize_event_stream_v1(animation_playback_controller *controller,
                                                   unit_control_data *control, const char **playback_stream,
                                                   unsigned char version)
{
    recorded_animation_initialize_unit_control(control, playback_stream, version);
}

bool recorded_animation_apply_event_stream_v1(animation_playback_controller *controller, unit_control_data *control,
                                              long *ticks, const char **playback_stream)
{
    bool result = true;
    const animation_event_v1 *event = (const animation_event_v1 *)*playback_stream;
    while (*ticks >= event->ticks && event->type != 1)
    {
        if (k_recorded_animation_apply_functions_v1[event->type])
            k_recorded_animation_apply_functions_v1[event->type](control, event, playback_stream);
        else
            *playback_stream += sizeof(animation_event_v1);
        *ticks -= event->ticks;
        event = (const animation_event_v1 *)*playback_stream;
    }
    result = event->type != 1 || *ticks != event->ticks;
    return result;
}

extern "C"
{
    animation_event_handler_v1 k_recorded_animation_apply_functions_v1[24] = {0,
                                                                              0,
                                                                              apply_animation_seat,
                                                                              apply_aiming_speed,
                                                                              apply_control_flags,
                                                                              apply_primary_weapon_index,
                                                                              apply_throttle,
                                                                              0,
                                                                              0,
                                                                              apply_facing_vector,
                                                                              apply_aiming_vector,
                                                                              apply_looking_vector,
                                                                              apply_multi_vector,
                                                                              apply_multi_vector,
                                                                              apply_multi_vector,
                                                                              apply_multi_vector,
                                                                              apply_secondary_weapon_index,
                                                                              apply_angle_vector,
                                                                              apply_angle_vector,
                                                                              apply_angle_vector,
                                                                              apply_angle_vector,
                                                                              apply_angle_vector,
                                                                              apply_angle_vector,
                                                                              apply_angle_vector};
}
