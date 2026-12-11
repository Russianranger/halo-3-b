#ifndef CSERIES_MINIDUMP_DIRECTORY_TYPES_H
#define CSERIES_MINIDUMP_DIRECTORY_TYPES_H

#include <stddef.h>

// The 12-byte stream directory entry shared by the minidump writers.
struct s_minidump_entry
{
    long stream_type;
    long data_size;
    long rva;
};

static_assert(sizeof(s_minidump_entry) == 12, "minidump_directory_entry_size");
static_assert(offsetof(s_minidump_entry, rva) == 8, "minidump_directory_rva_offset");

#endif // CSERIES_MINIDUMP_DIRECTORY_TYPES_H
