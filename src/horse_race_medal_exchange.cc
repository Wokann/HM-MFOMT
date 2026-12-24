#include "config.h"
#include "decimal_text.hh"
#include "constants/articles.h"
#include "constants/food.h"
#include "constants/object_icons.h"
#include "constants/portraits.h"
#include "constants/songs.h"
#include "horse_race_medal_exchange.hh"
#include "game_state_types.hh"
#include "hardware_blend.hh"
#include "hardware_blend_owner.hh"
#include "hardware_display_state.hh"
#include "hardware_dma_queue.hh"
#include "hardware_input.hh"
#include "hardware_sprite_buffer.hh"
#include "obj_palette_collection.hh"
#include "new_game_name_input.hh"
#include "ui_text_rows.hh"
#include "ui_text_window_border.hh"
#include "font_draw.hh"
#include "gbaio.h"
#include <new>

HorseRaceMedalExchangeCore::HorseRaceMedalExchangeCore(GameStateSaveImage * image)
    : HardwareContext(HardwareInputRepeatParameters(30, 1)), save(image),
      talk_window_mode(0),
      ui_state(new UiStateOwner(0, 31, 0, talk_window_mode,
          ObjTileCollection(), ObjPaletteCollection())),
      music_1(1), music_0(0), music_2(2), arrow_archive(&gUiNavigationArrowArchive),
      cursor_archive(&gUiHandCursorArchive),
      up_arrow(&arrow_archive, NAVIGATION_ARROW_UP),
      down_arrow(&arrow_archive, NAVIGATION_ARROW_DOWN),
      cursor(&cursor_archive, 0), glyph_tiles(7), glyph_palette(),
      arrow_tiles(4), arrow_palette(), cursor_tiles(2), cursor_palette()
{
    HorseRacePrizeTextVariables & variables = text_variables;
    variables.prize_index = HORSE_RACE_PRIZE_JEWEL_OF_TRUTH;
    medals = save->horse_race.medals;
    if (medals > HORSE_RACE_MEDAL_LIMIT)
        medals = HORSE_RACE_MEDAL_LIMIT;
    scroll_y = 0;
}

