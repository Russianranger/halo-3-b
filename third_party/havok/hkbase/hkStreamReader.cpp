#include "phys/phys_base_types.h"
#include "phys/phys_base.h"

#include "phys/phys_reader.h"

int phys_reader::skip(int size)
{
    int remaining = size;
    char buffer[512];
    while (remaining != 0)
    {
        int stream_bytes_read = read(buffer, remaining > 512 ? 512 : remaining);
        if (stream_bytes_read == 0)
            break;
        remaining -= stream_bytes_read;
    }
    return size - remaining;
}

int phys_reader::read_char()
{
    char character;
    if (read(&character, 1) != 0)
        return character;
    return -1;
}

phys_result phys_reader::set_stream_mark(int size)
{
    return PHYS_FAILURE;
}
phys_result phys_reader::rewind_to_mark()
{
    return PHYS_FAILURE;
}
phys_result phys_reader::seek(int offset, seek_whence seek_origin)
{
    return PHYS_FAILURE;
}
int phys_reader::tell() const
{
    return -1;
}
phys_bool phys_reader::mark_supported() const
{
    return phys_bool(false);
}
phys_bool phys_reader::seek_tell_supported() const
{
    return phys_bool(false);
}
