#ifndef TEXT_FONT_CACHE_CHARACTER_TYPES_H
#define TEXT_FONT_CACHE_CHARACTER_TYPES_H

#include <stddef.h>

struct s_font_cache_character_metrics
{
    short advance;
    unsigned short pixel_count;
    short width;
    short height;
    short origin_x;
    short origin_y;
};

struct s_font_cache_range
{
    unsigned int begin;
    unsigned int end;
};

struct s_font_cache_page_header
{
    unsigned short entries_offset;
    unsigned short entry_count;
    unsigned short data_offset;
    unsigned short data_size;
};
struct s_font_cache_page_entry
{
    union
    {
        unsigned long character;
        struct
        {
            unsigned short character_index;
            unsigned short font_index;
        };
    };
    unsigned short offset;
    unsigned short reserved;
};

struct font_cache_character_data
{
    long key;
    long frame_index;
    long hardware_block_index;
    s_font_cache_character_metrics metrics;
};

static_assert(sizeof(s_font_cache_character_metrics) == 12, "font_cache_metrics_size");
static_assert(sizeof(font_cache_character_data) == 24, "font_cache_character_data_size");
static_assert(offsetof(font_cache_character_data, hardware_block_index) == 8, "font_cache_character_hardware_offset");
static_assert(offsetof(font_cache_character_data, metrics) == 12, "font_cache_character_metrics_offset");
static_assert(sizeof(s_font_cache_page_header) == 8, "font_cache_page_header_size");
static_assert(sizeof(s_font_cache_page_entry) == 8, "font_cache_page_entry_size");

#endif
