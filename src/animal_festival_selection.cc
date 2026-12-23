#include "constants/calendar.h"
#include "constants/festivals.h"
#include "constants/portraits.h"
#include "constants/songs.h"
#include "farm_status_graphics.h"
#include "animal_festival_selection.hh"
#include "config.h"
#include "obj_palette_collection.hh"
#include "game_scene_return.hh"
#include "game_state.hh"
#include "hardware_blend_owner.hh"
#include "hardware_display_state.hh"
#include "hardware_dma_queue.hh"
#include "hardware_sprite_buffer.hh"
#include "font_decimal.hh"
#include "font_draw.hh"
#include "sprite_oam.h"
#include "gbaio.h"
#include "thumb_register_scope.h"
#include <new>

FestivalAnimalSelectionCore::FestivalAnimalSelectionCore(SceneTransitionOwner next,
    GameStateSaveImage * image, i32 animal_kind)
    : continuation(next), save(image), kind(animal_kind), result(), scroll(), scroll_position(0),
      arrow_archive(&gUiNavigationArrowArchive), cursor_archive(&gUiHandCursorArchive),
      up_arrow(&arrow_archive, NAVIGATION_ARROW_UP),
      down_arrow(&arrow_archive, NAVIGATION_ARROW_DOWN), cursor(&cursor_archive),
      ui(0, 29, 0, 0, ObjTileCollection(), ObjPaletteCollection()),
      eligibility(FESTIVAL_SELECTION_UNCHECKED), animal_slots(), selected_row(0),
      cursor_tiles(1), arrow_tiles(2), music(1), phase(FESTIVAL_SELECTION_BROWSE)
{
    switch (animal_kind) {
    default:
    case FESTIVAL_ANIMAL_COW:
        ui.ShowPortrait(TALK_PORTRAIT_BARLEY_NORMAL);
        break;
    case FESTIVAL_ANIMAL_SHEEP:
        ui.ShowPortrait(TALK_PORTRAIT_BARLEY_NORMAL);
        break;
    case FESTIVAL_ANIMAL_CHICKEN:
        ui.ShowPortrait(TALK_PORTRAIT_RICK_NORMAL);
        break;
    }

    for (i32 i = 0; i < 10; ++i) {
        row_tiles[i].Reset(2);
        row_palettes[i].Reset();
    }
}

// The old optimizer orders spills by pseudo register number. Inlining these unused
// locals advances that numbering without reserving any runtime storage.
template<int N, bool keep_order>
static inline void KeepFestivalTemporaries()
{
    KeepFestivalTemporaries<N / 2, keep_order>();
    KeepFestivalTemporaries<N - N / 2, keep_order>();
}

template<>
inline void KeepFestivalTemporaries<1, false>()
{
    i32 slot;
}

template<>
inline void KeepFestivalTemporaries<1, true>()
{
    // Keep the row buffers in spill order. The optimizer counts the loop
    // when sizing its expression table, then removes it.
    i32 slot = 0;
    while (slot)
        --slot;
}

template<u8 const * tiles, u16 const * palette>
static inline void SetFestivalPortrait(FestivalSelectionPortraitRow & row)
{
    // The label preserves the stack order of the overseas portrait and name rows.
set_portrait:
    row.tiles = tiles;
    row.palette = palette;
}

// Pass the packed dimensions as a word before setting the glyph arguments.
static inline void DrawFestivalDigit(u32 dims, void * tiles, u32 glyph, i32 background, i32 ink)
{
    DrawCharacterGlyphTo2DGfxBufferExt(dims, tiles, 0, 0, glyph, background, ink);
}

static inline void AddFestivalSlot(FestivalSelectionAnimalSlots * list, u32 index)
{
    if (list->count < ARRAY_COUNT(list->slots)) {
        u32 * current = &list->slots[list->count];
        if (current)
            *current = index;
        ++list->count;
    }
}

// The zero-length members keep these pointer slots addressable aggregates in agbcp.
struct FestivalBlendSlot {
    HardwareBlendObject * object;
    u8 aggregate_storage[0];
};
struct FestivalTransitionSlot {
    void * value;
    u8 aggregate_storage[0];
};

// Returning the row coordinate by reference preserves the scroll loop address calculation.
template<typename T>
static inline i16 const & FestivalRowY(T const * records, u32 index)
{
    return records[index].y;
}

template<bool coop>
static inline void DrawFestivalName(FestivalAnimalSelectionCore * core, Livestock * animal, i32 row,
    u32 name_slot, i32 visible_index, u32 names_offset, u32 hearts)
{
    typedef UiTextTileBuffer<12> NameTiles;
    typedef FestivalSelectionRecords<FestivalSelectionNameRow, 16> NameRows;

    FestivalSelectionNameRow record;
    FestivalSelectionNameRow * entry = &record;
    // Keep the row list independent of the tile buffer stride.
    NameRows FestivalAnimalSelectionCore::* rows = &FestivalAnimalSelectionCore::name_rows;
    u32 name_bytes;
    entry->y = row * 8;
    if (coop) {
        // The shifted halfword is zero. It keeps the coop stride tied to the heart loop.
        u32 tile = (name_slot + (static_cast<u16>(hearts) >> 16));
        name_bytes = (tile * (sizeof(core->name_tiles[0].tiles) / sizeof(u32)) + name_slot) * sizeof(u32);
    } else
        name_bytes = name_slot * sizeof(core->name_tiles[0]);

    // Add the stride before the field offset and recompute the address after calls.
    uptr const base = reinterpret_cast<uptr>(core);
    reinterpret_cast<NameTiles *>(name_bytes + base + names_offset)->Clear();
    {
        i32 ink = 1;
        reinterpret_cast<NameTiles *>(name_bytes + base + names_offset)->DrawStringExt(0, 0, animal->GetName(), 0, ink);
    }
    {
        i32 buffer_mask = 3;
        entry->tiles = reinterpret_cast<NameTiles *>(name_bytes + base + names_offset)->TileData();
        {
            i32 tile = (visible_index & buffer_mask) * NameTiles::TileCount + FESTIVAL_SELECTION_NAME_TILE;
            Fill2DGfxTilemapRect(&core->scroll->rows[row][3], static_cast<u16>(tile),
                NameTiles::TileWidth, 2, 0, 32);
            entry->destination = BG_VRAM_TILES[tile];
        }
    }
    {
        NameRows * list = &(core->*rows);
        if (ARRAY_COUNT(list->storage) > list->count) {
            new (list->End()) FestivalSelectionNameRow(record);
            ++list->count;
        }
    }
}

