#pragma implementation "ui_state.cc"
#include "config.h"
#include "obj_palette_collection.hh"
#include "gbaio.h"
#include "constants/dialogue.h"
#include "constants/songs.h"
#include "hardware_display_state.hh"
#include "hardware_input.hh"
#include "hardware_interrupt_guard.hh"
#include "hardware_sound.hh"
#include "thumb_register_scope.h"
#include "prelude.h"
#include "ui_state.hh"
#include "ui_portrait.hh"
#include "ui_text_stream.hh"
#include "ui_graphics_sizes.hh"
#include "ui_text_window.hh"
#include "font.hh"
#include "font_draw.hh"
#include "resource_handle.hh"
#include "sprite_oam.h"
#include "gbasvc.h"
#include <string.h>
#include <algorithm>
#include <new>

// Eight returned parameter bytes; their individual roles are still unknown.
struct UiStateByteParameters {
    u8 * Begin() { return bytes; }
    u8 * End() { return bytes + ARRAY_COUNT(bytes); }
    u8 & operator[](u32 index) { return bytes[index]; }
    u8 bytes[8];
};

// One returned byte; its role is still unknown.
struct UiStateByteValue {
    explicit UiStateByteValue(u8 input) : value(input) {}
    u8 value;
};

// The layout table stores one packed byte per choice. Coordinates address
// three text rows and 28 glyph columns; bit seven has no verified meaning.
struct UiTextLayoutPosition
{
    u8 row : 2;
    u8 column : 5;
    u8 : 1;
} PACKED;

// Navigation receives a halfword key mask by value. The native C++ ABI
// rounds this value object to one word, rather than a scalar u16 argument.
struct UiChoiceKeyState
{
    u16 value;
};

// The empty-string fallback precedes the packed choice positions in ROM.
// The 4-byte type alignment supplies the three trailing ROM padding bytes.
struct UiTextLayoutPositionTable
{
    char empty_string;
    UiTextLayoutPosition positions[UI_CHOICE_LAYOUT_COUNT][UI_CHOICE_SLOT_COUNT];
} ALIGN(4);

extern UiTextLayoutPositionTable const gUiTextLayoutPositionTable;

struct UiResourceChangeFlags
{
    bool active : 1;
    bool changed : 1;
    u8 : 6;
    UiResourceChangeFlags() : active(0), changed(0) {}
};

struct UiWindowSoundFlags
{
    unsigned enabled : 6;
    unsigned : 2;
    UiWindowSoundFlags() : enabled(UI_SOUND_DEFAULT_MASK) {}
};

struct UiStatePayload
{
    UiStatePayload(u32 background, u32 screen, u32 palette_bank, u32 mode,
        ObjTileCollection const & shared, ObjPaletteCollection const & resources);
    ~UiStatePayload();
    void Open();
    void OpenImmediately();
    void SetText(char const *, u16 speed, ScriptTextVariableStore *);
    void SetChoices(char const * first, char const * second, char const * third,
        char const * fourth, char const * fifth, char const * sixth,
        ScriptTextVariableStore *);
    void SetPromptChoices(char const * prompt, char const * first, char const * second,
        char const * third, char const * fourth,
        ScriptTextVariableStore *);
    i32 Update(HardwareInputState *, HardwareSpriteBufferState *, HardwareDisplayState *,
        HardwareLinkedList *, HardwareInterruptList *, HardwareMusicPlayerSlot *);
    void ShowPortrait(u32 index);
    void ShowHeartIndicator(u32 level);
    void HideHeartIndicator();

    unsigned background : 2;
    unsigned screen_block : 5;
    unsigned character_block : 2;
    unsigned first_tile : 10;
    unsigned background_palette : 4;
    unsigned : 9;
    u32 mode;
    i32 state;
    u8 window_animation_frame;
    u8 allow_resume;
    ObjPaletteCollectionEntry palette;
    ObjTileCollectionEntry background_state;
    HardwareLinkedList commands;
    UiDmaTransferQueue records;
    UiDmaTransferCommand records_command;
    UiTextRowOutput output;
    UiTextStream text;
    UiTextOutputUploadCommand output_command;
    UiTextTileCopyCommand tile_copy;
    UiTextWindowSetupCommand window;
    u32 choice_index;
    u32 choice_layout;
    IndexedResourceArchive hand_cursor;
    IndexedResourceArchive choice_cursor;
    IndexedResourceHandle choice_handle;
    ObjTileCollectionEntry choice_state;
    UiResourceChangeFlags portrait_flags;
    u32 portrait_id;
    UiPortraitGroupOwner portrait;
    ObjPaletteCollectionEntry portrait_palette;
    UiResourceChangeFlags nameplate_flags;
    UiTextTileBuffer<UI_NAMEPLATE_COLUMNS_PER_SPRITE> nameplate_tiles[UI_NAMEPLATE_SPRITE_COUNT];
    u8 heart_indicator_visible;
    IndexedResourceArchive heart_indicator_archive;
    IndexedResourceHandle heart_indicator_handle;
    ObjPaletteCollectionEntry heart_indicator_palette;
    UiWindowSoundFlags sound_flags;
};

EC UiTextLayoutPosition GetUiChoiceLayoutPosition(u32 layout, u32 selection);
EC void RenderUiChoiceLabel(UiStatePayload *, UiTextLayoutPosition const &,
    char const *, ScriptTextVariableStore *);
EC i32 MoveUiChoiceSelection(u32 layout, i32 selection, UiChoiceKeyState keys);
EC void HideUiPortrait(UiStatePayload * payload);
EC void HideUiNameplate(UiStatePayload * payload);

inline UiDmaTransferCommand::UiDmaTransferCommand(UiDmaTransferQueue & value) : queue(&value)
{
}

inline UiTextOutputUploadCommand::UiTextOutputUploadCommand(UiTextRowOutput * const & value) : output(value)
{
}

// These inline bodies must be visible to UiStatePayload. The original
// frontend emits their independent entries in reverse definition order.
#pragma interface "ui_state.cc"

inline UiTextTileCopyCommand::UiTextTileCopyCommand(u32 const * source, u32 * destination,
    u32 tile_count, bool alternate_nibbles)
    : HardwareLinkBase(), source(source), destination(destination), tile_count(tile_count),
      nibble_phase(0), alternate_nibbles(alternate_nibbles)
{
}

EC inline UiTextRow * GetUiTextOutputRow(UiTextRowOutput const * object, u32 index)
{
    return object->rows[index].Get();
}

