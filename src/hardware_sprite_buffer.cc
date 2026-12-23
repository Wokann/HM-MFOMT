#include "hardware_sprite_buffer.hh"

#include "hardware_dma.hh"
#include "gbaio.h"
#include "gbasvc.h"

// Indexed sprite rendering reads width and height together as a halfword.
struct HardwareSpriteDimensions const gHardwareSpriteDimensions[OAM_SHAPE_COUNT][OAM_SIZE_COUNT]
    SECTION(".rodata.iwram") = {
    { { 8, 8 }, { 16, 16 }, { 32, 32 }, { 64, 64 } },
    { { 16, 8 }, { 32, 8 }, { 32, 16 }, { 64, 32 } },
    { { 8, 16 }, { 8, 32 }, { 16, 32 }, { 32, 64 } },
};

HardwareSpriteBufferState::HardwareSpriteBufferState(u8 initial_sprite_count, u8 initial_matrix_count)
{
    u8 * entry;
    u8 * end;

    this->reset_sprite_count = initial_sprite_count & OAM_SPRITE_INDEX_MASK;
    this->sprite_count = initial_sprite_count & OAM_SPRITE_INDEX_MASK;
    this->reset_matrix_count = initial_matrix_count & OAM_MATRIX_INDEX_MASK;
    this->matrix_count = initial_matrix_count & OAM_MATRIX_INDEX_MASK;
    entry = (u8 *)this->sprites;
    end = (u8 *)(this->sprites + ARRAY_COUNT(this->sprites));
    do {
        entry[1] = 2;
        entry += sizeof(HardwareSpriteOamSlot);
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
            entry += sizeof(HardwareSpriteOamSlot);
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
