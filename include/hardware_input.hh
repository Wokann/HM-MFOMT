#ifndef HARDWARE_INPUT_HH
#define HARDWARE_INPUT_HH

#include "prelude.h"

struct HardwareInputRepeatParameters {
    u16 delay;
    u16 interval;
#ifdef __cplusplus
    HardwareInputRepeatParameters(u16 delay, u16 interval)
        : delay(delay), interval(interval) {}
#endif
};



#ifdef __cplusplus
// A value snapshot of the returned key word, independent of live input state.
// Native readers use both the word and its bytes in GBA little-endian order.
struct HardwareKeySnapshot {
    struct Buttons {
        u32 a : 1;
        u32 b : 1;
        u32 select : 1;
        u32 start : 1;
        u32 right : 1;
        u32 left : 1;
        u32 up : 1;
        u32 down : 1;
        u32 r : 1;
        u32 l : 1;
        u32 unused : 22;
    };

    union {
        u32 value;
        u8 bytes[4];
        Buttons buttons;
    };

    static u32 ShoulderBits(u32 keys, u32 mask)
    {
        u32 shoulders = keys >> 8;
        mask >>= 8;
        mask &= shoulders;
        return mask;
    }

    // Filter the low-byte buttons; shoulder keys occupy the next byte.
    u8 MaskedLowByte(u32 mask) const
    {
        return value & mask;
    }
};

#endif

struct HardwareInputState {
    u16 held;
    u16 held_high_halfword;
    u16 pressed;
    u16 pressed_high_halfword;
    u16 repeated;
    u16 repeat_delay;
    u16 repeat_interval;
    i16 held_frames[10];
#ifdef __cplusplus
    HardwareInputState(u16 delay, u16 interval);
    HardwareInputState(u32 held_value);
    HardwareInputState(u16 delay, u16 interval, u32 held_value);
#endif
};

EXTERN_C

u32 ReadHardwareKeys(void);
u16 * InitializeHardwareHeldKeys(u16 * held);
void AssignHardwareHeldKeys(u16 * held, u32 value);
u32 RefreshHardwareHeldKeys(u16 * held);
struct HardwareInputState * InitializeHardwareInputSnapshot(struct HardwareInputState * input);
struct HardwareInputState * InitializeHardwareInputSnapshotFromKeys(struct HardwareInputState * input, u32 value);
u32 UpdateHardwareKeySnapshot(struct HardwareInputState * input);

u32 UpdateHardwareKeyRepeat(struct HardwareInputState * input);
void SetHardwareKeyRepeatDelay(struct HardwareInputState * input, u16 delay);
void SetHardwareKeyRepeatInterval(struct HardwareInputState * input, u16 interval);

EXTERN_C_END

#endif // HARDWARE_INPUT_HH