EC inline UiTextRow * GetUiTextOutputRow_2(UiTextRowOutput const * object, u32 index)
{
    return object->rows[index].Get();
}

EC inline int GetUiTextOutputPhysicalRow(UiTextRowOutput const * object, int index)
{
    return GetUiTextPhysicalRow(object, index);
}

inline UiTextRowOutput::UiTextRowOutput(ObjPaletteCollectionEntry * palette,
    ObjTileCollection const & state)
    : palette(palette), cursor_column(0), cursor_row(0), top_row(0), pause_for_upload(0), upload_pending(0), page_has_text(0)
{
    for (int row = 0; row < 3; ++row) {
        rows[row] = new UiTextRow;
        for (int column = 0; column < 7; ++column) {
            UiTextRowEntry & entry = rows[row]->Entry(column);
            entry.state = state.Get(3);
            bool available = entry.state.HasHandle();
            if (available) {
                entry.pixels->Clear();
                // Keep the successful allocation flag live across the buffer clear.
                available = true;
            }
            entry.changed = available;
        }
    }
    upload_pending = 1;
}

EC inline void UploadUiTextRows(UiTextRowOutput * object)
{
    UploadUiTextOutput(object);
}

// Emit the three visible rows, retaining OAM affine coefficients.
EC inline void DrawUiTextRows(UiTextRowOutput * object, HardwareSpriteBufferState * sprites)
{
    i32 palette = object->palette->GetIndex();
    if (palette >= 0) {
        for (int row = 0, y = 107; row <= 2; ++row, y += 17) {
            int index = row + object->top_row;
            if (index > 2) index -= 3;
            UiTextRow * line = object->rows[index].Get();
            for (int column = 0, x = 8; column <= 6; ++column, x += 32) {
                UiTextRowEntry & entry = line->Entry(column);
                HardwareSpriteOamSlot attributes = { { 0 } };
                attributes.bits.mosaic = 1;
                attributes.bits.shape = ST_OAM_H_RECTANGLE;
                attributes.bits.size = ST_OAM_SIZE_2;
                if (entry.state.HasHandle())
                    attributes.bits.tile_index = entry.state.GetTileIndex();
                else
                    attributes.bits.affine_mode = ST_OAM_AFFINE_HIDE;
                // Keep the position and palette writes on a separate OAM slot for the original store order.
                HardwareSpriteOamSlot sprite;
                sprite = attributes;
                sprite.bits.y = y;
                sprite.halfwords.horizontal.x = x;
                sprite.bits.palette_bank = palette;
                sprites->AppendSprite(sprite.bits);
            }
        }
    }
}

EC inline void SetUiTextOutputCursor(UiTextRowOutput * object, u32 x, u32 y)
{
    u32 row = y;
    if (row > 2)
        row %= 3;
    object->cursor_row = row;

    u32 column = x;
    if (column > 27)
        column %= 28;
    object->cursor_column = column;
    object->pause_for_upload = 0;
}

EC inline u8 IsUiTextOutputUploadPending(UiTextRowOutput const * object)
{
    return object->upload_pending;
}

inline UiTextInputAdapter::UiTextInputAdapter(u32 const & pressed, u8 allow_resume)
    : pressed(pressed), allow_resume(allow_resume)
{
}

EC inline bool IsUiTextAdvancePressed(UiTextInputAdapter const * input)
{
    return HasUiTextAdvanceKeys(static_cast<u8>(input->pressed));
}

inline UiTextWindowSetupCommand::UiTextWindowSetupCommand(u32 screen, u32 tile, u32 background, u32 cursor)
    : HardwareLinkBase(), screen_block(screen), first_tile(tile),
      background_palette(background), cursor_palette(cursor)
{
}

UiStatePayload::UiStatePayload(u32 background, u32 screen, u32 palette_bank,
    u32 mode, ObjTileCollection const & shared, ObjPaletteCollection const & resources)
    : background(background), screen_block(screen), character_block(screen >> 3),
      first_tile((screen & 7) * 64 + 20), background_palette(palette_bank),
      mode(mode), state(UI_WINDOW_HIDDEN), window_animation_frame(0), allow_resume(1),
      palette(resources.Get()), background_state(shared.Get(2)),
      commands(), records(), records_command(records), output(&palette, shared),
      text(), output_command(&output),
      tile_copy(gUiSharedTiles,
          (BG_VRAM_TILES + character_block * (BG_CHAR_SIZE / TILE_SIZE_4BPP))[first_tile],
          gUiSharedTileByteCount / TILE_SIZE_4BPP, mode == 1),
      window(screen_block, first_tile, background_palette,
          palette.GetIndex()),
      choice_index(0), hand_cursor(&gUiHandCursorArchive),
      choice_cursor(&gDialogueChoiceCursorArchive),
      choice_handle(&choice_cursor, 0, 256), choice_state(shared.Get(7)),
      portrait_flags(), portrait(), portrait_palette(resources.Get()), nameplate_flags(),
      nameplate_tiles(), heart_indicator_visible(0),
      heart_indicator_archive(&gUiHeartIndicatorArchive),
      heart_indicator_handle(&heart_indicator_archive, 0, 256),
      heart_indicator_palette(resources.Get()), sound_flags()
{
}

UiStatePayload::~UiStatePayload()
{
}

static inline void QueueUiCopy(UiDmaTransferQueue & queue, void const * source,
    void * destination, u32 bytes)
{
    DmaTransferDescriptor transfer;
    transfer.SetCopy(source, destination, bytes);
    u32 const count = queue.count;
    // Bind the descriptor before the capacity check to keep the original stack slot.
    DmaTransferDescriptor const & copy = transfer;
    if (count < ARRAY_COUNT(queue.storage)) {
        DmaTransferDescriptor * const slot = queue.storage + count;
        new (slot) DmaTransferDescriptor(copy);
        ++queue.count;
    }
}

