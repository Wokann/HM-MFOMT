#ifndef HARDWARE_DISPLAY_STATE_HH
#define HARDWARE_DISPLAY_STATE_HH

#include "prelude.h"
#include "gbaio.h"

#ifdef __cplusplus
// Stage a register value in the caller's halfword before updating the display shadow.
#define STAGE_DISPLAY_REGISTER(state, halfword, member, flags) \
    { \
        u16 & output = GetHardwareDisplayState(state)->registers.member; \
        u16 & slot = (halfword); \
        slot = (flags); \
        output = slot; \
    }

// Display writes are halfword-sized even though this compiler rounds a
// standalone C++ value object up to a word.  Store through a halfword
// reference so a field assignment never becomes a wider bitfield update.
inline void WriteHardwareDisplayHalfword(u16 & destination, u16 value)
{
    destination = value;
}

inline u16 ReadHardwareDisplayHalfword(u16 const & value)
{
    return value;
}

inline void WriteHardwareDisplayFlags(u16 & destination, u16 flags)
{
    destination = ReadHardwareDisplayHalfword(flags);
}

inline void WriteHardwareDisplayRegister(u16 & destination, u16 input)
{
    u16 const & value = input;
    destination = value;
}

struct HardwareDisplayRegisterValue {
    u16 value;

    HardwareDisplayRegisterValue() {}

    template<class Integer>
    HardwareDisplayRegisterValue & operator=(Integer input)
    {
        WriteHardwareDisplayHalfword(value, input);
        return *this;
    }

    HardwareDisplayRegisterValue & operator=(u16 const & input)
    {
        WriteHardwareDisplayHalfword(value, input);
        return *this;
    }

    HardwareDisplayRegisterValue(int input)
    {
        WriteHardwareDisplayHalfword(value, input);
    }

    HardwareDisplayRegisterValue(u16 const & input)
    {
        WriteHardwareDisplayHalfword(value, input);
    }

    HardwareDisplayRegisterValue(HardwareDisplayRegisterValue const & input)
    {
        WriteHardwareDisplayHalfword(value, input.value);
    }

};
#endif

struct HardwareDisplayRegisters {
    // Full-word initialization and halfword DISPCNT updates are both native.
    union {
        u32 word;
        u16 dispcnt;
    } control;
    u16 status;
    u16 vcount;
    u16 background_control[4];
    u16 background_scroll[4][2];
    i16 bg2_matrix[4];
    i32 bg2_x;
    i32 bg2_y;
    i16 bg3_matrix[4];
    i32 bg3_x;
    i32 bg3_y;
    u16 window_horizontal[2];
    u16 window_vertical[2];
    u16 window_inside;
    u16 window_outside;
    u16 mosaic;
    // BLDCNT and BLDALPHA can be queued together as one DMA word.
    union {
        u32 blend_word;
        struct {
            u16 control;
            u16 alpha;
        } blend;
    };
    u16 blend_brightness;
};

struct HardwareDisplayState {
    // The shadow uses the same byte offsets as the hardware register block.
    struct HardwareDisplayRegisters registers;
#ifdef __cplusplus
    HardwareDisplayState();

    // Background layers and display tables share the hardware byte offsets.
    u16 & RegisterAtOffset(u32 offset)
    {
        u8 * bytes = reinterpret_cast<u8 *>(&registers);
        return *reinterpret_cast<u16 *>(bytes + offset);
    }

    void SetDisplayFlags(u16 flags)
    {
        registers.control.dispcnt = ReadHardwareDisplayHalfword(flags);
    }

    void SetBackgroundFlags(u32 layer, u16 flags)
    {
        registers.background_control[layer] = ReadHardwareDisplayHalfword(flags);
    }

    void SetHorizontalOffset(u32 layer, u16 offset)
    {
        u16 const & value = offset;
        registers.background_scroll[layer][0] = value;
    }

    void SetVerticalOffset(u32 layer, u16 offset)
    {
        u16 const & value = offset;
        registers.background_scroll[layer][1] = value;
    }

    void SetBlendControl(HardwareDisplayRegisterValue const & control)
    {
        WriteHardwareDisplayHalfword(registers.blend.control, control.value);
    }

    void SetBackgroundX(unsigned int index, HardwareDisplayRegisterValue const & input)
    {
        WriteHardwareDisplayHalfword(registers.background_scroll[index][0],
            ReadHardwareDisplayHalfword(input.value));
    }

    void SetBackgroundY(unsigned int index, HardwareDisplayRegisterValue const & input)
    {
        WriteHardwareDisplayHalfword(registers.background_scroll[index][1],
            ReadHardwareDisplayHalfword(input.value));
    }
#endif
};
#ifdef __cplusplus
// Physical display-register tables select the corresponding CPU shadow field.
inline void WriteHardwareDisplayRegister(HardwareDisplayState & display,
    u32 address, u16 input)
{
    u16 & destination = display.RegisterAtOffset(address - REG_BASE);
    u16 const & value = input;
    destination = value;
}
#endif

EXTERN_C

// Upload the display shadow with DMA, then write BLDY as a halfword.
void WriteHardwareDisplayState(struct HardwareDisplayState * state);
// This original BIOS path ends with a separate BG1 scroll write.
void WriteHardwareDisplayStateWithBios(struct HardwareDisplayState * state);

EXTERN_C_END

#endif // HARDWARE_DISPLAY_STATE_HH
