#include "interrupt_table.h"

u16 gInterruptNestingMasks[IRQ_TABLE_CAPACITY];
InterruptHandler gInterruptHandlers[IRQ_TABLE_CAPACITY];

static inline void * GetInterruptTableEntry(void * table, u32 index, ptrdiff_t entry_size)
{
    u8 * base = table;
    ptrdiff_t offset = (ptrdiff_t)index * entry_size;
    // This signed form preserves the original Thumb operand order.
    return base - -offset;
}

InterruptHandler ExchangeInterruptHandler(u32 index, InterruptHandler handler)
{
    InterruptHandler * slot = GetInterruptTableEntry(&gInterruptHandlers, index, sizeof(*gInterruptHandlers));
    InterruptHandler previous = *slot;
    *slot = handler;
    return previous;
}

u16 ExchangeInterruptNestingMask(u32 index, u16 value)
{
    u16 * slot = GetInterruptTableEntry(&gInterruptNestingMasks, index, sizeof(*gInterruptNestingMasks));
    u16 previous = *slot;
    *slot = value;
    return previous;
}
