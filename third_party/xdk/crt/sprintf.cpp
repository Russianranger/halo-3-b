// XDK CRT sprintf.c (sprintf_s); libcMT.lib builds it /O1 /Gy
#include <stdio.h>
#include <stdarg.h>

extern __inline int __cdecl sprintf_s(char *string, size_t sizeInBytes, const char *format, ...)
{
    va_list arglist;
    va_start(arglist, format);
    return _vsprintf_s_l(string, sizeInBytes, format, ((void *)0), arglist);
}