i32 UiStatePayload::Update(HardwareInputState * keys, HardwareSpriteBufferState * sprites,
    HardwareDisplayState * display, HardwareLinkedList * queue,
    HardwareInterruptList * events, HardwareMusicPlayerSlot * sound)
{
    u16 pressed = keys->pressed;
    u16 repeated = keys->repeated;
    UiTextInputAdapter text_input(pressed, allow_resume);

    switch (state)
    {
    case UI_WINDOW_HIDDEN:
    case UI_WINDOW_READY:
        break;
    case UI_WINDOW_OPENING:
        if (window_animation_frame >= UI_WINDOW_ANIMATION_FRAMES) {
            i32 const phase = text.phase;
            switch (phase) {
            case UI_TEXT_STREAM_IDLE:
                state = UI_WINDOW_READY;
                break;
            case UI_TEXT_STREAM_READING:
                state = UI_WINDOW_PRINTING;
                break;
            case UI_TEXT_STREAM_WAITING:
                state = UI_WINDOW_WAITING;
                break;
            }
        } else {
            ++window_animation_frame;
            if (window.IsLinked() && (sound_flags.enabled & UI_SOUND_OPEN)
                && sound && !sound->IsUnpaused())
                sound->Start(AUDIO_SFX_KAPPA_SURPRISE);
        }
        break;
    case UI_WINDOW_CLOSING:
        if (!window_animation_frame)
            state = UI_WINDOW_HIDDEN;
        else
            --window_animation_frame;
        break;
    case UI_WINDOW_PRINTING:
    case UI_WINDOW_WAITING: {
        i32 text_phase = ::UpdateUiTextStream(&text, &output, &text_input);
        switch (text_phase) {
        case UI_TEXT_STREAM_IDLE:
            state = UI_WINDOW_READY;
            break;
        case UI_TEXT_STREAM_READING:
            state = UI_WINDOW_PRINTING;
            break;
        case UI_TEXT_STREAM_WAITING:
            if (state != UI_WINDOW_WAITING) {
                ::InitializeIndexedResourceHandle(&choice_handle, &choice_cursor, 0);
                state = UI_WINDOW_WAITING;
            }
            break;
        }
        if (output.page_has_text) {
            if ((sound_flags.enabled & UI_SOUND_TEXT) && sound)
                sound->StartIfChangedOrPaused(AUDIO_SFX_TEXT_CHARACTER);
            output.page_has_text = 0;
        }
        break;
    }
    case UI_WINDOW_CHOICES: {
        if (!IsUiTextOutputUploadPending(&output)) {
            if (pressed & A_BUTTON) {
                state = UI_WINDOW_READY;
                if ((sound_flags.enabled & UI_SOUND_CONFIRM_CHOICE) && sound)
                    sound->Start(AUDIO_SFX_MENU_CONFIRM);
            } else {
                HardwareKeySnapshot const directions = { repeated };
                u32 const down = directions.buttons.down;
                u32 const up = directions.buttons.up;
                u32 const left = directions.buttons.left;
                u32 const right = directions.buttons.right;
                if ((down ^ up) != (left ^ right)) {
                    u32 old_choice = choice_index;
                    UiChoiceKeyState choice_keys = { repeated };
                    u32 new_choice = ::MoveUiChoiceSelection(choice_layout, old_choice, choice_keys);
                    choice_index = new_choice;
                    if (new_choice != old_choice
                        && (sound_flags.enabled & UI_SOUND_MOVE_CHOICE) && sound)
                        sound->Start(AUDIO_SFX_MENU_CURSOR);
                }
            }
        }
        break;
    }
    }

    {
        HardwareLinkedList * pending = &commands;
        bool const empty = (pending->first == &pending->sentinel);
        if (!empty)
            queue->Splice(pending);
    }

    if (state != UI_WINDOW_HIDDEN) {
        if (state == UI_WINDOW_CHOICES || (state == UI_WINDOW_WAITING && allow_resume)) {
            IndexedResourceUpdateResult update = ::UpdateIndexedResourceHandle(&choice_handle);
            IndexedResourceGroupResult frame = choice_handle.GetGroupData();

            if (update.flags.group_changed) {
                void const * pixels = frame.tiles.GetData();
                u32 tile = background_state.GetTileIndex();
                QueueUiCopy(records, pixels, OBJ_VRAM_TILES[tile], frame.tiles.GetByteCount());
            }

            // The archive stores signed offsets, but the hardware cursor uses unsigned OAM coordinates.
            HardwareSpriteOamEntry cursor = *reinterpret_cast<HardwareSpriteOamEntry const *>(frame.sprites.data);
            if (state == UI_WINDOW_CHOICES) {
                UiTextLayoutPosition const position = GetUiChoiceLayoutPosition(choice_layout, choice_index);
                u32 y = cursor.y + 115;
                cursor.y = y + position.row * 17;
                u32 x = cursor.x + 8;
                cursor.x = x + position.column * 8;
            } else {
                cursor.x = cursor.x + 236;
                cursor.y = cursor.y + 160;
                if (!update.flags.entry_advanced && update.flags.group_changed
                    && (sound_flags.enabled & UI_SOUND_WAIT) && sound)
                    sound->Start(AUDIO_SFX_PAGE_ADVANCE);
            }
            cursor.tile.palette_bank = palette.GetIndex();
            cursor.tile.index = background_state.GetTileIndex();
            cursor.mosaic = 1;
            sprites->AppendSprite(cursor);
        }

        u16 horizontal_scroll = 0;
        u32 layer = background;
        display->registers.control.dispcnt |= (DISPCNT_BG0_ON << layer) | UI_WINDOW_ENABLE_BITS;
        {
            u32 const control_offset = layer * sizeof(display->registers.background_control[0]);
            u32 const scroll_offset = layer * sizeof(display->registers.background_scroll[0]);
            u16 & background_control = display->RegisterAtOffset(control_offset + REG_OFFSET_BG0CNT);
            u32 const flags = background_control;
            WRITE_UI_DISPLAY_HALFWORD(background_control,
                (flags & 0x73) | (BGCNT_SCREENBASE(screen_block) | BGCNT_CHARBASE(character_block)));
            WRITE_UI_DISPLAY_HALFWORD(display->RegisterAtOffset(scroll_offset + REG_OFFSET_BG0HOFS),
                horizontal_scroll);
            WRITE_UI_DISPLAY_HALFWORD(display->RegisterAtOffset(scroll_offset + REG_OFFSET_BG0VOFS), 0xFFB0);
        }
        WRITE_UI_DISPLAY_HALFWORD(display->registers.window_inside, WIN_ALL);
        WRITE_UI_DISPLAY_HALFWORD(display->registers.window_outside, WIN_ALL & ~(1 << layer));

        u32 progress = window_animation_frame;
        if (progress >= UI_WINDOW_ANIMATION_FRAMES) {
            DrawUiTextRows(&output, sprites);

            queue->Append(&output_command);
            WRITE_UI_DISPLAY_HALFWORD(display->registers.window_horizontal[0], 0x00F0);
            WRITE_UI_DISPLAY_HALFWORD(display->registers.window_vertical[0], 0x68A0);

            if (portrait_flags.active
                && choice_state.HasHandle() && portrait_palette.HasHandle()) {
                if (heart_indicator_visible && heart_indicator_palette.HasHandle()) {
                    IndexedResourceUpdateResult update = ::UpdateIndexedResourceHandle(&heart_indicator_handle);
                    IndexedResourceGroupResult frame = heart_indicator_handle.GetGroupData();
                    if (update.flags.group_changed) {
                        IndexedResourceTileRange const * tiles = &frame.tiles;
                        void const * pixels = tiles->data;
                        u32 bytes = tiles->GetByteCount();
                        if (bytes > UI_PANEL_TILE_BYTES)
                            bytes = UI_PANEL_TILE_BYTES;
                        u32 tile = choice_state.GetTileIndex();
                        QueueUiCopy(records, pixels, OBJ_VRAM_TILES[UI_HEART_FIRST_TILE + tile], bytes);

                        IndexedResourcePaletteRange const * palettes = &frame.palettes;
                        void const * colors = palettes->data;
                        bytes = palettes->GetByteCount();
                        if (bytes > PLTT_SIZE_4BPP)
                            bytes = PLTT_SIZE_4BPP;
                        i32 bank = heart_indicator_palette.GetIndex();
                        QueueUiCopy(records, colors, OBJ_PLTT_BANKS[bank], bytes);
                    }
                    IndexedResourceSpriteParameters placement;
                    placement.x = 52;
                    placement.y = 92;
                    placement.tile_offset = choice_state.GetTileIndex() + UI_HEART_FIRST_TILE;
                    placement.palette_offset = heart_indicator_palette.GetIndex();
                    placement.mosaic = 1;
                    ::DrawIndexedResourceSprites(sprites, frame.sprites.Data(), frame.sprites.Count(), &placement);
                }

                IndexedResourceGroupResult frame = portrait.Get();
                if (portrait_flags.changed) {
                    IndexedResourceTileRange const * tiles = &frame.tiles;
                    void const * pixels = tiles->data;
                    u32 bytes = tiles->GetByteCount();
                    if (bytes > UI_PORTRAIT_TILE_BYTES)
                        bytes = UI_PORTRAIT_TILE_BYTES;
                    u32 tile = choice_state.GetTileIndex();
                    QueueUiCopy(records, pixels, OBJ_VRAM_TILES[tile], bytes);

                    IndexedResourcePaletteRange const * palettes = &frame.palettes;
                    void const * colors = palettes->data;
                    bytes = palettes->GetByteCount();
                    if (bytes > PLTT_SIZE_4BPP)
                        bytes = PLTT_SIZE_4BPP;
                    i32 bank = portrait_palette.GetIndex();
                    QueueUiCopy(records, colors, OBJ_PLTT_BANKS[bank], bytes);
                    portrait_flags.changed = false;
                }
                IndexedResourceSpriteParameters placement;
                placement.x = 40;
                placement.y = 104;
                placement.tile_offset = choice_state.GetTileIndex();
                placement.palette_offset = portrait_palette.GetIndex();
                placement.mosaic = 1;
                ::DrawIndexedResourceSprites(sprites, frame.sprites.Data(), frame.sprites.Count(), &placement);
            }

            if (nameplate_flags.active && choice_state.HasHandle()) {
                u16 & window_inside = display->registers.window_inside;
                window_inside |= WIN_ALL << 8;
                display->registers.window_outside |= (WIN_ALL & ~(1 << background)) << 8;
                WRITE_UI_DISPLAY_HALFWORD(display->registers.window_horizontal[1], 0x80F0);
                WRITE_UI_DISPLAY_HALFWORD(display->registers.window_vertical[1], 0x5068);

                if (nameplate_flags.changed) {
                    u32 first_tile = UI_NAMEPLATE_FIRST_TILE + choice_state.GetTileIndex();
                    for (u32 index = 0; index < UI_NAMEPLATE_SPRITE_COUNT; ++index) {
                        QueueUiCopy(records, nameplate_tiles[index].tiles,
                            OBJ_VRAM_TILES[first_tile + index * UI_PANEL_TILE_COUNT], UI_PANEL_TILE_BYTES);
                    }
                    nameplate_flags.changed = false;
                }

                {
                    HardwareSpriteOamEntry sprite = { 0 };
                    sprite.y = 84;
                    sprite.x = 136;
                    sprite.shape = ST_OAM_H_RECTANGLE;
                    sprite.size = ST_OAM_SIZE_2;
                    sprite.tile.index = choice_state.GetTileIndex() + UI_NAMEPLATE_FIRST_TILE;
                    sprite.tile.palette_bank = palette.GetIndex();
                    sprite.mosaic = 1;
                    u32 index = 0;
                    do {
                        sprites->AppendSprite(sprite);
                        sprite.x += UI_NAMEPLATE_COLUMNS_PER_SPRITE * 8;
                        sprite.tile.index += UI_PANEL_TILE_COUNT;
                    } while (++index < UI_NAMEPLATE_SPRITE_COUNT);
                }
            } else {
                WRITE_UI_DISPLAY_HALFWORD(display->registers.window_horizontal[1], 0xF0F0);
                WRITE_UI_DISPLAY_HALFWORD(display->registers.window_vertical[1], 0xA0A0);
            }
        } else {
            i32 height = progress * 56 / UI_WINDOW_ANIMATION_FRAMES;
            i32 y = 132 - height / 2;
            i32 width = progress * 240 / UI_WINDOW_ANIMATION_FRAMES;
            i32 x = 120 - width / 2;
            WRITE_UI_DISPLAY_HALFWORD(display->registers.window_horizontal[0], (x << 8) | (x + width));
            WRITE_UI_DISPLAY_HALFWORD(display->registers.window_vertical[0], (y << 8) | (y + height));
            WRITE_UI_DISPLAY_HALFWORD(display->registers.window_horizontal[1], 0xF0F0);
            WRITE_UI_DISPLAY_HALFWORD(display->registers.window_vertical[1], 0xA0A0);
        }

        if (mode == 2) {
            u16 & window_inside = display->registers.window_inside;
            window_inside |= UI_WINDOW_BLEND_ENABLE;
            u32 blend = (1 << background) | (BLDCNT_TGT1_ALL << 8) | (1 << 6) | (8 << 16) | (8 << 24);
            memcpy(&display->registers.blend_word, &blend, sizeof(blend));
        } else if (mode == 1 && tile_copy.IsLinked() == 0) {
            events->Append(&tile_copy);
        }
        queue->Append(&records_command);
    } else {
        u32 layer = background;
        display->registers.control.dispcnt &= ~((DISPCNT_BG0_ON << layer) | UI_WINDOW_ENABLE_BITS);
        if (mode == 1 && tile_copy.IsLinked())
            events->Remove(&tile_copy);
    }
    return state;
}

