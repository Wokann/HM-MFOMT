#include "hardware_display_state.hh"

#include "hardware_dma.hh"
#include "gbaio.h"
#include "gbasvc.h"

HardwareDisplayState::HardwareDisplayState()
{
    volatile u16 zero = 0;
    CpuSet((void const *)&zero, this, CPUSET_SRC_FIXED | CPUSET_16BIT
        | (offsetof(HardwareDisplayRegisters, blend_brightness) / sizeof(u16) + 1));
    this->registers.control.word = DISPCNT_FORCED_BLANK;
    {
        u16 clear = 0;
        u16 identity = 0x100;
        this->registers.bg2_matrix[0] = identity;
        this->registers.bg2_matrix[1] = clear;
        this->registers.bg2_matrix[2] = clear;
        this->registers.bg2_matrix[3] = identity;
        this->registers.bg3_matrix[0] = identity;
        this->registers.bg3_matrix[1] = clear;
        this->registers.bg3_matrix[2] = clear;
        this->registers.bg3_matrix[3] = identity;
    }
}

void WriteHardwareDisplayState(struct HardwareDisplayState * object)
{
    CopyHardwareDma3(object, (void *)&REG_DISPCNT,
        offsetof(struct HardwareDisplayRegisters, blend_brightness));
    REG_BLDY = object->registers.blend_brightness;
}

void WriteHardwareDisplayStateWithBios(struct HardwareDisplayState * object)
{
    CpuFastSet(object, (void *)&REG_DISPCNT,
        (REG_OFFSET_WIN0H - REG_OFFSET_DISPCNT) / sizeof(u32));
    CpuSet(object->registers.window_horizontal, (void *)&REG_WIN0H,
        CPUSET_32BIT | ((REG_OFFSET_BLDY - REG_OFFSET_WIN0H) / sizeof(u32)));
    // Keep this routine's distinct final BG1 write; it does not mirror BLDY.
    REG_BG1HOFS = object->registers.background_scroll[1][0];
}