SceneTransitionOwner HorseRaceMedalExchangeCore::Run()
{
    EnableHardwareForcedBlank(this);
    HardwareDisplayState * display = GetHardwareDisplayState(&this->state);
    HardwareDisplayRegisterValue display_value(BLDCNT_TGT1_ALL);
    display->SetBlendControl(display_value);
    HardwareBlendOwner blend(new HardwareBlendObject(
        GetHardwareDisplayState(&this->state)));
    ui_state->ShowPortrait(TALK_PORTRAIT_THOMAS_NORMAL);
    for (i32 index = 0; index < static_cast<i32>(ARRAY_COUNT(menu_prize_ids)); ++index)
        menu_prize_ids[index] = index;
    if (save->horse_race.jewel_of_truth_redeemed)
        menu_prize_ids[HORSE_RACE_PRIZE_JEWEL_OF_TRUTH] = HORSE_RACE_PRIZE_DRESS;
    if (save->horse_race.power_berry_redeemed)
        menu_prize_ids[HORSE_RACE_PRIZE_POWER_BERRY] = HORSE_RACE_PRIZE_PERFUME;
    InitializeHorseRacePrizeGraphics(this);
    InitializeHorseRacePrizeCatalogGraphics(this);
    selection = 0;
    first_visible_row = 0;
    selected_prize = HORSE_RACE_PRIZE_JEWEL_OF_TRUTH;
    dialogue_state = HORSE_RACE_DIALOGUE_CLOSED;
    phase = HORSE_RACE_EXCHANGE_FADE_IN;
    {
        HardwareBlendObject & fade = *blend.object;
        i16 step = BLEND_STEP_NORMAL;
        fade.blend.Begin(step, BLEND_MODE_LIGHTEN, 1);
    }
    GetHardwareCommandList(&this->state)->Append(blend.object);
    bool finished = false;
    do
    {
        UpdateHardwareFrame(this);
        UpdateHardwareInput(&this->state);
        switch (phase)
        {
        case HORSE_RACE_EXCHANGE_FADE_IN:
            if (!blend.IsQueued())
                ++phase;
            break;
        case HORSE_RACE_EXCHANGE_SELECT_PRIZE:
            // Sequence the field update before the common assignment in C++98.
            if (static_cast<u8>(GetHardwareRepeatedKeys(&this->state) & DPAD_UP))
            {
                music_2.Start(AUDIO_SFX_MENU_CURSOR);
                selection = selection > 0 ? (--selection, selection) : 0;
                if (selection < first_visible_row)
                {
                    --first_visible_row;
                    phase = HORSE_RACE_EXCHANGE_SCROLL_UP;
                }
            }
            else if (static_cast<u8>(GetHardwareRepeatedKeys(&this->state) & DPAD_DOWN))
            {
                music_2.Start(AUDIO_SFX_MENU_CURSOR);
                selection = selection < HORSE_RACE_PRIZE_MENU_COUNT - 1
                    ? (++selection, selection) : HORSE_RACE_PRIZE_MENU_COUNT - 1;
                if (selection - first_visible_row > HORSE_RACE_PRIZE_VISIBLE_ROWS - 1)
                {
                    ++first_visible_row;
                    phase = HORSE_RACE_EXCHANGE_SCROLL_DOWN;
                }
            }
            else if (static_cast<u8>(GetHardwarePressedKeys(&this->state) & A_BUTTON))
            {
                music_2.Start(AUDIO_SFX_MENU_CONFIRM);
                dialogue_state = HORSE_RACE_DIALOGUE_OPEN;
                selected_prize = menu_prize_ids[selection];
                if (gHorseRacePrizeCatalog[selected_prize].medal_cost <= medals)
                {
                    text_variables.prize_index = selected_prize;
                    phase = HORSE_RACE_EXCHANGE_CONFIRM_PRIZE;
                }
                else
                    phase = HORSE_RACE_EXCHANGE_INSUFFICIENT_MEDALS;
            }
            else if (static_cast<u8>(GetHardwarePressedKeys(&this->state) & B_BUTTON))
            {
                music_2.Start(AUDIO_SFX_MENU_CANCEL);
                dialogue_state = HORSE_RACE_DIALOGUE_OPEN;
                phase = HORSE_RACE_EXCHANGE_CONFIRM_EXIT;
            }
            break;
        case HORSE_RACE_EXCHANGE_CONFIRM_EXIT:
        case HORSE_RACE_EXCHANGE_EXIT_ACCEPTED:
        case HORSE_RACE_EXCHANGE_EXIT_DECLINED:
            if (dialogue_state == HORSE_RACE_DIALOGUE_CLOSED)
            {
                if (dialogue_choice == 0)
                    phase = HORSE_RACE_EXCHANGE_START_FADE_OUT;
                else
                    phase = HORSE_RACE_EXCHANGE_SELECT_PRIZE;
            }
            break;
        case HORSE_RACE_EXCHANGE_SCROLL_UP:
            scroll_y -= 4;
            if ((scroll_y & (HORSE_RACE_PRIZE_ROW_HEIGHT_PIXELS - 1)) == 0)
                phase = HORSE_RACE_EXCHANGE_SELECT_PRIZE;
            break;
        case HORSE_RACE_EXCHANGE_SCROLL_DOWN:
            scroll_y += 4;
            if ((scroll_y & (HORSE_RACE_PRIZE_ROW_HEIGHT_PIXELS - 1)) == 0)
                phase = HORSE_RACE_EXCHANGE_SELECT_PRIZE;
            break;
        case HORSE_RACE_EXCHANGE_INSUFFICIENT_MEDALS:
            if (dialogue_state == HORSE_RACE_DIALOGUE_CLOSED)
                phase = HORSE_RACE_EXCHANGE_SELECT_PRIZE;
            break;
        case HORSE_RACE_EXCHANGE_CONFIRM_PRIZE:
        case HORSE_RACE_EXCHANGE_REDEEM_PRIZE:
        case HORSE_RACE_EXCHANGE_DECLINE_PRIZE:
            if (dialogue_state == HORSE_RACE_DIALOGUE_CLOSED)
            {
                if (dialogue_choice == 0)
                {
                    switch (selected_prize)
                    {
                    case HORSE_RACE_PRIZE_POWER_BERRY:
                        AddFarmerPowerBerry(save->farmer);
                        save->horse_race.power_berry_redeemed = true;
                        SetHeldActorGraphicIndex(&save->farmer.held_item, ICON_POWER_BERRY);
                        break;
                    case HORSE_RACE_PRIZE_TRUFFLE:
                    {
                        Food food(gHorseRacePrizeItemIds[HORSE_RACE_PRIZE_TRUFFLE]);
                        SetHeldFood(&save->farmer.held_item, food);
                    } break;
                    case HORSE_RACE_PRIZE_JEWEL_OF_TRUTH:
                        save->horse_race.jewel_of_truth_redeemed = true;
                        ++save->event_state.jewels_of_truth_found_count;
                        save->event_state.jewel_of_truth_from_horse_race_prize_exchange_collected = true;
                        // The truth-jewel path also puts the prize in hand.
                    default:
                    {
                        Article article(gHorseRacePrizeItemIds[selected_prize]);
                        SetHeldArticle(&save->farmer.held_item, article);
                    } break;
                    }
                    medals -= gHorseRacePrizeCatalog[selected_prize].medal_cost;
                    save->horse_race.medals = medals;
                    phase = HORSE_RACE_EXCHANGE_START_FADE_OUT;
                }
                else
                    phase = HORSE_RACE_EXCHANGE_SELECT_PRIZE;
            }
            break;
        case HORSE_RACE_EXCHANGE_START_FADE_OUT:
            {
                HardwareBlendObject & fade = *blend.object;
                i16 step = BLEND_STEP_NORMAL;
                fade.blend.End(step, BLEND_MODE_LIGHTEN, 1);
            }
            GetHardwareCommandList(&this->state)->Append(blend.object);
            ++phase;
            break;
        case HORSE_RACE_EXCHANGE_WAIT_FADE_OUT:
            if (!blend.IsQueued())
                finished = true;
            break;
        }
        UpdateHorseRacePrizeDialogue(this);
        HardwareDisplayState * scroll_display = GetHardwareDisplayState(&this->state);
        display_value = scroll_y;
        scroll_display->SetBackgroundY(1, display_value);
        BuildHorseRacePrizeGlyphs(this);
        RenderHorseRacePrizeSprites(this);
    } while (finished != true);
    return SceneTransitionOwner();
}

