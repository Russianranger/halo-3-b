#ifndef GAME_PLAYER_ITERATOR_H
#define GAME_PLAYER_ITERATOR_H

struct player_iterator
{
    long player_index;
    long controller_index;
};

static_assert(sizeof(player_iterator) == 8, "player_iterator_size");

#endif // GAME_PLAYER_ITERATOR_H
