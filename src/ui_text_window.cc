#include "prelude.h"
#include "new.hh"
#include "gbaio.h"
#include "thumb_register_scope.h"
#include "ui_state.hh"
#pragma implementation "ui_text_window.hh"
#include "ui_text_window.hh"
#include <string.h>

bool UiTextWindowBorderCommand::Run()
{
    u16 entry = ((first_tile + 3) & 0x3FF) | (palette << 12);
    u32 fill = entry | (static_cast<u32>(entry) << 16);
    FillUiTextWindowTilemap(BG_SCREEN_BLOCKS[screen_block], fill);
    DrawUiTextWindowBorder(BG_SCREEN_BLOCKS[screen_block],
        x, 0, width, height, first_tile, palette);
    u32 const bank = palette;
    CpuFastSet(gUiSharedPalette, BG_PLTT_BANKS[bank], PLTT_SIZE_4BPP / sizeof(u32));
    return false;
}

// Use the constructor entry to initialize the packed fields before the list and both commands.
extern "C" UiTextWindow * ConstructUiTextWindow(UiTextWindow * window, i32 x, i32 y,
    u32 width, u32 height, u32 background, u32 screen, u32 palette, u32 mode)
    asm("__12UiTextWindowiiUiUiUiUiUiUi");

extern "C" UiTextWindow * ConstructUiTextWindow(UiTextWindow * window, i32 x, i32 y,
    u32 width, u32 height, u32 background, u32 screen, u32 palette, u32 mode)
{
    enum {
        BackgroundMask = 3,
        ScreenBlockMask = 31,
        PaletteMask = 15,
        ScreenBlockAddressShift = 2,
        FirstTileShift = 9,
        PaletteShift = 3,
        SharedTileOffset = 20,
    };

    window->position.x = x;
    window->position.y = y;
    window->width = width;
    window->height = height;

    // The packed fields overlap across byte, halfword and word updates.
    // Keep each intermediate value for the upload and border commands.
    u8 * const config = reinterpret_cast<u8 *>(&window->presentation);

    u32 background_and_screen;
    {
        u32 const background_index = background & BackgroundMask;
        u8 const configuration = config[0];
        background_and_screen = ~BackgroundMask;
        background_and_screen &= configuration;
        background_and_screen |= background_index;

        u32 const screen_index = (screen & ScreenBlockMask) << ScreenBlockAddressShift;
        background_and_screen &= ~(ScreenBlockMask << ScreenBlockAddressShift);
        background_and_screen |= screen_index;
        config[0] = background_and_screen;
    }

    // Snapshot each packed value before the next overlapping field is written.
    window->presentation.character_block = screen >> 3;
    u32 const character_configuration = *reinterpret_cast<u16 const *>(&window->presentation)
        & ((1u << FirstTileShift) - 1);

    window->presentation.first_tile = (screen & 7) * (BG_SCREEN_SIZE / TILE_SIZE_4BPP) + SharedTileOffset;
    u32 tile_bits;
    memcpy(&tile_bits, &window->presentation, sizeof(tile_bits));

    u32 palette_configuration;
    {
        u32 mask = PaletteMask;
        u32 const palette_bits = (palette & mask) << PaletteShift;
        u8 & palette_byte = config[sizeof(u16)];
        u8 const configuration = palette_byte;
        mask <<= PaletteShift;
        palette_configuration = ~mask;
        palette_configuration &= configuration;
        palette_configuration |= palette_bits;
        palette_byte = palette_configuration;
    }

    window->presentation.mode = mode;
    window->presentation.phase = UiTextWindow::HIDDEN;
    window->presentation.frame = 0;

    new (InPlace, &window->pending_uploads) HardwareLinkedList();

    u32 const character_block = (character_configuration << 23) >> 30;
    u32 tile_state = tile_bits << 13;
    u32 first_tile = tile_state >> 22;
    u32 const tile_index = (character_block << 9) + first_tile;
    // Reuse the tile temporary for the shared graphics transfer count.
    tile_state = gUiSharedTileByteCount >> 5;
    bool const dither = (mode == 1);
    {
        UiTextWindowTileUploadCommand * upload = &window->upload;
        u32 const * source = gUiSharedTiles;
        u32 * destination = BG_VRAM_TILES[tile_index];
        new (InPlace, upload) UiTextWindowTileUploadCommand;
        upload->source = source;
        upload->destination = destination;
        upload->tile_count = tile_state;
        upload->dither = dither;
        upload->phase = 0;
    }
    {
        i32 tile_x = static_cast<i16>(window->position.x) / 8;
        i32 tile_y = static_cast<i16>(window->position.y) / 8;
        u32 const tile_width = window->width >> 3;
        u32 const tile_height = window->height >> 3;
        u8 const screen_block = (background_and_screen << 25) >> 27;
        u32 const palette_bank = (palette_configuration << 25) >> 28;
        new (InPlace, &window->border) UiTextWindowBorderCommand(
            tile_x, tile_y, tile_width, tile_height, screen_block & ScreenBlockMask,
            first_tile, palette_bank);
    }
    return window;
}

