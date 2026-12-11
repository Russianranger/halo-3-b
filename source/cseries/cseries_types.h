#ifndef CSERIES_TYPES_H
#define CSERIES_TYPES_H

typedef signed char int8;
typedef unsigned char uint8;
typedef short int16;
typedef unsigned short uint16;
typedef long int32;
typedef unsigned long uint32;
typedef __int64 int64;
typedef unsigned __int64 uint64;

typedef unsigned char byte;
typedef unsigned short word;
typedef unsigned long dword;
typedef unsigned __int64 qword;

typedef float real;
typedef long datum_index;
typedef long string_id;
typedef unsigned long tag;

static_assert(sizeof(int8) == 1, "cseries_types_size_int8");
static_assert(sizeof(int16) == 2, "cseries_types_size_int16");
static_assert(sizeof(int32) == 4, "cseries_types_size_int32");
static_assert(sizeof(int64) == 8, "cseries_types_size_int64");
static_assert(sizeof(real) == 4, "cseries_types_size_real");
static_assert(sizeof(datum_index) == 4, "cseries_types_size_datum_index");
static_assert(sizeof(string_id) == 4, "cseries_types_size_string_id");
static_assert(sizeof(tag) == 4, "cseries_types_size_tag");

#endif // CSERIES_TYPES_H
