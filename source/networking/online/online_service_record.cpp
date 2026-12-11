#include "networking/online/online_service_record.h"
#include "networking/network_configuration_globals.h"

// Other compilers only: the Xbox link takes this object's constant-initialized .data words and its initializer from the image.
c_online_service_record_manager g_online_service_record_manager;

extern "C" void online_service_record_dispose_downloader(void)
{
    g_network_configuration_state.download.m_downloader.c_http_buffer_downloader::~c_http_buffer_downloader();
}