void UiStatePayload::Open()
{
    if (state == UI_WINDOW_HIDDEN) {
        output.NextPage();
        if (mode != 1)
            commands.HardwareLinkedList::Append(&tile_copy);
        commands.HardwareLinkedList::Append(&window);
        window_animation_frame = 0;
    }
    if (state < UI_WINDOW_HIDDEN)
        return;
    if (state > UI_WINDOW_CLOSING)
        return;
    state = UI_WINDOW_OPENING;
}

void UiStatePayload::OpenImmediately()
{
    Open();
    state = UI_WINDOW_READY;
    window_animation_frame = 9;
}

extern "C" void BeginUiWindowClose(UiStatePayload * payload)
{
    if (payload->state != UI_WINDOW_HIDDEN)
    {
        payload->state = UI_WINDOW_CLOSING;
    }
}

extern "C" void CloseUiWindowPayloadImmediately(UiStatePayload * payload)
{
    if (payload->state != UI_WINDOW_HIDDEN)
    {
        payload->state = UI_WINDOW_HIDDEN;
    }
}

void UiStatePayload::SetText(char const * message, u16 speed,
    ScriptTextVariableStore * variables)
{
    if (state >= UI_WINDOW_HIDDEN) {
        if (state <= UI_WINDOW_CLOSING)
            OpenImmediately();
        else if (state <= UI_WINDOW_CHOICES)
            output.NextPage();
    }
    SetUiTextStreamText(&text, message, variables);
    SetUiTextStreamSpeed(&text, speed);
    state = UI_WINDOW_PRINTING;
}

