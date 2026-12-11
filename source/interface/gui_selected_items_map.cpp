#include "tag_files/string_ids.h"
#include "saved_games/saved_game_files_operations.h"
#include "saved_games/content_catalogue_iteration.h"
#include "interface/gui_selected_items_map_dependencies.h"
#include "interface/file_share_category_dependencies.h"
#include "memory/static_arrays.h"
#include <string.h>
#include <stdlib.h>
#include "game/game_types.h"
#include "interface/gui_data.h"
#include "main/levels_map_datum_types.h"
#include "main/levels_globals.h"
#include "interface/gui_screens/start_menu/panes/game_editor/start_menu_game_editor.h"
#include <ppcintrinsics.h>
#include "interface/gui_selected_items_game_variant.h"
#include "interface/gui_selected_items_hopper.h"
#include "interface/gui_selected_items_level.h"
#include "interface/gui_selected_item_metadata.h"
#include "tag_files/files_windows.h"
#include "interface/gui_screens/scoreboard/gui_screen_scoreboard.h"
#include "cseries/async.h"
#include "shell/shell_types.h"
#include "memory/data_types.h"
#include "saved_games/saved_game_item_metadata_packed.h"
#include "interface/gui_selected_items_map.h"
#include "saved_games/saved_game_files.h"
#include "tag_files/file_reference.h"
#include "cseries/async_helpers.h"
#include "saved_games/content_item_types.h"
#include "saved_games/content_catalogue_types.h"
#include "saved_games/saved_game_variant_file_types.h"
#include "cseries/read_write_barrier.h"
#include "cseries/compiler_intrinsics.h"
#include <wchar.h>
#include "cseries/async_block.h"
#include "saved_games/content_catalogue_lookup.h"

// The indexed entry (680 bytes each, from 272) when the index is in range, else null.

// The owner's list of 620-byte items (from 0x5cc) and its count (0x7ee4).

class c_gui_selected_item;
// The display metadata block a selected item copies out (the item's block at +0x18).

#include "interface/gui_selected_item.h"
#include "interface/gui_selected_items.h"
#include "interface/gui_simple_selected_item.h"
static_assert(sizeof(void *) != 4 || ((sizeof(c_gui_simple_selected_item) == 0x190)),
              "c_gui_simple_selected_item_size");
static_assert(sizeof(void *) != 4 || ((sizeof(c_gui_map_selected_item) == 0x2a8)), "c_gui_map_selected_item_size");
// What a saved-game file enumeration hands back: the file reference (0x110), the item's kind, then the packed metadata.

#include "interface/gui_game_variant_datasource_types.h"

// Datasource column ids shared by the map category and subitem datasources
// (cache string table names; mirrors e_global_string_id in tag_files/string_ids.h,
// which this lane could not lease, so the shared adoption stays a follow-up).

// The category list's entries (620 bytes each): kind, id, name, description text, sort value.

// The autosave queue's per-controller session (672 bytes): its flags at 0x298 say whether the queue is ready.

// The autosave queue entry's metadata: its file type (10 = map variant) and its map id.

__forceinline c_gui_map_selected_item::c_gui_map_selected_item() :
    c_gui_simple_selected_item(_gui_selected_item_none, (const wchar_t *)L"", (const wchar_t *)L"",
                               c_gui_selected_item::_special_item_type_none,
                               static_cast<e_gui_selected_item_location>(0), 0, 0)
{
    sort = 0;
}

extern "C"
{
}

bool c_gui_map_selected_item::get_file_path(char *buffer, long size) const
{
    if (get_location() != 1 && get_location() != 2)
        return false;
    const s_file_reference *reference = &file;
    file_location_get_full_path(reference->location, reference->path, buffer, size);
    return true;
}

