#include "decimal_text.hh"
#include "config.h"
#include "constants/songs.h"
#include "new_game_data.hh"
#include FOMT_TEXT_INCLUDE(new_game_menu_1.cc)

// Six native rows, each with a label and its two choices. JP shares the numbered
// choices with the control row; overseas ROMs have distinct control text.
extern NewGameMenuLabelRow const gNewGameMenuLabels[NEW_GAME_ROW_COUNT] = {
    { gText_NewGameMenu_Diary          , gText_NewGameMenu_Save          , gText_NewGameMenu_Load },
    { gText_NewGameMenu_Blank          , gText_NewGameMenu_ChoiceNumber1 , gText_NewGameMenu_ChoiceNumber2 },
#if defined(REGION_JP) && !defined(UNIFY_REGIONS)
    { gText_NewGameMenu_ControlSettings, gText_NewGameMenu_ChoiceNumber1 , gText_NewGameMenu_ChoiceNumber2 },
#elif defined(UNIFY_REGIONS) || defined(REGION_US)
    { gText_NewGameMenu_ControlSettings, gText_NewGameMenu_ControlOption1, gText_NewGameMenu_ControlOption2 },
#endif
    { gText_NewGameMenu_ClockDisplay   , gText_NewGameMenu_Yes           , gText_NewGameMenu_No },
    { gText_NewGameMenu_FaceDisplay    , gText_NewGameMenu_Yes           , gText_NewGameMenu_No },
    { gText_NewGameMenu_NameDisplay    , gText_NewGameMenu_Yes           , gText_NewGameMenu_No },
};

#include FOMT_TEXT_INCLUDE(new_game_menu_2.cc)

#include "obj_palette_collection.hh"
#include "prelude.h"
#include "gbaio.h"
#include "new_game_menu.hh"
#include "ui_text_rows.hh"
#include "time_of_day.hh"
#include "calendar.hh"
#include "ui_graphics_sizes.hh"
#include "ui_text_window_border.hh"

#include "hardware_context.hh"
#include "intro_scene.hh"
#include "hardware_blend.hh"
#include "hardware_interrupt_guard.hh"
#include "hardware_sound.hh"
#include "sram_image.hh"
#include <stddef.h>
#include <string.h>

#include <new>

extern char const gCppRuntimeError_NewGameSave[] ALIGN(4) =
    "Error";

#pragma interface "new_game_menu.hh"
inline NewGameLoadedSaveTransition::NewGameLoadedSaveTransition(GameStateSaveImageOwner & owner)
    : state(owner.release()) {}

static inline void AppendSaveSummaryCharacter(FixedStr<127> & text, char const & character)
{
    text.AppendByte(character);
}

void FormatNewGameSaveSlotSummary(NewGameMenuCore *,
    NewGameMenuSaveSlotStatus & output, GameStateSaveImage const * snapshot)
{
    output.text.Clear();
    GameCalendar const & calendar = snapshot->clock.calendar;
    char number[24];
    FormatMenuDecimal(calendar.GetYear(200), number, 0);
#if defined(LANGUAGE_JP)
    output.text += number;
    output.text += gText_NewGameStatus_YearSuffix;
#elif defined(LANGUAGE_US)
    ((output.text += gText_NewGameStatus_YearSuffix) += number)
        += gText_NewGameStatus_SeasonSeparator;
#endif

    char const * const & season = GetCalendarSeasonLabel(calendar.date.GetSeason());
    output.text += season;
#if defined(LANGUAGE_JP)
    output.text += gText_NewGameStatus_SeasonSeparator;
    FormatMenuDecimal(calendar.date.GetDay() + 1, number, 0);
    output.text += number;
    output.text += gText_NewGameStatus_DaySuffix;
#elif defined(LANGUAGE_US)
    FormatMenuDecimal(calendar.date.GetDay() + 1, number, 0);
    output.text += gText_NewGameStatus_DaySuffix;
    output.text += number;
#endif

    output.text += gText_NewGameStatus_OpenParen;
    char const * const & weekday = GetCalendarWeekdayLabel(calendar.GetWeekday().value);
    FixedStr<127> & date = output.text;
    date += weekday;
    date += gText_NewGameStatus_CloseParen;

    AppendSaveSummaryCharacter(output.text, '\r');
    AppendSaveSummaryCharacter(output.text, '\n');
    char const * const & farm = snapshot->farm.GetName();
    output.text += farm;
    output.text += gText_NewGameStatus_FarmSuffix;

    AppendSaveSummaryCharacter(output.text, '\r');
    AppendSaveSummaryCharacter(output.text, '\n');
    char const * const & farmer = snapshot->farmer.GetName();
    output.text += farmer;
}

