#include "prelude.h"
#include "hardware_manager_lifetimes.hh"
#include "gbaio.h"

HardwareManagerVBlankBinding * gCurrentHardwareVBlankBinding;

void RunHardwareManagerVBlankCommands(void)
{
    HardwareLinkedList * commands = gCurrentHardwareVBlankBinding->commands;
    commands->Run();
}

HardwareManagerVBlankBinding::HardwareManagerVBlankBinding(HardwareLinkedList * const & list)
    : commands(list), guard(INTR_FLAG_VBLANK), previous(this),
      previous_handler(ExchangeInterruptHandler(IRQ_INDEX_VBLANK, RunHardwareManagerVBlankCommands))
{
    AcknowledgeAndEnableInterrupts(INTR_FLAG_VBLANK);
}

HardwareManagerVBlankBinding::~HardwareManagerVBlankBinding()
{
    u16 const previous_interrupts = DisableInterrupts(INTR_FLAG_VBLANK);
    ExchangeInterruptHandler(IRQ_INDEX_VBLANK, previous_handler);
    // Both paths destroy the members. This test preserves agbcp's deletion mask.
    if ((previous_interrupts & INTR_FLAG_VBLANK) == 0)
        return;
}

void AppendHardwareVBlankCommand(HardwareLinkedList * list, HardwareLinkBase * link)
{
    InterruptGuard guard(INTR_FLAG_VBLANK);
    list->HardwareLinkedList::Append(link);
}
