#ifndef AI_AI_INFORMATION_PACKET_H
#define AI_AI_INFORMATION_PACKET_H
#include "ai/ai_information_data.h"
struct ai_information_packet
{
    short type;
    short padding;
    long listener_object_index;
    ai_information_data payload;
};
static_assert(sizeof(ai_information_packet) == 32, "ai_information_packet_size");
#endif
