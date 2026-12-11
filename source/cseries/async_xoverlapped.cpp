#include "memory/tls_globals.h"
#include "memory/runtime_state_allocation.h"
#include "shell/shell.h"

#include <string.h>
#include <xtl.h>
#include "multithreading/thread_tls.h"
#include "multithreading/synchronization.h"
#include "cseries/async_xoverlapped.h"
#include "memory/memory_pool.h"
#include "networking/online/online_xenon.h"
#include "networking/online/online_lsp_xenon.h"
#include "cseries/async_xoverlapped_memory.h"
struct s_memory_pool;
#include "interface/virtual_keyboard_task.h"

#include "multithreading/synchronization_runtime.h"
#include "multithreading/synchronization_inline.h"
#include "memory/memory_pool_types.h"
#include "memory/normal_allocation.h"
#include "cseries/xam_user_signin.h"
#include "multithreading/synchronization_types.h"
#include "cseries/async_xoverlapped_globals.h"
namespace
{
class c_async_xoverlapped_scope_lock
{
public:
    __forceinline c_async_xoverlapped_scope_lock() { internal_critical_section_enter(24); }
    __forceinline ~c_async_xoverlapped_scope_lock() { internal_critical_section_leave(24); }
};

struct s_overlapped_dispose_globals
{
    s_memory_pool *memory_pool;
    // Address span contains other globals (including g_camera_globals), not object padding.
    char intervening_globals[0x1d4 - 4];
    c_overlapped_task *virtual_keyboard_task;
};

// Enter the overlapped-task critical section.
static __forceinline void async_xoverlapped_critical_section_enter(long index)
{
    s_synchronization_globals *globals = (s_synchronization_globals *)(&g_synch_globals);
    RtlEnterCriticalSection(&globals->critical_sections[index].critical_section);
    _InterlockedExchange(&globals->critical_sections[index].locking_thread.value, get_current_thread_index());
    _InterlockedIncrement(&globals->critical_sections[index].lock_count.value);
}
} // namespace
s_overlapped_globals g_overlapped_globals;

namespace
{
static __forceinline void virtual_keyboard_dispose_instance()
{
    s_overlapped_dispose_globals *globals = (s_overlapped_dispose_globals *)&g_overlapped_memory_pool;
    if (globals->virtual_keyboard_task)
    {
        c_overlapped_task *task = globals->virtual_keyboard_task;
        task->~c_overlapped_task();
        overlapped_free(task);
        globals->virtual_keyboard_task = 0;
    }
}
static __forceinline void overlapped_memory_dispose()
{
    if (g_overlapped_memory_pool)
    {
        ::memory_pool_dispose(g_overlapped_memory_pool);
        g_overlapped_memory_pool = 0;
    }
}
} // namespace

void c_overlapped_task::reset()
{
    c_async_xoverlapped_scope_lock lock;
    set_task_state_internal(_overlapped_task_state_none);
}

bool c_overlapped_task::is_result_successful(unsigned long calling_result, unsigned long overlapped_error,
                                             unsigned long overlapped_extended_error)
{
    bool result_successful =
        (calling_result == 0 || calling_result == 0x3e5) && overlapped_error == 0 && overlapped_extended_error == 0;
    return result_successful;
}

void c_overlapped_task::update(unsigned long) {}

void c_overlapped_task::success(unsigned long) {}

void c_overlapped_task::failure(unsigned long, unsigned long, unsigned long) {}

void c_overlapped_task::complete() {}

void overlapped_initialize()
{
    memset(&g_overlapped_globals, 0, sizeof(g_overlapped_globals));
    s_memory_pool *memory_pool =
        memory_pool_new("xoverlapped memory pool", 0x9bf80, 0, (unsigned int *)&g_runtime_state_allocation);
    g_overlapped_memory_pool = memory_pool;
    if (memory_pool)
    {
        memory_pool->reference_tracking_disabled = true;
        memory_pool->allocation_from_anywhere = true;
    }
    c_virtual_keyboard_task::get_instance("..\\cseries\\async_xoverlapped.cpp", 178, k_any_controller, 0, 0, 0, 0, 0);
}
void overlapped_dispose()
{
    overlapped_task_wait_for_all_tasks_to_finish();
    virtual_keyboard_dispose_instance();
    overlapped_memory_dispose();
}

