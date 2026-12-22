#include "main_menu_widget.hh"
#include "main_menu_data.hh"
#include "hardware_input.hh"
#include <new>
#include "sprite_oam.h"
#include "hardware_sound.hh"
#include "font_draw.hh"
#include "ui_text_rows.hh"
#include "constants/songs.h"

MainMenuWidget::MainMenuWidget(u32 background, u32 screen, u32 palette,
    u32 mode, u32 selection)
    : ControlWidget(0, 136, 240, 24, background, screen, palette, mode),
      data(new MainMenuData()), selection(selection), refresh_pending(0),
      blink_frame(1), input_enabled(1)
{
}

MainMenuWidget::~MainMenuWidget()
{
    delete data;
}

u32 MainMenuWidget::Update(HardwareInputState const * input,
    HardwareSpriteBufferState * sprites, HardwareDisplayState * display,
    HardwareLinkedList * uploads, HardwareLinkedList * commands)
{
    return UpdateImpl(input, sprites, display, uploads, commands, nullptr);
}

u32 MainMenuWidget::Update(HardwareInputState const * input,
    HardwareSpriteBufferState * sprites, HardwareDisplayState * display,
    HardwareLinkedList * uploads, HardwareLinkedList * commands,
    HardwareMusicPlayerSlot * music)
{
    return UpdateImpl(input, sprites, display, uploads, commands, music);
}

static inline void DrawMainMenuIcon(MainMenuSpriteResource * resource, u32 x, i32 palette,
                                    HardwareSpriteBufferState * out, HardwareLinkedList * queue)
{
    bool dirty = UpdateIndexedResourceHandle(&resource->handle).flags.group_changed;
    IndexedResourceGroupResult frame = resource->handle.GetGroupData();
    if (dirty)
    {
        void const * source = frame.tiles.data;
        i32 tile = resource->tiles.GetTileIndex();
        u32 size = frame.tiles.GetByteCount();
        resource->upload.QueueCopy(source, OBJ_VRAM_TILES[tile], size, queue);
    }
    // The archive stores signed offsets. Hardware coordinates wrap at 9 and 8 bits.
    HardwareSpriteOamEntry sprite = *reinterpret_cast<HardwareSpriteOamEntry const *>(frame.sprites.data);
    sprite.x += x;
    sprite.y += 150;
    sprite.tile.palette_bank = palette;
    sprite.tile.index = resource->tiles.GetTileIndex();
    sprite.mosaic = 1;
    out->AppendSprite(sprite);
}

