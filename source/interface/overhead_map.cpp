#include <string.h>
#include "interface/overhead_map.h"

struct s_overhead_map_globals
{
    char map_state[144];
};

s_overhead_map_globals overhead_map_globals;

void overhead_map_initialize(void) {}

void overhead_map_dispose(void) {}

void overhead_map_initialize_for_new_map(void)
{
    memset(&overhead_map_globals, 0, sizeof(overhead_map_globals));
}

void overhead_map_dispose_from_old_map(void) {}