void UpdateHorseRacePrizeDialogue(HorseRaceMedalExchangeCore * core)
{
    UiStateOwner const * ui = core->ui_state.Get();
    HardwareCoreState * state = static_cast<HardwareCoreState *>(
        GetHardwareCoreState(&core->state));
    HardwareSpriteBufferState * sprites = GetHardwareSpriteBuffer(&core->state);
    HardwareDisplayState * display = GetHardwareDisplayState(&core->state);
    HardwareLinkedList * links = GetHardwareCommandList(&core->state);
    HardwareInterruptList * interrupts = GetHardwareInterruptList(&core->state);
    HardwareMusicPlayerSlot * music = &core->music_1;
    switch (ui->Update(&state->input, sprites, display, links, interrupts, music))
    {
    case UI_WINDOW_HIDDEN:
        if (core->dialogue_state == HORSE_RACE_DIALOGUE_OPEN)
        {
            OpenUiWindow(core->ui_state.Get());
            core->dialogue_state = HORSE_RACE_DIALOGUE_SHOW_MESSAGE;
        }
        else
            core->dialogue_state = HORSE_RACE_DIALOGUE_CLOSED;
        break;
    case UI_WINDOW_READY:
        if (core->dialogue_state == HORSE_RACE_DIALOGUE_WAIT_FOR_DISMISSAL)
        {
            CloseUiWindow(core->ui_state.Get());
            core->dialogue_state = HORSE_RACE_DIALOGUE_CLOSING;
        }
        else if (core->dialogue_state == HORSE_RACE_DIALOGUE_WAIT_FOR_CHOICE)
        {
            u32 choice = core->ui_state->GetChoiceResult();
            core->dialogue_state = HORSE_RACE_DIALOGUE_SHOW_MESSAGE;
            switch (core->phase)
            {
            case HORSE_RACE_EXCHANGE_CONFIRM_EXIT:
                if (choice == CHOICE_OPTION_1)
                {
                    core->dialogue_choice = 0;
                    core->phase = HORSE_RACE_EXCHANGE_EXIT_ACCEPTED;
                }
                else if (choice == CHOICE_OPTION_2)
                {
                    core->dialogue_choice = 1;
                    core->phase = HORSE_RACE_EXCHANGE_EXIT_DECLINED;
                }
                break;
            case HORSE_RACE_EXCHANGE_CONFIRM_PRIZE:
                if (choice == CHOICE_OPTION_1)
                {
                    core->dialogue_choice = 0;
                    core->dialogue_state = HORSE_RACE_DIALOGUE_WAIT_FOR_DISMISSAL;
                    core->phase = HORSE_RACE_EXCHANGE_REDEEM_PRIZE;
                }
                else if (choice == CHOICE_OPTION_2)
                {
                    core->dialogue_choice = 1;
                    core->phase = HORSE_RACE_EXCHANGE_DECLINE_PRIZE;
                }
                break;
            }
        }
        else if (core->dialogue_state == HORSE_RACE_DIALOGUE_SHOW_MESSAGE)
        {
            core->dialogue_state = HORSE_RACE_DIALOGUE_WAIT_FOR_DISMISSAL;
            switch (core->phase)
            {
            case HORSE_RACE_EXCHANGE_CONFIRM_EXIT:
                ShowUiTwoChoicePrompt(core->ui_state.Get(), gText_HorseRace_PrizeExchangePrompt,
                    gText_HorseRace_PrizeExchangeYes, gText_HorseRace_PrizeExchangeNo,
                    &core->text_variables);
                core->dialogue_state = HORSE_RACE_DIALOGUE_WAIT_FOR_CHOICE;
                break;
            case HORSE_RACE_EXCHANGE_EXIT_ACCEPTED:
                SetUiWindowTextWithVariables(core->ui_state.Get(), gText_HorseRace_PrizeExchangeComeAgain,
                    &core->text_variables);
                break;
            case HORSE_RACE_EXCHANGE_EXIT_DECLINED:
                SetUiWindowTextWithVariables(core->ui_state.Get(), gText_HorseRace_PrizeExchangeTakeYourTime,
                    &core->text_variables);
                break;
            case HORSE_RACE_EXCHANGE_CONFIRM_PRIZE:
                ShowUiTwoChoicePrompt(core->ui_state.Get(), gText_HorseRace_PrizeSelectionConfirmation,
                    gText_HorseRace_PrizeExchangeYes, gText_HorseRace_PrizeExchangeNo,
                    &core->text_variables);
                core->dialogue_state = HORSE_RACE_DIALOGUE_WAIT_FOR_CHOICE;
                break;
            case HORSE_RACE_EXCHANGE_DECLINE_PRIZE:
                SetUiWindowTextWithVariables(core->ui_state.Get(), gText_HorseRace_PrizeExchangeLeaveConfirmation,
                    &core->text_variables);
                break;
            case HORSE_RACE_EXCHANGE_INSUFFICIENT_MEDALS:
                SetUiWindowTextWithVariables(core->ui_state.Get(), gText_HorseRace_PrizeExchangeInsufficientMedals,
                    &core->text_variables);
                break;
            }
        }
        break;
    case UI_WINDOW_OPENING:
    case UI_WINDOW_CLOSING:
    case UI_WINDOW_PRINTING:
    case UI_WINDOW_WAITING:
    case UI_WINDOW_CHOICES:
        break;
    }
}

