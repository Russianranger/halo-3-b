#ifndef OBJECTS_OBJECT_FUNCTION_DEFINITIONS_H
#define OBJECTS_OBJECT_FUNCTION_DEFINITIONS_H

#include <stddef.h>
#include "math/function_definitions.h"
#include "math/function_definition_types.h"

struct s_object_function_definition
{
    unsigned long flags;
    long scripting_name;
    long import_name;
    long turn_off_with;
    float min_value;
    c_function_definition function;
    long scale_by;
};

static_assert(sizeof(s_object_function_definition) == 0x2c, "object_function_definition_size");
static_assert(offsetof(s_object_function_definition, function) == 0x14, "object_function_definition_function_offset");
static_assert(offsetof(s_object_function_definition, scale_by) == 0x28, "object_function_definition_scale_offset");

#endif // OBJECTS_OBJECT_FUNCTION_DEFINITIONS_H
