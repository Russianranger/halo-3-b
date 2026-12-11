#ifndef MATH_FUNCTION_DEFINITIONS_CONSTANTS_H
#define MATH_FUNCTION_DEFINITIONS_CONSTANTS_H

#include "math/real_math.h"

// The shipped image forms this address as pool base + 6652; other platforms read the same
// white from the shared color table.
#include "cseries/global_real_argb_colors.h"

inline const real_argb_color *function_get_default_white_color()
{
    return &global_real_argb_colors[_real_argb_white];
}

#endif // MATH_FUNCTION_DEFINITIONS_CONSTANTS_H