bool overlapped_task_start_internal(c_overlapped_task *task, const char *file, long line)
{
    bool result = false;
    c_async_xoverlapped_scope_lock lock;
    s_task_slot *slot = 0;
    for (unsigned long index = 0; index < 64; index++)
    {
        if (!g_overlapped_globals.slots[index].task)
        {
            slot = &g_overlapped_globals.slots[index];
            break;
        }
    }
    if (slot)
    {
        slot->task = task;
        slot->task->set_task_state_internal(_overlapped_task_state_starting);
        result = true;
    }
    return result;
}

void overlapped_task_block_until_finished(c_overlapped_task *task)
{
    c_async_xoverlapped_scope_lock lock;
    s_task_slot *slot = find_task_slot(task);
    if (slot)
        task_block_until_finished(slot);
}

void overlapped_task_terminate(c_overlapped_task *task)
{
    c_async_xoverlapped_scope_lock lock;
    s_task_slot *slot = find_task_slot(task);
    if (slot)
        slot->terminated = true;
}

void overlapped_task_wait_for_all_tasks_to_finish()
{
    for (unsigned long slot_index = 0; slot_index < 64; slot_index++)
    {
        async_xoverlapped_critical_section_enter(24);
        s_task_slot *slot = &g_overlapped_globals.slots[slot_index];
        if (slot->task && slot->task->get_task_state() == 2)
            task_block_until_finished(slot);
        internal_critical_section_leave(24);
    }
}

bool task_is_complete(s_task_slot *task_slot, unsigned long *return_result, unsigned long *__restrict calling_result,
                      unsigned long *__restrict overlapped_error, unsigned long *__restrict overlapped_extended_error,
                      bool debug)
{
    bool complete = false;
    *return_result = 0;
    *calling_result = task_slot->calling_result;
    *overlapped_error = 0;
    *overlapped_extended_error = 0;
    if (task_slot->task->get_task_state() != 1)
    {
        if (task_slot->calling_result != ERROR_IO_PENDING)
        {
            complete = true;
        }
        else
        {
            unsigned long current_time = GetTickCount();
            complete = XHasOverlappedIoCompleted(&task_slot->overlapped);
            g_overlapped_globals.pending_poll = true;
            g_overlapped_globals.pending_poll_time = current_time;
            if (complete)
            {
                *overlapped_error = XGetOverlappedResult(&task_slot->overlapped, return_result, FALSE);
                unsigned long result = *overlapped_error;
                if (result != ERROR_SUCCESS && result != ERROR_IO_INCOMPLETE && result != ERROR_IO_PENDING)
                    *overlapped_extended_error = XGetOverlappedExtendedError(&task_slot->overlapped);
            }
        }
    }
    return complete;
}

extern "C" void task_now_finished(s_task_slot *slot, unsigned long return_result, unsigned long calling_result,
                                  unsigned long error, unsigned long extended_error)
{
    bool successful;
    if (slot->task->get_task_state() == 1)
        successful = false;
    else
        successful = !slot->terminated && slot->task->is_result_successful(calling_result, error, extended_error);
    slot->task->set_task_state_internal(_overlapped_task_state_completing);
    e_overlapped_task_state final_state;
    if (successful)
    {
        final_state = _overlapped_task_state_success;
        slot->task->success(return_result);
    }
    else
    {
        final_state = _overlapped_task_state_failure;
        if (slot->terminated)
            error = 1223;
        slot->task->failure(calling_result, error, extended_error);
    }
    slot->task->complete();
    if (slot->task)
    {
        if (slot->task->task_was_recycled_during_completion())
            slot->task->task_recycled_during_completion(false);
        else if (slot->task->busy())
            slot->task->set_task_state_internal(final_state);
    }
    async_xoverlapped_critical_section_enter(24);
    memset(slot, 0, sizeof(*slot));
    internal_critical_section_leave(24);
}