void RunNewGameMenuOpeningBlend(HardwareContext * core)
{
    GetHardwareDisplayState(&core->state)->SetBlendControl(BLDCNT_TGT1_ALL);
    HardwareBlendObject fade(GetHardwareDisplayState(&core->state));
    fade.blend.Begin(BLEND_STEP_NORMAL, BLEND_MODE_LIGHTEN, 1);
    GetHardwareCommandList(&core->state)->Append(&fade);
    while (fade.IsLinked())
        UpdateHardwareFrame(core);
}

void RunNewGameMenuClosingBlend(HardwareContext * core)
{
    GetHardwareDisplayState(&core->state)->SetBlendControl(BLDCNT_TGT1_ALL);
    HardwareBlendObject fade(GetHardwareDisplayState(&core->state));
    fade.blend.End(BLEND_STEP_NORMAL, BLEND_MODE_LIGHTEN, 1);
    GetHardwareCommandList(&core->state)->Append(&fade);
    while (fade.IsLinked())
        UpdateHardwareFrame(core);
}

void UpdateNewGameMenuUi(NewGameMenuCore * core)
{
    HardwareCoreState * const * hardware = &core->state;
    HardwareCoreState * state = GetHardwareCoreState(hardware);
    HardwareSpriteBufferState * sprites = GetHardwareSpriteBuffer(hardware);
    HardwareDisplayState * display = GetHardwareDisplayState(hardware);
    HardwareLinkedList * links = GetHardwareCommandList(hardware);
    HardwareInterruptList * manager = GetHardwareInterruptList(hardware);
    UiStateOwner const * owner = &core->ui_state;
    HardwareMusicPlayerSlot * music = &core->music_player_1;
    owner->Update(&state->input, sprites, display, links, manager, music);
}

static inline void StoreMenuSpriteAttributes(HardwareSpriteBufferState * buffer,
    u32 index, NewGameMenuSpriteAttributes const & attributes)
{
    HardwareSpriteOamSlot * destination = &buffer->sprites[index & 0x7F];
    memcpy(destination, &attributes,
        offsetof(HardwareSpriteOamRecord, affine_coefficient));
}

void RenderNewGameMenuLabelTiles(NewGameMenuCore *)
{
    u16 (*screen)[32] = BG_VRAM_DATA->screen_rows[29];
    FillHardwareDma3(0, &BG_CHAR_BLOCKS[1][BG_CHAR_SIZE - TILE_SIZE_4BPP],
        TILE_SIZE_4BPP);
    FillHardwareDma3(~u32(0), screen, BG_SCREEN_SIZE);
    UiTextTileBuffer<30, 12> buffer;
    u32 tile = 0;
    // The first tilemap row and two trailing columns keep the cleared blank tile.
    for (u32 y = 0; y < 12; ++y) {
        for (u32 x = 0; x < 30; ++x)
            screen[y + 1][x] = tile++;
    }
    buffer.Clear();
    for (u32 row = 0; row < NEW_GAME_ROW_COUNT; ++row) {
        NewGameMenuLabelRow const & labels = gNewGameMenuLabels[row];
        buffer.DrawString(16, row * 16, labels.label);
        buffer.DrawString(128, row * 16, labels.left_choice);
        buffer.DrawString(192, row * 16, labels.right_choice);
    }
    CopyHardwareDma3(buffer.tiles, BG_CHAR_BLOCKS[0],
        sizeof(buffer.tiles));
}

