#ifndef PHYSICS_HAVOK_SHAPES_MATH_QUERIES_H
#define PHYSICS_HAVOK_SHAPES_MATH_QUERIES_H

#include "math/real_math_types.h"

real_rectangle3d *real_rectangle3d_enclose_point(real_rectangle3d *rectangle, const real_point3d *point);

__declspec(noalias) float vector_intersect_plane3d(const real_point3d *point, const real_vector3d *vector,
                                                   const real_plane3d *plane);
__declspec(noalias) bool convex_hull2d_test_point(short count, const real_point2d *points, const real_point2d *point,
                                                  float epsilon);

#endif // PHYSICS_HAVOK_SHAPES_MATH_QUERIES_H