void UiStatePayload::SetChoices(char const * first, char const * second,
    char const * third, char const * fourth, char const * fifth, char const * sixth,
    ScriptTextVariableStore * variables)
{
    if (state >= UI_WINDOW_HIDDEN) {
        if (state <= UI_WINDOW_CLOSING)
            OpenImmediately();
        else if (state <= UI_WINDOW_CHOICES)
            output.NextPage();
    }
    // Layouts 0..4 hold two through six choices. Four or more use two columns
    // and the shorter encoded-byte limit. Missing inner slots stay selectable.
    int layout = UI_CHOICE_LAYOUT_6;
    u32 limit = UI_CHOICE_DOUBLE_COLUMN_MAX_BYTES;
    if (sixth == nullptr) {
        layout = UI_CHOICE_LAYOUT_5;
        if (fifth == nullptr) {
            layout = UI_CHOICE_LAYOUT_4;
            if (fourth == nullptr) {
                limit = UI_CHOICE_SINGLE_COLUMN_MAX_BYTES;
                layout = UI_CHOICE_LAYOUT_2;
                if (third != nullptr)
                    ++layout;
            }
        }
    }
    switch (layout) {
    default: layout = UI_CHOICE_LAYOUT_2;
    case UI_CHOICE_LAYOUT_6:
        if (sixth == nullptr || strlen(sixth) > limit)
            sixth = &gUiTextLayoutPositionTable.empty_string;
        // Fall through to validate every earlier optional slot.
    case UI_CHOICE_LAYOUT_5:
        if (fifth == nullptr || strlen(fifth) > limit)
            fifth = &gUiTextLayoutPositionTable.empty_string;
    case UI_CHOICE_LAYOUT_4:
        if (fourth == nullptr || strlen(fourth) > limit)
            fourth = &gUiTextLayoutPositionTable.empty_string;
    case UI_CHOICE_LAYOUT_3:
        if (third == nullptr || strlen(third) > limit)
            third = &gUiTextLayoutPositionTable.empty_string;
    case UI_CHOICE_LAYOUT_2:
        break;
    }
    if (second == nullptr || strlen(second) > limit)
        second = &gUiTextLayoutPositionTable.empty_string;
    if (first == nullptr || strlen(first) > limit)
        first = &gUiTextLayoutPositionTable.empty_string;
    switch (layout) {
    case UI_CHOICE_LAYOUT_6:
        RenderUiChoiceLabel(this, GetUiChoiceLayoutPosition(layout, CHOICE_OPTION_6), sixth, variables);
    case UI_CHOICE_LAYOUT_5:
        RenderUiChoiceLabel(this, GetUiChoiceLayoutPosition(layout, CHOICE_OPTION_5), fifth, variables);
    case UI_CHOICE_LAYOUT_4:
        RenderUiChoiceLabel(this, GetUiChoiceLayoutPosition(layout, CHOICE_OPTION_4), fourth, variables);
    case UI_CHOICE_LAYOUT_3:
        RenderUiChoiceLabel(this, GetUiChoiceLayoutPosition(layout, CHOICE_OPTION_3), third, variables);
    case UI_CHOICE_LAYOUT_2:
        RenderUiChoiceLabel(this, GetUiChoiceLayoutPosition(layout, CHOICE_OPTION_2), second, variables);
        RenderUiChoiceLabel(this, GetUiChoiceLayoutPosition(layout, CHOICE_OPTION_1), first, variables);
        break;
    default:
        layout = UI_CHOICE_LAYOUT_2;
    }
    choice_layout = layout;
    choice_index = CHOICE_OPTION_1;
    state = UI_WINDOW_CHOICES;
    InitializeIndexedResourceHandle(&choice_handle,
        &hand_cursor, 0);
}