void SubmitNewGameMenuChoiceSprite(NewGameMenuCore * core, u32 row,
    NewGameMenuSpriteAttributes attributes)
{
    attributes.bits.y += 8 + (row * 2 + 1) * 8;
    attributes.bits.x += core->choices[row] != 0 ? 192 : 128;
    if (row == NEW_GAME_ROW_SAVE_SLOT && core->active_row != NEW_GAME_ROW_SAVE_SLOT)
        attributes.bits.affine_mode = ST_OAM_AFFINE_HIDE;

    HardwareSpriteBufferState * buffer = GetHardwareSpriteBuffer(
        &core->state);
    StoreMenuSpriteAttributes(buffer, row, attributes);
}

void SubmitNewGameMenuCursorSprite(NewGameMenuCore * core, u32 row,
    NewGameMenuSpriteAttributes const initial)
{
    if (row == NEW_GAME_ROW_SAVE_SLOT)
        row = NEW_GAME_ROW_DIARY;
    NewGameMenuSpriteAttributes attributes = initial;
    attributes.bits.y += 8 + (row * 2 + 1) * 8;
    attributes.bits.x += 16;

    HardwareSpriteBufferState * buffer = GetHardwareSpriteBuffer(
        &core->state);
    StoreMenuSpriteAttributes(buffer, NEW_GAME_ROW_COUNT, attributes);
}

void UpdateNewGameMenuStatusText(NewGameMenuCore * core)
{
    char const * text = nullptr;
    switch (core->active_row) {
    case NEW_GAME_ROW_DIARY:
        text = core->choices[NEW_GAME_ROW_DIARY] != 0 ? gText_NewGameStatus_ReadDiary :
            gText_NewGameStatus_WriteDiary;
        break;
    case NEW_GAME_ROW_SAVE_SLOT: {
        bool empty = core->save_slot_status[core->choices[NEW_GAME_ROW_SAVE_SLOT]].IsEmpty();
        if (!empty)
            text = core->save_slot_status[core->choices[NEW_GAME_ROW_SAVE_SLOT]].Data();
        else
            text = gText_NewGameStatus_NoSavedData;
        break;
    }
    case NEW_GAME_ROW_CONTROLS:
        text = gText_NewGameHelp_Controls;
        break;
    case NEW_GAME_ROW_CLOCK:
        text = gText_NewGameHelp_ClockDisplay;
        break;
    case NEW_GAME_ROW_PORTRAIT:
        text = gText_NewGameHelp_FaceDisplay;
        break;
    case NEW_GAME_ROW_NAMEPLATE:
        text = gText_NewGameHelp_NameDisplay;
        break;
    }
    UiStateOwner const * owner = &core->ui_state;
    SetUiWindowTextAtSpeedWithVariables(owner,
        text != nullptr ? text : gText_NewGameMenu_Blank,
        0, nullptr);
}

bool TrySaveNewGameMenuSlot(NewGameMenuCore * core)
{
    if (core->current_save != nullptr) {
        u32 slot = core->choices[NEW_GAME_ROW_SAVE_SLOT];
        u32 offset = GetSramSaveSlotOffset(&core->sram, slot);
        u32 attempts = 3;
        do {
            InterruptGuard guard(INTR_FLAG_KEYPAD);
            if (WriteGameStateSaveImage(core->current_save, &core->sram, offset) == 0) {
                FormatNewGameSaveSlotSummary(core, core->save_slot_status[slot],
                    core->current_save);
                SetUiWindowTextAtSpeedWithVariables(&core->ui_state,
                    core->save_slot_status[slot].Data(), 0, nullptr);
                core->phase = NEW_GAME_MENU_NOTICE;
                core->music_player_2.Start(AUDIO_SFX_MENU_CONFIRM);
                MarkSramSaveSlotPresent(&core->sram, slot);
                SetLastUsedSramSaveSlot(&core->sram, slot);
                return true;
            }
        } while (--attempts != 0);
    }
    SetUiWindowTextAtSpeedWithVariables(&core->ui_state,
        gText_NewGameSave_SaveFailed, 0, nullptr);
    core->phase = NEW_GAME_MENU_NOTICE;
    core->music_player_2.Start(AUDIO_SFX_ERROR);
    return false;
}

