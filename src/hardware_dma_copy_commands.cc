#pragma implementation "hardware_dma_copy_commands.cc"
#include "hardware_dma_copy.hh"

bool HardwareDmaCopyLink::Run()
{
    CopyHardwareDma3(source, destination, byte_count);
    return false;
}
