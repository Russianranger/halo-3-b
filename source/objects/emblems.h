#ifndef OBJECTS_EMBLEMS_H
#define OBJECTS_EMBLEMS_H

struct emblem_info;

bool emblem_set_render_constants_for_emblem(const emblem_info *__restrict info);

union real_point2d;
struct D3DTexture;

extern "C" void emblem_draw_screen_quad(void *loading_screen, const real_point2d *position, const real_point2d *anchor,
                                        D3DTexture *texture, float scale);

#endif // OBJECTS_EMBLEMS_H