#include FOMT_TEXT_INCLUDE(horse_race_medal_exchange_1.cc)

u16 const gHorseRacePrizeItemIds[HORSE_RACE_PRIZE_COUNT] = {
    /* HORSE_RACE_PRIZE_JEWEL_OF_TRUTH */ ITEM_ARTICLE_JEWEL_OF_TRUTH,
    /* HORSE_RACE_PRIZE_POWER_BERRY */    0, // Applied directly to the farmer.
    /* HORSE_RACE_PRIZE_FACIAL_PACK */    ITEM_ARTICLE_FACIAL_PACK,
    /* HORSE_RACE_PRIZE_SKIN_LOTION */    ITEM_ARTICLE_SKIN_LOTION,
    /* HORSE_RACE_PRIZE_SUNBLOCK */       ITEM_ARTICLE_SUNBLOCK,
    /* HORSE_RACE_PRIZE_NECKLACE */       ITEM_ARTICLE_NECKLACE,
    /* HORSE_RACE_PRIZE_BROOCH */         ITEM_ARTICLE_BROOCH,
    /* HORSE_RACE_PRIZE_DIAMOND */        ITEM_ARTICLE_DIAMOND,
    /* HORSE_RACE_PRIZE_TRUFFLE */        ITEM_FOOD_TRUFFLE,
    /* HORSE_RACE_PRIZE_ADAMANTITE */     ITEM_ARTICLE_ADAMANTITE,
    /* HORSE_RACE_PRIZE_DRESS */          ITEM_ARTICLE_DRESS,
    /* HORSE_RACE_PRIZE_PERFUME */        ITEM_ARTICLE_PERFUME,
};