u32 MainMenuWidget::UpdateImpl(HardwareInputState const * input, HardwareSpriteBufferState * out,
                               HardwareDisplayState * display, HardwareLinkedList * queue,
                               HardwareLinkedList * commands, HardwareMusicPlayerSlot * music)
{
    i32 phase = ControlWidget::Update(display, queue, commands);
    switch (phase)
    {
    case UiTextWindow::HIDDEN:
    case UiTextWindow::OPENING:
    case UiTextWindow::CLOSING:
        break;
    case UiTextWindow::VISIBLE:
    {
        char const * label = nullptr;
        u32 label_index;
        if (input_enabled)
        {
            HardwareKeySnapshot const repeated = { input->repeated };
            HardwareKeySnapshot const keys(repeated);
            if (keys.buttons.left | keys.buttons.right)
            {
                if (keys.value & DPAD_LEFT)
                {
                    if (selection == 0)
                        selection = ARRAY_COUNT(gMenuEntryLabels) - 1;
                    else
                        selection--;
                }
                else if (keys.value & DPAD_RIGHT)
                {
                    if (selection == ARRAY_COUNT(gMenuEntryLabels) - 1)
                        selection = 0;
                    else
                        selection++;
                }
                if (music)
                    music->Start(AUDIO_SFX_MENU_CURSOR);
                label = gMenuEntryLabels[selection];
                blink_frame = 20;
            }
            else if ((keys.value & A_BUTTON) && music)
                music->Start(AUDIO_SFX_MENU_CONFIRM);
        }

        if (refresh_pending)
        {
            MainMenuData * menu = data;
            MainMenuSpriteResource * cursor = menu->cursor.Get();
            IndexedResourceGroupResult frame = cursor->handle.GetGroupData();
            void const * source = frame.palettes.data;
            u32 palette_index = menu->palette.GetIndex();
            u32 size = frame.palettes.GetByteCount();
            menu->palette_upload.QueueCopy(source, OBJ_PLTT_BANKS[palette_index], size, queue);

            label = gMenuEntryLabels[selection];
            refresh_pending = 0;
        }

        if (--blink_frame == 0)
            blink_frame = 40;
        if (blink_frame <= 19)
        {
            MainMenuData * base = data;
            u32 x = selection * 16 + 16;
            DrawMainMenuIcon(base->cursor.Get(), x, base->palette.GetIndex(), out, queue);
        }
        {
            MainMenuData * base = data;
            for (u32 index = 0; index < ARRAY_COUNT(base->icons); ++index)
            {
                MainMenuSpriteResource * icon = base->icons[index].Get();
                // Keep each icon address live separately across the palette lookup.
                DrawMainMenuIcon(icon + (reinterpret_cast<uptr>(icon) >> 31 >> 1),
                    index * 16 + 16, base->palette.GetIndex(), out, queue);
            }
        }

        MainMenuData * base = data;
        if (label)
        {
            UiTextTileDimensions dimensions(12, 2);
            Clear2DGfxBuffer(dimensions.Pack(), base->label.buffer.tiles, 0);
            UiTextTileDimensions text_dimensions(12, 2);
            DrawStringTo2DGfxBuffer(text_dimensions.Pack(), base->label.buffer.tiles, 0, 0, label);
        }
        i32 palette = base->palette.GetIndex();

        // Keep the non-null test in a word register through the upload loop.
        // Keep the nonzero test branchless before the two row uploads.
        uptr label_address = reinterpret_cast<uptr>(label);
        uptr nonzero_bits = (0 - label_address) | label_address;
        MainMenuLabelRenderer * label_renderer = &base->label;
        bool label_changed = ((nonzero_bits >> 31) != 0);

        HardwareSpriteOamEntry text = {};
        text.size = ST_OAM_SIZE_2;
        text.shape = ST_OAM_H_RECTANGLE;
        text.tile.palette_bank = palette;
        text.y = 142;
        text.mosaic = 1;
        for (label_index = 0; label_index < ARRAY_COUNT(label_renderer->tiles); ++label_index)
        {
            u32 tile = label_renderer->tiles[label_index].GetTileIndex();
            if (label_changed)
            {
                u32 * tile_pixels = label_renderer->buffer.tiles;
                u32 row = 0;
                u32 first_upload = label_index * 2;
                u32 first_tile = label_index * 4;
                while (row < 2)
                {
                    u32 byte_count = 4 * TILE_SIZE_4BPP;
                    u32 offset = first_tile + row * label_renderer->buffer.TileWidth;
                    label_renderer->uploads[first_upload + row].QueueCopy(
                        &tile_pixels[offset * (TILE_SIZE_4BPP / sizeof(u32))],
                        OBJ_VRAM_TILES[tile + row * 4], byte_count, queue);
                    ++row;
                }
            }
            text.tile.index = tile;
            text.x = label_index * 32 + 136;
            out->AppendSprite(text);
        }
        break;
    }
    }
    return phase;
}

void MainMenuWidget::Open()
{
    ControlWidget::Open();
    refresh_pending = 1;
    input_enabled = 1;
}

void MainMenuWidget::OpenImmediate()
{
    ControlWidget::OpenImmediate();
    refresh_pending = 1;
    input_enabled = 1;
}

u32 MainMenuWidget::GetSelection() const
{
    return selection;
}

void MainMenuWidget::DisableInput()
{
    input_enabled = 0;
}
