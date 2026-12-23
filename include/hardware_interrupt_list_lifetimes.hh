#ifndef HARDWARE_INTERRUPT_LIST_LIFETIMES_HH
#define HARDWARE_INTERRUPT_LIST_LIFETIMES_HH

#include "hardware_interrupt_guard.hh"
#include "gbaio.h"

// Both interrupt management and VBlank retain a copy of these inline methods.
// Their virtual calls and the command list table resolve to the first copy.
inline __attribute__((weak)) HardwareInterruptList::~HardwareInterruptList()
{
    HardwareInterruptList::Clear();
}

inline __attribute__((weak)) void HardwareInterruptList::Clear()
{
    InterruptGuard guard(INTR_FLAG_VBLANK);
    HardwareLinkedList::Clear();
}

#endif // HARDWARE_INTERRUPT_LIST_LIFETIMES_HH
