#include "tag_files/string_ids.h"
#include "interface/gui_widget.h"
#include "interface/gui_data.h"
#include "interface/gui_screens/start_menu/gui_start_menu_hq_transfers.h"
#include <ppcintrinsics.h>
#include <math.h>
#include <stdlib.h>
#include "interface/user_interface_memory.h"
#include "networking/online/online_files.h"
#include "interface/gui_screens/start_menu/gui_start_menu_hq_transfers_item_selected.h"
#include "interface/gui_screen_widget_legacy.h"
#include "cseries/crt_xdk.h"
#include "interface/c_gui_text_widget.h"
#include "interface/user_interface_messages.h"
#include "interface/c_gui_list_item_widget.h"

long c_gui_transfers_selected_item_datasource::get_current_item_count_internal()
{
    return item_count;
}

bool c_gui_transfers_selected_item_datasource::initialize(long parameter)
{
    m_name = parameter;
    item_count = 0;
    item_ids[0] = STRING_ID(gui, cancel_transfer);
    long count = item_count;
    unsigned char has_secondary_item = this->has_secondary_item;
    count++;
    item_count = count;
    if (has_secondary_item != 0)
        return true;
    item_ids[count] = STRING_ID(gui, transfer_now);
    item_count++;
    return true;
}

void c_gui_transfers_selected_item_datasource::get_column_names(string_id *const column_names, long *column_count)
{
    *column_count = 0;
    column_names[(*column_count)++] = STRING_ID(global, name);
}

bool c_gui_transfers_selected_item_datasource::get_string_id_value(long element_handle, long value_name,
                                                                   long *out_value)
{
    bool result = false;
    if (element_handle >= 0 && element_handle < item_count && value_name == STRING_ID(global, name))
    {
        *out_value = item_ids[element_handle];
        result = true;
    }
    return result;
}

void c_gui_start_menu_hq_transfers_item_selected::initialize_datasource()
{
    gui_screen_widget_initialize_datasource(this);
    c_gui_transfers_selected_item_datasource *task =
        (c_gui_transfers_selected_item_datasource *)::user_interface_malloc_tracked(
            sizeof(c_gui_transfers_selected_item_datasource), 0, 0);
    if (task)
    {
        new (task) c_gui_transfers_selected_item_datasource(filename, &status, enabled);
        if (task->initialize(STRING_ID(gui, item)))
        {
            m_datasource[m_datasource_count] = task;
            m_datasource_count++;
            return;
        }
        task->~c_gui_transfers_selected_item_datasource();
        ::user_interface_free((void const *)(task));
    }
}

void c_gui_start_menu_hq_transfers_item_selected::update(unsigned long current_milliseconds)

{
    gui_screen_widget_update(this, current_milliseconds);
    c_gui_text_widget *child_text_widget = static_cast<c_gui_text_widget *>(get_child_widget(_gui_text_widget, 0x29d));
    if (child_text_widget != 0)
        child_text_widget->set_text(status.description.metadata.name);
}

bool c_gui_start_menu_hq_transfers_item_selected::handle_list_item_chosen(const c_controller_input_message *message,
                                                                          long list, c_gui_list_item_widget *item,
                                                                          c_gui_data *data)
{
    bool handled = false;
    if (list == STRING_ID(gui, item))
    {
        long chosen;
        if (data->get_string_id_value(item->get_element_handle(), STRING_ID(global, name), &chosen))
        {
            switch (chosen)
            {
            case STRING_ID(gui, cancel_transfer):
                online_file_manager_delete_transfer(&g_online_file_manager, filename);
                transition_out_with_transition_type(0, _screen_transition_normal);
                break;
            case STRING_ID(gui, transfer_now):
                g_online_file_manager.bump_transfer_priority(filename);
                transition_out_with_transition_type(0, _screen_transition_normal);
                break;
            }
        }
        handled = true;
    }
    if (!handled)
        handled = false;
    return handled;
}
