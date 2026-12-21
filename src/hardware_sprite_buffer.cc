#include "hardware_sprite_buffer.hh"

#include "hardware_dma.hh"
#include "gbaio.h"
#include "gbasvc.h"

// Indexed sprite rendering reads width and height together as a halfword.
struct HardwareSpriteDimensions const gHardwareSpriteDimensions[3][4] SECTION(".rodata.iwram") = {
    { { 8, 8 }, { 16, 16 }, { 32, 32 }, { 64, 64 } },
    { { 16, 8 }, { 32, 8 }, { 32, 16 }, { 64, 32 } },
    { { 8, 16 }, { 8, 32 }, { 16, 32 }, { 32, 64 } },
};

HardwareSpriteBufferState::HardwareSpriteBufferState(u8 byte1, u8 byte3)
{
    u8 * entry;
    u8 * end;

    this->reset_sprite_count = byte1 & 0x7F;
    this->sprite_count = byte1 & 0x7F;
    this->reset_matrix_count = byte3 & 0x1F;
    this->matrix_count = byte3 & 0x1F;
    entry = (u8 *)this->sprites;
    end = (u8 *)(this->sprites + ARRAY_COUNT(this->sprites));
    do {
        entry[1] = 2;
        entry += 8;
    } while (entry != end);
}

void WriteHardwareSpriteBuffer(HardwareSpriteBufferState * object)
{
    CopyHardwareDma3(object->sprites, (void *)OAM, OAM_SIZE);
}

void WriteHardwareSpriteBufferWithBios(HardwareSpriteBufferState * object)
{
    CpuFastSet(object->sprites, (void *)OAM, OAM_SIZE / sizeof(u32));
}

void WritePrioritizedHardwareSpriteBuffer(HardwareSpriteBufferState * state)
{
    HardwareSpriteOamSlot * parameter_cursor = state->sprites;
    HardwareSpriteOamWords * oam = (HardwareSpriteOamWords *)OAM;
    HardwareSpriteOamSlot * end = &state->sprites[state->sprite_count];
    u32 priority = 0;
    do {
        HardwareSpriteOamSlot * entry = state->sprites;
        if (entry != end) {
            do {
                u16 attributes = entry->words.tile_palette;
                if ((attributes & 0x0C00) == priority) {
                    oam->position_and_mode = entry->words.position_and_mode;
                    oam->tile_palette = attributes;
                    oam->affine_coefficient = parameter_cursor->words.affine_coefficient;
                    ++parameter_cursor;
                    ++oam;
                }
                ++entry;
            } while (entry != end);
        }
        priority += 0x400;
    } while (priority <= 0xFFF);

    if (oam != (HardwareSpriteOamWords *)(OAM + OAM_SIZE)) {
        u32 hidden = 0x200;
        HardwareSpriteOamWords * last = (HardwareSpriteOamWords *)(OAM + OAM_SIZE);
        do {
            oam->position_and_mode = hidden;
            oam->affine_coefficient = parameter_cursor->words.affine_coefficient;
            ++parameter_cursor;
            ++oam;
        } while (oam != last);
    }
}

void ResetHardwareSpriteBuffer(HardwareSpriteBufferState * object)
{
    struct HardwareSpriteBufferState * buffer = (struct HardwareSpriteBufferState *)object;
    u8 old_count = buffer->sprite_count;
    u8 new_count = buffer->reset_sprite_count;
    if (old_count > new_count) {
        u8 * entry = (u8 *)(buffer->sprites + new_count);
        u8 * end = (u8 *)(buffer->sprites + old_count);
        do {
            entry[1] = 2;
            entry += 8;
        } while (entry != end);
    }
    buffer->sprite_count = new_count;
    buffer->matrix_count = buffer->reset_matrix_count;
}

void WriteAndResetHardwareSpriteBuffer(HardwareSpriteBufferState * object)
{
    WriteHardwareSpriteBuffer(object);
    ResetHardwareSpriteBuffer(object);
}

void WriteAndResetHardwareSpriteBufferWithBios(HardwareSpriteBufferState * object)
{
    CpuFastSet(object->sprites, (void *)OAM, OAM_SIZE / sizeof(u32));
    ResetHardwareSpriteBuffer(object);
}

void WriteAndResetPrioritizedHardwareSpriteBuffer(HardwareSpriteBufferState * object)
{
    WritePrioritizedHardwareSpriteBuffer(object);
    ResetHardwareSpriteBuffer(object);
}
