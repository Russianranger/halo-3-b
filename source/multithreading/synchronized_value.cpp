#include "multithreading/synchronized_value.h"

long c_synchronized_long::set_bit(long bit, bool enabled)
{
    return enabled ? bitwise_or(1 << bit) : bitwise_and(~(1 << bit));
}
