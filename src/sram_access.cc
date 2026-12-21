#include "sram_access.hh"

// Shared by the SRAM access contexts; startup zeroes this ordinary BSS.
u16 gSramAccessStatus;
u8 gSramAccessInitialized;