// The scroll and mask updates address the staged halfword and saved configuration together.
struct UiTextWindowRegisterStaging {
    HardwareDisplayRegisterValue output;
    u8 background_configuration;
};

static u32 const WindowOpenFrames = 9;

u32 UiTextWindow::Update(HardwareDisplayState * display, HardwareLinkedList * uploads,
    HardwareLinkedList * commands)
{
    enum { EnableWindow0 = 1 << 13, WindowBlend = 1 << 5 };
    u32 const WindowAllLayers = 0x3F;

    UiTextWindowRegisterStaging staging;
    i32 upload_mode;

    switch (presentation.phase) {
    case HIDDEN:
        break;
    case OPENING:
        if (presentation.frame >= WindowOpenFrames)
            presentation.phase = VISIBLE;
        else
            presentation.frame++;
        break;
    case CLOSING:
        if (!presentation.frame)
            presentation.phase = HIDDEN;
        else
            presentation.frame--;
        break;
    }

    HardwareLinkedList * pending = &pending_uploads;
    bool const empty = (pending->first == &pending->sentinel);
    if (!empty)
        uploads->Splice(pending);

    if (presentation.phase) {
        u32 opening_frame;
        u32 window_value = 0;
        // This packed byte supplies both the background index and the screen block.
        u8 const configuration = *reinterpret_cast<u8 const *>(&presentation);
        i32 const layer = presentation.background;

        // DISPCNT and the later blend write both take the display address in r5.
        register HardwareDisplayState * target asm("r5");
        u32 window_bits = EnableWindow0;
        {
            u32 flags = DISPCNT_BG0_ON << layer;
            // Keep the DISPCNT mask and its copy in separate registers.
            u32 mask = window_bits;
            asm ("" : "+r"(window_bits), "+r"(mask));
            flags |= mask;
            target = display;
            target->registers.control.dispcnt |= flags;
        }
        {
            u32 const control_offset = layer * sizeof(display->registers.background_control[0]);
            u32 const scroll_offset = layer * sizeof(display->registers.background_scroll[0]);

            staging.output.value = BGCNT_CHARBASE(presentation.character_block)
                | BGCNT_SCREENBASE(((static_cast<u32>(configuration) << 25) >> 27))
                | BGCNT_MOSAIC;
            display->RegisterAtOffset(control_offset + REG_OFFSET_BG0CNT) = staging.output.value;

            staging.output.value = window_value;
            display->RegisterAtOffset(scroll_offset + REG_OFFSET_BG0HOFS) = staging.output.value;
            {
                UiTextWindowRegisterStaging & saved = staging;
                saved.output.value = -static_cast<i32>(position.y);
                display->RegisterAtOffset(scroll_offset + REG_OFFSET_BG0VOFS) = saved.output.value;
                // Retain the frame register used by both open-size calculations.
                THUMB_REGISTER_SCOPE(4, opening_frame = presentation.frame);
                saved.background_configuration = configuration;
            }
        }

        if (opening_frame >= WindowOpenFrames) {
            staging.output.value = (position.x << 8) | (position.x + width);
            display->registers.window_horizontal[0] = staging.output.value;
            staging.output.value = (position.y << 8) | (position.y + height);
            display->registers.window_vertical[0] = staging.output.value;
        } else {
            window_value = (height * opening_frame) / WindowOpenFrames;
            i32 const y_origin = static_cast<i16>(position.y);
            i32 const y_center = (y_origin + (y_origin + height)) / 2;
            i32 const open_height = window_value;
            i32 const y = y_center - open_height / 2;

            i32 const open_width = (width * opening_frame) / WindowOpenFrames;
            i32 const x_origin = static_cast<i16>(position.x);
            i32 const x_center = (x_origin + (x_origin + width)) / 2;
            i32 const x = x_center - open_width / 2;

            staging.output.value = (static_cast<u32>(x) << 8) | (x + open_width);
            display->registers.window_horizontal[0] = staging.output.value;
            staging.output.value = (static_cast<u32>(y) << 8) | (y + open_height);
            display->registers.window_vertical[0] = staging.output.value;
        }

        staging.output.value = WindowAllLayers;
        display->registers.window_inside = staging.output.value;

        u32 background_mask;
        {
            UiTextWindowRegisterStaging & saved = staging;
            window_value = saved.background_configuration;
            window_value = (window_value << 30) >> 30;
            background_mask = 1u << window_value;
            u32 visible_layers = WindowAllLayers & ~background_mask;
            saved.output.value = visible_layers;
            display->registers.window_outside = saved.output.value;
        }
        upload_mode = presentation.mode;
        if (upload_mode == 2) {
            display->registers.window_inside |= WindowBlend;
            window_bits = background_mask | (1u << 6)
                | (BLDCNT_TGT1_ALL << 8) | (8u << 16) | (8u << 24);
            // Publish BLDCNT and BLDALPHA in one word for the display transfer.
            target = display;
            static_cast<volatile u32 &>(target->registers.blend_word) = window_bits;
        }
        if (upload_mode == 1 && !upload.IsLinked())
            commands->Append(&upload);
    } else {
        display->registers.control.dispcnt &= ~(DISPCNT_BG0_ON << presentation.background);
        if (upload.IsLinked())
            commands->Remove(&upload);
    }
    return presentation.phase;
}

