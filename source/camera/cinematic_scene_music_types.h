#ifndef CAMERA_CINEMATIC_SCENE_MUSIC_TYPES_H
#define CAMERA_CINEMATIC_SCENE_MUSIC_TYPES_H

#include <stddef.h>
#include "tag_files/tag_types.h"

struct s_cinematic_scene_music
{
    unsigned long flags;
    s_tag_reference sound;
    long frame;
};
static_assert(sizeof(s_cinematic_scene_music) == 0x18, "cinematic_scene_music_size");
static_assert(offsetof(s_cinematic_scene_music, sound) + offsetof(s_tag_reference, index) == 0x10,
              "cinematic_scene_music_index_offset");

#endif
