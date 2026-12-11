#include "physics/havok_memory.h"
#include "phys/phys_base.h"

#include "phys/phys_display_geometry.h"
#include "phys/phys_math.h"

phys_display_geometry::~phys_display_geometry()
{
    if (m_geometry)
    {
        delete m_geometry;
        m_geometry = 0;
    }
}
