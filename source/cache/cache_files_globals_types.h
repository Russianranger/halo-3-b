#ifndef CACHE_CACHE_FILES_GLOBALS_TYPES_H
#define CACHE_CACHE_FILES_GLOBALS_TYPES_H

extern "C"
{
    extern unsigned char g_cache_files_enabled;
    extern bool g_cache_files_override;
}
#define CACHE_FILES_ENABLED g_cache_files_enabled
#define CACHE_FILES_OVERRIDE g_cache_files_override

#endif
