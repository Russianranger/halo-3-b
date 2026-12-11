#ifndef SOUND_SOUND_XAUDIO_XENON_3D_VOICE_TYPES_H
#define SOUND_SOUND_XAUDIO_XENON_3D_VOICE_TYPES_H

#include <stddef.h>
#include "math/real_math_types.h"

struct s_platform_sound_voice_update_definition
{
    long listener;
    unsigned long flags;
    real_point3d position;
    real_vector3d velocity;
    real_vector3d forward;
    real_vector3d up;
    float reverb_lpf;
    float direct_lpf;
    float gain;
    float direct_rate;
    float reverb_rate;
};

struct s_sound_transmission_transform
{
    float silence_distance;
    float attack_distance;
    float minimum_distance;
    float maximum_distance;
};

struct s_xaudio_speaker_cross_mix
{
    float direct;
    float cross;
};

static_assert(sizeof(s_platform_sound_voice_update_definition) == 0x4c, "platform_sound_voice_update_size");
static_assert(offsetof(s_platform_sound_voice_update_definition, flags) == 0x4,
              "platform_sound_voice_update_flags_offset");
static_assert(offsetof(s_platform_sound_voice_update_definition, position) == 0x8,
              "platform_sound_voice_update_position_offset");
static_assert(offsetof(s_platform_sound_voice_update_definition, reverb_lpf) == 0x38,
              "platform_sound_voice_update_reverb_lpf_offset");
static_assert(offsetof(s_platform_sound_voice_update_definition, gain) == 0x40,
              "platform_sound_voice_update_gain_offset");
static_assert(offsetof(s_platform_sound_voice_update_definition, direct_rate) == 0x44,
              "platform_sound_voice_update_direct_rate_offset");
static_assert(offsetof(s_platform_sound_voice_update_definition, reverb_rate) == 0x48,
              "platform_sound_voice_update_reverb_rate_offset");
static_assert(sizeof(s_sound_transmission_transform) == 16, "sound_transmission_transform_size");
static_assert(sizeof(s_xaudio_speaker_cross_mix) == 8, "xaudio_speaker_cross_mix_size");

#endif // SOUND_SOUND_XAUDIO_XENON_3D_VOICE_TYPES_H
