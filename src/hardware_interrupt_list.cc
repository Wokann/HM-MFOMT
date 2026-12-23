#include "hardware_interrupt_guard.hh"
#include "gbaio.h"

void HardwareInterruptList::Append(HardwareLinkBase * link)
{
    InterruptGuard guard(INTR_FLAG_VBLANK);
    HardwareLinkedList::Append(link);
}

void HardwareInterruptList::Remove(HardwareLinkBase * link)
{
    InterruptGuard guard(INTR_FLAG_VBLANK);
    HardwareLinkedList::Remove(link);
}

void HardwareInterruptList::Splice(HardwareLinkedList * source)
{
    InterruptGuard guard(INTR_FLAG_VBLANK);
    HardwareLinkedList::Splice(source);
}

void HardwareInterruptList::Swap(HardwareLinkedList * other)
{
    InterruptGuard guard(INTR_FLAG_VBLANK);
    HardwareLinkedList::Swap(other);
}
