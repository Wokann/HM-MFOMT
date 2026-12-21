#ifndef HARDWARE_DMA_QUEUE_HH
#define HARDWARE_DMA_QUEUE_HH

#include "hardware_dma_queue_storage.hh"
#include "gbaio.h"
#include <memory>
#include <algorithm>

inline void QueueHardwareDmaTransfer(HardwareDmaQueue * queue, void const * source,
    void * destination, u32 byte_count)
{
    DmaTransferDescriptor transfer;
    transfer.SetCopy(source, destination, byte_count);
    queue->PushBack(transfer);
}

inline void QueueObjTileTransfer(HardwareDmaQueue * queue, void const * source,
    u32 first_tile, u32 tile_offset, u32 byte_count)
{
    DmaTransferDescriptor transfer;
    transfer.SetCopy(source, OBJ_VRAM_TILES[first_tile + tile_offset], byte_count);
    queue->PushBack(transfer);
}

// Report pages and the chicken festival insert descriptors at the end of the range.
// Retain the general insertion path for their original Thumb stack layout.
static inline void GrowDmaTransferRange(HardwareDmaQueue * queue, DmaTransferDescriptor * position,
    u32 count, DmaTransferDescriptor const & value, bool at_end)
{
    u32 old_size = queue->Size();
    u32 new_size = old_size + std::max(old_size, count);
    DmaTransferDescriptor * replacement = AllocateArrayStorage<DmaTransferDescriptor>(new_size);
    DmaTransferDescriptor * end = replacement;
    end = uninitialized_copy_ptrs(queue->first, position, end);
    if (count == 1) {
        std::construct(end, value);
        ++end;
    } else {
        end = std::uninitialized_fill_n(end, count, value);
    }
    if (!at_end) {
        u32 remaining = std::distance(position, queue->last);
        end = uninitialized_copy_ptrs(position, position + remaining, end);
    }
    std::destroy(queue->first, queue->last);
    if (queue->first != nullptr)
        free(queue->first);
    SetArrayStorage(*queue, replacement, end, replacement + new_size);
}

static inline void InsertDmaDescriptor(HardwareDmaQueue * queue,
    DmaTransferDescriptor const & value)
{
    if (queue->last != queue->allocation.end) {
        std::construct(queue->last, value);
        std::advance(queue->last, 1);
    } else {
        GrowDmaTransferRange(queue, queue->last, 1, value, true);
    }
}

static inline void InsertHardwareDmaTransfer(HardwareDmaQueue * queue, void const * source,
    void * destination, u32 byte_count)
{
    DmaTransferDescriptor transfer;
    transfer.SetCopy(source, destination, byte_count);
    InsertDmaDescriptor(queue, transfer);
}

#endif // HARDWARE_DMA_QUEUE_HH
