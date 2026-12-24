#ifndef SRAM_ACCESS_HH
#define SRAM_ACCESS_HH

#include "prelude.h"
#include "interrupt.h"

EXTERN_C

// Only write verification sets a flag in the current SRAM implementation.
enum SramAccessStatusFlag {
    SRAM_STATUS_UNKNOWN_BIT_0 = 1 << 0,
    SRAM_STATUS_UNKNOWN_BIT_1 = 1 << 1,
    SRAM_STATUS_UNKNOWN_BIT_2 = 1 << 2,
    SRAM_STATUS_UNKNOWN_BIT_3 = 1 << 3,
    SRAM_STATUS_UNKNOWN_BIT_4 = 1 << 4,
    SRAM_STATUS_UNKNOWN_BIT_5 = 1 << 5,
    SRAM_STATUS_UNKNOWN_BIT_6 = 1 << 6,
    SRAM_STATUS_UNKNOWN_BIT_7 = 1 << 7,
    SRAM_STATUS_WRITE_VERIFY_FAILED = 1 << 8,
    SRAM_STATUS_UNKNOWN_BIT_9 = 1 << 9,
};

// The error/status word and one-time initialization flag belong to the SRAM
// service, not to the unknown per-caller context storage below.
extern u16 gSramAccessStatus;
extern u8 gSramAccessInitialized;

void SramAccessNoOp(void);
// The low two bits of context[4] select Timer 0..3. The other fields remain unknown.
InterruptHandler ExchangeTimerInterruptHandler(u8 const *context, InterruptHandler handler);

EXTERN_C_END

// The startup local and the name-entry core both reserve two words for this
// access context. Its constructor initializes the shared SRAM service;
// the contents of the context itself remain unknown here.
struct SramAccess
{
    u32 access_context_words[2];
#ifdef __cplusplus
    SramAccess();
    static u16 const & GetStatus() { return gSramAccessStatus; }
    // Preserve the native full-SRAM erase: ignore individual write failures.
    bool Erase();
    bool Read(void * destination, u32 offset, u32 size);
    bool Write(u32 offset, void const *source, u32 size);
    void AddStatusFlag(u16 flag);
#endif
};


#endif // SRAM_ACCESS_HH
