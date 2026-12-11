#ifndef MATH_REAL_MATH_INTERPOLATE_H
#define MATH_REAL_MATH_INTERPOLATE_H

#include "math/real_math_types.h"

template <class t_point>
void real_math_interpolate_points(const t_point *a, const t_point *b, float fraction, t_point *__restrict result);
#ifndef REAL_MATH_DEFINING_TU
extern template void real_math_interpolate_points<real_point3d>(const real_point3d *, const real_point3d *, float,
                                                                real_point3d *__restrict);
#endif

#endif // MATH_REAL_MATH_INTERPOLATE_H
