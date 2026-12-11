#ifndef AI_SQUAD_ITERATOR_TYPES_H
#define AI_SQUAD_ITERATOR_TYPES_H

struct squad_group_datum;

struct squad_group_squad_iterator
{
    squad_group_datum *squad_group;
    squad_group_datum *root_squad_group;
    long squad_index;
    long next_squad_index;
    long previous_squad_index;
};

struct ai_index_squad_iterator
{
    squad_group_squad_iterator squad_group_iterator;
    long squad_group_index;
    long squad_index;
    long next_squad_index;
    short task_index;
    short objective_index;
    bool objective_squads_started;
};

struct squad_actor_iterator
{
    long squad_index;
    long index;
    long next_index;
    bool active_only;
};

struct ai_index_actor_iterator
{
    long actor_index;
    bool single;
    bool done;
    ai_index_squad_iterator squad_iterator;
    squad_actor_iterator actor_iterator;
};

#if defined(_M_PPCBE) || defined(_XBOX)
static_assert(sizeof(void *) != 4 || sizeof(squad_group_squad_iterator) == 0x14, "squad_group_squad_iterator_size");
static_assert(sizeof(void *) != 4 || sizeof(ai_index_squad_iterator) == 0x28, "ai_index_squad_iterator_size");
static_assert(sizeof(void *) != 4 || sizeof(squad_actor_iterator) == 0x10, "squad_actor_iterator_size");
static_assert(sizeof(void *) != 4 || sizeof(ai_index_actor_iterator) == 0x40, "ai_index_actor_iterator_size");
#endif

#endif // AI_SQUAD_ITERATOR_TYPES_H
