#ifndef CACHE_CACHE_FILE_BULK_READER_SET_BITS_TYPES_H
#define CACHE_CACHE_FILE_BULK_READER_SET_BITS_TYPES_H

#include "memory/data_types.h"

union s_cache_file_bulk_reader_set_bits
{
    unsigned long value;
    struct
    {
        unsigned long flags : 2;
        unsigned long offset : 15;
        unsigned long index : 15;
    };
};

#endif // CACHE_CACHE_FILE_BULK_READER_SET_BITS_TYPES_H
