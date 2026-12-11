#include "phys/phys_base_types.h"
#include "phys/phys_base.h"
#include "phys/phys_writer.h"
phys_result phys_writer::seek(int offset, seek_whence seek_origin)
{
    return PHYS_FAILURE;
}
int phys_writer::tell() const
{
    return -1;
}
phys_bool phys_writer::seek_tell_supported() const
{
    return phys_bool(false);
}
