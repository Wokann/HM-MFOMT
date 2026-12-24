#include "sram_access.hh"
#include "libsram.h"
#include "gbaio.h"

// Shared by the SRAM access contexts; startup zeroes this ordinary BSS.
u16 gSramAccessStatus;
u8 gSramAccessInitialized;

void SramAccessNoOp(void)
{
}

SramAccess::SramAccess()
{
    if (gSramAccessInitialized == 0)
    {
        gSramAccessInitialized = 1;
        gSramAccessStatus = 0;
    }
}

bool SramAccess::Erase()
{
    u8 bytes[8];
    u8 index;
    u32 offset;
    u32 limit;

    for (index = 0; index < sizeof(bytes); index++)
        bytes[index] = 0xFF;

    offset = 0;
    limit = SRAM_SIZE;
    do
    {
        Write(offset, bytes, sizeof(bytes));
        offset += sizeof(bytes);
    } while (offset < limit);

    return true;
}

bool SramAccess::Write(u32 offset, void const *source, u32 size)
{
    gSramAccessStatus = 0;
    if (size == 0)
        return false;

    bool success = true;
    if (WriteSramFastAndVerify(static_cast<u8 const *>(source),
            reinterpret_cast<u8 *>(SRAM_BASE | offset), size) != 0) {
        AddStatusFlag(SRAM_STATUS_WRITE_VERIFY_FAILED);
        success = false;
    }
    return success;
}

bool SramAccess::Read(void *destination, u32 offset, u32 size)
{
    gSramAccessStatus = 0;
    if (size == 0)
        return false;

    ReadSramFast((u8 const *)(SRAM_BASE | offset), static_cast<u8 *>(destination), size);
    return true;
}

InterruptHandler ExchangeTimerInterruptHandler(u8 const *context, InterruptHandler handler)
{
    u32 flags = context[4];
    u32 mask = 3;
    return ExchangeInterruptHandler((flags & mask) + IRQ_INDEX_TIMER_0, handler);
}

void SramAccess::AddStatusFlag(u16 flag)
{
    switch (flag)
    {
    case SRAM_STATUS_UNKNOWN_BIT_0:
        gSramAccessStatus |= SRAM_STATUS_UNKNOWN_BIT_0;
        break;
    case SRAM_STATUS_UNKNOWN_BIT_1:
        gSramAccessStatus |= SRAM_STATUS_UNKNOWN_BIT_1;
        break;
    case SRAM_STATUS_WRITE_VERIFY_FAILED:
    case SRAM_STATUS_UNKNOWN_BIT_9:
        gSramAccessStatus |= flag;
        break;
    case SRAM_STATUS_UNKNOWN_BIT_2:
        gSramAccessStatus |= SRAM_STATUS_UNKNOWN_BIT_2;
        break;
    case SRAM_STATUS_UNKNOWN_BIT_5:
        gSramAccessStatus |= SRAM_STATUS_UNKNOWN_BIT_5;
        break;
    case SRAM_STATUS_UNKNOWN_BIT_3:
        gSramAccessStatus |= SRAM_STATUS_UNKNOWN_BIT_3;
        break;
    case SRAM_STATUS_UNKNOWN_BIT_4:
        gSramAccessStatus |= SRAM_STATUS_UNKNOWN_BIT_4;
        break;
    case SRAM_STATUS_UNKNOWN_BIT_6:
        gSramAccessStatus |= SRAM_STATUS_UNKNOWN_BIT_6;
        break;
    case SRAM_STATUS_UNKNOWN_BIT_7:
        gSramAccessStatus |= SRAM_STATUS_UNKNOWN_BIT_7;
        break;
    }
}
