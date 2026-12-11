#include "animations/animation_data.h"

bool c_animation_data::valid() const
{
    return m_data && m_sizes && m_frame_count > 0 && total_size() > 0;
}
