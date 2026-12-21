#include "hardware_vblank_binding.hh"

extern struct HardwareLinkedListVTable const __vt_21HardwareInterruptList;

void DestroyVBlankGuardedCommandList(struct HardwareInterruptList * list, u32 flags)
{
    list->list.vtable = &__vt_21HardwareInterruptList;
    ClearHardwareInterruptList(list);
    DestroyHardwareLinkedList(&list->list, flags);
}
