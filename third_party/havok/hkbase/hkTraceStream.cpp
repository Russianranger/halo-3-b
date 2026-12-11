#define PHYS_CONFIG_SIMD 1

#include "phys/phys_base.h"

#include "phys/phys_trace_stream.h"
#include <stdarg.h>

phys_ref_object *PHYS_CALL phys_trace_stream_create()
{
    return new phys_trace_stream();
}
template <> phys_trace_stream *phys_singleton<phys_trace_stream>::s_instance = 0;
static phys_singleton_init_node phys_singleton_reg_trace_stream(phys_trace_stream_create,
                                                                (void **)&phys_trace_stream::s_instance);

static const int PHYS_TRACE_STREAM_MAX_STRING_SIZE = 1024;

void phys_trace_stream::printf(const char *title, const char *format_str, ...)
{

    {
        for (int i = 0; i < m_trace_titles.getSize(); i++)
        {
            if (0 == phys_string::str_cmp(m_trace_titles[i].m_value, title))
            {

                return;
            }
        }
    }

    m_counter++;
    if (m_counter == 2051)
    {

        m_counter *= 1;
    }

    if (m_stream)
    {
        char buf[PHYS_TRACE_STREAM_MAX_STRING_SIZE];

        va_list args;
        va_start(args, format_str);

        if (format_str[0] == '#')
        {
            phys_string::sprintf(buf, "%4i\t\t", m_counter);
            m_stream->write(buf, phys_string::str_len(buf));
            phys_string::vsnprintf(buf, PHYS_TRACE_STREAM_MAX_STRING_SIZE, format_str + 1, args);
        }
        else
        {
            phys_string::vsnprintf(buf, PHYS_TRACE_STREAM_MAX_STRING_SIZE, format_str, args);
        }
        va_end(args);
        m_stream->write(buf, phys_string::str_len(buf));
    }
}

void phys_trace_stream::skip_printf(const char *title, const char *format_str, ...) {}