bool c_gui_map_category_datasource::initialize(long mode) __restrict
{
    this->m_name = mode;
    this->m_item_count = 0;
    this->m_items[this->m_item_count].type = 0;
    this->m_items[this->m_item_count].id = -1;
    this->m_items[this->m_item_count].name.set(this->m_first_name);
    this->m_items[this->m_item_count].text.set(this->m_first_description);
    this->m_items[this->m_item_count].value = -2;
    this->m_item_count++;
    if (content_file_share_enabled())
    {
        this->m_items[this->m_item_count].type = 1;
        this->m_items[this->m_item_count].id = -1;
        this->m_items[this->m_item_count].name.set(this->m_second_name);
        this->m_items[this->m_item_count].text.set(this->m_second_description);
        this->m_items[this->m_item_count].value = -1;
        this->m_item_count++;
    }
    long unique_ids[52];
    long unique_id_count = 50;
    levels_get_multiplayer_map_ids(unique_ids, &unique_id_count);
    levels_map_datum level;
    long count = unique_id_count;
    for (long i = 0; i < count; i++)
    {
        long id = unique_ids[i];
        if (levels_is_map_type_allowed(id) && levels_try_and_get_datum(g_level_globals.multiplayer_levels, id, &level))
        {
            this->m_items[this->m_item_count].type = 2;
            this->m_items[this->m_item_count].id = id;
            this->m_items[this->m_item_count].name.set(level.display_name);
            this->m_items[this->m_item_count].text.set(level.description);
            this->m_items[this->m_item_count].value = level.sort_order;
            this->m_item_count++;
        }
    }
    qsort(this->m_items, this->m_item_count, sizeof(s_gui_selected_items_map_category_entry),
          game_variant_category_sort_proc);
    return 1;
}

void c_gui_map_category_datasource::get_column_names(string_id *const names, long *count)
{
    *count = 0;
    names[0] = STRING_ID(global, category);
    names[++*count] = STRING_ID(global, title);
    names[++*count] = STRING_ID(global, description);
    ++*count;
}

long c_gui_map_category_datasource::get_current_item_count_internal()
{
    return this->m_item_count;
}

bool c_gui_map_category_datasource::get_text_value(long context, long string_id, c_static_wchar_string<1024> *value)
{
    bool found = false;
    if (context >= 0 && context < m_item_count)
    {
        switch (string_id)
        {
        case STRING_ID(global, title):
            value->set(m_items[context].name);
            found = true;
            break;
        case STRING_ID(global, description):
            value->set(m_items[context].text.m_string);
            found = true;
            break;
        }
    }
    return found;
}

bool c_gui_map_category_datasource::get_string_id_value(long context, long string_id, long *result)
{
    bool found = false;
    if (string_id == STRING_ID(gui, image_name))
    {
        *result = STRING_ID(gui, map_image);
        found = true;
    }
    return found;
}

c_gui_map_subitem_selectable_item_datasource::c_gui_map_subitem_selectable_item_datasource() :
    m_map_id(-1), m_selected_item_count(0), m_controller_index(-1), m_enumeration_complete(0)
{
}

c_gui_map_selected_item &c_gui_map_selected_item::operator=(const c_gui_map_selected_item &other)
{
    m_type = other.m_type;
    m_special_type = other.m_special_type;
    m_location = other.m_location;
    m_flag14 = other.m_flag14;
    m_flag15 = other.m_flag15;
    m_flag16 = other.m_flag16;
    memcpy(&m_metadata, &other.m_metadata, sizeof(m_metadata));
    controller_index = other.controller_index;
    file = other.file;
    sort = other.sort;
    return *this;
}

void c_gui_map_subitem_selectable_item_datasource::begin_enumeration(long controller_index, e_map_id map_id)
{
    if (m_map_id == -1)
        begin_saved_game_files_enumeration(controller_index, map_id);
    else
        begin_autosave_queue_enumeration(controller_index, map_id);
}

