#include <string.h>

#include "shell/shell.h"

static const char shell_compatible_build_string[32] = "11855.07.08.20.2317.halo3_ship";

// The single compatible build: number 11855 with its full build string.
shell_name_table g_shell_compatible_builds = {{{11855, shell_compatible_build_string}}};

bool g_shell_application_paused;

extern "C" unsigned char shell_build_string_is_compatible(const char *name)
{
    unsigned int i;
    bool result = false;

    for (i = 0; i < 1; i++)
    {
        if (strcmp(name, g_shell_compatible_builds.entries[i].name) == 0)
        {
            result = true;
            break;
        }
    }
    return result;
}
