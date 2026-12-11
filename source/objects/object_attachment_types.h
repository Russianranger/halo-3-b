#ifndef OBJECTS_OBJECT_ATTACHMENT_TYPES_H
#define OBJECTS_OBJECT_ATTACHMENT_TYPES_H

#include <stddef.h>

// object_datum::attached_lights is an array of type/datum pairs (objects.cpp).
struct s_object_datum_attachment
{
    signed char type;
    char alignment[3];
    long datum_index;
};

static_assert(sizeof(s_object_datum_attachment) == 8, "object_datum_attachment_size");
static_assert(offsetof(s_object_datum_attachment, datum_index) == 4, "object_datum_attachment_index_offset");

#endif
