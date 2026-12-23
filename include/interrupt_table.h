#ifndef INTERRUPT_TABLE_H
#define INTERRUPT_TABLE_H

#include "prelude.h"

EXTERN_C

typedef void (*InterruptHandler)(void);

// DispatchInterrupt indexes these tables by the set bit in IE & IF.
enum {
    IRQ_INDEX_VBLANK = 0,
    IRQ_INDEX_HBLANK = 1,
    IRQ_INDEX_VCOUNT = 2,
    IRQ_INDEX_TIMER_0 = 3,
    IRQ_INDEX_TIMER_1 = 4,
    IRQ_INDEX_TIMER_2 = 5,
    IRQ_INDEX_TIMER_3 = 6,
    IRQ_INDEX_SERIAL = 7,
    IRQ_INDEX_DMA_0 = 8,
    IRQ_INDEX_DMA_1 = 9,
    IRQ_INDEX_DMA_2 = 10,
    IRQ_INDEX_DMA_3 = 11,
    IRQ_INDEX_KEYPAD = 12,
    IRQ_INDEX_GAMEPAK = 13,
    IRQ_TABLE_CAPACITY = 16,
};

// Each IRQ slot has a nesting-enable mask and a callback. The ARM dispatcher
// intersects this mask with IE before invoking the corresponding callback.
extern u16 gInterruptNestingMasks[IRQ_TABLE_CAPACITY];
extern InterruptHandler gInterruptHandlers[IRQ_TABLE_CAPACITY];

// Exchange one slot without adding bounds checks absent from the original.
InterruptHandler ExchangeInterruptHandler(u32 index, InterruptHandler handler);
u16 ExchangeInterruptNestingMask(u32 index, u16 value);

EXTERN_C_END

#endif // INTERRUPT_TABLE_H
