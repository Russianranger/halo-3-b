#ifndef EFFECTS_EFFECT_CREATION_NOALIAS_H
#define EFFECTS_EFFECT_CREATION_NOALIAS_H
#include "effects/effect_creation.h"
__declspec(noalias) long effect_new_from_object(c_tag_index tag_index, const s_damage_owner *damage_owner, long flags,
                                                long object_index, float scale_a, float scale_b,
                                                const real_rgb_color *color, const effect_vector_field *vector_field,
                                                long mode);
#endif
