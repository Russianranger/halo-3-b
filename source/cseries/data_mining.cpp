#include "cseries/data_mining_event_types.h"

c_datamine::c_datamine(long level, const char *event_name, long category_count, ...)
{
    this->level = level;
    this->category_count = 0;
    format = 0;
    output = 0;
    event = 0;
    position = 0;
}
