#pragma implementation "ui_text_commands.hh"
#include "ui_text_commands.hh"

bool UiDmaTransferCommand::Run()
{
    UiDmaTransferQueue * const transfers = queue;
    if (!transfers->Empty()) {
        DmaTransferDescriptor * const first = transfers->storage;
        ExecuteBiosTransfers(first, first + transfers->count);
        DmaTransferDescriptor * const last = transfers->storage + transfers->count;
        DmaTransferDescriptor * const range_end = last;
        DmaTransferDescriptor * current = first;
        u32 const saved_count = static_cast<u32 const volatile &>(transfers->count);
        do {
            DmaTransferDescriptor * const entry = current;
            if (entry == range_end)
                break;
            entry->~DmaTransferDescriptor();
        } while (++current != range_end);
        transfers->count = saved_count - (last - first);
    }
    return false;
}

bool UiTextOutputUploadCommand::Run()
{
    UiTextOutputUploadCommand * command = this;
    UploadUiTextOutput(command->output);
    return false;
}
