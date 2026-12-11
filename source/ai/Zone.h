#ifndef AI_ZONE_H
#define AI_ZONE_H

#include <stddef.h>

#include "ai/ai_point3d.h"
#include "tag_files/tag_types.h"

// A reference to one area of one zone (ai\Zone.cpp; ZONE_AREA_REF_NONE lives there in the March 2007
// debug build). Copied and compared by value as one word.
#pragma pack(push, 2)
struct zone_area_ref
{
    union
    {
        struct
        {
            short zone_index;
            short area_index;
        };
        long value;
    };
};
#pragma pack(pop)

static_assert(sizeof(zone_area_ref) == 4, "zone_area_ref_size");

extern zone_area_ref ZONE_AREA_REF_NONE;

struct area_definition
{
    char name[32];
    long flags;
    c_ai_point3d point;
    float radius; // squads: adoption and dynamic-area falloff
    short first_firing_position;
    short firing_position_count;
    unsigned long cluster_bits[8]; // ai_update_activation intersects these with the BSP PVS.
    short manual_reference_frame;
    short structure_bsp_index;
    s_tag_block flight_hints;
};

struct zone_definition
{
    char name[32];
    unsigned long flags;
    short structure_bsp_index;
    unsigned short bsp_flags;
    s_tag_block firing_positions;
    s_tag_block areas;
};

static_assert(offsetof(area_definition, radius) == 0x34, "area_definition_radius_offset");
static_assert(offsetof(area_definition, flags) == 0x20, "area_definition_flags_offset");
static_assert(sizeof(area_definition) == 0x6c, "area_definition_size");
static_assert(offsetof(area_definition, point) == 0x24, "area_definition_point_offset");
static_assert(offsetof(area_definition, first_firing_position) == 0x38, "area_definition_firing_position_offset");
static_assert(offsetof(area_definition, flight_hints) == 0x60, "area_definition_flight_hints_offset");
static_assert(offsetof(area_definition, cluster_bits) == 0x3c, "area_definition_cluster_bits_offset");
static_assert(offsetof(area_definition, name) == 0, "area_definition_name_offset");
static_assert(offsetof(area_definition, manual_reference_frame) == 0x5c,
              "area_definition_manual_reference_frame_offset");
static_assert(offsetof(area_definition, structure_bsp_index) == 0x5e, "area_definition_structure_bsp_index_offset");
static_assert(sizeof(zone_definition) == 0x40, "zone_definition_size");
static_assert(offsetof(zone_definition, name) == 0, "zone_definition_name_offset");
static_assert(offsetof(zone_definition, flags) == 0x20, "zone_definition_flags_offset");
static_assert(offsetof(zone_definition, structure_bsp_index) == 0x24, "zone_definition_structure_bsp_index_offset");
static_assert(offsetof(zone_definition, bsp_flags) == 0x26, "zone_definition_bsp_flags_offset");
static_assert(offsetof(zone_definition, areas) == 0x34, "zone_definition_areas_offset");
static_assert(offsetof(zone_definition, firing_positions) == 0x28, "zone_definition_firing_positions_offset");

area_definition *zone_get_area(short zone_index, short area_index);

#endif // AI_ZONE_H
