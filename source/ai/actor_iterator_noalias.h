#ifndef AI_ACTOR_ITERATOR_NOALIAS_H
#define AI_ACTOR_ITERATOR_NOALIAS_H

struct actor_datum;
struct actor_iterator;

__declspec(noalias) actor_datum *actor_iterator_next(actor_iterator *iterator);

#endif // AI_ACTOR_ITERATOR_NOALIAS_H
