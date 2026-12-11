#include "tag_files/string_ids.h"
#include "cseries/cseries.h"
#include "memory/static_arrays.h"

#include "interface/user_interface.h"
#include "text/unicode.h"

#include "interface/gui_selected_items_network_mode.h"
#include <new>
static_assert(sizeof(void *) != 4 || ((offsetof(c_gui_simple_selected_item, m_metadata) == 0x18)),
              "network_mode_item_metadata_offset");
static_assert(sizeof(void *) != 4 || ((sizeof(c_gui_network_mode_selected_item) == 0x198)), "network_mode_item_size");
static_assert(sizeof(void *) != 4 || ((offsetof(c_gui_network_mode_category_datasource, m_mode_names) == 0x10c)),
              "network_mode_category_names_offset");
static_assert(sizeof(void *) != 4 || offsetof(c_gui_network_mode_category_datasource, m_selected_items) == 0x230,
              "network_mode_category_items_offset");
static_assert(sizeof(void *) != 4 ||
                  offsetof(c_gui_network_mode_subitem_selectable_item_datasource, m_selected_items) == 0x230,
              "network_mode_subitem_items_offset");
static_assert(sizeof(void *) != 4 || offsetof(c_gui_network_mode_category_datasource, m_selected_item_count) == 0x6f8,
              "network_mode_category_count_offset");
static_assert(sizeof(void *) != 4 || sizeof(c_gui_network_mode_subitem_selectable_item_datasource) == 0x700,
              "network_mode_subitem_size");

c_gui_network_mode_category_datasource::c_gui_network_mode_category_datasource(c_gui_screen_widget *screen) :
    c_gui_ordered_data(), m_selected_item_count(0), m_screen(screen)
{
}

c_gui_network_mode_subitem_selectable_item_datasource::c_gui_network_mode_subitem_selectable_item_datasource(
    c_gui_screen_widget *screen) : c_gui_ordered_data(), m_selected_item_count(0), m_screen(screen)
{
}

class c_gui_selected_item;

bool c_gui_network_mode_category_datasource::initialize(long name)
{
    m_name = name;
    add_category(STRING_ID(gui, network_mode_xbox_live_private),
                 STRING_ID(gui, network_mode_xbox_live_private_description), _network_mode_category_xbox_live_private,
                 k_network_mode_choice_count, true);
    add_category(STRING_ID(gui, network_mode_system_link), STRING_ID(gui, network_mode_system_link_description),
                 _network_mode_category_system_link, k_network_mode_choice_count, true);
    add_category(STRING_ID(gui, network_mode_offline), STRING_ID(gui, network_mode_offline_description),
                 _network_mode_category_offline, k_network_mode_choice_count, false);
    return true;
}

bool c_gui_network_mode_category_datasource::get_integer_value(long element_handle, long value_name, long *value)
{
    bool result = false;
    *value = NONE;
    if (element_handle >= 0 && element_handle < m_selected_item_count)
    {
        if (value_name != STRING_ID(global, category))
        {
            if (value_name == STRING_ID(gui, image_index))
            {
                *value = m_selected_items[element_handle].get_network_mode();
                result = true;
            }
        }
        else
        {
            *value = m_selected_items[element_handle].get_network_mode();
            result = true;
        }
    }
    return result;
}

void c_gui_network_mode_category_datasource::add_category(long name_handle, long description_handle,
                                                          e_network_mode_category network_mode,
                                                          e_network_mode_choice choice, bool special)
{
    c_static_wchar_string<1024> name;
    c_static_wchar_string<1024> description;
    if (m_screen->get_string_by_string_id(name_handle, &name) &&
        m_screen->get_string_by_string_id(description_handle, &description))
    {
        ustrnzcpy(m_mode_names[m_selected_item_count], name.m_string, 48);
        c_gui_network_mode_selected_item item(L" ", description.m_string, network_mode, k_network_mode_choice_count,
                                              (c_gui_selected_item::e_special_item_type)(special ? 2 : -1));
        m_selected_items[m_selected_item_count] = item;
        m_selected_item_count++;
    }
}

bool c_gui_network_mode_subitem_selectable_item_datasource::initialize(long name, e_network_mode_category network_mode)
{
    m_name = name;
    unsigned int category = (unsigned int)network_mode;
    if (category >= 1)
    {
        if (category == 1)
        {
            add_subitem(STRING_ID(gui, network_mode_system_link_advertise),
                        STRING_ID(gui, network_mode_system_link_advertise_description),
                        _network_mode_category_system_link, _network_mode_choice_system_link_advertise);
            add_subitem(STRING_ID(gui, network_mode_system_link_browse),
                        STRING_ID(gui, network_mode_system_link_browse_description), _network_mode_category_system_link,
                        _network_mode_choice_system_link_browse);
        }
    }
    else
    {
        add_subitem(STRING_ID(gui, network_mode_xbox_live_advertise_anyone),
                    STRING_ID(gui, network_mode_xbox_live_advertise_anyone_description),
                    _network_mode_category_xbox_live_private, _network_mode_choice_xbox_live_advertise_anyone);
        if (!get_alpha_is_internal_beta())
            add_subitem(STRING_ID(gui, network_mode_xbox_live_advertise_friends),
                        STRING_ID(gui, network_mode_xbox_live_advertise_friends_description),
                        _network_mode_category_xbox_live_private, _network_mode_choice_xbox_live_advertise_friends);
        add_subitem(STRING_ID(gui, network_mode_xbox_live_advertise_invite_only),
                    STRING_ID(gui, network_mode_xbox_live_advertise_invite_only_description),
                    _network_mode_category_xbox_live_private, _network_mode_choice_xbox_live_advertise_invite_only);
    }
    return true;
}

