#pragma implementation "scroll_buffer_upload.hh"
#include "hardware_display_state.hh"
#include "gbaio.h"
#include "scroll_state.hh"
#include "hardware_dma.hh"
#include <string.h>
#include "allocation_failure.hh"

inline void ScrollBufferUploadCommand::SetTransfers(void const * first, void * target, u32 bytes,
    void const * second, void * other_target, u32 other_bytes)
{
    first_source = first;
    first_destination = target;
    first_bytes = bytes;
    second_source = second;
    second_destination = other_target;
    second_bytes = other_bytes;
}

inline ScrollBufferRow * ScrollBufferRowAllocator::Allocate(u32 count) const
{
    return AllocateArrayStorage<ScrollBufferRow>(count);
}

inline ScrollBufferRowStorage::ScrollBufferRowStorage(u32 count,
    ScrollBufferRowAllocator const & allocator)
    : first(nullptr), last(nullptr), allocation(allocator)
{
    first = allocation.Allocate(count);
    last = first;
    allocation.end = first + count;
}

inline ScrollBufferRows::ScrollBufferRows(u32 count)
    : ScrollBufferRowStorage(count, ScrollBufferRowAllocator())
{
    last = uninitialized_fill_n_ptrs(first, count, ScrollBufferRow());
}

ScrollState::ScrollState(u32 count, HardwareLinkedList * commands,
    HardwareDisplayState * display, u16 * destination)
    : commands(commands), display(display), rows(count), upload()
{
    memset(rows.first, 0xFF, count * sizeof(ScrollBufferRow));
    height = count * 8;
    last_rendered_position = 0xFFFF;
    hardware_position = 0;
    scroll_offset = -1;
    position = 0;
    bottom_limit = 160;
    this->destination = destination;
}

extern "C" void UploadScrollBufferRows(ScrollState * state, i32 first, i32 last)
{
    if (state->upload.IsLinked() || (first == 0 && last == 0))
        return;
    // Preserve the original arithmetic for requests wider than one screen block.
    if (last - first > 32)
        first = last + 32;
    u32 wrapped = last & 31;
    i32 count = last - first;
    if (wrapped < static_cast<u32>(count) && wrapped != 0) {
        i32 before_wrap = count - wrapped;
        state->upload.SetTransfers(
            &state->rows[first],
            state->destination + (32 - before_wrap) * 32, before_wrap * 64,
            &state->rows[first + before_wrap],
            state->destination, wrapped * 64);
        state->commands->Append(&state->upload);
    } else {
        state->upload.SetTransfers(
            &state->rows[first],
            state->destination + (first & 31) * 32, count * 64,
            nullptr, nullptr, 0);
        state->commands->Append(&state->upload);
    }
    state->scroll_offset = state->position - state->position % 8;
}

extern "C" void SetScrollPosition(ScrollState * state, i16 position)
{
    if (position + 160 > state->bottom_limit) {
        state->hardware_position = 96;
        return;
    }
    state->hardware_position = position % 256;
    if (state->hardware_position != state->last_rendered_position) {
        u16 offset = state->hardware_position;
        if (state->display != nullptr)
            state->display->SetVerticalOffset(1, offset);
        else
            REG_BG1VOFS = offset;
        state->last_rendered_position = state->hardware_position;
    }
    i32 top = position - 48;
    if (top <= 0 || state->bottom_limit <= 256)
        state->position = 0;
    else if (position + 208 >= state->bottom_limit)
        state->position = state->bottom_limit - 256;
    else
        state->position = top;

    if (state->position != state->scroll_offset) {
        i32 first = 0;
        i32 last = 0;
        if (state->scroll_offset < 0) {
            first = state->position / 8;
            last = (state->position + 256) / 8;
        } else if (state->position > state->scroll_offset) {
            if (state->position - state->scroll_offset > 7) {
                first = (state->scroll_offset + 256) / 8;
                last = (state->position + 256) / 8;
            }
        } else if (state->scroll_offset > state->position) {
            if (state->scroll_offset - state->position > 7) {
                first = state->position / 8;
                last = state->scroll_offset / 8;
            }
        }
        UploadScrollBufferRows(state, first, last);
    }
}

extern "C" void ResetScrollPosition(ScrollState * state, i32 value)
{
    state->last_rendered_position = 0xFFFF;
    state->scroll_offset = -1;
    SetScrollPosition(state, static_cast<i16>(value));
}

extern "C" void ClearScrollBuffer(ScrollState * state)
{
    ScrollBufferRow * first = state->rows.first;
    ScrollBufferRow * last = state->rows.last;
    memset(first, 0xFF, (last - first) * sizeof(ScrollBufferRow));
}

ScrollBufferUploadCommand::~ScrollBufferUploadCommand() {}

bool ScrollBufferUploadCommand::Run()
{
    CopyHardwareDma3(first_source, first_destination, first_bytes);
    if (second_destination != nullptr)
        CopyHardwareDma3(second_source, second_destination, second_bytes);
    return false;
}

extern "C" void SetScrollBottomLimit(ScrollState * state, i16 limit)
{
    if (limit <= state->height)
        state->bottom_limit = limit;
    else
        state->bottom_limit = state->height;
    if (state->bottom_limit < 160)
        state->bottom_limit = 160;
}
