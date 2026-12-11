#ifndef MOTOR_MOVER_H
#define MOTOR_MOVER_H

bool mover_is_in_entering_state(long object_index);

void mover_move(long object_index);
void mover_delete(long object_index);

#endif // MOTOR_MOVER_H
