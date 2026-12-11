#ifndef RASTERIZER_RASTERIZER_VERTEX_SCREEN_TYPES_H
#define RASTERIZER_RASTERIZER_VERTEX_SCREEN_TYPES_H

struct rasterizer_vertex_screen
{
    float x;
    float y;
    float u;
    float v;
    unsigned long color;
};

static_assert(sizeof(void *) != 4 || sizeof(rasterizer_vertex_screen) == 0x14, "rasterizer_vertex_screen_size");

#endif // RASTERIZER_RASTERIZER_VERTEX_SCREEN_TYPES_H
