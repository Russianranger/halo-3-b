#define PHYS_CONFIG_SIMD 1
#include "phys/phys_bsd_socket.h"

#include "phys/phys_base.h"

#include "phys/phys_socket.h"
phys_socket *PHYS_CALL phys_socket_create()
{
    return new phys_bsd_socket();
}

phys_bool phys_socket::s_platformNetInitialized;
void(PHYS_CALL *phys_socket::s_platformNetInit)(void) = phys_bsd_network_init;
void(PHYS_CALL *phys_socket::s_platformNetQuit)(void) = phys_bsd_network_quit;

phys_socket::phys_socket()
{
    m_reader.m_reader_socket = this;
    m_writer.m_reader_socket = this;

    if (s_platformNetInitialized == false && s_platformNetInit)
    {
        s_platformNetInit();
        s_platformNetInitialized = true;
    }
}

int phys_socket::reader_adapter::read(void *buf, int nbytes)
{
    char *char_buffer = static_cast<char *>(buf);
    int size = 0;
    while (size < nbytes)
    {
        int r = m_reader_socket->read(char_buffer + size, nbytes - size);
        size += r;
        if (r == 0)
        {
            return size;
        }
    }
    return nbytes;
}

phys_bool phys_socket::reader_adapter::is_stream_ok() const
{
    return m_reader_socket->is_stream_ok();
}

int phys_socket::socket_writer_adapter::write(const void *buf, int nbytes)
{
    const char *char_buffer = static_cast<const char *>(buf);
    int size = 0;
    while (size < nbytes)
    {
        int w = m_reader_socket->write(char_buffer + size, nbytes - size);
        size += w;
        if (w == 0)
        {
            return size;
        }
    }
    return nbytes;
}

phys_bool phys_socket::socket_writer_adapter::is_stream_ok() const
{
    return m_reader_socket->is_stream_ok();
}