#include FOMT_TEXT_INCLUDE(horse_race_medal_exchange_2.cc)

void InitializeHorseRacePrizeGraphics(HorseRaceMedalExchangeCore * core)
{
    WriteHardwareDisplayRegister(GetHardwareDisplayState(&core->state)->registers.background_scroll[1][0], 0);
    WriteHardwareDisplayRegister(GetHardwareDisplayState(&core->state)->registers.background_scroll[1][1], core->scroll_y);
    WriteHardwareDisplayRegister(GetHardwareDisplayState(&core->state)->registers.background_scroll[2][0], 0);
    WriteHardwareDisplayRegister(GetHardwareDisplayState(&core->state)->registers.background_scroll[2][1], 0);
    WriteHardwareDisplayRegister(GetHardwareDisplayState(&core->state)->registers.background_scroll[3][0], 0);
    WriteHardwareDisplayRegister(GetHardwareDisplayState(&core->state)->registers.background_scroll[3][1], 0);
    FillHardwareDma3(0, &BG_CHAR_BLOCKS[1][BG_CHAR_SIZE - TILE_SIZE_4BPP], TILE_SIZE_4BPP);
    FillHardwareDma3(0xFFFFFFFF, BG_SCREEN_BLOCKS[28], BG_SCREEN_SIZE);
    FillHardwareDma3(0xFFFFFFFF, BG_SCREEN_BLOCKS[29], BG_SCREEN_SIZE);
    FillHardwareDma3(0xFFFFFFFF, BG_SCREEN_BLOCKS[30], BG_SCREEN_SIZE);
    GetHardwareDisplayState(&core->state)->SetDisplayFlags(
        DISPCNT_OBJ_1D_MAP | DISPCNT_BG1_ON | DISPCNT_BG2_ON | DISPCNT_BG3_ON | DISPCNT_OBJ_ON);
    GetHardwareDisplayState(&core->state)->SetBackgroundFlags(3,
        BGCNT_SCREENBASE(28) | BGCNT_PRIORITY(3) | BGCNT_SIZE(1) | BGCNT_MOSAIC);
    GetHardwareDisplayState(&core->state)->SetBackgroundFlags(2,
        BGCNT_SCREENBASE(29) | BGCNT_PRIORITY(1) | BGCNT_MOSAIC);
    GetHardwareDisplayState(&core->state)->SetBackgroundFlags(1,
        BGCNT_SCREENBASE(30) | BGCNT_PRIORITY(2) | BGCNT_SIZE(1) | BGCNT_MOSAIC);
    CopyHardwareDma3(gUiSharedTiles, BG_CHAR_BLOCKS[0], gUiSharedTileByteCount);
    FillHardwareDma3(0x00030003, BG_SCREEN_BLOCKS[28], BG_SCREEN_SIZE);
    GetHardwareDisplayState(&core->state)->SetHorizontalOffset(3, 0);
    GetHardwareDisplayState(&core->state)->SetVerticalOffset(3, 0);
    DrawUiTextWindowBorder(BG_SCREEN_BLOCKS[29], 0, 0, 32, 3, 0, 0);
    GetHardwareDisplayState(&core->state)->SetHorizontalOffset(2, 0);
    GetHardwareDisplayState(&core->state)->SetVerticalOffset(2, 0);
    GetHardwareDisplayState(&core->state)->SetHorizontalOffset(1, 0);
    GetHardwareDisplayState(&core->state)->SetVerticalOffset(1, 0);
    CopyHardwareDma3(gUiSharedPalette, BG_PLTT_BANKS[0], PLTT_SIZE_4BPP);
    u16 volatile * palette = BG_PLTT_BANKS[2];
    *palette++ = RGB(0, 31, 0);
    *palette++ = RGB(0, 0, 0);
    *palette++ = RGB(24, 16, 16);
    OBJ_PLTT_BANKS[core->glyph_palette.GetIndex()][0] = RGB(0, 31, 0);
    OBJ_PLTT_BANKS[core->glyph_palette.GetIndex()][1] = RGB(0, 0, 0);
    OBJ_PLTT_BANKS[core->glyph_palette.GetIndex()][2] = RGB(24, 16, 16);
    UiSpriteGlyphBuffer glyph;
    for (i32 index = 0; index < static_cast<i32>(ARRAY_COUNT(gHorseRacePrizeExchangeCharacterCodes)); ++index)
    {
        u32 character = gHorseRacePrizeExchangeCharacterCodes[index];
#ifdef UNIFY_REGIONS
        glyph.Clear();
#endif
        glyph.DrawCharacterExt(0, 0, character, 0, 1);
        u32 tile = core->glyph_tiles.GetTileIndex() + index * UiMenuGlyphCell::TileCount;
        CopyHardwareDma3(glyph.TileData(), OBJ_VRAM_TILES[tile], sizeof(glyph.tiles));
    }

}