// The subitem datasource column set.
void c_gui_map_subitem_selectable_item_datasource::get_column_names(string_id *const names, long *count)
{
    *count = 0;
    names[(*count)++] = STRING_ID(global, title);
    names[(*count)++] = STRING_ID(global, description);
    names[(*count)++] = STRING_ID(gui, image_index);
    names[(*count)++] = STRING_ID(global, locked);
    names[(*count)++] = STRING_ID(gui, item_saved);
    names[(*count)++] = STRING_ID(gui, image_name);
    names[(*count)++] = STRING_ID(gui, no_hdd);
    names[(*count)++] = STRING_ID(gui, no_items);
    names[(*count)++] = STRING_ID(gui, item_can_be_saved);
    names[(*count)++] = STRING_ID(gui, item_built_in);
    names[(*count)++] = STRING_ID(gui, item_options);
}

// the entry's display text comes from its metadata block through the saved-files formatter.
bool c_gui_map_subitem_selectable_item_datasource::get_text_value(long element_handle, long value_name,
                                                                  c_static_wchar_string<1024> *value)
{
    bool result = false;
    if (element_handle >= 0 && element_handle < this->item_count())
    {
        const c_gui_map_selected_item *item = this->item_at(element_handle);
        s_gui_selected_items_block metadata;
        result = saved_game_files_get_metadata_string(item->get_metadata(&metadata), value_name, value);
    }
    return result;
}

// Look up the selected item string identifier.
bool c_gui_map_subitem_selectable_item_datasource::get_string_id_value(long context, long string_id, long *result)
{
    bool found = false;
    if (string_id == STRING_ID(gui, image_name))
    {
        *result = STRING_ID(gui, map_variant_image);
        found = true;
    }
    else if (string_id == STRING_ID(gui, no_hdd))
    {
        *result = STRING_ID(gui, recent_maps_no_hdd);
        found = true;
    }
    else if (string_id == STRING_ID(gui, no_items))
    {
        *result = STRING_ID(gui, recent_maps_no_items);
        found = true;
    }
    else if (string_id == STRING_ID(gui, item_can_be_saved))
    {
        *result = STRING_ID(gui, map_variant_can_be_saved);
        found = true;
    }
    else if (string_id == STRING_ID(gui, item_saved))
    {
        *result = STRING_ID(gui, map_variant_saved);
        found = true;
    }
    else if (string_id == STRING_ID(gui, item_built_in))
    {
        *result = STRING_ID(gui, map_variant_built_in);
        found = true;
    }
    else if (string_id == STRING_ID(gui, item_options))
    {
        *result = STRING_ID(gui, map_variant_options);
        found = true;
    }
    return found;
}

const c_gui_selected_item *c_gui_map_subitem_selectable_item_datasource::get_gui_selected_item(long index) const
{

    const c_gui_map_selected_item *result = 0;
    if (index >= 0 && index < m_selected_item_count)
        result = &m_entries[index];
    return (const c_gui_selected_item *)result;
}

long c_gui_map_subitem_selectable_item_datasource::get_current_item_count_internal()
{
    return m_selected_item_count;
}

void c_gui_map_subitem_selectable_item_datasource::begin_saved_game_files_enumeration(long controller_index,
                                                                                      e_map_id map_id)
{
    if (m_enumeration_complete != 0)
        return;
    s_saved_game_queue_item item;
    while (m_queue.has_items() && saved_game_queue_try_and_get_next(&m_queue, &item))
    {
        if (item.valid != 1)
            continue;
        if (m_selected_item_count >= 151)
            continue;
        s_gui_selected_items_block metadata;
        gui_selected_items_unpack_metadata((s_gui_selected_items_block *)(&metadata), &item.metadata);
        long index = m_selected_item_count++;
        m_entries[index] = c_gui_map_selected_item(&metadata, static_cast<e_gui_selected_item_location>(2),
                                                   m_controller_index, &item.file, 0, -1, item.valid == 2, 0);
    }
    qsort(m_entries, m_selected_item_count, sizeof(m_entries[0]), map_selected_item_sort_proc);
    if (!m_queue.active() && !m_queue.has_items())
        m_enumeration_complete = 1;
}

