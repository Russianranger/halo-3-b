#ifndef NETWORKING_SESSION_NETWORK_SESSION_REMOTE_JOIN_TYPES_H
#define NETWORKING_SESSION_NETWORK_SESSION_REMOTE_JOIN_TYPES_H

#include "networking/transport/transport_security_types.h"
#include "networking/session/network_session_class.h"
#include <stddef.h>

// The remote session join record is 104 bytes in total.
// The nonce sets the object's eight-byte alignment; security identifiers remain
// byte-aligned within the four-byte-packed record (identifier at +0x1c).
#pragma pack(push, 4)
struct __declspec(align(8)) s_network_session_remote_session_join_data
{
    long join_state;
    long join_to;
    long join_type;
    long join_from;
    unsigned __int64 nonce;
    long timestamp;
    s_transport_secure_identifier identifier;
    s_transport_secure_key key;
    s_transport_secure_address address;
    e_network_session_class session_class;
    long join_result;
    bool join_as_friend;
};
#pragma pack(pop)

static_assert(sizeof(s_network_session_remote_session_join_data) == 0x68, "network_remote_join_size");
static_assert(__alignof(s_network_session_remote_session_join_data) == 8, "network_remote_join_alignment");
static_assert(offsetof(s_network_session_remote_session_join_data, nonce) == 0x10, "network_remote_join_nonce");
static_assert(offsetof(s_network_session_remote_session_join_data, timestamp) == 0x18, "network_remote_join_timestamp");
static_assert(offsetof(s_network_session_remote_session_join_data, identifier) == 0x1c,
              "network_remote_join_identifier");
static_assert(offsetof(s_network_session_remote_session_join_data, key) == 0x24, "network_remote_join_key");
static_assert(offsetof(s_network_session_remote_session_join_data, address) == 0x34, "network_remote_join_address");
static_assert(offsetof(s_network_session_remote_session_join_data, session_class) == 0x58,
              "network_remote_join_session_class");
static_assert(offsetof(s_network_session_remote_session_join_data, join_result) == 0x5c, "network_remote_join_result");
static_assert(offsetof(s_network_session_remote_session_join_data, join_as_friend) == 0x60,
              "network_remote_join_friend");

#endif // NETWORKING_SESSION_NETWORK_SESSION_REMOTE_JOIN_TYPES_H
