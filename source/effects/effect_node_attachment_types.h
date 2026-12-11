#ifndef EFFECTS_EFFECT_NODE_ATTACHMENT_TYPES_H
#define EFFECTS_EFFECT_NODE_ATTACHMENT_TYPES_H

#include <stddef.h>
#include "math/real_math_types.h"

struct effects_node_attachment
{
    short identifier;
    unsigned char type;
    long definition_index;
    float age;
    real_point3d world_point;
    long object_index;
    short node_index;
    real_point3d local_point;
};

static_assert(sizeof(effects_node_attachment) == 0x2c, "effect_node_attachment_size");
static_assert(offsetof(effects_node_attachment, object_index) == 0x18, "effect_node_attachment_object_offset");
static_assert(offsetof(effects_node_attachment, local_point) == 0x20, "effect_node_attachment_local_offset");

#endif