template<int kind>
static inline void DrawFestivalRow(FestivalAnimalSelectionCore * core, Livestock * animal, i32 row,
    u32 name_slot, i32 visible_index, u16 const * condition_tiles, i32 season_tile, i32 age_tile, i32 day_tile,
    i32 winner_tile, i32 heart_tile, u32 names_offset)
{
    FestivalSelectionPortraitRow portrait;
    portrait.y = row * 8;
    portrait.x = 8;
    if (kind == FESTIVAL_ANIMAL_CHICKEN) {
        Chicken * chicken = static_cast<Chicken *>(animal);
        switch (chicken->GetGrowthStage()) {
        case ANIMAL_CHICKEN_GROWTH_STAGE_ADULT:
            SetFestivalPortrait<gAdultChickenIconTiles, gAdultChickenIconPalette>(portrait);
            break;
        case ANIMAL_CHICKEN_GROWTH_STAGE_CHICK:
        default:
            SetFestivalPortrait<gChickIconTiles, gChickIconPalette>(portrait);
            break;
        }
    } else if (kind == FESTIVAL_ANIMAL_COW) {
        Cow * cow = static_cast<Cow *>(animal);
        switch (cow->GetGrowthStage()) {
        case ANIMAL_COW_GROWTH_STAGE_ADULT:
            SetFestivalPortrait<gAdultCowIconTiles, gAdultCowIconPalette>(portrait);
            if (cow->IsPregnant()) {
                SetFestivalPortrait<gPregnantCowIconTiles, gPregnantCowIconPalette>(portrait);
            }
            break;
        case ANIMAL_COW_GROWTH_STAGE_YOUNG:
            SetFestivalPortrait<gYoungCowIconTiles, gYoungCowIconPalette>(portrait);
            break;
        case ANIMAL_COW_GROWTH_STAGE_CALF:
        default:
            SetFestivalPortrait<gCalfIconTiles, gCalfIconPalette>(portrait);
            break;
        }
    } else {
        Sheep * sheep = static_cast<Sheep *>(animal);
        switch (sheep->GetGrowthStage()) {
        case ANIMAL_SHEEP_GROWTH_STAGE_ADULT:
            SetFestivalPortrait<gAdultSheepIconTiles, gAdultSheepIconPalette>(portrait);
            if (sheep->IsPregnant()) {
                SetFestivalPortrait<gPregnantSheepIconTiles, gPregnantSheepIconPalette>(portrait);
            }
            if (sheep->IsSheared()) {
                SetFestivalPortrait<gShearedSheepIconTiles, gShearedSheepIconPalette>(portrait);
            }
            break;
        case ANIMAL_SHEEP_GROWTH_STAGE_LAMB:
        default:
            SetFestivalPortrait<gLambIconTiles, gLambIconPalette>(portrait);
            break;
        }
    }
    if (ARRAY_COUNT(core->portrait_rows.storage) > core->portrait_rows.count) {
        new (core->portrait_rows.End()) FestivalSelectionPortraitRow(portrait);
        ++core->portrait_rows.count;
    }
    if (animal->IsFestivalWinner())
        Fill2DGfxTilemapRect(
            &core->scroll->rows[row - 2][1], static_cast<u16>(winner_tile), 2, 2, 1, 32);
    {
        u32 heart;
        for (heart = 0; heart < animal->GetAffection() / 25; heart++)
            Fill2DGfxTilemapRect(
                &core->scroll->rows[row + 2][heart + 5], static_cast<u16>(heart_tile), 1, 1, 2, 32);
        DrawFestivalName<(kind == FESTIVAL_ANIMAL_CHICKEN)>(
            core, animal, row, name_slot, visible_index, names_offset, heart);
        {
            u16 * condition_text = &core->scroll->rows[row][16];
            u16 const * labels = condition_tiles;
            i32 condition;
            if (animal->IsSick())
                condition = 2;
            else
                condition = animal->IsUnhappy() != 0;

            u16 const * label = labels + condition;
            Fill2DGfxTilemapRect(condition_text, *label, FESTIVAL_SELECTION_CONDITION_WIDTH, 2, 0, 32);
        }
        DrawMenuDecimal(
            animal->GetAge() / 120, &core->scroll->rows[row][26], FESTIVAL_SELECTION_DIGIT_TILE, 0, 32);
        Fill2DGfxTilemapRect(&core->scroll->rows[row][27], static_cast<u16>(age_tile), 2, 2, 0, 32);
        u32 total = animal->GetAge();
        GameDate birthday = core->save->clock.calendar.date - total;
        Fill2DGfxTilemapRect(&core->scroll->rows[row + 2][23 - FESTIVAL_SELECTION_SEASON_WIDTH],
            static_cast<u16>(season_tile + birthday.GetSeason() * FESTIVAL_SELECTION_SEASON_WIDTH * 2),
                FESTIVAL_SELECTION_SEASON_WIDTH, 2, 0, 32);
        DrawMenuDecimal(
            birthday.GetDay() + 1, &core->scroll->rows[row + 2][26], FESTIVAL_SELECTION_DIGIT_TILE, 0, 32);
        Fill2DGfxTilemapRect(
            &core->scroll->rows[row + 2][27], static_cast<u16>(day_tile), 2, 2, 0, 32);
    }
}

static inline void ReleaseFestivalSelection(
    SceneTransitionOwner * out, FestivalAnimalSelectionCore * core, FestivalTransitionSlot * handoff)
{
    SceneTransition * next = core->continuation.release();
    handoff->value = next;
    // Release clears the transferred slot before the final owner check.
    SceneTransitionOwnerTransfer transfer(handoff->value, next);
    out->value = transfer.release();
}

// Derive the transfer size from the label. References keep the source and
// byte offset in their original stack slots across the nine transfers.
template<bool first, class Label>
static inline void QueueFestivalLabel(HardwareDmaQueue * queue, Label const & label, u32 const & tile,
    u32 const & bytes = Label::TileCount * TILE_SIZE_4BPP)
{
    u32 const * const & source = label.TileData();
    DmaTransferDescriptor copy;
    // Preserve the tile offset stack slots when queuing the first label.
    u8 transfer_space[first ? 12 : 0];
    u8 * base;
    u32 const & offset = tile * TILE_SIZE_4BPP;
    base = BG_VRAM_DATA->bytes;
    // Load the VRAM base separately from the shifted tile offset.
resolve_tiles:
    copy.SetCopy(source, &base[offset], bytes);
    queue->PushBack(copy);
}

// Keep the frame data and transfer sizes by reference for the original DMA spill order.
static inline void QueueFestivalTiles(
    HardwareDmaQueue * queue, void const * const & source, u32 const & tile, u32 const & bytes)
{
    QueueHardwareDmaTransfer(queue, source, OBJ_VRAM_TILES[tile], bytes);
}

