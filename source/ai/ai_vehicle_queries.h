#ifndef AI_AI_VEHICLE_QUERIES_H
#define AI_AI_VEHICLE_QUERIES_H

// the vehicle implementation narrows it when indexing the actor array.
extern "C" unsigned char ai_vehicle_enterable(long actor_index, int vehicle_index, float radius,
                                              unsigned char check_distance);

#endif