class c_content_catalogue;
extern "C"
{
}

class c_map_variant;
extern "C"
{
}

static __forceinline long gui_selected_items_map_autosave_queue_read_file(const s_file_reference *file, void *buffer,
                                                                          long buffer_size,
                                                                          c_synchronized_long *success,
                                                                          c_synchronized_long *done)
{
    char file_path[256];
    file_location_get_full_path(file->location, file->path, file_path, sizeof(file_path));
    return async_read_entire_file(file_path, buffer, buffer_size, 0, _async_category_saved_games,
                                  _async_priority_blocking_generic, success, done);
}

bool c_gui_map_selected_item::get_map_variant(c_map_variant *map_variant) const
{
    bool result = false;
    switch (get_location())
    {
    case 1:
    {
        c_content_catalogue *catalogue = (c_content_catalogue *)&content_catalogues().catalogues[controller_index];
        long content_item_index = content_catalogue_find_item_by_file_reference(catalogue, &file);
        if (content_item_index != -1 && ((s_content_item *)catalogue)->make_ready_for_access(content_item_index, true))
        {
            s_blffile_map_variant blf_file;
            c_synchronized_long success(0);
            c_synchronized_long done(0);
            if (saved_game_files_read(controller_index, content_item_index, &blf_file, sizeof(blf_file), &success,
                                      &done) != -1)
            {
                async_block_until_done(&done, simple_yield_function, 0, 0, 0, 0);
                if (success.peek() == 1)
                {
                    bool valid = false;
                    if (blf_file.copy_to_and_validate(map_variant, &valid))
                        result = true;
                }
            }
            content_catalogue_close_item(catalogue, content_item_index, true);
        }
        break;
    }
    case 2:
    {
        s_blffile_map_variant blf_file;
        c_synchronized_long success(0);
        c_synchronized_long done(0);
        if (gui_selected_items_map_autosave_queue_read_file(&file, &blf_file, sizeof(blf_file), &success, &done) != -1)
        {
            async_block_until_done(&done, simple_yield_function, 0, 0, 0, 0);
            if (success.peek() == 1)
            {
                bool valid = false;
                if (blf_file.copy_to_and_validate(map_variant, &valid))
                    result = true;
            }
        }
        break;
    }
    }
    return result;
}

void c_gui_map_subitem_selectable_item_datasource::begin_autosave_queue_enumeration(long controller_index,
                                                                                    e_map_id map_id)
{
    if (!m_enumeration_complete)
    {
        c_content_catalogue *session = &content_catalogues().catalogues[m_controller_index];
        if (content_catalogue_has_storage_device(session) && (unsigned char)((session->m_flags.value >> 1) & 1))
        {
            int handle = content_catalogue_get_first_item_index(session);
            while (handle != -1 && m_selected_item_count < 151)
            {
                s_saved_game_item_metadata_packed metadata;
                s_file_reference file;
                wchar_t name[192];
                if (content_catalogue_item_metadata_matches((const c_content_catalogue *)session, handle, &metadata) &&
                    metadata.file_type == 10 && metadata.map_id == m_map_id &&
                    ((c_start_menu_game_editor *)(const c_content_catalogue *)session)
                        ->load_progress_ui((e_controller_index)handle, (s_file_reference *)&file))
                {
                    gui_selected_items_unpack_metadata((s_gui_selected_items_block *)name, &metadata);
                    int index = m_selected_item_count++;
                    int special_type = content_catalogue_is_item_created(session, handle);
                    m_entries[index] = c_gui_map_selected_item(
                        (const s_gui_selected_items_block *)name, static_cast<e_gui_selected_item_location>(1),
                        m_controller_index, &file, 0, -1, content_catalogue_is_item_corrupt(session, handle),
                        (unsigned char)special_type);
                }
                handle = content_catalogue_get_next_item_index(session, handle);
            }
            qsort(m_entries, m_selected_item_count, sizeof(m_entries[0]), map_selected_item_sort_proc);
            m_enumeration_complete = 1;
        }
    }
}

