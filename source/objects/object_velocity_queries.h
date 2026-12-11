#ifndef OBJECTS_OBJECT_VELOCITY_QUERIES_H
#define OBJECTS_OBJECT_VELOCITY_QUERIES_H

union real_point3d;
union real_vector3d;

bool object_get_early_mover_local_space_velocity(long, const real_point3d *, real_vector3d *, real_vector3d *, bool,
                                                 bool);
__declspec(noalias) void object_get_velocities(long, real_vector3d *, real_vector3d *);

#endif // OBJECTS_OBJECT_VELOCITY_QUERIES_H
