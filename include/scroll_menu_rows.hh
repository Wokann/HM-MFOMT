#ifndef SCROLL_MENU_ROWS_HH
#define SCROLL_MENU_ROWS_HH

#include "allocation_failure.hh"
#include "utility/container_algorithms.hh"
#include "scroll_menu.hh"
#include "hardware_dma_queue.hh"
#include <algorithm>
#include <memory>

template <class Row>
inline void ScrollMenuRows<Row>::Grow(Row * old_end, u32 count,
    Row const & value)
{
    u32 old_size = old_end - first;
    u32 new_size = old_size + std::max(old_size, count);
    Row * replacement = AllocateArrayStorage<Row>(new_size);
    Row * current = replacement;
    current = uninitialized_copy_ptrs(first, old_end, current);
    if (count == 1) {
        std::construct(current, value);
        ++current;
    } else {
        current = uninitialized_fill_n_ptrs(current, count, value);
    }
    std::destroy(first, last);
    if (first != nullptr)
        free(first);
    SetArrayStorage(*this, replacement, current, replacement + new_size);
}

template <class Row>
inline void ScrollMenuRows<Row>::PushBack(Row const & value)
{
    if (last != allocation.end) {
        std::construct(last, value);
        ++last;
    } else {
        Grow(last, 1, value);
    }
}

// Report rows advance the capacity iterator separately from the used range.
// The shorter ScrollMenuRows::Grow changes the page constructor stack layout.
template <class Row>
static inline void GrowReportRows(ScrollMenuRows<Row> * queue, Row * position,
    u32 count, Row const & value)
{
    u32 old_size = position - queue->first;
    u32 new_size = old_size + std::max(old_size, count);
    Row * replacement = AllocateArrayStorage<Row>(new_size);
    Row * end = replacement;
    end = uninitialized_copy_ptrs(queue->first, position, end);
    if (count == 1) {
        std::construct(end, value);
        ++end;
    } else {
        end = std::uninitialized_fill_n(end, count, value);
    }
    // Retain the old range start for destruction. Reusing it at free() changes
    // how agbcp allocates the page labels across this loop.
    Row * const old = queue->first;
    std::destroy(old, queue->last);
    if (queue->first != nullptr)
        free(queue->first);
    Row * capacity_end = replacement;
    std::advance(capacity_end, new_size);
    SetArrayStorage(*queue, replacement, end, capacity_end);
}

template <class Row>
static inline void AppendReportRow(ScrollMenuRows<Row> * queue,
    Row const & value)
{
    if (queue->last != queue->allocation.end) {
        std::construct(queue->last, value);
        ++queue->last;
    } else {
        GrowReportRows(queue, queue->last, 1, value);
    }
}

#endif // SCROLL_MENU_ROWS_HH