void c_gui_network_mode_subitem_selectable_item_datasource::add_subitem(long name_handle, long description_handle,
                                                                        e_network_mode_category network_mode,
                                                                        e_network_mode_choice choice)
{
    c_static_wchar_string<1024> name;
    c_static_wchar_string<1024> description;
    if ((unsigned long)m_selected_item_count < 3 && m_screen->get_string_by_string_id(name_handle, &name) &&
        m_screen->get_string_by_string_id(description_handle, &description))
    {
        ustrnzcpy(m_mode_names[m_selected_item_count], name.m_string, 48);
        long index = m_selected_item_count++;
        c_gui_network_mode_selected_item item(name.m_string, description.m_string, network_mode, choice,
                                              c_gui_selected_item::_special_item_type_none);
        m_selected_items[index] = item;
    }
}

const c_gui_selected_item *
c_gui_network_mode_subitem_selectable_item_datasource::get_gui_selected_item(long element_handle) const
{
    const c_gui_network_mode_selected_item *result =
        element_handle >= 0 && element_handle < m_selected_item_count ? &m_selected_items[element_handle] : 0;
    return (const c_gui_selected_item *)result;
}

bool c_gui_network_mode_category_datasource::get_string_id_value(long element_handle, long value_name, long *value)
{
    bool found = false;
    if (value_name == STRING_ID(gui, image_name))
    {
        *value = STRING_ID(gui, network_mode);
        found = true;
    }
    return found;
}

bool c_gui_network_mode_subitem_selectable_item_datasource::get_integer_value(long element_handle, long value_name,
                                                                              long *value)
{
    bool found = false;
    *value = NONE;
    if (element_handle >= 0 && element_handle < m_selected_item_count)
    {
        if (value_name == STRING_ID(global, category))
        {
            *value = m_selected_items[element_handle].get_network_mode();
            found = true;
        }
    }
    return found;
}

bool c_gui_network_mode_subitem_selectable_item_datasource::get_text_value(long element_handle, long value_name,
                                                                           c_static_wchar_string<1024> *value)
{
    bool found = false;
    if (element_handle >= 0 && element_handle < m_selected_item_count)
    {
        switch (value_name)
        {
        case STRING_ID(global, title):
            value->set(m_mode_names[element_handle]);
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

bool c_gui_network_mode_subitem_selectable_item_datasource::get_string_id_value(long element_handle, long value_name,
                                                                                long *value)
{
    bool found = false;
    if (value_name == STRING_ID(gui, image_name))
    {
        *value = STRING_ID(gui, advertisement_mode_image);
        found = true;
    }
    return found;
}

long c_gui_network_mode_subitem_selectable_item_datasource::get_current_item_count_internal()
{
    return m_selected_item_count;
}

void c_gui_network_mode_category_datasource::get_column_names(string_id *const column_names, long *column_count)
{
    *column_count = 0;
    column_names[0] = STRING_ID(global, category);
    column_names[++*column_count] = STRING_ID(global, title);
    column_names[++*column_count] = STRING_ID(global, description);
    ++*column_count;
}

bool c_gui_network_mode_category_datasource::get_text_value(long element_handle, long value_name,
                                                            c_static_wchar_string<1024> *value)
{
    bool found = false;
    if (element_handle >= 0 && element_handle < m_selected_item_count)
    {
        switch (value_name)
        {
        case STRING_ID(global, title):
            value->set(m_mode_names[element_handle]);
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

const c_gui_selected_item *c_gui_network_mode_category_datasource::get_gui_selected_item(long element_handle) const
{
    const c_gui_network_mode_selected_item *result =
        element_handle >= 0 && element_handle < m_selected_item_count ? &m_selected_items[element_handle] : 0;
    return (const c_gui_selected_item *)result;
}

long c_gui_network_mode_category_datasource::get_current_item_count_internal()
{
    return m_selected_item_count;
}

void c_gui_network_mode_subitem_selectable_item_datasource::get_column_names(string_id *const column_names,
                                                                             long *column_count)
{
    *column_count = 0;
    column_names[0] = STRING_ID(global, category);
    column_names[++*column_count] = STRING_ID(global, title);
    column_names[++*column_count] = STRING_ID(global, description);
    ++*column_count;
}