void UiStatePayload::SetPromptChoices(char const * prompt, char const * first,
    char const * second, char const * third, char const * fourth,
    ScriptTextVariableStore * variables)
{
    if (prompt == nullptr || strlen(prompt) > UI_CHOICE_PROMPT_MAX_BYTES)
        prompt = &gUiTextLayoutPositionTable.empty_string;
    // Layouts 5..7 reserve the first row for the prompt and hold 2..4 choices.
    int layout = UI_CHOICE_LAYOUT_PROMPT_4;
    u32 limit = UI_CHOICE_DOUBLE_COLUMN_MAX_BYTES;
    if (fourth == nullptr) {
        layout = UI_CHOICE_LAYOUT_PROMPT_3;
        if (third == nullptr) {
            limit = UI_CHOICE_SINGLE_COLUMN_MAX_BYTES;
            layout = UI_CHOICE_LAYOUT_PROMPT_2;
        }
    }
    switch (layout) {
    default: layout = UI_CHOICE_LAYOUT_PROMPT_2;
    case UI_CHOICE_LAYOUT_PROMPT_4:
        if (fourth == nullptr || strlen(fourth) > limit)
            fourth = &gUiTextLayoutPositionTable.empty_string;
    case UI_CHOICE_LAYOUT_PROMPT_3:
        if (third == nullptr || strlen(third) > limit)
            third = &gUiTextLayoutPositionTable.empty_string;
    case UI_CHOICE_LAYOUT_PROMPT_2:
        break;
    }
    if (second == nullptr || strlen(second) > limit)
        second = &gUiTextLayoutPositionTable.empty_string;
    if (first == nullptr || strlen(first) > limit)
        first = &gUiTextLayoutPositionTable.empty_string;
    output.NextPage();
    UiTextLayoutPosition prompt_position = {0, 0};
    RenderUiChoiceLabel(this, prompt_position, prompt, variables);
    switch (layout) {
    case UI_CHOICE_LAYOUT_PROMPT_4:
        RenderUiChoiceLabel(this, GetUiChoiceLayoutPosition(layout, CHOICE_OPTION_4), fourth, variables);
    case UI_CHOICE_LAYOUT_PROMPT_3:
        RenderUiChoiceLabel(this, GetUiChoiceLayoutPosition(layout, CHOICE_OPTION_3), third, variables);
    case UI_CHOICE_LAYOUT_PROMPT_2:
        RenderUiChoiceLabel(this, GetUiChoiceLayoutPosition(layout, CHOICE_OPTION_2), second, variables);
        RenderUiChoiceLabel(this, GetUiChoiceLayoutPosition(layout, CHOICE_OPTION_1), first, variables);
        break;
    default:
        layout = UI_CHOICE_LAYOUT_PROMPT_2;
    }
    choice_layout = layout;
    choice_index = CHOICE_OPTION_1;
    state = UI_WINDOW_CHOICES;
    InitializeIndexedResourceHandle(&choice_handle,
        &hand_cursor, 0);
}

UiTextLayoutPosition GetUiChoiceLayoutPosition(u32 layout, u32 selection)
{
    if (layout >= UI_CHOICE_LAYOUT_COUNT)
        layout = UI_CHOICE_LAYOUT_2;
    if (selection - 1 >= UI_CHOICE_SLOT_COUNT)
        selection = CHOICE_OPTION_1;
    return gUiTextLayoutPositionTable.positions[layout][selection - 1];
}

void RenderUiChoiceLabel(UiStatePayload * payload, UiTextLayoutPosition const & position,
    char const * text, ScriptTextVariableStore * variables)
{
    SetUiTextOutputCursor(&payload->output, position.column, position.row);
    SetUiTextStreamText(&payload->text, text, variables);
    u32 phase;
    do {
        UiTextInput input;
        phase = UpdateUiTextStream(&payload->text, &payload->output, &input);
    } while (phase == UI_TEXT_STREAM_READING);
}

i32 MoveUiChoiceSelection(u32 layout, i32 selection, UiChoiceKeyState keys)
{
    switch (layout) {
    case UI_CHOICE_LAYOUT_2:
    case UI_CHOICE_LAYOUT_PROMPT_2:
        if (keys.value & (DPAD_UP | DPAD_DOWN)) {
            switch (selection) {
            case CHOICE_OPTION_1: return CHOICE_OPTION_2;
            case CHOICE_OPTION_2: return CHOICE_OPTION_1;
            }
        } else if (keys.value & (DPAD_LEFT | DPAD_RIGHT)) {
            return selection;
        }
        break;
    case UI_CHOICE_LAYOUT_3:
        if (keys.value & DPAD_DOWN) {
            switch (selection) {
            case CHOICE_OPTION_1: return CHOICE_OPTION_2;
            case CHOICE_OPTION_2: return CHOICE_OPTION_3;
            case CHOICE_OPTION_3: return CHOICE_OPTION_1;
            }
        } else if (keys.value & DPAD_UP) {
            switch (selection) {
            case CHOICE_OPTION_1: return CHOICE_OPTION_3;
            case CHOICE_OPTION_2: return CHOICE_OPTION_1;
            case CHOICE_OPTION_3: return CHOICE_OPTION_2;
            }
        } else if (keys.value & (DPAD_LEFT | DPAD_RIGHT)) {
            return selection;
        }
        break;
    case UI_CHOICE_LAYOUT_PROMPT_3:
        if (keys.value & DPAD_DOWN) {
            switch (selection) {
            case CHOICE_OPTION_1: return CHOICE_OPTION_2;
            case CHOICE_OPTION_2: return CHOICE_OPTION_1;
            case CHOICE_OPTION_3: return CHOICE_OPTION_2;
            }
        } else if (keys.value & DPAD_UP) {
            switch (selection) {
            case CHOICE_OPTION_1: return CHOICE_OPTION_2;
            case CHOICE_OPTION_2: return CHOICE_OPTION_1;
            case CHOICE_OPTION_3: return CHOICE_OPTION_2;
            }
        } else if (keys.value & (DPAD_LEFT | DPAD_RIGHT)) {
            switch (selection) {
            case CHOICE_OPTION_1: return CHOICE_OPTION_3;
            case CHOICE_OPTION_2: return CHOICE_OPTION_3;
            case CHOICE_OPTION_3: return CHOICE_OPTION_1;
            }
        }
        break;
    case UI_CHOICE_LAYOUT_4:
    case UI_CHOICE_LAYOUT_PROMPT_4:
        if (keys.value & DPAD_DOWN) {
            switch (selection) {
            case CHOICE_OPTION_1: return CHOICE_OPTION_2;
            case CHOICE_OPTION_2: return CHOICE_OPTION_1;
            case CHOICE_OPTION_3: return CHOICE_OPTION_4;
            case CHOICE_OPTION_4: return CHOICE_OPTION_3;
            }
        } else if (keys.value & DPAD_UP) {
            switch (selection) {
            case CHOICE_OPTION_1: return CHOICE_OPTION_2;
            case CHOICE_OPTION_2: return CHOICE_OPTION_1;
            case CHOICE_OPTION_3: return CHOICE_OPTION_4;
            case CHOICE_OPTION_4: return CHOICE_OPTION_3;
            }
        } else if (keys.value & (DPAD_LEFT | DPAD_RIGHT)) {
            switch (selection) {
            case CHOICE_OPTION_1: return CHOICE_OPTION_3;
            case CHOICE_OPTION_2: return CHOICE_OPTION_4;
            case CHOICE_OPTION_3: return CHOICE_OPTION_1;
            case CHOICE_OPTION_4: return CHOICE_OPTION_2;
            }
        }
        break;
    case UI_CHOICE_LAYOUT_5:
        if (keys.value & DPAD_DOWN) {
            switch (selection) {
            case CHOICE_OPTION_1: return CHOICE_OPTION_2;
            case CHOICE_OPTION_2: return CHOICE_OPTION_3;
            case CHOICE_OPTION_3: return CHOICE_OPTION_1;
            case CHOICE_OPTION_4: return CHOICE_OPTION_5;
            case CHOICE_OPTION_5: return CHOICE_OPTION_4;
            }
        } else if (keys.value & DPAD_UP) {
            switch (selection) {
            case CHOICE_OPTION_1: return CHOICE_OPTION_3;
            case CHOICE_OPTION_2: return CHOICE_OPTION_1;
            case CHOICE_OPTION_3: return CHOICE_OPTION_2;
            case CHOICE_OPTION_4: return CHOICE_OPTION_5;
            case CHOICE_OPTION_5: return CHOICE_OPTION_4;
            }
        } else if (keys.value & (DPAD_LEFT | DPAD_RIGHT)) {
            switch (selection) {
            case CHOICE_OPTION_1: return CHOICE_OPTION_4;
            case CHOICE_OPTION_2: return CHOICE_OPTION_5;
            case CHOICE_OPTION_3: return CHOICE_OPTION_5;
            case CHOICE_OPTION_4: return CHOICE_OPTION_1;
            case CHOICE_OPTION_5: return CHOICE_OPTION_2;
            }
        }
        break;
    case UI_CHOICE_LAYOUT_6:
        if (keys.value & DPAD_DOWN) {
            switch (selection) {
            case CHOICE_OPTION_1: return CHOICE_OPTION_2;
            case CHOICE_OPTION_2: return CHOICE_OPTION_3;
            case CHOICE_OPTION_3: return CHOICE_OPTION_1;
            case CHOICE_OPTION_4: return CHOICE_OPTION_5;
            case CHOICE_OPTION_5: return CHOICE_OPTION_6;
            case CHOICE_OPTION_6: return CHOICE_OPTION_4;
            }
        } else if (keys.value & DPAD_UP) {
            switch (selection) {
            case CHOICE_OPTION_1: return CHOICE_OPTION_3;
            case CHOICE_OPTION_2: return CHOICE_OPTION_1;
            case CHOICE_OPTION_3: return CHOICE_OPTION_2;
            case CHOICE_OPTION_4: return CHOICE_OPTION_6;
            case CHOICE_OPTION_5: return CHOICE_OPTION_4;
            case CHOICE_OPTION_6: return CHOICE_OPTION_5;
            }
        } else if (keys.value & (DPAD_LEFT | DPAD_RIGHT)) {
            switch (selection) {
            case CHOICE_OPTION_1: return CHOICE_OPTION_4;
            case CHOICE_OPTION_2: return CHOICE_OPTION_5;
            case CHOICE_OPTION_3: return CHOICE_OPTION_6;
            case CHOICE_OPTION_4: return CHOICE_OPTION_1;
            case CHOICE_OPTION_5: return CHOICE_OPTION_2;
            case CHOICE_OPTION_6: return CHOICE_OPTION_3;
            }
        }
        break;
    }
    return CHOICE_OPTION_1;
}

