#include "cseries/cseries_wrapped.h"
#include "memory/bitstream.h"
#include "game/game_types.h"
#include "game/player_traits.h"
#include <string.h>

#include "game/game_engine_base_variant.h"
#include "game/game_engine_sandbox_variant.h"

static __forceinline long game_engine_sandbox_traits_get_edit_mode(const c_game_engine_sandbox_variant *variant)
{
    return variant->m_edit_mode;
}
static __forceinline void game_engine_sandbox_traits_set_edit_mode(c_game_engine_sandbox_variant *variant,
                                                                   unsigned long mode)
{
    if (mode <= 1)
        variant->m_edit_mode = (c_game_engine_sandbox_variant::e_sandbox_edit_mode_settings)mode;
    else
        variant->m_edit_mode = (c_game_engine_sandbox_variant::e_sandbox_edit_mode_settings)0;
}
static __forceinline short game_engine_sandbox_traits_get_respawn_time(const c_game_engine_sandbox_variant *variant)
{
    return variant->m_respawn_time;
}
static __forceinline void game_engine_sandbox_traits_set_respawn_time(c_game_engine_sandbox_variant *variant,
                                                                      short seconds)
{
    if (seconds < 0 || seconds > 60)
        seconds = 5;
    variant->m_respawn_time = seconds;
}
static __forceinline bool
game_engine_sandbox_traits_get_open_channel_voice(const c_game_engine_sandbox_variant *variant)
{
    return variant->m_variant_flags.test(c_game_engine_sandbox_variant::_sandbox_variant_open_channel_voice);
}
static __forceinline void game_engine_sandbox_traits_set_open_channel_voice(c_game_engine_sandbox_variant *variant,
                                                                            bool enabled)
{
    variant->m_variant_flags.set(c_game_engine_sandbox_variant::_sandbox_variant_open_channel_voice, enabled);
}
static __forceinline const c_player_traits *
game_engine_sandbox_traits_get_player_traits(const c_game_engine_sandbox_variant *variant)
{
    return &variant->m_player_traits;
}

void c_game_engine_sandbox_variant::set(const c_game_engine_sandbox_variant *source)
{
    c_game_engine_base_variant::set(source);
    game_engine_sandbox_traits_set_edit_mode(this, game_engine_sandbox_traits_get_edit_mode(source));
    game_engine_sandbox_traits_set_respawn_time(this, game_engine_sandbox_traits_get_respawn_time(source));
    game_engine_sandbox_traits_set_open_channel_voice(this, game_engine_sandbox_traits_get_open_channel_voice(source));
    m_player_traits.set(game_engine_sandbox_traits_get_player_traits(source), true);
}

void c_game_engine_sandbox_variant::validate()
{
    c_game_engine_sandbox_variant local;
    local.set(this);
    set(&local);
}

void c_game_engine_sandbox_variant::encode(c_bitstream *packet) const
{
    c_game_engine_base_variant::encode(packet);
    packet->write_bool("sandbox-open-channel-voice", game_engine_sandbox_traits_get_open_channel_voice(this));
    packet->write_integer("sandbox-edit-mode", game_engine_sandbox_traits_get_edit_mode(this), 2);
    packet->write_integer("sandbox-respawn-time", game_engine_sandbox_traits_get_respawn_time(this), 6);
    game_engine_sandbox_traits_get_player_traits(this)->encode(packet);
}

void c_game_engine_sandbox_variant::decode(c_bitstream *packet)
{
    initialize();
    c_game_engine_base_variant::decode(packet);
    game_engine_sandbox_traits_set_open_channel_voice(this, packet->read_bool("sandbox-open-channel-voice"));
    game_engine_sandbox_traits_set_edit_mode(this, packet->read_integer("sandbox-edit-mode", 2));
    game_engine_sandbox_traits_set_respawn_time(this, (unsigned short)packet->read_integer("sandbox-respawn-time", 6));
    m_player_traits.decode(packet);
}

void c_game_engine_sandbox_variant::initialize()
{
    c_game_engine_base_variant::initialize();
    m_variant_flags.clear();
    game_engine_sandbox_traits_set_edit_mode(this, 0);
    game_engine_sandbox_traits_set_respawn_time(this, 5);
    game_engine_sandbox_traits_set_open_channel_voice(this, true);
    m_player_traits.clear();
    m_miscellaneous_options.m_round_limit = 1;
    m_miscellaneous_options.m_round_time_limit_minutes = 0;
}