static inline void QueueFestivalPalette(
    HardwareDmaQueue * queue, void const * const & source, u32 palette, u32 const & bytes)
{
    QueueHardwareDmaTransfer(queue, source, OBJ_PLTT_BANKS[palette], bytes);
}

// The named result acquires the continuation only when the scene exits.
SceneTransitionOwner RunFestivalAnimalSelectionCore(FestivalAnimalSelectionCore * core)
    return out(SceneTransitionOwner::Pending)
{
    struct {
        u16 value;
        // Keep the halfword at the start of the eight-byte display temporary.
        u8 reserved[6];
    } control;
    u32 tiles[FESTIVAL_SELECTION_DIGIT_WIDTH * 2 * TILE_SIZE_4BPP / sizeof(u32)];
    u16 condition_tiles[3];

    u32 names_offset = offsetof(FestivalAnimalSelectionCore, name_tiles);
    EnableHardwareForcedBlank(core);
    {
        u16 & reg = GetHardwareDisplayState(&core->state)->registers.background_control[0];
        u16 * slot = &control.value;
        *slot = BGCNT_SCREENBASE(29) | BGCNT_MOSAIC | BGCNT_PRIORITY(0);
        reg = *slot;
    }
    {
        u16 & reg = GetHardwareDisplayState(&core->state)->registers.background_control[1];
        u16 * slot = &control.value;
        *slot = BGCNT_SCREENBASE(30) | BGCNT_MOSAIC | BGCNT_PRIORITY(1);
        reg = *slot;
    }
    {
        u16 & reg = GetHardwareDisplayState(&core->state)->registers.background_control[2];
        u16 * slot = &control.value;
        *slot = BGCNT_SCREENBASE(31) | BGCNT_WRAP | BGCNT_MOSAIC | BGCNT_PRIORITY(2);
        reg = *slot;
    }
    FillHardwareDma3(0xFFFFFFFF, BG_SCREEN_BLOCKS[29], 3 * BG_SCREEN_SIZE);
    FillHardwareDma3(0, BG_VRAM_TILES[1023], TILE_SIZE_4BPP);
    {
        u16 & reg = GetHardwareDisplayState(&core->state)->registers.control.dispcnt;
        u16 * slot = &control.value;
        *slot = DISPCNT_OBJ_ON | DISPCNT_BG2_ON | DISPCNT_BG1_ON | DISPCNT_OBJ_1D_MAP;
        reg = *slot;
    }
    CopyHardwareDma3(gUiSharedTiles, BG_VRAM_TILES[0], gUiSharedTileByteCount);
    FillHardwareDma3(0x00030003, BG_SCREEN_BLOCKS[31], BG_SCREEN_SIZE);
    for (i32 digit = 0; digit <= 9; ++digit) {
        u32 glyph = gAnimalStatusScreenDigitGlyphs[digit];
        UiTextTileDimensions size(FESTIVAL_SELECTION_DIGIT_WIDTH, 2);
#ifdef UNIFY_REGIONS
        memset(tiles, 0, sizeof(tiles));
#endif
        DrawFestivalDigit(reinterpret_cast<u32 const &>(size), tiles, glyph, 0, 1);
        CopyHardwareDma3(tiles,
            BG_VRAM_TILES[FESTIVAL_SELECTION_DIGIT_TILE + digit * FESTIVAL_SELECTION_DIGIT_WIDTH * 2], sizeof(tiles));
    }
    memset(condition_tiles, 0, sizeof(condition_tiles));
    // Retain the stack order for the three condition labels.
    KeepFestivalTemporaries<53, true>();
    i32 tile_offset = 0;
    condition_tiles[0] = tile_offset + 32;
#ifdef UNIFY_REGIONS
    // The original labels rely on trailing spaces to overwrite the whole row.
    core->unhappy_label.Clear();
    core->spring_label.Clear();
    core->summer_label.Clear();
    core->autumn_label.Clear();
    core->winter_label.Clear();
    core->age_label.Clear();
    core->day_label.Clear();
#endif
    core->healthy_label.Clear();
    core->healthy_label.DrawStringExt(0, 0, gText_AnimalStatusScreen_Healthy, 0, 1);
    QueueFestivalLabel<true>(GetHardwareDmaQueue(&core->state), core->healthy_label, condition_tiles[0]);
    tile_offset = FESTIVAL_SELECTION_CONDITION_WIDTH * 2;
    condition_tiles[1] = tile_offset + 32;
    core->unhappy_label.DrawStringExt(0, 0, gText_AnimalStatusScreen_Unhappy, 0, 1);
    QueueFestivalLabel<false>(GetHardwareDmaQueue(&core->state), core->unhappy_label, condition_tiles[1]);
    tile_offset += FESTIVAL_SELECTION_CONDITION_WIDTH * 2;
    condition_tiles[2] = tile_offset + 32;
    core->sick_label.Clear();
    core->sick_label.DrawStringExt(0, 0, gText_AnimalStatusScreen_Sick, 0, 1);
    QueueFestivalLabel<false>(GetHardwareDmaQueue(&core->state), core->sick_label, condition_tiles[2]);
    tile_offset += FESTIVAL_SELECTION_CONDITION_WIDTH * 2;
    i32 season_tile = tile_offset + 32;
    core->spring_label.DrawStringExt(0, 0, gText_AnimalStatusScreen_Spring, 0, 1);
    QueueFestivalLabel<false>(GetHardwareDmaQueue(&core->state), core->spring_label, season_tile);
    tile_offset += FESTIVAL_SELECTION_SEASON_WIDTH * 2;
    {
        i32 tile = tile_offset + 32;
        core->summer_label.DrawStringExt(0, 0, gText_AnimalStatusScreen_Summer, 0, 1);
        QueueFestivalLabel<false>(GetHardwareDmaQueue(&core->state), core->summer_label, tile);
    }
    tile_offset += FESTIVAL_SELECTION_SEASON_WIDTH * 2;
    {
        i32 tile = tile_offset + 32;
        core->autumn_label.DrawStringExt(0, 0, gText_AnimalStatusScreen_Autumn, 0, 1);
        QueueFestivalLabel<false>(GetHardwareDmaQueue(&core->state), core->autumn_label, tile);
    }
    tile_offset += FESTIVAL_SELECTION_SEASON_WIDTH * 2;
    {
        i32 tile = tile_offset + 32;
        core->winter_label.DrawStringExt(0, 0, gText_AnimalStatusScreen_Winter, 0, 1);
        QueueFestivalLabel<false>(GetHardwareDmaQueue(&core->state), core->winter_label, tile);
    }
    tile_offset += FESTIVAL_SELECTION_SEASON_WIDTH * 2;
    // Keep the age and day tile offsets in their original spill slots.
    KeepFestivalTemporaries<234, false>();
    i32 age_tile = tile_offset + 32;
    core->age_label.DrawStringExt(0, 0, gText_AnimalStatusScreen_Age, 0, 1);
    QueueFestivalLabel<false>(GetHardwareDmaQueue(&core->state), core->age_label, age_tile);
    tile_offset += 4;
    i32 day_tile = tile_offset + 32;
    core->day_label.DrawStringExt(0, 0, gText_AnimalStatusScreen_Day, 0, 1);
    QueueFestivalLabel<false>(GetHardwareDmaQueue(&core->state), core->day_label, day_tile);
    tile_offset += 4;

    i32 winner_tile = tile_offset + 32;
    QueueHardwareDmaTransfer(GetHardwareDmaQueue(&core->state), gAnimalFestivalIcon01Tiles,
        BG_VRAM_TILES[winner_tile], 4 * TILE_SIZE_4BPP);
    QueueHardwareDmaTransfer(GetHardwareDmaQueue(&core->state), gAnimalFestivalIcon01Palette,
        BG_PLTT_BANKS[1], PLTT_SIZE_4BPP);
    tile_offset += 4;
    i32 heart_tile = tile_offset + 32;
    QueueHardwareDmaTransfer(GetHardwareDmaQueue(&core->state), gAnimalAffectionHeartIconTiles,
        BG_VRAM_TILES[heart_tile], TILE_SIZE_4BPP);
    QueueHardwareDmaTransfer(GetHardwareDmaQueue(&core->state), gAnimalAffectionHeartIconPalette,
        BG_PLTT_BANKS[2], PLTT_SIZE_4BPP);

    FillHardwareDma3(0x03FF03FF, BG_VRAM_DATA->screen_blocks[30], BG_SCREEN_SIZE);
    core->scroll = new ScrollState(100, GetHardwareInterruptList(&core->state),
        GetHardwareDisplayState(&core->state), BG_VRAM_DATA->screen_blocks[30]);
    // Separate the row counters from the label temporaries.
    KeepFestivalTemporaries<118, false>();
    i32 row = 0;
    i32 chickens = 0;
    i32 cows = 0;
    i32 sheep = 0;
    switch (core->kind) {
    case FESTIVAL_ANIMAL_CHICKEN: {
        u32 capacity;
        u32 index = 0;
        u32 slot;
        capacity = core->save->farm.coop.GetCapacity();
        slot = index;
        if (slot < capacity) {
            do {
                Chicken * animal = core->save->farm.coop.GetChicken(slot);
                if (animal) {
                    AddFestivalSlot(&core->animal_slots, index);
                    row = chickens * FESTIVAL_SELECTION_ROW_HEIGHT + 2;
                    DrawFestivalRow<FESTIVAL_ANIMAL_CHICKEN>(core, animal, row, index, chickens,
                        condition_tiles, season_tile, age_tile, day_tile, winner_tile, heart_tile,
                        names_offset);
                    chickens++;
                }
                {
                    u32 step;
                    // Keep the slot increment separate from the populated row count.
                    do {
                        step = 1;
                    } while (0);
                    index += step;
                }
                // Preserve the counter copy at the loop back edge.
                tile_offset = chickens;
                slot = index;
            } while (slot < capacity);
        }
        break;
    }
    case FESTIVAL_ANIMAL_COW: {
        u32 capacity;
        u32 index = 0;
        u32 slot;
        capacity = core->save->farm.barn.GetCapacity();
        slot = index;
        if (slot < capacity) {
            do {
                Cow * animal = core->save->farm.barn.GetCow(slot);
                if (animal) {
                    AddFestivalSlot(&core->animal_slots, index);
                    row = cows * FESTIVAL_SELECTION_ROW_HEIGHT + 2;
                    DrawFestivalRow<FESTIVAL_ANIMAL_COW>(core, animal, row, cows, cows, condition_tiles,
                        season_tile, age_tile, day_tile, winner_tile, heart_tile, names_offset);
                    cows++;
                }
                {
                    u32 step;
                    // Keep the slot increment separate from the populated row count.
                    do {
                        step = 1;
                    } while (0);
                    index += step;
                }
                // Preserve the counter copy at the loop back edge.
                tile_offset = cows;
                slot = index;
            } while (slot < capacity);
        }
        break;
    }
    case FESTIVAL_ANIMAL_SHEEP: {
        u32 capacity;
        u32 index = 0;
        u32 slot;
        capacity = core->save->farm.barn.GetCapacity();
        slot = index;
        if (slot < capacity) {
            do {
                Sheep * animal = core->save->farm.barn.GetSheep(slot);
                if (animal) {
                    AddFestivalSlot(&core->animal_slots, index);
                    row = sheep * FESTIVAL_SELECTION_ROW_HEIGHT + 2;
                    DrawFestivalRow<FESTIVAL_ANIMAL_SHEEP>(core, animal, row, sheep, sheep,
                        condition_tiles, season_tile, age_tile, day_tile, winner_tile, heart_tile,
                        names_offset);
                    sheep++;
                }
                {
                    u32 step;
                    // Keep the slot increment separate from the populated row count.
                    do {
                        step = 1;
                    } while (0);
                    index += step;
                }
                // Preserve the counter copy at the loop back edge.
                tile_offset = sheep;
                slot = index;
            } while (slot < capacity);
        }
        break;
    }
    }
    SetScrollBottomLimit(core->scroll.Get(), (row + FESTIVAL_SELECTION_ROW_HEIGHT) * 8);
    SetScrollPosition(core->scroll.Get(), core->scroll_position >> 4);
    core->up_arrow.x = 232;
    core->up_arrow.y = 8;
    core->down_arrow.x = 232;
    core->down_arrow.y = 144;

    IndexedResourceGroupResult cursor_frame = core->cursor.resource.GetGroupData();
    QueueFestivalPalette(GetHardwareDmaQueue(&core->state), cursor_frame.palettes.GetData(),
        core->cursor_palette.GetIndex(), cursor_frame.palettes.GetByteCount());
    IndexedResourceGroupResult arrow_frame = core->up_arrow.resource.GetGroupData();
    QueueFestivalPalette(GetHardwareDmaQueue(&core->state), arrow_frame.palettes.GetData(),
        core->arrow_palette.GetIndex(), arrow_frame.palettes.GetByteCount());
    FestivalBlendSlot blend_slot;
    bool leaving, animate;
    {
        HardwareDisplayState * display = GetHardwareDisplayState(&core->state);
        u16 * flags = &control.value;
        *flags = BLDCNT_TGT1_ALL;
        u16 * reg = &display->registers.blend.control;
        *reg = *flags;
    }
    blend_slot.object = new HardwareBlendObject(GetHardwareDisplayState(&core->state));
    BeginHardwareBlend(&blend_slot.object->blend, BLEND_STEP_NORMAL, BLEND_MODE_LIGHTEN, 1);
    GetHardwareCommandList(&core->state)->Append(blend_slot.object);
    leaving = false;
    for (;;) {
        i32 bottom;
        UpdateHardwareFrame(core);
        UpdateHardwareInput(&core->state);
        HardwareInputState * input = &GetHardwareCoreState(&core->state)->input;
        HardwareSpriteBufferState * sprites = GetHardwareSpriteBuffer(&core->state);
        HardwareDisplayState * display = GetHardwareDisplayState(&core->state);
        HardwareLinkedList * commands = GetHardwareCommandList(&core->state);
        HardwareInterruptList * interrupts = GetHardwareInterruptList(&core->state);
        UiStateOwner * ui = &core->ui;
        HardwareMusicPlayerSlot * music = &core->music;
        i32 response = ui->Update(input, sprites, display, commands, interrupts, music);
        bool busy = (blend_slot.object->previous_slot != nullptr);
        {
            FestivalTransitionSlot handoff;
#if defined(REGION_JP)
            HardwareBlendObject * finished;
#endif
            if (leaving && !busy) {
                static_cast<ReturnToGameScene *>(core->continuation.get())
                    ->request.festival_animal_index = core->result.animal_index;
                ReleaseFestivalSelection(&out, core, &handoff);
#if defined(REGION_JP)
                finished = blend_slot.object;
#endif
                // The empty list and completed fade share the same return slot.
                goto finish_selection;
            }
            switch (core->animal_slots.count) {
            default:
                bottom = FestivalSelectionCursorRow::BOTTOM;
                break;
            case 0: {
                core->result.kind = core->kind;
                core->result.animal_index = -1;
                static_cast<ReturnToGameScene *>(core->continuation.get())
                    ->request.festival_animal_index = -1;
                ReleaseFestivalSelection(&out, core, &handoff);
#if defined(REGION_JP)
                finished = blend_slot.object;
#endif
            finish_selection:
                // Keep one cleanup path and the original spill order across both exits.
#if defined(REGION_JP)
                delete finished;
#elif defined(REGION_US)
                delete static_cast<SceneTransition *>(handoff.value);
                delete blend_slot.object;
#endif
                return;
            }
            case 1:
                bottom = FestivalSelectionCursorRow::TOP;
                break;
            case 2:
                bottom = FestivalSelectionCursorRow::MIDDLE;
                break;
            }
        }
        switch (core->phase) {
        case FESTIVAL_SELECTION_BROWSE: {
            // Read the scroll timer before updating the cursor.
            i32 * frames = &core->cursor.scroll_frames;
            i32 motion = *frames;
            if (motion) {
                if (motion > 0) {
                    core->scroll_position += FESTIVAL_SELECTION_SCROLL_STEP;
                    i32 next = *frames + 1;
                    *frames = next;
                    if (next == FESTIVAL_SELECTION_SCROLL_FRAMES)
                        *frames = 0;
                } else {
                    core->scroll_position -= FESTIVAL_SELECTION_SCROLL_STEP;
                    i32 next = *frames - 1;
                    *frames = next;
                    if (next == -FESTIVAL_SELECTION_SCROLL_FRAMES)
                        *frames = 0;
                }
                SetScrollPosition(core->scroll.Get(), core->scroll_position);
                break;
            }
            if (static_cast<u16>(GetHardwareRepeatedKeys(&core->state)) & DPAD_UP) {
                i32 & y = core->cursor.row.position;
                if (y > FestivalSelectionCursorRow::TOP) {
                    switch (y) {
                    case FestivalSelectionCursorRow::TOP:
                        break;
                    case FestivalSelectionCursorRow::MIDDLE:
                        y = FestivalSelectionCursorRow::TOP;
                        break;
                    case FestivalSelectionCursorRow::BOTTOM:
                        y = FestivalSelectionCursorRow::MIDDLE;
                        break;
                    }
                    --core->selected_row;
                    core->music.Start(AUDIO_SFX_MENU_CURSOR);
                } else if (core->scroll_position <= 0) {
                    core->scroll_position = motion;
                } else {
                    core->scroll_position -= FESTIVAL_SELECTION_SCROLL_STEP;
                    *frames = *frames - 1;
                    --core->selected_row;
                    core->music.Start(AUDIO_SFX_MENU_CURSOR);
                }
                SetScrollPosition(core->scroll.Get(), core->scroll_position);
            } else if (static_cast<u16>(GetHardwareRepeatedKeys(&core->state)) & DPAD_DOWN) {
                i32 height = core->scroll->bottom_limit;
                u16 limit = height - 160;
                i32 & y = core->cursor.row.position;
                if (y < bottom) {
                    switch (y) {
                    case FestivalSelectionCursorRow::TOP:
                        y = FestivalSelectionCursorRow::MIDDLE;
                        break;
                    case FestivalSelectionCursorRow::MIDDLE:
                        y = FestivalSelectionCursorRow::BOTTOM;
                        break;
                    case FestivalSelectionCursorRow::BOTTOM:
                        break;
                    }
                    ++core->selected_row;
                    core->music.Start(AUDIO_SFX_MENU_CURSOR);
                } else if (core->scroll_position >= static_cast<i16>(limit)) {
                    core->scroll_position = limit;
                } else {
                    core->scroll_position += FESTIVAL_SELECTION_SCROLL_STEP;
                    *frames = *frames + 1;
                    ++core->selected_row;
                    core->music.Start(AUDIO_SFX_MENU_CURSOR);
                }
                SetScrollPosition(core->scroll.Get(), core->scroll_position);
            } else if (static_cast<u16>(GetHardwarePressedKeys(&core->state)) & A_BUTTON) {
                switch (core->kind) {
                case FESTIVAL_ANIMAL_CHICKEN: {
                    Chicken * animal = core->save->farm.coop.GetChicken(
                        *(core->selected_row + core->animal_slots.slots));
                    if (animal) {
                        FestivalSelectionEligibility status;
                        if (animal->GetGrowthStage() == ANIMAL_CHICKEN_GROWTH_STAGE_CHICK)
                            status = FESTIVAL_SELECTION_TOO_YOUNG;
                        else if (animal->IsSick())
                            status = FESTIVAL_SELECTION_SICK;
                        else
                            status = FESTIVAL_SELECTION_ELIGIBLE;
                        core->eligibility = status;
                    }
                    break;
                }
                case FESTIVAL_ANIMAL_COW: {
                    Cow * animal =
                        core->save->farm.barn.GetCow(*(core->selected_row + core->animal_slots.slots));
                    if (animal) {
                        FestivalSelectionEligibility status;
                        if (animal->GetGrowthStage() <= ANIMAL_COW_GROWTH_STAGE_YOUNG)
                            status = FESTIVAL_SELECTION_TOO_YOUNG;
                        else if (animal->IsSick())
                            status = FESTIVAL_SELECTION_SICK;
                        else if (animal->IsPregnant())
                            status = FESTIVAL_SELECTION_PREGNANT;
                        else
                            status = FESTIVAL_SELECTION_ELIGIBLE;
                        core->eligibility = status;
                    }
                    break;
                }
                case FESTIVAL_ANIMAL_SHEEP: {
                    Sheep * animal =
                        core->save->farm.barn.GetSheep(*(core->selected_row + core->animal_slots.slots));
                    if (animal) {
                        FestivalSelectionEligibility status;
                        if (animal->GetGrowthStage() == ANIMAL_SHEEP_GROWTH_STAGE_LAMB)
                            status = FESTIVAL_SELECTION_TOO_YOUNG;
                        else if (animal->IsSick())
                            status = FESTIVAL_SELECTION_SICK;
                        else if (animal->IsPregnant())
                            status = FESTIVAL_SELECTION_PREGNANT;
                        else if (animal->IsSheared())
                            status = FESTIVAL_SELECTION_SHEARED;
                        else
                            status = FESTIVAL_SELECTION_ELIGIBLE;
                        core->eligibility = status;
                    }
                    break;
                }
                }
                OpenUiWindow(&core->ui);
                core->phase = FESTIVAL_SELECTION_SHOW_ELIGIBILITY;
            } else if (static_cast<u16>(GetHardwarePressedKeys(&core->state)) & B_BUTTON) {
                OpenUiWindow(&core->ui);
                core->phase = FESTIVAL_SELECTION_ASK_TO_CANCEL;
            }
            break;
        }
        case FESTIVAL_SELECTION_SHOW_ELIGIBILITY:
            if (response != UI_WINDOW_READY)
                break;
            switch (core->eligibility) {
            case FESTIVAL_SELECTION_ELIGIBLE:
                switch (core->kind) {
                case FESTIVAL_ANIMAL_CHICKEN:
                    SetUiWindowPromptChoices(&core->ui, gText_AnimalContest_ChickenConfirmation,
                        gText_AnimalContest_Yes, gText_AnimalContest_No, nullptr, nullptr, nullptr);
                    break;
                case FESTIVAL_ANIMAL_COW:
                    SetUiWindowPromptChoices(&core->ui, gText_AnimalContest_CowConfirmation,
                        gText_AnimalContest_Yes, gText_AnimalContest_No, nullptr, nullptr, nullptr);
                    break;
                case FESTIVAL_ANIMAL_SHEEP:
                    SetUiWindowPromptChoices(&core->ui, gText_AnimalContest_SheepConfirmation,
                        gText_AnimalContest_Yes, gText_AnimalContest_No, nullptr, nullptr, nullptr);
                    break;
                }
                core->phase = FESTIVAL_SELECTION_CONFIRM_ANIMAL;
                break;
            case FESTIVAL_SELECTION_TOO_YOUNG:
                switch (core->kind) {
                case FESTIVAL_ANIMAL_CHICKEN:
                    SetUiWindowText(&core->ui, gText_AnimalContest_BabyChickIneligible);
                    break;
                case FESTIVAL_ANIMAL_COW:
                    SetUiWindowText(&core->ui, gText_AnimalContest_AdultCowIneligible);
                    break;
                case FESTIVAL_ANIMAL_SHEEP:
                    SetUiWindowText(&core->ui, gText_AnimalContest_AdultSheepIneligible);
                    break;
                }
                core->phase = FESTIVAL_SELECTION_DISMISS_INELIGIBLE;
                break;
            case FESTIVAL_SELECTION_SICK:
                switch (core->kind) {
                case FESTIVAL_ANIMAL_CHICKEN:
                    SetUiWindowText(&core->ui, gText_AnimalContest_SickChickenIneligible);
                    break;
                case FESTIVAL_ANIMAL_COW:
                    SetUiWindowText(&core->ui, gText_AnimalContest_SickCowIneligible);
                    break;
                case FESTIVAL_ANIMAL_SHEEP:
                    SetUiWindowText(&core->ui, gText_AnimalContest_SickSheepIneligible);
                    break;
                }
                core->phase = FESTIVAL_SELECTION_DISMISS_INELIGIBLE;
                break;
            case FESTIVAL_SELECTION_PREGNANT:
                switch (core->kind) {
                case FESTIVAL_ANIMAL_COW:
                    SetUiWindowText(&core->ui, gText_AnimalContest_PregnantCowIneligible);
                    break;
                case FESTIVAL_ANIMAL_SHEEP:
                    SetUiWindowText(&core->ui, gText_AnimalContest_PregnantSheepIneligible);
                    break;
                }
                core->phase = FESTIVAL_SELECTION_DISMISS_INELIGIBLE;
                break;
            case FESTIVAL_SELECTION_SHEARED:
                SetUiWindowText(&core->ui, gText_AnimalContest_ShornSheepIneligible);
                core->phase = FESTIVAL_SELECTION_DISMISS_INELIGIBLE;
                break;
            case FESTIVAL_SELECTION_UNCHECKED:
                break;
            }
            break;
        case FESTIVAL_SELECTION_DISMISS_INELIGIBLE:
            if (response != UI_WINDOW_READY)
                break;
            core->eligibility = FESTIVAL_SELECTION_UNCHECKED;
            core->phase = FESTIVAL_SELECTION_BROWSE;
            CloseUiWindow(&core->ui);
            break;
        case FESTIVAL_SELECTION_CONFIRM_ANIMAL: {
            if (response != UI_WINDOW_READY)
                break;
            char const * const chicken_accepted = gText_AnimalContest_ChickenEntryAccepted;
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
            char const * const cow_accepted = gText_AnimalContest_CowEntryAccepted;
            char const * const sheep_accepted = gText_AnimalContest_SheepEntryAccepted;
#elif defined(REGION_US)
            char const * const cow_accepted = gText_AnimalContest_ChickenEntryAccepted;
            char const * const sheep_accepted = gText_AnimalContest_ChickenEntryAccepted;
#endif
            switch (core->kind) {
            case FESTIVAL_ANIMAL_CHICKEN:
                switch (core->ui.GetChoiceResult()) {
                case FESTIVAL_SELECTION_YES:
                    SetUiWindowText(&core->ui, chicken_accepted);
                    core->phase = FESTIVAL_SELECTION_FINISH_ACCEPTED;
                    break;
                case FESTIVAL_SELECTION_NO:
                    SetUiWindowText(&core->ui, gText_AnimalContest_ChickenSelectionPrompt);
                    core->phase = FESTIVAL_SELECTION_DISMISS_RETRY;
                    break;
                }
                break;
            case FESTIVAL_ANIMAL_COW:
                switch (core->ui.GetChoiceResult()) {
                case FESTIVAL_SELECTION_YES:
                    SetUiWindowText(&core->ui, cow_accepted);
                    core->phase = FESTIVAL_SELECTION_FINISH_ACCEPTED;
                    break;
                case FESTIVAL_SELECTION_NO:
                    SetUiWindowText(&core->ui, gText_AnimalContest_CowSelectionPrompt);
                    core->phase = FESTIVAL_SELECTION_DISMISS_RETRY;
                    break;
                }
                break;
            case FESTIVAL_ANIMAL_SHEEP:
                switch (core->ui.GetChoiceResult()) {
                case FESTIVAL_SELECTION_YES:
                    SetUiWindowText(&core->ui, sheep_accepted);
                    core->phase = FESTIVAL_SELECTION_FINISH_ACCEPTED;
                    break;
                case FESTIVAL_SELECTION_NO:
                    SetUiWindowText(&core->ui, gText_AnimalContest_SheepSelectionPrompt);
                    core->phase = FESTIVAL_SELECTION_DISMISS_RETRY;
                    break;
                }
                break;
            }
            break;
        }
        case FESTIVAL_SELECTION_ASK_TO_CANCEL: {
            if (response != UI_WINDOW_READY)
                break;
            char const * const chicken_question = gText_AnimalContest_ChickenEntryDeclinedQuestion;
#if defined(UNIFY_REGIONS) || defined(LANGUAGE_JP)
            char const * const livestock_question = gText_AnimalContest_LivestockEntryDeclinedQuestion;
#elif defined(LANGUAGE_US)
            char const * const livestock_question = gText_AnimalContest_ChickenEntryDeclinedQuestion;
#endif
            switch (core->kind) {
            case FESTIVAL_ANIMAL_CHICKEN:
                SetUiWindowPromptChoices(&core->ui, chicken_question,
                    gText_AnimalContest_Yes, gText_AnimalContest_No, nullptr, nullptr, nullptr);
                core->phase = FESTIVAL_SELECTION_CONFIRM_CANCEL;
                break;
            case FESTIVAL_ANIMAL_COW:
                SetUiWindowPromptChoices(&core->ui, livestock_question,
                    gText_AnimalContest_Yes, gText_AnimalContest_No, nullptr, nullptr, nullptr);
                core->phase = FESTIVAL_SELECTION_CONFIRM_CANCEL;
                break;
            case FESTIVAL_ANIMAL_SHEEP:
                SetUiWindowPromptChoices(&core->ui, livestock_question,
                    gText_AnimalContest_Yes, gText_AnimalContest_No, nullptr, nullptr, nullptr);
                core->phase = FESTIVAL_SELECTION_CONFIRM_CANCEL;
                break;
            }
            break;
        }
        case FESTIVAL_SELECTION_CONFIRM_CANCEL:
            if (response != UI_WINDOW_READY)
                break;
            switch (core->kind) {
            case FESTIVAL_ANIMAL_CHICKEN:
                switch (core->ui.GetChoiceResult()) {
                case FESTIVAL_SELECTION_YES:
                    SetUiWindowText(&core->ui, gText_AnimalContest_ChickenEntryDeclinedResponse);
                    core->phase = FESTIVAL_SELECTION_FINISH_CANCELLED;
                    break;
                case FESTIVAL_SELECTION_NO:
                    SetUiWindowText(&core->ui, gText_AnimalContest_ChickenSelectionPrompt);
                    core->phase = FESTIVAL_SELECTION_DISMISS_RETRY;
                    break;
                }
                break;
            case FESTIVAL_ANIMAL_COW:
                switch (core->ui.GetChoiceResult()) {
                case FESTIVAL_SELECTION_YES:
                    SetUiWindowText(&core->ui, gText_AnimalContest_LivestockEntryDeclinedResponse);
                    core->phase = FESTIVAL_SELECTION_FINISH_CANCELLED;
                    break;
                case FESTIVAL_SELECTION_NO:
                    SetUiWindowText(&core->ui, gText_AnimalContest_CowSelectionPrompt);
                    core->phase = FESTIVAL_SELECTION_DISMISS_RETRY;
                    break;
                }
                break;
            case FESTIVAL_ANIMAL_SHEEP:
                switch (core->ui.GetChoiceResult()) {
                case FESTIVAL_SELECTION_YES:
                    SetUiWindowText(&core->ui, gText_AnimalContest_LivestockEntryDeclinedResponse);
                    core->phase = FESTIVAL_SELECTION_FINISH_CANCELLED;
                    break;
                case FESTIVAL_SELECTION_NO:
                    SetUiWindowText(&core->ui, gText_AnimalContest_SheepSelectionPrompt);
                    core->phase = FESTIVAL_SELECTION_DISMISS_RETRY;
                    break;
                }
                break;
            }
            break;
        case FESTIVAL_SELECTION_DISMISS_RETRY:
            if (response == UI_WINDOW_READY) {
                core->phase = FESTIVAL_SELECTION_BROWSE;
                CloseUiWindow(&core->ui);
            }
            break;
        case FESTIVAL_SELECTION_FINISH_CANCELLED:
            if (response == UI_WINDOW_READY) {
                core->phase = FESTIVAL_SELECTION_FADING_OUT;
                CloseUiWindow(&core->ui);
                core->result.kind = core->kind;
                core->result.animal_index = -1;
                leaving = true;
                HardwareBlendObject * fade = blend_slot.object;
                i32 step = BLEND_STEP_NORMAL;
                EndHardwareBlend(&fade->blend, step, BLEND_MODE_LIGHTEN, 1);
                GetHardwareCommandList(&core->state)->Append(blend_slot.object);
            }
            break;
        case FESTIVAL_SELECTION_FINISH_ACCEPTED:
            if (response == UI_WINDOW_READY) {
                core->result.kind = core->kind;
                core->result.animal_index = *(core->selected_row + core->animal_slots.slots);
                leaving = true;
                HardwareBlendObject * fade = blend_slot.object;
                i32 step = BLEND_STEP_NORMAL;
                EndHardwareBlend(&fade->blend, step, BLEND_MODE_LIGHTEN, 1);
                GetHardwareCommandList(&core->state)->Append(blend_slot.object);
                core->phase = FESTIVAL_SELECTION_FADING_OUT;
            }
            break;
        case FESTIVAL_SELECTION_FADING_OUT:
            break;
        }

        IndexedResourceSpriteParameters parameters;
        if (core->scroll_position >= core->scroll->bottom_limit - 160)
            core->down_arrow.visible = 0;
        else
            core->down_arrow.visible = 1;
        if (core->scroll_position == 0)
            core->up_arrow.visible = 0;
        else
            core->up_arrow.visible = 1;
        animate = false;
        if (response == UI_WINDOW_HIDDEN)
            animate = true;
        if (core->cursor.visible) {
            if (animate)
                UpdateIndexedResourceHandle(&core->cursor.resource);
            IndexedResourceGroupResult frame = core->cursor.resource.GetGroupData();
            parameters = core->cursor.parameters;
            parameters.x = core->cursor.x;
            parameters.y = core->cursor.row.position;
            parameters.priority = 1;
            parameters.palette_offset = core->cursor_palette.GetIndex();
            parameters.tile_offset = core->cursor_tiles.GetTileIndex();
            parameters.mosaic = 1;
            DrawIndexedResourceSprites(GetHardwareSpriteBuffer(&core->state), frame.sprites.Data(),
                frame.sprites.Count(), &parameters);
            QueueFestivalTiles(GetHardwareDmaQueue(&core->state), frame.tiles.GetData(),
                core->cursor_tiles.GetTileIndex(), frame.tiles.GetByteCount());
        }
        if (core->up_arrow.visible) {
            if (animate)
                UpdateIndexedResourceHandle(&core->up_arrow.resource);
            IndexedResourceGroupResult frame = core->up_arrow.resource.GetGroupData();
            parameters = core->up_arrow.parameters;
            parameters.x = core->up_arrow.x;
            parameters.y = core->up_arrow.y;
            parameters.priority = 1;
            parameters.palette_offset = core->arrow_palette.GetIndex();
            parameters.tile_offset = core->arrow_tiles.GetTileIndex();
            DrawIndexedResourceSprites(GetHardwareSpriteBuffer(&core->state), frame.sprites.Data(),
                frame.sprites.Count(), &parameters);
            QueueFestivalTiles(GetHardwareDmaQueue(&core->state), frame.tiles.GetData(),
                core->arrow_tiles.GetTileIndex(), frame.tiles.GetByteCount());
        }
        if (core->down_arrow.visible) {
            if (animate)
                UpdateIndexedResourceHandle(&core->down_arrow.resource);
            IndexedResourceGroupResult frame = core->down_arrow.resource.GetGroupData();
            parameters = core->down_arrow.parameters;
            parameters.x = core->down_arrow.x;
            parameters.y = core->down_arrow.y;
            parameters.priority = 1;
            parameters.palette_offset = core->arrow_palette.GetIndex();
            parameters.tile_offset = core->arrow_tiles.GetTileIndex();
            DrawIndexedResourceSprites(GetHardwareSpriteBuffer(&core->state), frame.sprites.Data(),
                frame.sprites.Count(), &parameters);
            QueueFestivalTiles(GetHardwareDmaQueue(&core->state), frame.tiles.GetData(),
                core->arrow_tiles.GetTileIndex(), frame.tiles.GetByteCount());
        }

        {
#if defined(REGION_US)
            // The wider labels change the spill order of the two row iterators.
            KeepFestivalTemporaries<355, false>();
#endif
            u32 row_index;
            {
                u32 object_index;
                FestivalSelectionRecords<FestivalSelectionPortraitRow, 16> * list;
                for (row_index = 0;
                     FestivalRowY(core->portrait_rows.storage, row_index)
                         + FESTIVAL_SELECTION_ROW_HEIGHT_PIXELS < core->scroll_position;
                     ++row_index) {
                }
                object_index = 0;
                if (row_index < core->portrait_rows.count) {
                    do {
                        FestivalSelectionPortraitRow * record;
                        list = &core->portrait_rows;
                        record = &list->storage[row_index];
                        if (record->y <= core->scroll_position + 160) {
                            i32 tile = core->row_tiles[object_index].GetTileIndex();
                            i32 palette = core->row_palettes[object_index].GetIndex();
                            QueueHardwareDmaTransfer(
                                GetHardwareDmaQueue(&core->state), record->tiles, OBJ_VRAM_TILES[tile], 4 * TILE_SIZE_4BPP);
                            {
                                HardwareDmaQueue * queue = GetHardwareDmaQueue(&core->state);
                                FestivalSelectionPortraitRow * source = &list->storage[row_index];
                                HardwareDmaQueue * palette_queue = queue;
                                QueueFestivalPalette(palette_queue, source->palette, palette, PLTT_SIZE_4BPP);
                            }
                            {
                                HardwareSpriteBufferState * buffer =
                                    GetHardwareSpriteBuffer(&core->state);
                                FestivalSelectionPortraitRow * source = &list->storage[row_index];
                                {
                                    i32 y = source->y - core->scroll_position;
                                    HardwareSpriteOamEntry sprite = InitializeMosaicSpriteOam(
                                        source->x, y, tile, palette, 1, ST_OAM_SIZE_1, ST_OAM_SQUARE);
                                    buffer->AppendSprite(sprite);
                                }
                            }
                            object_index++;
                        }
                        row_index++;
                    } while (row_index < list->count);
                }
            }
            {
                FestivalSelectionRecords<FestivalSelectionNameRow, 16> * list;
                for (row_index = 0;
                     FestivalRowY(core->name_rows.storage, row_index)
                         + FESTIVAL_SELECTION_ROW_HEIGHT_PIXELS < core->scroll_position;
                     ++row_index) {
                }
                if (row_index < core->name_rows.count) {
                    do {
                        FestivalSelectionNameRow * record;
                        list = &core->name_rows;
                        record = &list->storage[row_index];
                        if (record->y <= core->scroll_position + 160) {
                            QueueHardwareDmaTransfer(GetHardwareDmaQueue(&core->state), record->tiles,
                                record->destination, 12 * 2 * TILE_SIZE_4BPP);
                        }
                        row_index++;
                    } while (row_index < list->count);
                }
            }
        }
    }
}

FestivalAnimalSelectionScene::FestivalAnimalSelectionScene(SceneTransitionOwner next,
    GameStateSaveImage * image, i32 kind)
    : core(new FestivalAnimalSelectionCore(next, image, kind))
{
}

FestivalAnimalSelectionScene::~FestivalAnimalSelectionScene()
{
}

SceneTransitionOwner FestivalAnimalSelectionScene::Run()
{
    return RunFestivalAnimalSelectionCore(core.Get());
}

FestivalAnimalSelectionResult FestivalAnimalSelectionScene::GetSelectionResult() const
{
    return core->result;
}

#include FOMT_TEXT_INCLUDE(animal_festival_selection.cc)
