#ifndef SRAM_IMAGE_HH
#define SRAM_IMAGE_HH

#include "prelude.h"
#include "gbaio.h"

struct SramAccess;

// Cartridge SRAM offsets are relative to SRAM_BASE. Bits 0 and 1 of
// present_slots mark the two independent files; last_slot is zero-based.
struct SramImageHeader {
    /* 0x00 */ char signature[32];
    /* 0x20 */ u32 present_slots;
    /* 0x24 */ u32 last_slot;
};

enum {
    SRAM_SAVE_SLOT_COUNT = 2,
    SRAM_SAVE_SLOT_BYTES = (SRAM_SIZE - sizeof(SramImageHeader)) / SRAM_SAVE_SLOT_COUNT
};

EXTERN_C

// Fixed 32-byte header used to identify a valid MFOMT SRAM image.
extern char const gSramImageSignature[32];

u8 IsValidSramImage(struct SramAccess *source);
void InitializeSramImageHeader(struct SramAccess *destination);
u32 GetSramSaveSlotMask(struct SramAccess *source);
u32 GetSramSaveSlotOffset(struct SramAccess const *unused, u32 index);
void MarkSramSaveSlotPresent(struct SramAccess *source, u32 index);
void ClearSramSaveSlotPresent(struct SramAccess *source, u32 index);
void SetLastUsedSramSaveSlot(struct SramAccess *destination, u32 value);
u32 GetLastUsedSramSaveSlot(struct SramAccess *source);


EXTERN_C_END

#endif // SRAM_IMAGE_HH
