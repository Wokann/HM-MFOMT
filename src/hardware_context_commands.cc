#pragma implementation "hardware_context_commands.cc"
#include "hardware_context.hh"

bool HardwareDisplayCommand::Run()
{
    WriteHardwareDisplayState(display);
    return false;
}

bool HardwareSpriteBufferCommand::Run()
{
    WriteAndResetHardwareSpriteBuffer(buffer);
    return false;
}

bool HardwareDmaQueueCommand::Run()
{
    HardwareDmaQueue * storage = queue;
    if (!storage->IsEmpty()) {
        ExecuteDmaTransfers(storage->first, storage->first + storage->Size());
        storage->Clear();
    }
    return false;
}