bool TryLoadNewGameMenuSlot(NewGameMenuCore * core)
{
    u32 slot = core->choices[NEW_GAME_ROW_SAVE_SLOT];
    u32 offset = GetSramSaveSlotOffset(&core->sram, slot);
    u32 status = 0;
    u32 attempts = 3;
    do {
        InterruptGuard guard(INTR_FLAG_KEYPAD);
        GameStateSaveImageOwner loaded(new GameStateSaveImage(
            core->sram, offset, status));
        if (status == 0) {
            if (core->current_save != nullptr) {
                core->current_save->~GameStateSaveImage();
                if (core->current_save != nullptr)
                    new (core->current_save) GameStateSaveImage(*loaded.get());
            } else {
                core->continuation = new NewGameLoadedSaveTransition(loaded);
            }
            core->music_player_2.Start(AUDIO_SFX_MENU_CONFIRM);
            SetLastUsedSramSaveSlot(&core->sram, slot);
            return true;
        }
        ::operator delete(loaded.release());
    } while (--attempts != 0);

    SetUiWindowTextAtSpeedWithVariables(&core->ui_state,
        gText_NewGameSave_LoadFailed, 0, nullptr);
    core->phase = NEW_GAME_MENU_NOTICE;
    core->music_player_2.Start(AUDIO_SFX_ERROR);
    return false;
}

// The running scene and the title menu read their options from different owners.
static inline void ApplyDisplayOptions(NewGameMenuCore * core, GameDisplayOptions const & display)
{
    NewGameMenuSpriteAttributes const & sprite = core->option_attributes;
    core->choices[NEW_GAME_ROW_CONTROLS] = (display.control_scheme == true);
    SubmitNewGameMenuChoiceSprite(core, NEW_GAME_ROW_CONTROLS, sprite);

    core->choices[NEW_GAME_ROW_CLOCK] = (display.show_clock == false);
    SubmitNewGameMenuChoiceSprite(core, NEW_GAME_ROW_CLOCK, sprite);
    core->choices[NEW_GAME_ROW_PORTRAIT] = (display.show_portrait == false);
    SubmitNewGameMenuChoiceSprite(core, NEW_GAME_ROW_PORTRAIT, sprite);
    core->choices[NEW_GAME_ROW_NAMEPLATE] = (display.show_nameplate == false);
    SubmitNewGameMenuChoiceSprite(core, NEW_GAME_ROW_NAMEPLATE, sprite);
}

NewGameMenuCore::NewGameMenuCore(GameStateSaveImage * save, SceneTransitionOwner next)
    : HardwareContext(HardwareSpriteBufferParameters(NEW_GAME_ROW_COUNT + 1, 0)),
      current_save(save),
      continuation(next),
      ui_state(0, 31, 15, 0, ObjTileCollection(), ObjPaletteCollection()),
      music_player_1(1),
      music_player_2(2),
      resources(&gUiHandCursorArchive),
      state_entry(2),
      option_attributes(),
      selector_resource(&resources, 0, 256),
      active_row(NEW_GAME_ROW_DIARY),
      phase(NEW_GAME_MENU_SELECTION)
{
    IndexedResourceGroupResult group = resources.IndexedResourceArchive::GetGroupData(0);
    option_attributes.archive_record = group.sprites.Data()[0];
    option_attributes.bits.tile.index = state_entry.GetTileIndex();
    option_attributes.bits.tile.palette_bank = resource_entry.GetIndex();
    option_attributes.bits.mosaic = 1;
    selector_attributes = option_attributes;

    for (u32 slot = 0; slot < ARRAY_COUNT(save_slot_status); ++slot) {
        u32 mask = GetSramSaveSlotMask(&sram);
        u32 flag = (1u << slot);
        bool saved = (flag & mask) != 0;
        if (saved) {
            u32 offset = GetSramSaveSlotOffset(&sram, slot);
            u32 status = 0;
            i32 remaining = 3;
            do {
                GameStateSaveImageOwner snapshot(new GameStateSaveImage(sram, offset, status));
                if (status == 0) {
                    FormatNewGameSaveSlotSummary(this, save_slot_status[slot], snapshot.get());
                    saved_display_options[slot] = snapshot.get()->display_options;
                    break;
                }
                // The SRAM constructor has already torn down the failed image.
                ::operator delete(snapshot.release());
            } while (--remaining != -1);
        }
    }

    u32 last_save_slot = GetLastUsedSramSaveSlot(&sram);
    if (current_save != nullptr) {
        choices[NEW_GAME_ROW_DIARY] = 0;
        choices[NEW_GAME_ROW_SAVE_SLOT] = last_save_slot != 0;
        ApplyDisplayOptions(this, current_save->display_options);
    } else {
        active_row = NEW_GAME_ROW_SAVE_SLOT;
        choices[NEW_GAME_ROW_DIARY] = 1;
        choices[NEW_GAME_ROW_SAVE_SLOT] = last_save_slot != 0;
        ApplyDisplayOptions(this, saved_display_options[choices[NEW_GAME_ROW_SAVE_SLOT]]);
    }
}

