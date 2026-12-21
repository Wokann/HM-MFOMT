#ifndef HARDWARE_DMA_QUEUE_STORAGE_HH
#define HARDWARE_DMA_QUEUE_STORAGE_HH

#include "hardware_context.hh"
#include "utility/algorithm.hh"
#include "allocation_failure.hh"
#include "utility/container_algorithms.hh"

inline void DestroyDmaDescriptors(DmaTransferDescriptor * first, DmaTransferDescriptor * last)
{
    // Preserve the iterator reference used by the container destruction path.
    DmaTransferDescriptor * const & start = first;
    destroy_ptrs(start, last);
}

template<bool KeepBuffer>
inline void HardwareDmaQueue::Grow(DmaTransferDescriptor * old_end, u32 count,
    DmaTransferDescriptor const & value)
{
    u32 old_size = old_end - first;
    u32 new_size = old_size + Max(old_size, count);
    DmaTransferDescriptor * replacement = AllocateArrayStorage<DmaTransferDescriptor>(new_size);
    DmaTransferDescriptor * end = replacement;
    // Capture the active range after allocation and keep its base through destruction.
    DmaTransferDescriptor * begin = KeepBuffer ? static_cast<HardwareDmaQueue volatile *>(this)->first : first;
    end = uninitialized_copy_ptrs(begin, old_end, end);
    if (count == 1) {
        new (end) DmaTransferDescriptor(value);
        ++end;
    } else {
        end = uninitialized_fill_n_ptrs(end, count, value);
    }
    // Keeping the old range through destruction lets agbcp free the saved base directly.
    DmaTransferDescriptor * old_last = last;
    DmaTransferDescriptor * old_first = first;
    DestroyDmaDescriptors(old_first, old_last);
    DmaTransferDescriptor * storage = KeepBuffer ? old_first : first;
    if (storage != nullptr)
        free(storage);
    SetArrayStorage(*this, replacement, end, replacement + new_size);
}

template<bool KeepBuffer>
inline void HardwareDmaQueue::Append(DmaTransferDescriptor const & value)
{
    if (last != allocation.end) {
        new (last) DmaTransferDescriptor(value);
        ++last;
    } else {
        Grow<KeepBuffer>(last, 1, value);
    }
}

inline void HardwareDmaQueue::PushBack(DmaTransferDescriptor const & value)
{
    Append<false>(value);
}

#endif // HARDWARE_DMA_QUEUE_STORAGE_HH
