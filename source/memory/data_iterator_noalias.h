#ifndef MEMORY_DATA_ITERATOR_NOALIAS_H
#define MEMORY_DATA_ITERATOR_NOALIAS_H

struct s_data_iterator;

__declspec(noalias) void *data_iterator_next(s_data_iterator *iterator);

#endif // MEMORY_DATA_ITERATOR_NOALIAS_H