void UiTextWindow::Open()
{
    if (presentation.phase == HIDDEN) {
        u32 copy_mode = presentation.mode;
        if (copy_mode != 1)
            pending_uploads.Append(&upload);
        pending_uploads.Append(&border);
        presentation.frame = 0;
    }
    switch (presentation.phase) {
    case HIDDEN:
    case OPENING:
    case CLOSING:
        presentation.phase = OPENING;
        break;
    case VISIBLE:
        break;
    default:
        break;
    }
}

void UiTextWindow::OpenImmediate()
{
    Open();
    presentation.phase = VISIBLE;
    presentation.frame = WindowOpenFrames;
}

void UiTextWindow::Close()
{
    if (presentation.phase != HIDDEN)
        presentation.phase = CLOSING;
}

void UiTextWindow::CloseImmediate()
{
    if (presentation.phase != HIDDEN)
        presentation.phase = HIDDEN;
}

void UiPosition::Set(u32 x, u32 y)
{
    this->x = x;
    this->y = y;
}

void UiPosition::Offset(u32 dx, u32 dy)
{
    x += dx;
    y += dy;
}

ControlWidget::ControlWidget(i32 x, i32 y, u32 width, u32 height,
    u32 background, u32 screen, u32 palette, u32 mode)
    : state(new UiTextWindow(x, y, width, height, background, screen, palette, mode))
{
}

ControlWidget::~ControlWidget()
{
    delete state;
}

u32 ControlWidget::GetPhase() const
{
    return state->presentation.phase;
}

u32 ControlWidget::Update(HardwareDisplayState * display,
    HardwareLinkedList * uploads, HardwareLinkedList * commands)
{
    return state->Update(display, uploads, commands);
}

void ControlWidget::Open()
{
    state->Open();
}

void ControlWidget::OpenImmediate()
{
    state->OpenImmediate();
}

void ControlWidget::Close()
{
    state->Close();
}

void ControlWidget::CloseImmediate()
{
    state->CloseImmediate();
}

i32 ControlWidget::GetX() const
{
    return static_cast<i16>(state->position.x);
}

i32 ControlWidget::GetY() const
{
    return static_cast<i16>(state->position.y);
}

void ControlWidget::SetPosition(u32 x, u32 y)
{
    state->position.Set(x, y);
}

void ControlWidget::OffsetPosition(u32 x, u32 y)
{
    state->position.Offset(x, y);
}