void UiStatePayload::ShowPortrait(u32 index)
{
    // This yields zero after agbcp lowers the original unsigned range check.
    u32 const first = (index % 2u) / 2u;
    if (index < first || index >= GetUiPortraitCount()) {
        HideUiPortrait(this);
        return;
    }
    if (portrait_flags.active) {
        if (portrait_id == index)
            return;
    } else {
        portrait_flags.active = true;
    }
    portrait.Set(index);
    portrait_id = index;
    portrait_flags.changed = true;
}

extern "C" void HideUiPortrait(UiStatePayload * payload)
{
    payload->portrait_flags.active = 0;
}

// The encoded input must contain 1..12 bytes. Invalid text only disables the
// nameplate. The three sprites each hold four columns of the name.
extern "C" void SetUiNameplateText(UiStatePayload * payload, char const * text)
{
    u32 remaining = text != nullptr ? strlen(text) : 0;
    if (remaining - 1 > UI_NAMEPLATE_TEXT_MAX_BYTES - 1) {
        HideUiNameplate(payload);
        return;
    }
#ifdef UNIFY_REGIONS
    for (u32 i = 0; i < UI_NAMEPLATE_SPRITE_COUNT; ++i)
        payload->nameplate_tiles[i].Clear();

    // A double-width name glyph may span two adjacent four-tile sprites.
    u32 column = 0;
    u32 code = 0;
    while (*text) {
        code = (code << 8) | static_cast<u8>(*text++);
        FontGlyphTiles glyph;
        i32 width = DrawCharacterGlyph(&glyph, code);
        if (!width)
            continue;
        for (i32 half = 0; half < width; ++half, ++column) {
            u32 * tiles = payload->nameplate_tiles[column / UI_NAMEPLATE_COLUMNS_PER_SPRITE].tiles
                + (column % UI_NAMEPLATE_COLUMNS_PER_SPRITE) * FONT_TILE_ROWS;
            CpuFastSet(glyph + half * FONT_TILE_ROWS, tiles, FONT_TILE_ROWS);
            CpuFastSet(glyph + (half + 2) * FONT_TILE_ROWS,
                tiles + UI_NAMEPLATE_COLUMNS_PER_SPRITE * FONT_TILE_ROWS, FONT_TILE_ROWS);
        }
        code = 0;
    }
#else
    char const * cursor = text;
    for (u32 index = 0; index < UI_NAMEPLATE_SPRITE_COUNT; ++index) {
        UiTextTileBuffer<UI_NAMEPLATE_COLUMNS_PER_SPRITE> * buffer = payload->nameplate_tiles + index;
        buffer->Clear();
        if (remaining != 0) {
            char part[UI_NAMEPLATE_CHUNK_BYTES + 1];
            char * output = part;
            do {
                *output++ = *cursor++;
                --remaining;
            } while (remaining != 0 && output != part + UI_NAMEPLATE_CHUNK_BYTES);
            *output = '\0';
            buffer->DrawString(0, 0, part);
        }
    }
#endif
    payload->nameplate_flags.active = 1;
    payload->nameplate_flags.changed = 1;
}

extern "C" void HideUiNameplate(UiStatePayload * payload)
{
    payload->nameplate_flags.active = 0;
}