// The hopper subitem columns fold onto the same bytes: one copy serves both.
void c_gui_hopper_subitem_selectable_item_datasource::get_column_names(string_id *const names, long *count)
{
    *count = 0;
    names[(*count)++] = STRING_ID(global, title);
    names[(*count)++] = STRING_ID(global, description);
}

// The level subitem columns (March gui_selected_items_level.obj 0x83727c68: title 710, description 711)
// fold onto the same bytes as the game-variant and hopper copies above.
void c_gui_level_subitem_selectable_item_datasource::get_column_names(string_id *const names, long *count)
{
    *count = 0;
    names[(*count)++] = STRING_ID(global, title);
    names[(*count)++] = STRING_ID(global, description);
}

c_gui_map_selected_item::c_gui_map_selected_item(const s_gui_selected_items_block *metadata,
                                                 e_gui_selected_item_location location, long controller_index,
                                                 const s_file_reference *file, long sort_order, long,
                                                 unsigned char enabled, unsigned char corrupt) :
    c_gui_simple_selected_item(_gui_selected_item_map, metadata, location, enabled, corrupt)
{
    this->controller_index = controller_index;
    memset(&this->file, 0, sizeof(this->file));
    sort = sort_order;
    if (file != 0)
        memcpy(&this->file, file, offsetof(s_file_reference, handle));
    else
        memset(&this->file, 0, sizeof(this->file));
}

static __forceinline void gui_selected_items_map_wstring_copy(wchar_t *destination, const wchar_t *source, long count)
{
    long i = 0;
    do
    {
        if ((destination[i] = *source) == 0)
            break;
        source++;
        i++;
    } while (i <= count - 1);
    destination[count - 1] = 0;
}

bool c_gui_map_subitem_selectable_item_datasource::initialize(long name, e_map_id map_id,
                                                              e_controller_index controller_index)
{
    m_name = name;
    m_map_id = map_id;
    m_selected_item_count = 0;
    m_controller_index = controller_index;
    bool success = true;
    if (map_id != -1)
    {
        levels_map_datum level;
        if (levels_try_and_get_datum(g_level_globals.multiplayer_levels, map_id, &level))
        {
            s_saved_game_item_metadata_packed record;
            saved_game_files_initialize_metadata((s_saved_game_item_metadata_record *)&record, controller_index, 10,
                                                 level.display_name, (const wchar_t *)L"", 0, 0);
            record.map_id = map_id;
            s_gui_selected_items_block metadata;
            gui_selected_items_unpack_metadata((s_gui_selected_items_block *)(&metadata),
                                               (const s_saved_game_item_metadata_packed *)((const char *)&record));
            gui_selected_items_map_wstring_copy(metadata.description, level.description, 128);
            c_gui_map_selected_item *entry = &m_entries[m_selected_item_count];
            *entry = c_gui_map_selected_item(&metadata, static_cast<e_gui_selected_item_location>(0), controller_index,
                                             0, level.sort_order, -1, 0, 0);
            m_selected_item_count++;
        }
        else
        {
            success = false;
        }
    }
    else
    {
        saved_game_queue_start_enumeration(&m_queue, 10);
    }
    return success;
}
void c_gui_map_subitem_selectable_item_datasource::cancel()
{
    s_gui_map_saved_game_queue *queue = &m_queue;
    queue->cancel.set(1);
    async_block_until_done(&queue->done, simple_yield_function, 1, 0, 0, 0);
}

long c_gui_map_subitem_selectable_item_datasource::is_enumerating()
{
    return m_enumeration_complete == 0;
}

