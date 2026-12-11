#ifndef NETWORKING_TRANSPORT_TRANSPORT_QOS_GLOBALS_H
#define NETWORKING_TRANSPORT_TRANSPORT_QOS_GLOBALS_H

struct s_data_array;

// Startup clears the leading word; QoS tests its initialized byte and uses the
// attempt array at +4. The shared field name data is also required by the placement proxy.
struct s_transport_qos_globals
{
    union
    {
        unsigned char initialized;
        unsigned long initialized_storage;
    };
    union
    {
        s_data_array *data;
        // Preserve the tracker's accepted post-datum_delete reload of this slot.
        s_data_array *volatile v_data;
    };
};

static_assert(sizeof(void *) != 4 || sizeof(s_transport_qos_globals) == 8, "transport_qos_globals_size");

extern "C" s_transport_qos_globals transport_qos_globals;

inline s_transport_qos_globals &transport_qos_get_globals()
{
    return transport_qos_globals;
}
#endif // NETWORKING_TRANSPORT_TRANSPORT_QOS_GLOBALS_H