void InitializeHorseRacePrizeCatalogGraphics(HorseRaceMedalExchangeCore * core)
{
    IndexedResourceGroupResult group(nullptr, 0, nullptr, 0, nullptr, 0, nullptr, 0);
    group = HorseRaceSpriteGroup(core->up_arrow.resource);
    CopyHardwareDma3(group.palettes.GetData(),
        OBJ_PLTT_BANKS[core->arrow_palette.GetIndex()],
        group.palettes.GetByteCount());
    group = core->cursor_archive.GetGroupData(0);
    CopyHardwareDma3(group.palettes.GetData(),
        OBJ_PLTT_BANKS[core->cursor_palette.GetIndex()],
        group.palettes.GetByteCount());
    CopyHardwareDma3(group.tiles.GetData(),
        OBJ_VRAM_TILES[core->cursor_tiles.GetTileIndex()], group.tiles.GetByteCount());
    UiTextTileBuffer<14> name;
    for (i32 index = 0; index < static_cast<i32>(ARRAY_COUNT(core->menu_prize_ids)); ++index)
    {
        name.Clear();
        name.DrawStringExt(0, 0,
            gHorseRacePrizeCatalog[core->menu_prize_ids[index]].name, 0, 1);
        CopyHardwareDma3(name.tiles,
            BG_VRAM_TILES[0x2800 / TILE_SIZE_4BPP + index * name.TileCount], sizeof(name.tiles));
    }
    FillHardwareDma3(0xFFFFFFFF, core->name_tilemap, sizeof(core->name_tilemap));
    u16 first_tile = 0x2140;
    for (i32 row = 0; row < static_cast<i32>(ARRAY_COUNT(core->menu_prize_ids)); ++row)
    {
        for (i32 column = 0; column < 14; ++column)
        {
            core->name_tilemap[row * 2 + 4][column + 2] = first_tile + column;
            core->name_tilemap[row * 2 + 5][column + 2] = first_tile + 14 + column;
        }
        first_tile += 28;
    }
    CopyHardwareDma3(core->name_tilemap, BG_SCREEN_BLOCKS[30], sizeof(core->name_tilemap));
}