// The zero high halfword keeps the input masks live until register allocation.
static inline u32 MenuKeyHighHalf(u32 value)
{
    return static_cast<u32>(static_cast<u16>(value)) >> 16;
}

SceneTransitionOwner RunNewGameMenuCore(NewGameMenuCore * core)
{
    EnableHardwareForcedBlank(core);
    u32 choice_mask = 1;
    HardwareDisplayState * display = GetHardwareDisplayState(&core->state);
    display->SetDisplayFlags(DISPCNT_OBJ_1D_MAP | DISPCNT_BG2_ON | DISPCNT_BG3_ON | DISPCNT_OBJ_ON);
    CopyHardwareDma3(gUiSharedPalette, BG_PLTT_BANKS[0], gUiSharedPaletteByteCount);
    display->SetBackgroundFlags(3,
        BGCNT_PRIORITY(0) | BGCNT_CHARBASE(3) | BGCNT_MOSAIC | BGCNT_SCREENBASE(30));
    CopyHardwareDma3(gUiSharedTiles, BG_CHAR_BLOCKS[3], gUiSharedTileByteCount);
    DrawUiTextWindowBorder(BG_SCREEN_BLOCKS[30], 0, 0, 30, 20, 0, 0);
    display->SetBackgroundFlags(2, BGCNT_PRIORITY(0) | BGCNT_MOSAIC | BGCNT_SCREENBASE(29));

    RenderNewGameMenuLabelTiles(core);
    DisableUiWindowSounds(core->ui_state, UI_SOUND_TEXT | UI_SOUND_WAIT | UI_SOUND_CONFIRM_CHOICE);
    OpenUiWindowImmediately(&core->ui_state);
    UpdateNewGameMenuUi(core);
    u16 const background0 = display->registers.background_control[0];
    WriteHardwareDisplayHalfword(display->registers.background_control[0], background0 | BGCNT_MOSAIC);
    UpdateNewGameMenuStatusText(core);

    IndexedResourceGroupResult group = core->resources.IndexedResourceArchive::GetGroupData(0);
    CopyHardwareDma3(group.tiles.GetData(),
        OBJ_VRAM_TILES[core->state_entry.GetTileIndex()],
        UI_HAND_CURSOR_TILE_BYTES);
    CopyHardwareDma3(group.palettes.GetData(),
        OBJ_PLTT_BANKS[core->resource_entry.GetIndex()],
        PLTT_SIZE_4BPP);

    u32 row;
    for (row = 0; row < NEW_GAME_ROW_COUNT; row++)
        SubmitNewGameMenuChoiceSprite(core, row, core->option_attributes);
    RunNewGameMenuOpeningBlend(core);

    NewGameMenuPhase * phase = &core->phase;
    char const * const yes = gText_NewGameMenu_Yes_2;
    char const * const no = gText_NewGameMenu_No_2;

    for (;;) {
        UpdateHardwareFrame(core);
        UpdateHardwareInput(&core->state);
        UpdateNewGameMenuUi(core);
        u32 keys = GetHardwareRepeatedKeys(&core->state);

        NewGameMenuPhase * current_phase = phase;
        switch (*current_phase) {
        case NEW_GAME_MENU_SELECTION: {
            if (UpdateIndexedResourceHandle(&core->selector_resource).flags.group_changed) {
                HardwareSpriteOamRecord const & sprite =
                    core->selector_resource.GetGroupData().sprites.Data()[0];
                // Copy the raw OAM byte without sign-extending the Y bitfield.
                core->selector_attributes.bits.y = static_cast<u32>(sprite.y) & 0xff;
                core->selector_attributes.bits.x = sprite.x;

                u32 const & active_row = core->active_row;
                SubmitNewGameMenuChoiceSprite(core, active_row, core->selector_attributes);
                SubmitNewGameMenuCursorSprite(core, active_row,
                    core->current_save ? core->selector_attributes : core->option_attributes);
            }

            u32 const key_high = MenuKeyHighHalf(keys);
            u32 first_option = NEW_GAME_ROW_CONTROLS + key_high;
            u8 cancel = static_cast<u8>(keys & B_BUTTON);
            if (cancel) {
                if (core->current_save) {
                    if (core->active_row != NEW_GAME_ROW_SAVE_SLOT)
                        break;
                    core->music_player_2.Start(AUDIO_SFX_MENU_CANCEL);
                    core->active_row = NEW_GAME_ROW_DIARY;
                    UpdateNewGameMenuStatusText(core);
                    SubmitNewGameMenuChoiceSprite(core, NEW_GAME_ROW_SAVE_SLOT, core->option_attributes);
                    SubmitNewGameMenuChoiceSprite(core, NEW_GAME_ROW_DIARY, core->selector_attributes);
                    continue;
                }
                core->music_player_2.Start(AUDIO_SFX_MENU_CANCEL);
                HardwareMusicPlayerSlot(0).FadeOut(2);
                break;
            }

            choice_mask = A_BUTTON + MenuKeyHighHalf(keys >> 1);
            if (keys & A_BUTTON) {
                i32 active_row = core->active_row;
                if (active_row == NEW_GAME_ROW_DIARY) {
                    core->active_row = NEW_GAME_ROW_SAVE_SLOT;
                    SubmitNewGameMenuChoiceSprite(core, NEW_GAME_ROW_DIARY, core->option_attributes);
                    SubmitNewGameMenuChoiceSprite(core, NEW_GAME_ROW_SAVE_SLOT, core->selector_attributes);
                    UpdateNewGameMenuStatusText(core);
                    core->music_player_2.Start(AUDIO_SFX_MENU_CONFIRM);
                    continue;
                }
                if (active_row != NEW_GAME_ROW_SAVE_SLOT)
                    continue;

                u8 slot = core->choices[NEW_GAME_ROW_SAVE_SLOT];
                u8 read_diary = core->choices[NEW_GAME_ROW_DIARY];
                if (read_diary) {
                    if (core->save_slot_status[slot].IsEmpty() != choice_mask) {
                        SetUiWindowPromptChoices(&core->ui_state, gText_NewGameSave_LoadPrompt,
                            yes, no, nullptr, nullptr, nullptr);
                        *phase = static_cast<NewGameMenuPhase>(NEW_GAME_MENU_LOAD_CONFIRMATION + key_high);
                    } else {
                        SetUiWindowTextAtSpeedWithVariables(&core->ui_state, gText_NewGameStatus_NoSavedData, 0, 0);
                        *phase = NEW_GAME_MENU_NOTICE;
                        core->music_player_2.Start(AUDIO_SFX_ERROR);
                    }
                    continue;
                }
                if (core->save_slot_status[slot].IsEmpty() == choice_mask) {
                    TrySaveNewGameMenuSlot(core);
                    continue;
                }
                SetUiWindowPromptChoices(&core->ui_state, gText_NewGameSave_OverwritePrompt,
                    yes, no, nullptr, nullptr, nullptr);
                *phase = NEW_GAME_MENU_SAVE_CONFIRMATION;
                continue;
            }

            u32 right_key;
            u32 left_key;
            {
                u32 horizontal_keys = keys + MenuKeyHighHalf(keys >> 3);
                right_key = horizontal_keys << 27;
                horizontal_keys <<= 26;
                left_key = horizontal_keys;
            }
            if ((right_key >> 31) != (left_key >> 31)) {
                u8 choice = core->choices[core->active_row];
                choice ^= choice_mask;
                core->choices[core->active_row] = choice;
                GameStateSaveImage * save = core->current_save;
                u32 * active_row = &core->active_row;
                if (save) {
                    switch (*active_row) {
                    case NEW_GAME_ROW_DIARY:
                    case NEW_GAME_ROW_SAVE_SLOT:
                        UpdateNewGameMenuStatusText(core);
                        break;
                    case NEW_GAME_ROW_CONTROLS: {
                        GameStateSaveImage * current = core->current_save;
                        u32 enabled = (choice != 0);
                        current->display_options.control_scheme = enabled;
                        break;
                    }
                    case NEW_GAME_ROW_CLOCK: {
                        GameStateSaveImage * current = core->current_save;
                        u32 enabled = 1;
                        if (choice)
                            enabled = 0;
                        current->display_options.show_clock = enabled;
                        break;
                    }
                    case NEW_GAME_ROW_PORTRAIT: {
                        GameStateSaveImage * current = core->current_save;
                        u32 enabled = 1;
                        if (choice)
                            enabled = 0;
                        current->display_options.show_portrait = enabled;
                        break;
                    }
                    case NEW_GAME_ROW_NAMEPLATE: {
                        GameStateSaveImage * current = core->current_save;
                        u32 enabled = 1;
                        if (choice)
                            enabled = 0;
                        current->display_options.show_nameplate = enabled;
                        break;
                    }
                    }
                } else {
                    UpdateNewGameMenuStatusText(core);

                    u32 slot = core->choices[NEW_GAME_ROW_SAVE_SLOT];
                    // Form the slot stride before adding the saved options offset.
                    u32 const offset = slot * sizeof(GameDisplayOptions);
                    uptr address = offset + reinterpret_cast<uptr>(core);
                    address += offsetof(NewGameMenuCore, saved_display_options);
                    GameDisplayOptions const * options = reinterpret_cast<GameDisplayOptions const *>(address);
                    u8 const * flags = reinterpret_cast<u8 const *>(options);
                    {
                        // The control choice reads the packed word, while the other choices read its low byte.
                        u8 control_choice = 0;
                        if (options->control_scheme != 0) {
                            control_choice = 1;
                            // Keep the initializer's row counter live on this path.
                            row = 7;
                        }
                        core->choices[NEW_GAME_ROW_CONTROLS] = control_choice;
                    }
                    SubmitNewGameMenuChoiceSprite(core, NEW_GAME_ROW_CONTROLS, core->option_attributes);

                    // The byte store discards the high copy of hidden. Multiplication keeps
                    // agbcp from folding the XOR and AND into a single BIC.
                    {
                        u32 const hidden = (*flags >> NEW_GAME_SHOW_CLOCK_BIT) ^ choice_mask;
                        core->choices[NEW_GAME_ROW_CLOCK] = (hidden & choice_mask) | (hidden * 0x100);
                        SubmitNewGameMenuChoiceSprite(core, NEW_GAME_ROW_CLOCK, core->option_attributes);
                    }
                    {
                        u32 const hidden = (*flags >> NEW_GAME_SHOW_PORTRAIT_BIT) ^ choice_mask;
                        core->choices[NEW_GAME_ROW_PORTRAIT] = (hidden & choice_mask) | (hidden * 0x100);
                        SubmitNewGameMenuChoiceSprite(core, NEW_GAME_ROW_PORTRAIT, core->option_attributes);
                    }
                    {
                        u32 const hidden = (*flags >> NEW_GAME_SHOW_NAMEPLATE_BIT) ^ choice_mask;
                        core->choices[NEW_GAME_ROW_NAMEPLATE] = (hidden & choice_mask) | (hidden * 0x100);
                        SubmitNewGameMenuChoiceSprite(core, NEW_GAME_ROW_NAMEPLATE, core->option_attributes);
                    }
                }
                SubmitNewGameMenuChoiceSprite(core, *active_row, core->selector_attributes);
            } else {
                if (!core->current_save)
                    continue;
                u32 down_key = keys << 24;
                u32 up_key = keys << 25;
                if ((down_key >> 31) == (up_key >> 31))
                    continue;

                i32 previous = core->active_row;
                i32 next = DPAD_DOWN;
                next &= keys;
                next = static_cast<u8>(next);
                u32 * active_row = &core->active_row;
                if (next) {
                    if (previous == NEW_GAME_ROW_DIARY)
                        next = static_cast<u8>(first_option);
                    else
                        next = previous == NEW_GAME_ROW_NAMEPLATE ? NEW_GAME_ROW_DIARY : previous + 1;
                } else {
                    if (previous == NEW_GAME_ROW_CONTROLS)
                        next = NEW_GAME_ROW_DIARY;
                    else if (previous == NEW_GAME_ROW_SAVE_SLOT)
                        next = NEW_GAME_ROW_NAMEPLATE + MenuKeyHighHalf(keys >> 10);
                    else
                        next = previous == NEW_GAME_ROW_DIARY ? NEW_GAME_ROW_NAMEPLATE : previous - 1;
                }
                *active_row = next;
                SubmitNewGameMenuChoiceSprite(core, previous, core->option_attributes);
                SubmitNewGameMenuChoiceSprite(core, *active_row, core->selector_attributes);
                SubmitNewGameMenuCursorSprite(core, *active_row, core->selector_attributes);
                UpdateNewGameMenuStatusText(core);
            }
            core->music_player_2.Start(AUDIO_SFX_MENU_CURSOR);
            continue;
        }
        case NEW_GAME_MENU_SAVE_CONFIRMATION: {
            UiStateOwner * window = &core->ui_state;
            i32 state = window->GetState();
            if (state != UI_WINDOW_READY) {
                if (state == UI_WINDOW_CHOICES)
                    continue;
            }
            if (window->GetChoiceResult() == 1) {
                TrySaveNewGameMenuSlot(core);
                continue;
            }
            // Share the cancellation path without combining the two dialogs.
            goto cancel_confirmation;
        }
        case NEW_GAME_MENU_LOAD_CONFIRMATION: {
            UiStateOwner * window = &core->ui_state;
            i32 state = window->GetState();
            if (state != UI_WINDOW_READY) {
                if (state == UI_WINDOW_CHOICES)
                    continue;
            }
            if (window->GetChoiceResult() == 1) {
                if (TryLoadNewGameMenuSlot(core)) {
                    HardwareMusicPlayerSlot(0).FadeOut(2);
                    break;
                }
                continue;
            }
        }
        cancel_confirmation:
            core->music_player_2.Start(AUDIO_SFX_MENU_CONFIRM);
            UpdateNewGameMenuStatusText(core);
            *current_phase = NEW_GAME_MENU_SELECTION;
            continue;
        case NEW_GAME_MENU_NOTICE:
            if (core->ui_state.GetState() == UI_WINDOW_WAITING)
                continue;
            UpdateNewGameMenuStatusText(core);
            *phase = NEW_GAME_MENU_SELECTION;
            continue;
        default:
            continue;
        }
        break;
    }

    RunNewGameMenuClosingBlend(core);
    return core->continuation;
}

NewGameMenuScene::NewGameMenuScene()
{
    core = new NewGameMenuCore(nullptr, SceneTransitionOwner(new MenuIntroTransition));
}

NewGameMenuScene::NewGameMenuScene(GameStateSaveImage * save, SceneTransitionOwner continuation)
{
    core = new NewGameMenuCore(save, continuation);
}

NewGameMenuScene::~NewGameMenuScene()
{
    delete core;
}

SceneTransitionOwner NewGameMenuScene::Run()
{
    return RunNewGameMenuCore(core);
}
