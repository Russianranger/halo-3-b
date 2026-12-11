#include "tag_files/string_ids.h"
#include <stddef.h>
#include "cseries/cseries.h"
#include "game/game_types.h"
#include "interface/gui_data.h"
#include "interface/gui_roster_data.h"
#include "interface/user_interface_networking_externs.h"
#include "memory/static_arrays.h"
#include "interface/gui_selected_items.h"
#include "interface/gui_simple_selected_item.h"
#include "interface/gui_selected_items_difficulty.h"

static_assert(sizeof(void *) != 4 || (sizeof(c_gui_difficulty_selected_item) == 0x198), "difficulty_item_size");
static_assert(sizeof(void *) != 4 || (offsetof(c_gui_difficulty_selected_item, m_difficulty) == 0x190),
              "difficulty_item_value_offset");
static_assert(sizeof(void *) != 4 || (offsetof(c_gui_difficulty_category_datasource, m_selected_items) == 0x110),
              "difficulty_items_offset");
static_assert(sizeof(void *) != 4 || (offsetof(c_gui_difficulty_category_datasource, m_selected_item_count) == 0x770),
              "difficulty_item_count_offset");

struct s_gui_selected_item_file_info
{
    long valid;
    long size;
};

e_gui_selected_item_location c_gui_simple_selected_item::get_location() const
{
    return m_location;
}

const wchar_t *c_gui_simple_selected_item::get_title() const
{
    return m_metadata.name;
}

const wchar_t *c_gui_simple_selected_item::get_description() const
{
    return m_metadata.description;
}

bool c_gui_simple_selected_item::is_valid() const
{
    return m_type != _gui_selected_item_none;
}

bool c_gui_simple_selected_item::get_flag14() const
{
    return m_flag14;
}

bool c_gui_simple_selected_item::get_enabled() const
{
    return m_flag15;
}

bool c_gui_simple_selected_item::get_corrupt() const
{
    return m_flag16;
}

extern "C" void gui_selected_item_get_file_info(void *item, long type, s_gui_selected_item_file_info *info)
{
    (void)item;
    if (type == 1)
    {
        info->valid = 1;
        info->size = 0x96000;
        return;
    }
    info->size = 0;
    info->valid = 0;
}

long c_gui_roster_data::get_current_item_count_internal()
{
    return m_player_count;
}

bool c_gui_difficulty_selected_item::find_title_and_description(e_campaign_difficulty_level difficulty,
                                                                c_static_wchar_string<1024> *title,
                                                                c_static_wchar_string<1024> *description)
{
    bool found = false;
    long title_id = NONE;
    long description_id = NONE;
    switch (difficulty)
    {
    case _campaign_difficulty_easy:
        title_id = 0x119;
        description_id = STRING_ID(gui, easy_description);
        break;
    case _campaign_difficulty_normal:
        title_id = 0xad;
        description_id = STRING_ID(gui, normal_description);
        break;
    case _campaign_difficulty_heroic:
        title_id = 0x11a;
        description_id = STRING_ID(gui, heroic_description);
        break;
    case _campaign_difficulty_legendary:
        title_id = 0x11b;
        description_id = STRING_ID(gui, legendary_description);
        break;
    }
    if (title_id != NONE && description_id != NONE)
    {
        user_interface_global_string_get(title_id, (unsigned short *)title);
        user_interface_global_string_get(description_id, (unsigned short *)description);
        found = true;
    }
    return found;
}

c_gui_difficulty_category_datasource::c_gui_difficulty_category_datasource()
{
    m_selected_item_count = 0;
}

long c_gui_difficulty_category_datasource::get_current_item_count_internal()
{
    return m_selected_item_count;
}

bool c_gui_difficulty_category_datasource::initialize(long name)
{
    c_static_wchar_string<1024> difficulty_title;
    c_static_wchar_string<1024> difficulty_description;
    long difficulty = 0;
    m_name = name;
    m_selected_item_count = 0;
    do
    {
        if ((unsigned char)c_gui_difficulty_selected_item::find_title_and_description(
                (e_campaign_difficulty_level)difficulty, &difficulty_title, &difficulty_description))
        {
            long index = m_selected_item_count;
            m_selected_item_count = index + 1;
            m_selected_items[index] = c_gui_difficulty_selected_item(
                difficulty_title.get_string(), difficulty_description.get_string(),
                static_cast<e_campaign_difficulty_level>(difficulty), c_gui_selected_item::_special_item_type_none);
        }
        difficulty = difficulty + 1;
    } while (difficulty < 4);
    return 1;
}

void c_gui_difficulty_category_datasource::get_column_names(string_id *const column_names, long *column_count)
{
    *column_count = 0;
    column_names[(*column_count)++] = STRING_ID(global, category);
    column_names[(*column_count)++] = STRING_ID(global, title);
    column_names[(*column_count)++] = STRING_ID(global, description);
    column_names[(*column_count)++] = STRING_ID(gui, image_index);
}

bool c_gui_difficulty_category_datasource::get_integer_value(long element_handle, long value_name, long *value)
{
    bool result = false;
    *value = NONE;
    if (element_handle >= 0 && element_handle < m_selected_item_count)
    {
        if (value_name != STRING_ID(global, category))
        {
            if (value_name == STRING_ID(gui, image_index))
            {
                *value = m_selected_items[element_handle].get_difficulty();
                result = true;
            }
        }
        else
        {
            *value = m_selected_items[element_handle].get_difficulty();
            result = true;
        }
    }
    return result;
}

bool c_gui_difficulty_category_datasource::get_text_value(long element_handle, long value_name,
                                                          c_static_wchar_string<1024> *value)
{
    bool found = false;
    if (element_handle >= 0 && element_handle < m_selected_item_count)
    {
        switch (value_name)
        {
        case STRING_ID(global, title):
            value->set(m_selected_items[element_handle].get_title());
            found = true;
            break;
        case STRING_ID(global, description):
            value->set(m_selected_items[element_handle].get_description());
            found = true;
            break;
        }
    }
    return found;
}

bool c_gui_difficulty_category_datasource::get_string_id_value(long element_handle, long value_name, long *value)
{
    bool found = false;
    if (value_name == STRING_ID(gui, image_name))
    {
        *value = STRING_ID(gui, difficulty_image);
        found = true;
    }
    return found;
}

const c_gui_selected_item *c_gui_difficulty_category_datasource::get_gui_selected_item(long element_handle) const
{
    return &m_selected_items[element_handle];
}