extern "C" s_task_slot *find_task_slot(c_overlapped_task *task)
{
    s_task_slot *result = 0;
    for (unsigned long slot_index = 0; slot_index < 64; slot_index++)
    {
        if (g_overlapped_globals.slots[slot_index].task == task)
            result = &g_overlapped_globals.slots[slot_index];
    }
    return result;
}

void task_block_until_finished(s_task_slot *task_slot)
{
    unsigned long return_result, calling_result, overlapped_error, overlapped_extended_error;
    while (task_slot->task && !task_is_complete(task_slot, &return_result, &calling_result, &overlapped_error,
                                                &overlapped_extended_error, true))
    {
        overlapped_update();
        SwitchToThread();
    }
    if (task_slot->task)
        task_now_finished(task_slot, return_result, calling_result, overlapped_error, overlapped_extended_error);
}

void overlapped_update()
{
    for (unsigned long slot_index = 0; slot_index < 64; slot_index++)
    {
        {
            // PC port fix: release CS 24 (xoverlapped) before invoking task completion/update callbacks.
            // Callbacks like c_storage_device::success -> c_content_catalogue::begin_enumeration acquire
            // CS 21 (saved_game), while async_main holds CS 21 in content_catalogue_handle_enumeration_step
            // and calls overlapped_task_start_internal (CS 24), causing an AB-BA deadlock at boot.
            async_xoverlapped_critical_section_enter(24);
            s_task_slot *slot = &g_overlapped_globals.slots[slot_index];
            c_overlapped_task *update_task = 0;
            bool finished = false;
            unsigned long return_result = 0, calling_result = 0, overlapped_error = 0, overlapped_extended_error = 0;
            if (slot->task && slot->task->get_task_state() == 2)
            {
                if (task_is_complete(slot, &return_result, &calling_result, &overlapped_error,
                                     &overlapped_extended_error, false))
                {
                    slot->task->set_task_state_internal(_overlapped_task_state_completing);
                    finished = true;
                }
                else
                {
                    update_task = slot->task;
                }
            }
            internal_critical_section_leave(24);
            if (finished)
                task_now_finished(slot, return_result, calling_result, overlapped_error, overlapped_extended_error);
            else if (update_task)
                update_task->update(return_result);
        }
        {
            async_xoverlapped_critical_section_enter(24);
            s_task_slot *slot = &g_overlapped_globals.slots[slot_index];
            if (slot->task && slot->task->get_task_state() == 1)
            {
                long pending_count = 0;
                for (unsigned long index = 0; index < 64; index++)
                {
                    if (g_overlapped_globals.slots[index].task &&
                        g_overlapped_globals.slots[index].task->get_task_state() == 2)
                        pending_count++;
                }
                if (pending_count < 3)
                {
                    unsigned long start_time = GetTickCount();
                    slot->calling_result = slot->task->start(&slot->overlapped);
                    slot->task->set_task_state_internal(_overlapped_task_state_pending);
                    slot->terminated = false;
                    g_overlapped_globals.task_started = true;
                    g_overlapped_globals.task_start_time = start_time;
                }
            }
            internal_critical_section_leave(24);
        }
    }
}

// is any local user signed in with online enabled
bool online_lsp_service_available()
{
    bool result = false;
    long user_index = 0;
    while (user_index < 4 && !result)
    {
        long signin_info[12];
        if (::online_local_xuid_is_online_enabled())
        {
            bool signed_in = false;
            if (overlapped_get_signin_info(user_index, 4, signin_info) == 0)
                signed_in = true;
            if (signed_in)
            {
                result = true;
                break;
            }
        }
        user_index++;
    }
    return result;
}

#pragma optimize("s", on)
// XamUserGetSigninInfo's HRESULT as a Win32 error code

extern "C" unsigned long overlapped_get_signin_info(unsigned long user_index, unsigned long flags, void *signin_info)
{
    unsigned long error;
    long result = XamUserGetSigninInfo(user_index, flags, signin_info);
    if (SUCCEEDED(result))
        error = ERROR_SUCCESS;
    else
        error = HRESULT_FACILITY(result) == FACILITY_WIN32 ? HRESULT_CODE(result) : ERROR_FUNCTION_FAILED;
    return error;
}
