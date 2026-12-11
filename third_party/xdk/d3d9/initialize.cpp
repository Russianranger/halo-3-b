#include <ppcintrinsics.h>
#include <xtl.h>

#include "rasterizer/d3d_device_private.h"

extern "C" void d3d9_set_device_flag(initialize_device *device)
{
    device->flags = device->flags | 2;
}