bool c_gui_map_subitem_selectable_item_datasource::get_integer_value(long element_handle, long value_name, long *value)
{
    bool result = false;
    *value = -1;
    if (element_handle >= 0 && element_handle < m_selected_item_count)
    {
        switch (value_name)
        {
        case STRING_ID(gui, map_id):
        {
            const c_gui_map_selected_item *entry = &m_entries[element_handle];
            *value = entry->get_map_id();
            result = true;
            break;
        }
        case STRING_ID(global, locked):
        {
            const c_gui_map_selected_item *entry = &m_entries[element_handle];
            *value = entry->get_location() ? -1 : 0;
            result = true;
            break;
        }
        case STRING_ID(gui, corrupt_file):
        {
            const c_gui_map_selected_item *view = &m_entries[element_handle];
            *value = -(view->get_enabled() == 0);
            result = true;
            break;
        }
        case STRING_ID(gui, item_saved):
        {
            const c_gui_map_selected_item *entry = &m_entries[element_handle];
            if (entry->get_location() == 2)
            {
                s_gui_selected_items_block metadata;
                const void *info = entry->get_metadata(&metadata);
                unsigned __int64 unique_id = ((const s_gui_selected_items_block *)info)->unique_id;
                *value = saved_game_files_has_unique_id(m_controller_index, unique_id);
                result = true;
            }
            else
            {
                *value = 1;
                result = true;
            }
            break;
        }
        case STRING_ID(gui, new):
        {
            const c_gui_map_selected_item *view = &m_entries[element_handle];
            *value = -(view->get_corrupt() == 0);
            result = true;
            break;
        }
        }
    }
    return result;
}

int map_selected_item_sort_proc(const void *a, const void *b)
{
    int result = 0;
    const c_gui_map_selected_item *map_a = (const c_gui_map_selected_item *)a;
    const c_gui_map_selected_item *map_b = (const c_gui_map_selected_item *)b;
    s_gui_selected_items_block metadata_a, metadata_b;
    map_a->get_metadata(&metadata_a);
    map_b->get_metadata(&metadata_b);
    if (map_a->get_special_item_type() < map_b->get_special_item_type())
        result = -1;
    else if (map_a->get_special_item_type() > map_b->get_special_item_type())
        result = 1;
    else if (map_a->get_location() < map_b->get_location())
        result = -1;
    else if (map_a->get_location() > map_b->get_location())
        result = 1;
    else if (map_a->get_sort_order() < map_b->get_sort_order())
        result = -1;
    else if (map_a->get_sort_order() > map_b->get_sort_order())
        result = 1;
    else if (metadata_a.date > metadata_b.date)
        result = -1;
    else if (metadata_a.date < metadata_b.date)
        result = 1;
    else
        result = wcscmp(map_a->get_title(), map_b->get_title());
    return result;
}

// Runs from the datasource's implicit destructor, inlined into its scalar deleting destructor (0x4ec1a8).
inline s_gui_map_saved_game_queue::~s_gui_map_saved_game_queue()
{
    cancel.set(1);
    async_block_until_done(&done, simple_yield_function, 1, 0, 0, 0);
}

bool c_gui_map_category_datasource::get_integer_value(long element_handle, long value_name, long *value)
{
    bool result = false;
    *value = -1;
    if (element_handle >= 0 && element_handle < m_item_count)
    {
        switch (value_name)
        {
        case STRING_ID(global, category):
        case STRING_ID(gui, map_id):
            *value = m_items[element_handle].id;
            _ReadWriteBarrier();
            result = true;
            break;
        case STRING_ID(gui, image_index):
            if (m_items[element_handle].type == 0)
            {
                *value = 0;
                result = true;
            }
            else if (m_items[element_handle].type == 1)
            {
                *value = 1;
                result = true;
            }
            break;
        case STRING_ID(gui, special_status):
            *value = m_items[element_handle].type;
            result = true;
            break;
        }
    }
    return result;
}
