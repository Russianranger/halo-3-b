#ifndef RASTERIZER_RASTERIZER_VIEWPORT_STATE_H
#define RASTERIZER_RASTERIZER_VIEWPORT_STATE_H

#include "math/real_math_types.h"
#include <stddef.h>

// The last scissor and viewport rectangles saved by rasterizer_main.cpp.
struct s_rasterizer_last_rectangles
{
    rectangle2d scissor;
    rectangle2d viewport;
};

static_assert(sizeof(s_rasterizer_last_rectangles) == 16, "rasterizer_last_rectangles_size");
static_assert(offsetof(s_rasterizer_last_rectangles, viewport) == 8, "rasterizer_last_viewport_offset");

extern "C" s_rasterizer_last_rectangles g_rasterizer_last_rectangles;

// On Xbox this is a separate symbol placed on g_rasterizer_last_rectangles.viewport;
// other builds name that field directly so both spellings read the same rectangle.
#define g_rasterizer_viewport_bounds (g_rasterizer_last_rectangles.viewport)

#endif // RASTERIZER_RASTERIZER_VIEWPORT_STATE_H