void BuildHorseRacePrizeGlyphs(HorseRaceMedalExchangeCore * core)
{
    core->glyph_count = 0;
    for (i32 row = 0; row < static_cast<i32>(ARRAY_COUNT(core->menu_prize_ids)); ++row)
    {
        i32 y = row * HORSE_RACE_PRIZE_ROW_HEIGHT_PIXELS;
        i32 scroll_offset = core->scroll_y;
        scroll_offset -= 32;
        y -= scroll_offset;
        AppendHorseRacePrizeNumber(core, 144, y, 3,
            gHorseRacePrizeCatalog[core->menu_prize_ids[row]].medal_cost, 4, HORSE_RACE_MEDAL_UNIT);
    }
    for (i32 index = 0; index < static_cast<i32>(ARRAY_COUNT(gHorseRacePrizeExchangeCharacterCodes))
        - HORSE_RACE_BALANCE_TITLE; ++index)
        AppendHorseRacePrizeGlyph(core, 8 + index * (UiSpriteGlyphBuffer::TileWidth * 8),
            4, index + HORSE_RACE_BALANCE_TITLE, 1);
    AppendHorseRacePrizeNumber(core, HORSE_RACE_MEDALS_X, 4, 1, core->medals, 5, HORSE_RACE_MEDAL_UNIT);
}

void AppendHorseRacePrizeNumber(HorseRaceMedalExchangeCore * core, i32 x, i32 y,
    i32 priority, i32 value, i32 digits, i32 suffix)
{
    i32 divisor = digits;
    i32 digit;
    if (divisor > 1)
    {
        --divisor;
        digit = 10;
        while (divisor > 1)
        {
            digit *= 10;
            --divisor;
        }
        divisor = digit;
    }
    else
        divisor = 1;
    bool started = false;
    while (divisor > 0)
    {
        if (divisor == 1)
            started = true;
        digit = value / divisor;
        if (digit != 0 || started)
        {
            AppendHorseRacePrizeGlyph(core, x, y, digit, priority);
            started = true;
        }
        x += MENU_DIGIT_WIDTH * 8;
        value -= digit * divisor;
        divisor /= 10;
    }
#if defined(BUGFIX) && defined(LANGUAGE_US)
    // Blank unit sprites can push the English prize list past its 48 entries.
    if (suffix != 0 && gHorseRacePrizeExchangeCharacterCodes[suffix] != ' ')
#else
    if (suffix != 0)
#endif
        AppendHorseRacePrizeGlyph(core, x, y, suffix, priority);
}

void AppendHorseRacePrizeGlyph(HorseRaceMedalExchangeCore * core, i32 x, i32 y,
    i32 glyph, i32 priority)
{
    core->glyphs[core->glyph_count].x = x;
    core->glyphs[core->glyph_count].y = y;
    core->glyphs[core->glyph_count].glyph_index = glyph;
    core->glyphs[core->glyph_count].priority = priority;
    ++core->glyph_count;
}

static inline void QueueHorseRacePrizeArrow(HorseRaceMedalExchangeCore * core,
    ObjTileCollectionEntry & arrow_tiles, IndexedResourceTileRange const & tiles, u32 tile_offset)
{
    QueueObjTileTransfer(GetHardwareDmaQueue(&core->state),
        tiles.GetData(), arrow_tiles.GetTileIndex(), tile_offset, tiles.GetByteCount());
}