void UiStatePayload::ShowHeartIndicator(u32 level)
{
    if (level >= heart_indicator_archive.GetEntryDescriptorCount()) {
        HideHeartIndicator();
        return;
    }
    heart_indicator_visible = 1;
    ResolveIndexedResourceHandle(&heart_indicator_handle, level);
}

void UiStatePayload::HideHeartIndicator()
{
    heart_indicator_visible = 0;
}

extern "C" UiStateByteParameters MakeDefaultUiStateParameters()
{
    UiStateByteParameters result;
    std::fill(result.Begin(), result.End(), static_cast<u8>(0));
    result[2] = 1;
    result[3] = 21;
    result[7] = 1;
    return result;
}

extern "C" UiStateByteValue MakeDefaultUiStateByteValue()
{
    return UiStateByteValue(3);
}

UiStateOwner::UiStateOwner(u32 background, u32 screen, u32 palette_bank, u32 mode,
    ObjTileCollection const & shared, ObjPaletteCollection const & resources)
{
    value = new UiStatePayload(background, screen, palette_bank, mode, shared, resources);
}

UiStateOwner::~UiStateOwner()
{
    delete value;
}

i32 UiStateOwner::GetState() const
{
    return value->state;
}

i32 UiStateOwner::Update(HardwareInputState * state,
    HardwareSpriteBufferState * sprites, HardwareDisplayState * display,
    HardwareLinkedList * links, HardwareInterruptList * manager, HardwareMusicPlayerSlot * music) const
{
    return value->Update(state, sprites, display, links, manager, music);
}

EC void OpenUiWindow(UiStateOwner const * object)
{
    object->value->Open();
}

EC void OpenUiWindowImmediately(UiStateOwner const * object)
{
    object->value->OpenImmediately();
}

EC void CloseUiWindow(UiStateOwner const * object)
{
    BeginUiWindowClose(object->value);
}

EC void CloseUiWindowImmediately(UiStateOwner const * object)
{
    CloseUiWindowPayloadImmediately(object->value);
}

EC void SetUiWindowText(UiStateOwner const * object, char const * text)
{
    object->value->SetText(text, 0x100, nullptr);
}

EC void SetUiWindowTextWithVariables(UiStateOwner const * object, char const * text,
    ScriptTextVariableStore * variables)
{
    object->value->SetText(text, 0x100, variables);
}

EC void SetUiWindowTextAtSpeed(UiStateOwner const * object, char const * text, u16 speed)
{
    object->value->SetText(text, speed, nullptr);
}

EC void SetUiWindowTextAtSpeedWithVariables(UiStateOwner const * object, char const * text, u16 speed,
    ScriptTextVariableStore * variables)
{
    object->value->SetText(text, speed, variables);
}

u8 UiStateOwner::DisableResume() const
{
    u8 const previous = value->allow_resume;
    value->allow_resume = 0;
    return previous;
}

u8 UiStateOwner::EnableResume() const
{
    u8 const previous = value->allow_resume;
    value->allow_resume = 1;
    return previous;
}

u32 UiStateOwner::GetChoiceResult() const
{
    if (value->state == UI_WINDOW_CHOICES)
        return 0;
    return value->choice_index;
}

EC void SetUiWindowChoices(UiStateOwner const * object, char const * first, char const * second,
    char const * third, char const * fourth, char const * fifth, char const * sixth,
    ScriptTextVariableStore * variables)
{
    object->value->SetChoices(first, second, third, fourth, fifth, sixth, variables);
}

EC void SetUiWindowPromptChoices(UiStateOwner const * object, char const * prompt, char const * first,
    char const * second, char const * third, char const * fourth,
    ScriptTextVariableStore * variables)
{
    object->value->SetPromptChoices(prompt, first, second, third, fourth, variables);
}

void UiStateOwner::ShowPortrait(u32 index) const
{
    value->ShowPortrait(index);
}

EC void HideUiWindowPortrait(UiStateOwner const * object)
{
    HideUiPortrait(object->value);
}

EC void SetUiWindowNameplate(UiStateOwner const * object, char const * text)
{
    SetUiNameplateText(object->value, text);
}

EC void HideUiWindowNameplate(UiStateOwner const * object)
{
    HideUiNameplate(object->value);
}

void UiStateOwner::ShowHeartIndicator(u32 level) const
{
    value->ShowHeartIndicator(level);
}

void UiStateOwner::HideHeartIndicator() const
{
    value->HideHeartIndicator();
}

EC u32 DisableUiWindowSounds(UiStateOwner const & object, u32 const flag_mask)
{
    UiStatePayload * const data = object.value;
    u32 const old_flags = data->sound_flags.enabled;
    data->sound_flags.enabled &= ~flag_mask;
    return old_flags;
}

EC u32 EnableUiWindowSounds(UiStateOwner const & object, u32 const flag_mask)
{
    UiStatePayload * const data = object.value;
    u32 const old_flags = data->sound_flags.enabled;
    data->sound_flags.enabled |= flag_mask;
    return old_flags;
}

// Keep the native text/table/pointer order. Definitions follow their consumers
// so the old compiler retains accesses through the named pointer/count objects.

UiTextLayoutPositionTable const gUiTextLayoutPositionTable = {
    '\0',
    {
        { {0,  2}, {1,  2}, {0,  0}, {0,  0}, {0,  0}, {0,  0} },
        { {0,  2}, {1,  2}, {2,  2}, {0,  0}, {0,  0}, {0,  0} },
        { {0,  2}, {1,  2}, {0, 16}, {1, 16}, {0,  0}, {0,  0} },
        { {0,  2}, {1,  2}, {2,  2}, {0, 16}, {1, 16}, {0,  0} },
        { {0,  2}, {1,  2}, {2,  2}, {0, 16}, {1, 16}, {2, 16} },
        { {1,  2}, {2,  2}, {0,  0}, {0,  0}, {0,  0}, {0,  0} },
        { {1,  2}, {2,  2}, {1, 16}, {0,  0}, {0,  0}, {0,  0} },
        { {1,  2}, {2,  2}, {1, 16}, {2, 16}, {0,  0}, {0,  0} },
    },
};

u32 const * const gUiSharedTiles = gUiSharedTileData;
u32 const gUiSharedTileByteCount = UI_SHARED_TILE_BYTES;
u16 const * const gUiSharedPalette = gUiSharedPaletteData;
u32 const gUiSharedPaletteByteCount = UI_SHARED_PALETTE_BYTES;