void RenderHorseRacePrizeSprites(HorseRaceMedalExchangeCore * core)
{
    IndexedResourceSpriteParameters parameters;
    IndexedResourceGroupResult group(nullptr, 0, nullptr, 0, nullptr, 0, nullptr, 0);
    if (core->phase > HORSE_RACE_EXCHANGE_FADE_IN)
    {
        UpdateIndexedResourceHandle(&core->cursor.resource);
        group = core->cursor.resource.GetGroupData();
        parameters = core->cursor.parameters;
        parameters.x = 12;
        parameters.y = core->selection * HORSE_RACE_PRIZE_ROW_HEIGHT_PIXELS -
            static_cast<i16>(core->first_visible_row * HORSE_RACE_PRIZE_ROW_HEIGHT_PIXELS - 40);
        parameters.tile_offset = core->cursor_tiles.GetTileIndex();
        parameters.palette_offset = core->cursor_palette.GetIndex();
        parameters.priority = 2;
        parameters.mosaic = 1;
        HardwareSpriteBufferState * sprites = GetHardwareSpriteBuffer(&core->state);
        DrawIndexedResourceSprites(sprites, group.sprites.Data(), group.sprites.Count(), &parameters);
    }
    if (core->scroll_y != 0)
    {
        UpdateIndexedResourceHandle(&core->up_arrow.resource);
        group = core->up_arrow.resource.GetGroupData();
        parameters = core->up_arrow.parameters;
        parameters.x = 232;
        parameters.y = 26;
        parameters.tile_offset = core->arrow_tiles.GetTileIndex() + 4;
        parameters.palette_offset = core->arrow_palette.GetIndex();
        parameters.priority = 2;
        parameters.mosaic = 1;
        QueueHorseRacePrizeArrow(core, core->arrow_tiles, group.tiles, 4);
        HardwareSpriteBufferState * sprites = GetHardwareSpriteBuffer(&core->state);
        DrawIndexedResourceSprites(sprites, group.sprites.Data(), group.sprites.Count(), &parameters);
    }
    if (core->scroll_y <= (HORSE_RACE_PRIZE_MENU_COUNT - HORSE_RACE_PRIZE_VISIBLE_ROWS) *
            HORSE_RACE_PRIZE_ROW_HEIGHT_PIXELS - 1)
    {
        UpdateIndexedResourceHandle(&core->down_arrow.resource);
        group = core->down_arrow.resource.GetGroupData();
        parameters = core->down_arrow.parameters;
        parameters.x = 232;
        parameters.y = 152;
        parameters.tile_offset = core->arrow_tiles.GetTileIndex() + 8;
        parameters.palette_offset = core->arrow_palette.GetIndex();
        parameters.priority = 2;
        parameters.mosaic = 1;
        QueueHorseRacePrizeArrow(core, core->arrow_tiles, group.tiles, 8);
        HardwareSpriteBufferState * sprites = GetHardwareSpriteBuffer(&core->state);
        DrawIndexedResourceSprites(sprites, group.sprites.Data(), group.sprites.Count(), &parameters);
    }
    HardwareSpriteOamRecord attributes;
    attributes.affine_mode = ST_OAM_AFFINE_NONE;
    attributes.object_mode = ST_OAM_OBJ_NORMAL;
    attributes.mosaic = 1;
    attributes.color_mode = ST_OAM_4BPP;
#if defined(REGION_JP)
    attributes.shape = ST_OAM_SQUARE;
#elif defined(REGION_US)
    attributes.shape = ST_OAM_V_RECTANGLE;
#endif
    attributes.affine_index_low = 0;
    attributes.horizontal_flip = 0;
    attributes.vertical_flip = 0;
#if defined(REGION_JP)
    attributes.size = ST_OAM_SIZE_1;
#elif defined(REGION_US)
    attributes.size = ST_OAM_SIZE_0;
#endif
    attributes.palette_bank = static_cast<u16>(core->glyph_palette.GetIndex());
    attributes.affine_coefficient = 0;
    attributes.mosaic = 1;
    while (--core->glyph_count >= 0)
    {
        attributes.priority = core->glyphs[core->glyph_count].priority;
        attributes.x = core->glyphs[core->glyph_count].x;
        attributes.y = core->glyphs[core->glyph_count].y;
        attributes.tile_index = core->glyph_tiles.GetTileIndex() +
            core->glyphs[core->glyph_count].glyph_index * UiMenuGlyphCell::TileCount;
        GetHardwareSpriteBuffer(&core->state)->AppendSprite(attributes);
    }
}

HorseRaceMedalExchangeScene::HorseRaceMedalExchangeScene(SceneTransitionOwner next, GameStateSaveImage * image)
    : core(new HorseRaceMedalExchangeCore(image)), continuation(next)
{
}

HorseRaceMedalExchangeScene::~HorseRaceMedalExchangeScene()
{
}

SceneTransitionOwner HorseRaceMedalExchangeScene::Run()
{
    core->Run();
    return continuation;
}
