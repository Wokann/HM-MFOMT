#include "constants/calendar.h"
#include "constants/entities.h"
#include "constants/events.h"
#include "constants/tools.h"
#include "farm_status_screen.hh"

#include "animal.hh"
#include "livestock.hh"
#include "game_state.hh"
#include "time_of_day.hh"
#include "thumb_register_scope.h"
#include "scroll_state.hh"
#include "scroll_menu_rows.hh"
#include "records_screen.hh"
#include "font.hh"
#include "font_decimal.hh"
#include "font_draw.hh"
#include "gbaio.h"
#include <algorithm>
#include <new>

EXTERN_C
extern u8 const gFarmStatusPowerBerryIconTiles[];
extern u16 const gFarmStatusPowerBerryIconPalette[];
extern u8 const gFarmStatusMysticBerryIconTiles[];
extern u16 const gFarmStatusMysticBerryIconPalette[];
extern u8 const gFarmStatusRedRingIconTiles[];
extern u16 const gFarmStatusRedRingIconPalette[];
extern u8 const gFarmStatusPearlRingIconTiles[];
extern u16 const gFarmStatusPearlRingIconPalette[];
extern u8 const gFarmStatusBlueRingIconTiles[];
extern u16 const gFarmStatusBlueRingIconPalette[];
extern u8 const gFarmStatusOrangeRingIconTiles[];
extern u16 const gFarmStatusOrangeRingIconPalette[];
extern u8 const gFarmStatusGreenRingIconTiles[];
extern u16 const gFarmStatusGreenRingIconPalette[];
extern u8 const gFarmStatusPurpleRingIconTiles[];
extern u16 const gFarmStatusPurpleRingIconPalette[];
extern u8 const gFarmStatusBlackRingIconTiles[];
extern u16 const gFarmStatusBlackRingIconPalette[];
extern u8 const gFarmStatusFarmerPortraitTiles[];
extern u16 const gFarmStatusFarmerPortraitPalette[];
extern u8 const gFarmStatusKaiPortraitTiles[];
extern u16 const gFarmStatusKaiPortraitPalette[];
extern u8 const gFarmStatusGrayPortraitTiles[];
extern u16 const gFarmStatusGrayPortraitPalette[];
extern u8 const gFarmStatusRickPortraitTiles[];
extern u16 const gFarmStatusRickPortraitPalette[];
extern u8 const gFarmStatusCliffPortraitTiles[];
extern u16 const gFarmStatusCliffPortraitPalette[];
extern u8 const gFarmStatusDoctorPortraitTiles[];
extern u16 const gFarmStatusDoctorPortraitPalette[];
extern u8 const gFarmStatusKappaPortraitTiles[];
extern u16 const gFarmStatusKappaPortraitPalette[];
extern u8 const gFarmStatusWonPortraitTiles[];
extern u16 const gFarmStatusWonPortraitPalette[];
extern u8 const gFarmStatusGourmetPortraitTiles[];
extern u16 const gFarmStatusGourmetPortraitPalette[];
extern u8 const gFarmStatusChildPortraitTiles[];
extern u16 const gFarmStatusChildPortraitPalette[];
extern u8 const gAnimalFestivalIcon09Tiles[];
extern u16 const gAnimalFestivalIcon09Palette[];
extern u8 const gFarmStatusHorsePortraitTiles[];
extern u16 const gFarmStatusHorsePortraitPalette[];
extern u8 const gFarmStatusChickenCountIconTiles[];
extern u16 const gFarmStatusChickenCountIconPalette[];
extern u8 const gFarmStatusCowCountIconTiles[];
extern u16 const gFarmStatusCowCountIconPalette[];
extern u8 const gFarmStatusSheepCountIconTiles[];
extern u16 const gFarmStatusSheepCountIconPalette[];
extern u8 const gFarmStatusLearnedRecipeCountIconTiles[];
extern u16 const gFarmStatusLearnedRecipeCountIconPalette[];

extern u16 const gFarmStatusToolsPagePalette[];
extern u16 const gFarmStatusToolsPaletteBank1[];
extern u8 const gFarmStatusToolsTiles09C[];
extern u8 const gFarmStatusToolsTiles0A5[];
extern u8 const gFarmStatusToolsTiles0AE[];
extern u8 const gFarmStatusToolsTiles0B7[];
extern u8 const gFarmStatusToolsTile058[];
extern u8 const gFarmStatusToolsTile059[];
extern u8 const gFarmStatusToolsTile05A[];
extern u8 const gFarmStatusToolsTile05B[];

extern u8 const gAnimalFestivalIcon01Tiles[];
extern u16 const gAnimalFestivalIcon01Palette[];
extern u8 const gAnimalAffectionHeartIconTiles[];
extern u16 const gAnimalAffectionHeartIconPalette[];

extern u8 const gAdultCowIconTiles[];
extern u16 const gAdultCowIconPalette[];
extern u8 const gYoungCowIconTiles[];
extern u16 const gYoungCowIconPalette[];
extern u8 const gPregnantCowIconTiles[];
extern u16 const gPregnantCowIconPalette[];
extern u8 const gCalfIconTiles[];
extern u16 const gCalfIconPalette[];
extern u8 const gMilkedCowIconTiles[];
extern u16 const gMilkedCowIconPalette[];
extern u8 const gAdultChickenIconTiles[];
extern u16 const gAdultChickenIconPalette[];
extern u8 const gChickIconTiles[];
extern u16 const gChickIconPalette[];
extern u8 const gAdultSheepIconTiles[];
extern u16 const gAdultSheepIconPalette[];
extern u8 const gShearedSheepIconTiles[];
extern u16 const gShearedSheepIconPalette[];
extern u8 const gPregnantSheepIconTiles[];
extern u16 const gPregnantSheepIconPalette[];
extern u8 const gLambIconTiles[];
extern u16 const gLambIconPalette[];

extern u8 const gFarmStatusHarvestSpritesTile070[];
extern u8 const gFarmStatusHarvestSpritesTile071[];
extern u8 const gFarmStatusHarvestSpritesTile072[];
extern u8 const gFarmStatusHarvestSpritesTiles073[];
extern u8 const gFarmStatusHarvestSpritesTiles077[];
extern u8 const gFarmStatusHarvestSpriteCakeIconTiles[];
extern u16 const gFarmStatusHarvestSpriteCakeIconPalette[];
extern u8 const gFarmStatusHarvestSpritesTiles09C[];
extern u8 const gFarmStatusHarvestSpritesTiles0A5[];
extern u8 const gFarmStatusHarvestSpritesTiles0AE[];
extern u16 const gFarmStatusHarvestSpritesPagePalette[];

extern u16 const gFarmStatusCreatureIcon11Palette[];
extern u8 const gFarmStatusCreatureIcon11Tiles[];
extern u16 const gFarmStatusEarningsPagePalette[];
extern u8 const gFarmStatusEarningsTiles09C[];
extern u8 const gFarmStatusEarningsTiles0A5[];
extern u16 const gFarmStatusHarvestSpriteTaskIconPalette[];
extern u8 const gFarmStatusHarvestSpriteTaskIconTiles[];
EXTERN_C_END

template <typename T, u32 Capacity>
inline void FarmStatusEntries<T, Capacity>::PushBack(T const & value)
{
    if (count < Capacity) {
        std::construct(End(), value);
        ++count;
    }
}

inline GameStateSaveImage * FarmStatusScreenCore::GetSave() const
{
    return save;
}

FarmStatusScreenCore::FarmStatusScreenCore(GameStateSaveImage * image, u8 argument)
    : ScrollMenu(argument), save(image), pages()
{
    FarmStatusPageEntry entry;
    entry.Clear();
    entry.page = PAGE_OVERVIEW;
    pages.PushBack(entry);
    bool const has_chickens = (GetSave()->farm.coop.CountChickens() != 0);
    if (has_chickens) {
        entry.page = PAGE_CHICKENS;
        pages.PushBack(entry);
    }
    bool const has_cows = (GetSave()->farm.barn.CountCows() != 0);
    if (has_cows) {
        entry.page = PAGE_COWS;
        pages.PushBack(entry);
    }
    bool const has_sheep = (GetSave()->farm.barn.CountSheeps() != 0);
    if (has_sheep) {
        entry.page = PAGE_SHEEP;
        pages.PushBack(entry);
    }
    entry.page = PAGE_HARVEST_SPRITES;
    pages.PushBack(entry);
    entry.page = PAGE_EARNINGS;
    pages.PushBack(entry);
    entry.page = PAGE_TOOLS;
    pages.PushBack(entry);
    selected_page = 0;
    SelectPage(pages[selected_page].page);
}

static inline FixedStr<22> FarmStatusTitle(GameStateSaveImage const & image)
{
    FixedStr<22> title(image.farm.GetName());
    return title += gText_FarmStatus_OverviewTitle;
}

FarmStatusOverviewPage::FarmStatusOverviewPage(ScrollMenu * owner, GameStateSaveImage * image)
    : ScrollMenuPage(owner, image, 64, FarmStatusTitle(*image))
{
    ScrollState * view = scroll.Get();

#if defined(REGION_JP)
#define BIRD_UNIT gText_FarmStatus_CounterBirds
#define HEAD_UNIT gText_FarmStatus_CounterHeads
#define ANIMAL_UNIT gText_FarmStatus_CounterAnimals
#define SHEET_UNIT gText_FarmStatus_CounterSheets
#define PIECE_UNIT gText_FarmStatus_CounterPieces
#define LUMBER_UNIT gText_FarmStatus_CounterLongObjects
#elif defined(REGION_US)
#define BIRD_UNIT gText_FarmStatus_CountFieldPadding
#define HEAD_UNIT gText_FarmStatus_CountFieldPadding
#define ANIMAL_UNIT gText_FarmStatus_CountFieldPadding
#define SHEET_UNIT gText_FarmStatus_CountFieldPadding
#define PIECE_UNIT gText_FarmStatus_CountFieldPadding
#define LUMBER_UNIT gText_FarmStatus_CountFieldPadding
#endif

    // Keep the first counter buffer separate from its tile index in agbcp.
    UiTextTileBuffer<2> & birds = bird_count_label;
    i32 bird_tile = 0x38;
    birds.DrawLabel(BIRD_UNIT);
    InsertHardwareDmaTransfer(GetHardwareDmaQueue(&menu->state), birds.TileData(),
        BG_VRAM_TILES[bird_tile], birds.TileBytes());

    i32 head_tile = 0x3C;
    head_count_label.DrawLabel(HEAD_UNIT);
    InsertHardwareDmaTransfer(GetHardwareDmaQueue(&menu->state), head_count_label.TileData(),
        BG_VRAM_TILES[head_tile], head_count_label.TileBytes());
    animal_count_label.DrawLabel(ANIMAL_UNIT);
    i32 animal_tile = 0x40;
    InsertHardwareDmaTransfer(GetHardwareDmaQueue(&menu->state), animal_count_label.TileData(),
        BG_VRAM_TILES[animal_tile], animal_count_label.TileBytes());
    sheet_count_label.DrawLabel(SHEET_UNIT);
    i32 sheet_tile = 0x44;
    InsertHardwareDmaTransfer(GetHardwareDmaQueue(&menu->state), sheet_count_label.TileData(),
        BG_VRAM_TILES[sheet_tile], sheet_count_label.TileBytes());
    piece_count_label.DrawLabel(PIECE_UNIT);
    i32 piece_tile = 0x48;
    InsertHardwareDmaTransfer(GetHardwareDmaQueue(&menu->state), piece_count_label.TileData(),
        BG_VRAM_TILES[piece_tile], piece_count_label.TileBytes());
    lumber_count_label.DrawLabel(LUMBER_UNIT);
    i32 lumber_tile = 0x4C;
    InsertHardwareDmaTransfer(GetHardwareDmaQueue(&menu->state), lumber_count_label.TileData(),
        BG_VRAM_TILES[lumber_tile], lumber_count_label.TileBytes());

#undef BIRD_UNIT
#undef HEAD_UNIT
#undef ANIMAL_UNIT
#undef SHEET_UNIT
#undef PIECE_UNIT
#undef LUMBER_UNIT

    gold_unit.DrawLabel(gText_FarmStatus_GoldUnit);
    i32 gold_tile = 0x50;
    InsertHardwareDmaTransfer(GetHardwareDmaQueue(&menu->state), gold_unit.TileData(),
        BG_VRAM_TILES[gold_tile], gold_unit.TileBytes());

    i32 champion_tile = 0x54;
    InsertHardwareDmaTransfer(GetHardwareDmaQueue(&menu->state), gAnimalFestivalIcon01Tiles,
        BG_VRAM_TILES[champion_tile], 4 * TILE_SIZE_4BPP);
    InsertHardwareDmaTransfer(GetHardwareDmaQueue(&menu->state), gAnimalFestivalIcon01Palette,
        BG_PLTT_BANKS[1], PLTT_SIZE_4BPP);
    i32 heart_tile = 0x58;
    InsertHardwareDmaTransfer(GetHardwareDmaQueue(&menu->state), gAnimalAffectionHeartIconTiles,
        BG_VRAM_TILES[heart_tile], TILE_SIZE_4BPP);
    InsertHardwareDmaTransfer(GetHardwareDmaQueue(&menu->state), gAnimalAffectionHeartIconPalette,
        BG_PLTT_BANKS[2], PLTT_SIZE_4BPP);
    i32 power_berry_tile = 0x59;
    InsertHardwareDmaTransfer(GetHardwareDmaQueue(&menu->state), gFarmStatusPowerBerryIconTiles,
        BG_VRAM_TILES[power_berry_tile], TILE_SIZE_4BPP);
    InsertHardwareDmaTransfer(GetHardwareDmaQueue(&menu->state), gFarmStatusPowerBerryIconPalette,
        BG_PLTT_BANKS[3], PLTT_SIZE_4BPP);
    i32 mystic_berry_tile = 0x5A;
    InsertHardwareDmaTransfer(GetHardwareDmaQueue(&menu->state), gFarmStatusMysticBerryIconTiles,
        BG_VRAM_TILES[mystic_berry_tile], TILE_SIZE_4BPP);
    InsertHardwareDmaTransfer(GetHardwareDmaQueue(&menu->state), gFarmStatusMysticBerryIconPalette,
        BG_PLTT_BANKS[4], PLTT_SIZE_4BPP);

    i32 red_ring_tile = 0x5C;
    InsertHardwareDmaTransfer(GetHardwareDmaQueue(&menu->state), gFarmStatusRedRingIconTiles,
        BG_VRAM_TILES[red_ring_tile], 4 * TILE_SIZE_4BPP);
    InsertHardwareDmaTransfer(GetHardwareDmaQueue(&menu->state), gFarmStatusRedRingIconPalette,
        BG_PLTT_BANKS[5], PLTT_SIZE_4BPP);
    i32 pearl_ring_tile = 0x60;
    InsertHardwareDmaTransfer(GetHardwareDmaQueue(&menu->state), gFarmStatusPearlRingIconTiles,
        BG_VRAM_TILES[pearl_ring_tile], 4 * TILE_SIZE_4BPP);
    InsertHardwareDmaTransfer(GetHardwareDmaQueue(&menu->state), gFarmStatusPearlRingIconPalette,
        BG_PLTT_BANKS[6], PLTT_SIZE_4BPP);
    i32 blue_ring_tile = 0x64;
    InsertHardwareDmaTransfer(GetHardwareDmaQueue(&menu->state), gFarmStatusBlueRingIconTiles,
        BG_VRAM_TILES[blue_ring_tile], 4 * TILE_SIZE_4BPP);
    InsertHardwareDmaTransfer(GetHardwareDmaQueue(&menu->state), gFarmStatusBlueRingIconPalette,
        BG_PLTT_BANKS[7], PLTT_SIZE_4BPP);
    i32 orange_ring_tile = 0x68;
    InsertHardwareDmaTransfer(GetHardwareDmaQueue(&menu->state), gFarmStatusOrangeRingIconTiles,
        BG_VRAM_TILES[orange_ring_tile], 4 * TILE_SIZE_4BPP);
    InsertHardwareDmaTransfer(GetHardwareDmaQueue(&menu->state), gFarmStatusOrangeRingIconPalette,
        BG_PLTT_BANKS[8], PLTT_SIZE_4BPP);
    i32 green_ring_tile = 0x6C;
    InsertHardwareDmaTransfer(GetHardwareDmaQueue(&menu->state), gFarmStatusGreenRingIconTiles,
        BG_VRAM_TILES[green_ring_tile], 4 * TILE_SIZE_4BPP);
    InsertHardwareDmaTransfer(GetHardwareDmaQueue(&menu->state), gFarmStatusGreenRingIconPalette,
        BG_PLTT_BANKS[9], PLTT_SIZE_4BPP);
    i32 purple_ring_tile = 0x70;
    InsertHardwareDmaTransfer(GetHardwareDmaQueue(&menu->state), gFarmStatusPurpleRingIconTiles,
        BG_VRAM_TILES[purple_ring_tile], 4 * TILE_SIZE_4BPP);
    InsertHardwareDmaTransfer(GetHardwareDmaQueue(&menu->state), gFarmStatusPurpleRingIconPalette,
        BG_PLTT_BANKS[10], PLTT_SIZE_4BPP);
    i32 black_ring_tile = 0x74;
    InsertHardwareDmaTransfer(GetHardwareDmaQueue(&menu->state), gFarmStatusBlackRingIconTiles,
        BG_VRAM_TILES[black_ring_tile], 4 * TILE_SIZE_4BPP);
    // Declare the row before the last palette upload to preserve the temporary slots.
    i32 row;
    InsertHardwareDmaTransfer(GetHardwareDmaQueue(&menu->state), gFarmStatusBlackRingIconPalette,
        BG_PLTT_BANKS[11], PLTT_SIZE_4BPP);

    row = 4;
    ScrollMenuSpriteRow icon;
    icon.y = row * 8;
    icon.x = 0;
    icon.tiles = gFarmStatusCreatureIcon11Tiles;
    icon.palette = gFarmStatusCreatureIcon11Palette;
    AppendReportRow(&sprites, icon);
    u32 balance = save_image->money_account.balance;
#if defined(REGION_JP)
    DrawDecimalTo2x2Tilemap(balance, &view->rows[row][22], 0x120, 0, 32);
#elif defined(REGION_US)
    DrawDecimalTo1x2Tilemap(balance, &view->rows[row][22], 0x120, 0, 32);
#endif
    Fill2DGfxTilemapRect(&view->rows[row][23], static_cast<u16>(gold_tile), 2, 2, 0, 32);
    row += 3;

    icon.y = row * 8;
    icon.x = 0;
    icon.tiles = gFarmStatusFarmerPortraitTiles;
    icon.palette = gFarmStatusFarmerPortraitPalette;
    AppendReportRow(&sprites, icon);
    farmer_name.Clear();
    farmer_name.DrawString(0, 0, save_image->farmer.GetName());
    InsertHardwareDmaTransfer(GetHardwareDmaQueue(&menu->state), farmer_name.TileData(),
        BG_VRAM_TILES[0x180], farmer_name.TileBytes());
    Fill2DGfxTilemapRect(&view->rows[row][2], 0x180, 12, 2, 0, 32);
    if (HasFarmerMysticBerry(save_image->farmer))
        Fill2DGfxTilemapRect(&view->rows[row + 2][2], static_cast<u16>(mystic_berry_tile), 1, 1, 4, 32);
    u32 berries = GetFarmerPowerBerryCount(save_image->farmer);
    for (u32 i = 0; i < berries; ++i)
        Fill2DGfxTilemapRect(&view->rows[row + 2][i + 4],
            static_cast<u16>(power_berry_tile), 1, 1, 3, 32);

    // For the first ring the shift discards all other bits. Later rings use the sign alone.
    if (save_image->event_state.rings.ShiftToSignBit(RING_ANNIVERSARY) != 0)
        Fill2DGfxTilemapRect(&view->rows[row][16], static_cast<u16>(red_ring_tile), 2, 2, 5, 32);
    if (save_image->event_state.rings.ShiftToSignBit(RING_TEN_MILLION_STEPS) < 0)
        Fill2DGfxTilemapRect(&view->rows[row][18], static_cast<u16>(pearl_ring_tile), 2, 2, 6, 32);
    if (save_image->event_state.rings.ShiftToSignBit(RING_BIRTHDAY) < 0)
        Fill2DGfxTilemapRect(&view->rows[row][20], static_cast<u16>(blue_ring_tile), 2, 2, 7, 32);
    if (save_image->event_state.rings.ShiftToSignBit(RING_WEDDING) < 0)
        Fill2DGfxTilemapRect(&view->rows[row][22], static_cast<u16>(orange_ring_tile), 2, 2, 8, 32);
    if (save_image->event_state.rings.ShiftToSignBit(RING_MAILBOX) < 0)
        Fill2DGfxTilemapRect(&view->rows[row][24], static_cast<u16>(green_ring_tile), 2, 2, 9, 32);
    if (save_image->event_state.rings.ShiftToSignBit(RING_STARRY_NIGHT) < 0)
        Fill2DGfxTilemapRect(&view->rows[row][26], static_cast<u16>(purple_ring_tile), 2, 2, 10, 32);
    if (save_image->event_state.rings.ShiftToSignBit(RING_WINTER_THANKSGIVING) < 0)
        Fill2DGfxTilemapRect(&view->rows[row][28], static_cast<u16>(black_ring_tile), 2, 2, 11, 32);

    row += 4;

    if (save_image->npcs.IsMarried()) {
        u32 character = save_image->npcs.GetSpouseCharacterId();
        Bachelor const * spouse = save_image->npcs.GetBachelor(character);
        switch (character) {
        case ENTITY_KAI:
            icon.tiles = gFarmStatusKaiPortraitTiles;
            icon.palette = gFarmStatusKaiPortraitPalette;
            break;
        case ENTITY_GRAY:
            icon.tiles = gFarmStatusGrayPortraitTiles;
            icon.palette = gFarmStatusGrayPortraitPalette;
            break;
        case ENTITY_RICK:
            icon.tiles = gFarmStatusRickPortraitTiles;
            icon.palette = gFarmStatusRickPortraitPalette;
            break;
        case ENTITY_CLIFF:
            icon.tiles = gFarmStatusCliffPortraitTiles;
            icon.palette = gFarmStatusCliffPortraitPalette;
            break;
        case ENTITY_DOCTOR:
            icon.tiles = gFarmStatusDoctorPortraitTiles;
            icon.palette = gFarmStatusDoctorPortraitPalette;
            break;
        case ENTITY_KAPPA:
            icon.tiles = gFarmStatusKappaPortraitTiles;
            icon.palette = gFarmStatusKappaPortraitPalette;
            break;
        case ENTITY_WON:
            icon.tiles = gFarmStatusWonPortraitTiles;
            icon.palette = gFarmStatusWonPortraitPalette;
            break;
        case ENTITY_GOURMET:
            icon.tiles = gFarmStatusGourmetPortraitTiles;
            icon.palette = gFarmStatusGourmetPortraitPalette;
            break;
        default:
            spouse = nullptr;
            break;
        }
        if (spouse != nullptr) {
            icon.y = row * 8;
            icon.x = 0;
            AppendReportRow(&sprites, icon);
            spouse_name.Clear();
            spouse_name.DrawString(0, 0, save_image->npcs.GetCharacterName(character));
            InsertHardwareDmaTransfer(GetHardwareDmaQueue(&menu->state), spouse_name.TileData(),
                BG_VRAM_TILES[0x198], spouse_name.TileBytes());
            Fill2DGfxTilemapRect(&view->rows[row][2], 0x198, 12, 2, 0, 32);
            u32 hearts = std::min(10u, spouse->GetLove() / 6553);
            for (u32 i = 0; i < hearts; ++i)
                Fill2DGfxTilemapRect(&view->rows[row + 2][i + 4],
                    static_cast<u16>(heart_tile), 1, 1, 2, 32);
        }

        Child const * child = save_image->npcs.GetChild();
        if (child != nullptr) {
            icon.y = row * 8;
            icon.x = 120;
            icon.tiles = gFarmStatusChildPortraitTiles;
            icon.palette = gFarmStatusChildPortraitPalette;
            AppendReportRow(&sprites, icon);
            child_name.Clear();
            child_name.DrawString(0, 0, child->GetName());
            InsertHardwareDmaTransfer(GetHardwareDmaQueue(&menu->state), child_name.TileData(),
                BG_VRAM_TILES[0x1B0], child_name.TileBytes());
            Fill2DGfxTilemapRect(&view->rows[row][17], 0x1B0, 12, 2, 0, 32);
            u32 hearts = std::min(10u, child->GetFriendship() / 25);
            for (u32 i = 0; i < hearts; ++i)
                Fill2DGfxTilemapRect(&view->rows[row + 2][i + 19],
                    static_cast<u16>(heart_tile), 1, 1, 2, 32);
        }
        row += 5;
    }

    icon.y = row * 8;
    icon.x = 0;
    icon.tiles = gAnimalFestivalIcon09Tiles;
    icon.palette = gAnimalFestivalIcon09Palette;
    AppendReportRow(&sprites, icon);
    if (save_image->dog.IsFestivalWinner())
        Fill2DGfxTilemapRect(&view->rows[row - 2][0], static_cast<u16>(champion_tile), 2, 2, 1, 32);
    dog_name.Clear();
    dog_name.DrawString(0, 0, save_image->dog.GetName());
    InsertHardwareDmaTransfer(GetHardwareDmaQueue(&menu->state), dog_name.TileData(),
        BG_VRAM_TILES[0x1C8], dog_name.TileBytes());
    Fill2DGfxTilemapRect(&view->rows[row][2], 0x1C8, 12, 2, 0, 32);
    u32 dog_hearts = std::min(10u, save_image->dog.GetAffection() / 25);
    for (u32 i = 0; i < dog_hearts; ++i)
        Fill2DGfxTilemapRect(&view->rows[row + 2][i + 4], static_cast<u16>(heart_tile), 1, 1, 2, 32);

    Horse const * horse = save_image->farm.GetHorse();
    if (horse != nullptr) {
        icon.y = row * 8;
        icon.x = 120;
        icon.tiles = gFarmStatusHorsePortraitTiles;
        icon.palette = gFarmStatusHorsePortraitPalette;
        AppendReportRow(&sprites, icon);
        if (horse->IsFestivalWinner())
            Fill2DGfxTilemapRect(&view->rows[row - 2][15],
                static_cast<u16>(champion_tile), 2, 2, 1, 32);
        horse_name.Clear();
        horse_name.DrawString(0, 0, horse->GetName());
        InsertHardwareDmaTransfer(GetHardwareDmaQueue(&menu->state), horse_name.TileData(),
            BG_VRAM_TILES[0x1E0], horse_name.TileBytes());
        Fill2DGfxTilemapRect(&view->rows[row][17], 0x1E0, 12, 2, 0, 32);
        u32 hearts = std::min(10u, horse->GetAffection() / 25);
        for (u32 i = 0; i < hearts; ++i)
            Fill2DGfxTilemapRect(&view->rows[row + 2][i + 19],
                static_cast<u16>(heart_tile), 1, 1, 2, 32);
    }
    row += 4;

    icon.y = row * 8;
    icon.x = 32;
    icon.tiles = gAdultChickenIconTiles;
    icon.palette = gAdultChickenIconPalette;
    AppendReportRow(&sprites, icon);
#if defined(REGION_JP)
    DrawDecimalTo2x2Tilemap(save_image->farm.coop.CountChickens(), &view->rows[row][9], 0x120, 0, 32);
#elif defined(REGION_US)
    DrawDecimalTo1x2Tilemap(save_image->farm.coop.CountChickens(), &view->rows[row][9], 0x120, 0, 32);
#endif
    Fill2DGfxTilemapRect(&view->rows[row][10], static_cast<u16>(bird_tile), 2, 2, 0, 32);
    icon.x = 148;
    icon.tiles = gFarmStatusChickenCountIconTiles;
    icon.palette = gFarmStatusChickenCountIconPalette;
    AppendReportRow(&sprites, icon);
#if defined(REGION_JP)
    DrawDecimalTo2x2Tilemap(save_image->farm.coop.GetStoredBushelCount(),
        &view->rows[row][25], 0x120, 0, 32);
#elif defined(REGION_US)
    DrawDecimalTo1x2Tilemap(save_image->farm.coop.GetStoredBushelCount(),
        &view->rows[row][25], 0x120, 0, 32);
#endif
    Fill2DGfxTilemapRect(&view->rows[row][26], static_cast<u16>(piece_tile), 2, 2, 0, 32);
    row += 3;

    icon.y = row * 8;
    icon.x = 32;
    icon.tiles = gAdultCowIconTiles;
    icon.palette = gAdultCowIconPalette;
    AppendReportRow(&sprites, icon);
#if defined(REGION_JP)
    DrawDecimalTo2x2Tilemap(save_image->farm.barn.CountCows(), &view->rows[row][9], 0x120, 0, 32);
#elif defined(REGION_US)
    DrawDecimalTo1x2Tilemap(save_image->farm.barn.CountCows(), &view->rows[row][9], 0x120, 0, 32);
#endif
    Fill2DGfxTilemapRect(&view->rows[row][10], static_cast<u16>(head_tile), 2, 2, 0, 32);
    icon.x = 148;
    icon.tiles = gFarmStatusCowCountIconTiles;
    icon.palette = gFarmStatusCowCountIconPalette;
    AppendReportRow(&sprites, icon);
#if defined(REGION_JP)
    DrawDecimalTo2x2Tilemap(save_image->farm.barn.GetStoredBushelCount(),
        &view->rows[row][25], 0x120, 0, 32);
#elif defined(REGION_US)
    DrawDecimalTo1x2Tilemap(save_image->farm.barn.GetStoredBushelCount(),
        &view->rows[row][25], 0x120, 0, 32);
#endif
    Fill2DGfxTilemapRect(&view->rows[row][26], static_cast<u16>(piece_tile), 2, 2, 0, 32);
    row += 3;

    icon.y = row * 8;
    icon.x = 32;
    icon.tiles = gAdultSheepIconTiles;
    icon.palette = gAdultSheepIconPalette;
    AppendReportRow(&sprites, icon);
#if defined(REGION_JP)
    DrawDecimalTo2x2Tilemap(save_image->farm.barn.CountSheeps(), &view->rows[row][9], 0x120, 0, 32);
#elif defined(REGION_US)
    DrawDecimalTo1x2Tilemap(save_image->farm.barn.CountSheeps(), &view->rows[row][9], 0x120, 0, 32);
#endif
    Fill2DGfxTilemapRect(&view->rows[row][10], static_cast<u16>(head_tile), 2, 2, 0, 32);
    row += 3;

    icon.y = row * 8;
    icon.x = 32;
    icon.tiles = gFarmStatusSheepCountIconTiles;
    icon.palette = gFarmStatusSheepCountIconPalette;
    AppendReportRow(&sprites, icon);
#if defined(REGION_JP)
    DrawDecimalTo2x2Tilemap(save_image->cooking_recipes.CountLearnedRecipes(),
        &view->rows[row][11], 0x120, 0, 32);
#elif defined(REGION_US)
    DrawDecimalTo1x2Tilemap(save_image->cooking_recipes.CountLearnedRecipes(),
        &view->rows[row][11], 0x120, 0, 32);
#endif
    Fill2DGfxTilemapRect(&view->rows[row][12], static_cast<u16>(sheet_tile), 2, 2, 0, 32);
    icon.y = row * 8;
    icon.x = 148;
    icon.tiles = gFarmStatusLearnedRecipeCountIconTiles;
    icon.palette = gFarmStatusLearnedRecipeCountIconPalette;
    AppendReportRow(&sprites, icon);
#if defined(REGION_JP)
    DrawDecimalTo2x2Tilemap(save_image->farm.GetStoredLumberCount(),
        &view->rows[row][25], 0x120, 0, 32);
#elif defined(REGION_US)
    DrawDecimalTo1x2Tilemap(save_image->farm.GetStoredLumberCount(),
        &view->rows[row][25], 0x120, 0, 32);
#endif
    Fill2DGfxTilemapRect(&view->rows[row][26], static_cast<u16>(lumber_tile), 2, 2, 0, 32);
    row += 3;
    SetScrollBottomLimit(view, row * 8);
}

template <u32 Width>
static inline void DrawAnimalStatusLabel(HardwareDmaQueue * queue,
    UiTextTileBuffer<Width> & label, char const * text, u32 tile)
{
    label.DrawLabel(text);
    InsertHardwareDmaTransfer(queue, label.TileData(), BG_VRAM_TILES[tile], label.TileBytes());
}

FarmStatusAnimalPage::FarmStatusAnimalPage(ScrollMenu * owner, GameStateSaveImage * image,
    u32 rows, char const * title)
    : ScrollMenuPage(owner, image, rows, title)
{
    HardwareDmaQueue * queue = GetHardwareDmaQueue(&menu->state);

    healthy_label.Clear();
    DrawAnimalStatusLabel(queue, healthy_label, gText_FarmStatus_Healthy, CONDITION_TILE);
    DrawAnimalStatusLabel(queue, unhappy_label, gText_FarmStatus_Unhappy,
        CONDITION_TILE + CONDITION_LABEL_WIDTH * 2);
    sick_label.Clear();
    DrawAnimalStatusLabel(queue, sick_label, gText_FarmStatus_Sick,
        CONDITION_TILE + CONDITION_LABEL_WIDTH * 4);

    DrawAnimalStatusLabel(queue, spring_label, gText_FarmStatus_Spring, SEASON_TILE);
    DrawAnimalStatusLabel(queue, summer_label, gText_FarmStatus_Summer,
        SEASON_TILE + SEASON_LABEL_WIDTH * 2);
    DrawAnimalStatusLabel(queue, autumn_label, gText_FarmStatus_Autumn,
        SEASON_TILE + SEASON_LABEL_WIDTH * 4);
    DrawAnimalStatusLabel(queue, winter_label, gText_FarmStatus_Winter,
        SEASON_TILE + SEASON_LABEL_WIDTH * 6);

    DrawAnimalStatusLabel(queue, age_label, gText_FarmStatus_AgeUnit, YEAR_TILE);
#if defined(REGION_JP)
    char const * day_unit = gText_FarmStatus_DayUnit;
#elif defined(REGION_US)
    char const * day_unit = gText_FarmStatus_CountFieldPadding;
#endif
    DrawAnimalStatusLabel(queue, count_label, day_unit, DAY_TILE);

    InsertHardwareDmaTransfer(queue, gAnimalFestivalIcon01Tiles,
        BG_VRAM_TILES[CHAMPION_TILE], 4 * TILE_SIZE_4BPP);
    InsertHardwareDmaTransfer(queue, gAnimalFestivalIcon01Palette,
        BG_PLTT_BANKS[1], PLTT_SIZE_4BPP);
    InsertHardwareDmaTransfer(queue, gAnimalAffectionHeartIconTiles,
        BG_VRAM_TILES[HEART_TILE], TILE_SIZE_4BPP);
    InsertHardwareDmaTransfer(queue, gAnimalAffectionHeartIconPalette,
        BG_PLTT_BANKS[2], PLTT_SIZE_4BPP);
}

u32 const * FarmStatusAnimalPage::DrawAnimalName(u32 index, char const * text)
{
    if (index < 16) {
        UiTextTileBuffer<12> & buffer = name_tiles[index];
        buffer.Clear();
        buffer.DrawString(0, 0, text);
        return buffer.TileData();
    }
    return nullptr;
}

u32 FarmStatusAnimalPage::Draw()
{
    ScrollMenuPage::Draw();
    return 1;
}

extern "C" u32 GetAnimalAffectionHearts(Animal const * animal)
{
    return std::min(10u, animal->GetAffection() / 25);
}

extern "C" u32 GetFarmStatusLivestockConditionTile(Livestock const * animal)
{
    u32 const first_tile = FarmStatusAnimalPage::CONDITION_TILE;
    u32 const label_tiles = UiTextTileBuffer<FarmStatusAnimalPage::CONDITION_LABEL_WIDTH>::TileCount;

    if (animal->IsSick())
        return first_tile + 2 * label_tiles;
    if (animal->IsUnhappy())
        return first_tile + label_tiles;
    return first_tile;
}

void FarmStatusAnimalPage::AddAnimalRow(u32 row, Livestock const & animal,
    u8 const * tiles, u16 const * palette)
{
    u32 tile_row = row * 5 + 5;
    ScrollMenuSpriteRow sprite;
    sprite.y = tile_row * 8;
    sprite.x = 8;
    sprite.tiles = tiles;
    sprite.palette = palette;
    sprites.PushBack(sprite);

    ScrollState * state = scroll.Get();
    if (animal.IsFestivalWinner())
        Fill2DGfxTilemapRect(&state->rows[tile_row - 2][1], CHAMPION_TILE, 2, 2, 1, 32);

    u32 hearts = GetAnimalAffectionHearts(&animal);
    for (u32 heart = 0; heart < hearts; ++heart)
        Fill2DGfxTilemapRect(&state->rows[tile_row + 2][5 + heart], HEART_TILE, 1, 1, 2, 32);

    ScrollMenuTransferRow transfer;
    transfer.y = tile_row * 8;
    transfer.source = DrawAnimalName(row, animal.GetName());
    u32 name_tile = 384 + (row & 3) * 24;
    Fill2DGfxTilemapRect(&state->rows[tile_row][3], name_tile, 12, 2, 0, 32);
    transfer.destination = BG_VRAM_TILES[name_tile];
    transfer.size = 24 * TILE_SIZE_4BPP;
    transfers.PushBack(transfer);

    u16 * status = &state->rows[tile_row][16];
    u16 condition_tile = GetFarmStatusLivestockConditionTile(&animal);
    Fill2DGfxTilemapRect(status, condition_tile, CONDITION_LABEL_WIDTH, 2, 0, 32);

    u32 years = animal.GetAge() / 120;
#if defined(REGION_JP)
    DrawDecimalTo2x2Tilemap(years, &state->rows[tile_row][26], 0x120, 0, 32);
#elif defined(REGION_US)
    DrawDecimalTo1x2Tilemap(years, &state->rows[tile_row][26], 0x120, 0, 32);
#endif
    Fill2DGfxTilemapRect(&state->rows[tile_row][27], YEAR_TILE, 2, 2, 0, 32);

    // Count one extra day back when displaying a birthday before 06:00.
    u32 extra_day = 0;
    if (save_image->clock.calendar.time.clock_hour < 6)
        extra_day = 1;
    GameDate const birthday = save_image->clock.calendar.date - (animal.GetAge() + extra_day);
    Fill2DGfxTilemapRect(&state->rows[tile_row + 2][SEASON_COLUMN],
        static_cast<u16>(SEASON_TILE + birthday.GetSeason() * (SEASON_LABEL_WIDTH * 2)),
        SEASON_LABEL_WIDTH, 2, 0, 32);
#if defined(REGION_JP)
    DrawDecimalTo2x2Tilemap(birthday.GetDay() + 1, &state->rows[tile_row + 2][26], 0x120, 0, 32);
#elif defined(REGION_US)
    DrawDecimalTo1x2Tilemap(birthday.GetDay() + 1, &state->rows[tile_row + 2][26], 0x120, 0, 32);
#endif
    Fill2DGfxTilemapRect(&state->rows[tile_row + 2][27], DAY_TILE, 2, 2, 0, 32);
}

FarmStatusChickenPage::FarmStatusChickenPage(ScrollMenu * menu, GameStateSaveImage * image)
    : FarmStatusAnimalPage(menu, image, Coop::MAX_CAPACITY * 5 + 5, gText_FarmStatus_ChickenList)
{
    u32 count = 0;
    u32 slot = 0;
    u32 capacity = save_image->farm.coop.GetCapacity();
    for (; slot < capacity; ++slot) {
        Chicken const * chicken = save_image->farm.coop.GetChicken(slot);
        if (chicken) {
            u8 const * tiles;
            u16 const * palette;
            switch (chicken->GetGrowthStage()) {
            case ANIMAL_CHICKEN_GROWTH_STAGE_ADULT:
                tiles = gAdultChickenIconTiles;
                palette = gAdultChickenIconPalette;
                break;
            case ANIMAL_CHICKEN_GROWTH_STAGE_CHICK:
            default:
                tiles = gChickIconTiles;
                palette = gChickIconPalette;
                break;
            }
            AddAnimalRow(count, *chicken, tiles, palette);
            ++count;
        }
    }
    SetScrollBottomLimit(scroll.Get(), (count * 5 + 5) * 8);
}

FarmStatusCowPage::FarmStatusCowPage(ScrollMenu * menu, GameStateSaveImage * image)
    : FarmStatusAnimalPage(menu, image, Barn::MAX_CAPACITY * 5 + 5, gText_FarmStatus_CattleList)
{
    u32 count = 0;
    u32 slot = 0;
    u32 capacity = save_image->farm.barn.GetCapacity();
    for (; slot < capacity; ++slot) {
        Cow const * cow = save_image->farm.barn.GetCow(slot);
        if (cow) {
            u8 const * tiles;
            u16 const * palette;
            switch (cow->GetGrowthStage()) {
            case ANIMAL_COW_GROWTH_STAGE_ADULT:
                tiles = gAdultCowIconTiles;
                palette = gAdultCowIconPalette;
                if (cow->IsPregnant()) {
                    tiles = gPregnantCowIconTiles;
                    palette = gPregnantCowIconPalette;
                } else if (cow->HasBeenMilked()) {
                    tiles = gMilkedCowIconTiles;
                    palette = gMilkedCowIconPalette;
                }
                break;
            case ANIMAL_COW_GROWTH_STAGE_YOUNG:
                tiles = gYoungCowIconTiles;
                palette = gYoungCowIconPalette;
                break;
            case ANIMAL_COW_GROWTH_STAGE_CALF:
            default:
                tiles = gCalfIconTiles;
                palette = gCalfIconPalette;
                break;
            }
            AddAnimalRow(count, *cow, tiles, palette);
            ++count;
        }
    }
    SetScrollBottomLimit(scroll.Get(), (count * 5 + 5) * 8);
}

FarmStatusSheepPage::FarmStatusSheepPage(ScrollMenu * menu, GameStateSaveImage * image)
    : FarmStatusAnimalPage(menu, image, Barn::MAX_CAPACITY * 5 + 5, gText_FarmStatus_SheepList)
{
    u32 count = 0;
    u32 slot = 0;
    u32 capacity = save_image->farm.barn.GetCapacity();
    for (; slot < capacity; ++slot) {
        Sheep const * sheep = save_image->farm.barn.GetSheep(slot);
        if (sheep) {
            u8 const * tiles;
            u16 const * palette;
            switch (sheep->GetGrowthStage()) {
            case ANIMAL_SHEEP_GROWTH_STAGE_ADULT:
                tiles = gAdultSheepIconTiles;
                palette = gAdultSheepIconPalette;
                if (sheep->IsPregnant()) {
                    tiles = gPregnantSheepIconTiles;
                    palette = gPregnantSheepIconPalette;
                } else if (sheep->IsSheared()) {
                    tiles = gShearedSheepIconTiles;
                    palette = gShearedSheepIconPalette;
                }
                break;
            case ANIMAL_SHEEP_GROWTH_STAGE_LAMB:
            default:
                tiles = gLambIconTiles;
                palette = gLambIconPalette;
                break;
            }
            AddAnimalRow(count, *sheep, tiles, palette);
            ++count;
        }
    }
    SetScrollBottomLimit(scroll.Get(), (count * 5 + 5) * 8);
}

static inline void DrawHarvestSpriteSkill(ScrollState * view, i32 row, i32 offset,
    HarvestSprite const & sprite, HarvestSprite::Task task, u32 symbol, u32 bar)
{
    i32 tile = 0;
    Fill2DGfxTilemapRect(&view->rows[row + offset][4], static_cast<u16>(symbol), 1, 1, 2, 32);
    i32 pixels = sprite.GetTaskExp(task) * 80 / 255;
    for (; tile < pixels / 8; ++tile)
        Fill2DGfxTilemapRect(&view->rows[row + offset][tile + 5],
            static_cast<u16>(bar + 8), 1, 1, 3, 32);
    if (tile < 10) {
        Fill2DGfxTilemapRect(&view->rows[row + offset][tile + 5],
            static_cast<u16>(bar + pixels % 8), 1, 1, 3, 32);
        for (++tile; tile < 10; ++tile)
            Fill2DGfxTilemapRect(&view->rows[row + offset][tile + 5],
                static_cast<u16>(bar), 1, 1, 3, 32);
    }
}

FarmStatusHarvestSpritesPage::FarmStatusHarvestSpritesPage(ScrollMenu * owner, GameStateSaveImage * image)
    : ScrollMenuPage(owner, image, 53, gText_FarmStatus_HarvestSpriteList)
{
    ScrollState * view = scroll.Get();
    day_unit.DrawLabel(gText_FarmStatus_DayUnit);
    i32 day_tile = 0x38;
    InsertHardwareDmaTransfer(GetHardwareDmaQueue(&menu->state), day_unit.TileData(),
        BG_VRAM_TILES[day_tile], day_unit.TileBytes());
    days_remaining.DrawLabel(gText_FarmStatus_DaysRemaining);
    i32 remaining_tile = 0x3C;
    InsertHardwareDmaTransfer(GetHardwareDmaQueue(&menu->state), days_remaining.TileData(),
        BG_VRAM_TILES[remaining_tile], days_remaining.TileBytes());
    work_assignment.DrawLabel(gText_FarmStatus_WorkAssignment);
    i32 assignment_tile = 0x3C + 2 * DAYS_REMAINING_WIDTH;
    InsertHardwareDmaTransfer(GetHardwareDmaQueue(&menu->state), work_assignment.TileData(),
        BG_VRAM_TILES[assignment_tile], work_assignment.TileBytes());
    not_assigned.DrawLabel(gText_FarmStatus_NotAssigned);
    i32 idle_tile = 0x54;
    InsertHardwareDmaTransfer(GetHardwareDmaQueue(&menu->state), not_assigned.TileData(),
        BG_VRAM_TILES[idle_tile], not_assigned.TileBytes());

#if defined(REGION_JP)
    enum { BAR_TILE = 0x80, REMAINING_COLUMN = 19, DAYS_COLUMN = 24, UNIT_COLUMN = 25 };
#elif defined(REGION_US)
    enum { BAR_TILE = 0x9C, REMAINING_COLUMN = 24, DAYS_COLUMN = 19, UNIT_COLUMN = 21 };
#endif
    i32 heart_tile = 0x6C;
    InsertHardwareDmaTransfer(GetHardwareDmaQueue(&menu->state), gAnimalAffectionHeartIconTiles,
        BG_VRAM_TILES[heart_tile], 4 * TILE_SIZE_4BPP);
    InsertHardwareDmaTransfer(GetHardwareDmaQueue(&menu->state), gAnimalAffectionHeartIconPalette,
        BG_PLTT_BANKS[1], PLTT_SIZE_4BPP);
    // Keep the first two task slots adjacent across the DMA insertions in agbcp.
    i32 watering_tile = 0x70;
    i32 harvest_tile;
    InsertHardwareDmaTransfer(GetHardwareDmaQueue(&menu->state), gFarmStatusHarvestSpritesTile070,
        BG_VRAM_TILES[watering_tile], TILE_SIZE_4BPP);
    harvest_tile = 0x71;
    InsertHardwareDmaTransfer(GetHardwareDmaQueue(&menu->state), gFarmStatusHarvestSpritesTile071,
        BG_VRAM_TILES[harvest_tile], TILE_SIZE_4BPP);
    i32 animals_tile = 0x72;
    InsertHardwareDmaTransfer(GetHardwareDmaQueue(&menu->state), gFarmStatusHarvestSpritesTile072,
        BG_VRAM_TILES[animals_tile], TILE_SIZE_4BPP);
    i32 watering_job_tile = 0x73;
    InsertHardwareDmaTransfer(GetHardwareDmaQueue(&menu->state), gFarmStatusHarvestSpritesTiles073,
        BG_VRAM_TILES[watering_job_tile], 4 * TILE_SIZE_4BPP);
    i32 harvest_job_tile = 0x77;
    InsertHardwareDmaTransfer(GetHardwareDmaQueue(&menu->state), gFarmStatusHarvestSpritesTiles077,
        BG_VRAM_TILES[harvest_job_tile], 4 * TILE_SIZE_4BPP);
    i32 animals_job_tile = 0x7B;
    InsertHardwareDmaTransfer(GetHardwareDmaQueue(&menu->state), gFarmStatusHarvestSpriteCakeIconTiles,
        BG_VRAM_TILES[animals_job_tile], 4 * TILE_SIZE_4BPP);
    InsertHardwareDmaTransfer(GetHardwareDmaQueue(&menu->state), gFarmStatusHarvestSpriteCakeIconPalette,
        BG_PLTT_BANKS[2], PLTT_SIZE_4BPP);
    i32 watering_bar_tile = BAR_TILE;
    InsertHardwareDmaTransfer(GetHardwareDmaQueue(&menu->state), gFarmStatusHarvestSpritesTiles09C,
        BG_VRAM_TILES[watering_bar_tile], 9 * TILE_SIZE_4BPP);
    i32 harvest_bar_tile = BAR_TILE + 9;
    InsertHardwareDmaTransfer(GetHardwareDmaQueue(&menu->state), gFarmStatusHarvestSpritesTiles0A5,
        BG_VRAM_TILES[harvest_bar_tile], 9 * TILE_SIZE_4BPP);
    i32 animals_bar_tile = BAR_TILE + 18;
    InsertHardwareDmaTransfer(GetHardwareDmaQueue(&menu->state), gFarmStatusHarvestSpritesTiles0AE,
        BG_VRAM_TILES[animals_bar_tile], 9 * TILE_SIZE_4BPP);
    InsertHardwareDmaTransfer(GetHardwareDmaQueue(&menu->state), gFarmStatusHarvestSpritesPagePalette,
        BG_PLTT_BANKS[3], PLTT_SIZE_4BPP);
    InsertHardwareDmaTransfer(GetHardwareDmaQueue(&menu->state), gFarmStatusHarvestSpriteTaskIconTiles,
        OBJ_VRAM_TILES[5], TILE_SIZE_4BPP);
    InsertHardwareDmaTransfer(GetHardwareDmaQueue(&menu->state), gFarmStatusHarvestSpriteTaskIconPalette,
        OBJ_PLTT_BANKS[1], PLTT_SIZE_4BPP);

    i32 row = 4;
    for (u32 index = 0; index < 7; ++index) {
        HarvestSprite const * sprite = save_image->npcs.GetHarvestSpriteByIndex(index);
        if (sprite == nullptr)
            continue;

        u32 character;
        ScrollMenuSpriteRow icon;
        ScrollMenuTransferRow label;
        icon.x = 8;
        icon.y = row * 8;
        switch (index) {
        default:
            icon.tiles = gRecordsMinigameTask04Tiles;
            icon.palette = gRecordsMinigameTask04Palette;
            character = ENTITY_CHEF;
            break;
        case 1:
            icon.tiles = gRecordsMinigameTask02Tiles;
            icon.palette = gRecordsMinigameTask02Palette;
            character = ENTITY_NAPPY;
            break;
        case 6:
            icon.tiles = gRecordsMinigameTask01Tiles;
            icon.palette = gRecordsMinigameTask01Palette;
            character = ENTITY_TIMID;
            break;
        case 5:
            icon.tiles = gRecordsMinigameTask06Tiles;
            icon.palette = gRecordsMinigameTask06Palette;
            character = ENTITY_HOGGY;
            break;
        case 0:
            icon.tiles = gRecordsMinigameTask00Tiles;
            icon.palette = gRecordsMinigameTask00Palette;
            character = ENTITY_STAID;
            break;
        case 2:
            icon.tiles = gRecordsMinigameTask03Tiles;
            icon.palette = gRecordsMinigameTask03Palette;
            character = ENTITY_BOLD;
            break;
        case 4:
            icon.tiles = gRecordsMinigameTask05Tiles;
            icon.palette = gRecordsMinigameTask05Palette;
            character = ENTITY_AQUA;
            break;
        }
        sprites.PushBack(icon);

        label.y = row * 8;
        name_tiles[index].Clear();
        name_tiles[index].DrawString(0, 0, save_image->npcs.GetCharacterName(character));
        label.source = name_tiles[index].TileData();
        // Four name buffers cycle through the visible rows in VRAM.
        u32 tile = (index & 3) * 24 + 0x180;
        Fill2DGfxTilemapRect(&view->rows[row][3], static_cast<u16>(tile), 12, 2, 0, 32);
        label.destination = BG_VRAM_TILES[tile];
        label.size = name_tiles[index].TileBytes();
        transfers.PushBack(label);

        u32 hearts = std::min(10u, sprite->GetFriendship() / 25);
        for (u32 i = 0; i < hearts; ++i)
            Fill2DGfxTilemapRect(&view->rows[row + 2][i + 5],
                static_cast<u16>(heart_tile), 1, 1, 1, 32);

        icon.x = 120;
        icon.tiles = gFarmStatusHarvestSpriteTaskIconTiles;
        icon.palette = gFarmStatusHarvestSpriteTaskIconPalette;
        DrawHarvestSpriteSkill(view, row, 3, *sprite, HarvestSprite::TASK_WATER, watering_tile,
            watering_bar_tile);
        icon.y = (row + 3) * 8 + 1;
        task_markers.PushBack(icon);
        DrawHarvestSpriteSkill(view, row, 4, *sprite, HarvestSprite::TASK_HARVEST, harvest_tile,
            harvest_bar_tile);
        icon.y = (row + 4) * 8 + 1;
        task_markers.PushBack(icon);
        DrawHarvestSpriteSkill(view, row, 5, *sprite, HarvestSprite::TASK_ANIMALS, animals_tile,
            animals_bar_tile);
        icon.y = (row + 5) * 8 + 1;
        task_markers.PushBack(icon);

        Fill2DGfxTilemapRect(&view->rows[row + 2][17],
            static_cast<u16>(assignment_tile), WORK_ASSIGNMENT_WIDTH, 2, 0, 32);

        // Keep the day counter in each job branch to preserve its argument order in agbcp.
        switch (sprite->GetCurrentTask()) {
        case HarvestSprite::TASK_WATER:
            Fill2DGfxTilemapRect(&view->rows[row + 4][17],
                static_cast<u16>(watering_job_tile), 2, 2, 2, 32);
            Fill2DGfxTilemapRect(&view->rows[row + 4][REMAINING_COLUMN],
                static_cast<u16>(remaining_tile), DAYS_REMAINING_WIDTH, 2, 0, 32);
#if defined(REGION_JP)
            DrawDecimalTo2x2Tilemap(sprite->GetWorkDaysLeft(),
                &view->rows[row + 4][DAYS_COLUMN], 0x120, 0, 32);
#elif defined(REGION_US)
            DrawDecimalTo1x2Tilemap(sprite->GetWorkDaysLeft(),
                &view->rows[row + 4][DAYS_COLUMN], 0x120, 0, 32);
#endif
            Fill2DGfxTilemapRect(&view->rows[row + 4][UNIT_COLUMN],
                static_cast<u16>(day_tile), 2, 2, 0, 32);
            break;
        case HarvestSprite::TASK_HARVEST:
            Fill2DGfxTilemapRect(&view->rows[row + 4][17],
                static_cast<u16>(harvest_job_tile), 2, 2, 2, 32);
            Fill2DGfxTilemapRect(&view->rows[row + 4][REMAINING_COLUMN],
                static_cast<u16>(remaining_tile), DAYS_REMAINING_WIDTH, 2, 0, 32);
#if defined(REGION_JP)
            DrawDecimalTo2x2Tilemap(sprite->GetWorkDaysLeft(),
                &view->rows[row + 4][DAYS_COLUMN], 0x120, 0, 32);
#elif defined(REGION_US)
            DrawDecimalTo1x2Tilemap(sprite->GetWorkDaysLeft(),
                &view->rows[row + 4][DAYS_COLUMN], 0x120, 0, 32);
#endif
            Fill2DGfxTilemapRect(&view->rows[row + 4][UNIT_COLUMN],
                static_cast<u16>(day_tile), 2, 2, 0, 32);
            break;
        case HarvestSprite::TASK_ANIMALS:
            Fill2DGfxTilemapRect(&view->rows[row + 4][17],
                static_cast<u16>(animals_job_tile), 2, 2, 2, 32);
            Fill2DGfxTilemapRect(&view->rows[row + 4][REMAINING_COLUMN],
                static_cast<u16>(remaining_tile), DAYS_REMAINING_WIDTH, 2, 0, 32);
#if defined(REGION_JP)
            DrawDecimalTo2x2Tilemap(sprite->GetWorkDaysLeft(),
                &view->rows[row + 4][DAYS_COLUMN], 0x120, 0, 32);
#elif defined(REGION_US)
            DrawDecimalTo1x2Tilemap(sprite->GetWorkDaysLeft(),
                &view->rows[row + 4][DAYS_COLUMN], 0x120, 0, 32);
#endif
            Fill2DGfxTilemapRect(&view->rows[row + 4][UNIT_COLUMN],
                static_cast<u16>(day_tile), 2, 2, 0, 32);
            break;
        case HarvestSprite::TASK_NONE:
            Fill2DGfxTilemapRect(&view->rows[row + 4][17],
                static_cast<u16>(idle_tile), 12, 2, 0, 32);
            break;
        }
        row += 6;
    }
    SetScrollBottomLimit(view, (row + 1) * 8);
}

static inline MoneyAccount const * GetReportAccount(GameStateSaveImage const * image)
{
    return &image->money_account;
}

static inline u32 UsesLargeEarningsScale(MoneyAccount const & account)
{
    return account.daily_total_exceeded_five_digits;
}

static inline void DrawFarmStatusNumber(u32 value, u16 * right_tile)
{
#if defined(REGION_JP)
    DrawDecimalTo2x2Tilemap(value, right_tile, 0x120, 0, 32);
#elif defined(REGION_US)
    DrawDecimalTo1x2Tilemap(value, right_tile, 0x120, 0, 32);
#endif
}

FarmStatusEarningsPage::FarmStatusEarningsPage(ScrollMenu * owner, GameStateSaveImage * image)
    : ScrollMenuPage(owner, image, 150, gText_FarmStatus_EarningsReport)
{
    ScrollState * view = scroll.Get();

#if defined(REGION_JP)
    // The Japanese sign follows the two visible columns, even in a wider tile buffer.
    enum { SIGN_COLUMN = 5 };
#elif defined(REGION_US)
    enum { SIGN_COLUMN = 9 };
#endif
#if defined(REGION_JP)
    enum { INCOME_BAR_TILE = 0x80 };
#elif defined(REGION_US)
    enum { INCOME_BAR_TILE = 0x9C };
#endif
    enum { EXPENSE_BAR_TILE = INCOME_BAR_TILE + 9 };

    i32 day_tile = 0x38;
    day_unit.DrawLabel(gText_FarmStatus_DayUnit);
    InsertHardwareDmaTransfer(GetHardwareDmaQueue(&menu->state), day_unit.TileData(),
        BG_VRAM_TILES[day_tile], day_unit.TileBytes());
    i32 gold_tile = 0x3C;
    gold_unit.DrawLabel(gText_FarmStatus_GoldUnit);
    InsertHardwareDmaTransfer(GetHardwareDmaQueue(&menu->state), gold_unit.TileData(),
        BG_VRAM_TILES[gold_tile], gold_unit.TileBytes());
    i32 plus_tile = 0x40;
    plus_sign.DrawLabel(gText_FarmStatus_PlusSign);
    InsertHardwareDmaTransfer(GetHardwareDmaQueue(&menu->state), plus_sign.TileData(),
        BG_VRAM_TILES[plus_tile], plus_sign.TileBytes());
    i32 minus_tile = 0x44;
    minus_sign.DrawLabel(gText_FarmStatus_MinusSign);
    InsertHardwareDmaTransfer(GetHardwareDmaQueue(&menu->state), minus_sign.TileData(),
        BG_VRAM_TILES[minus_tile], minus_sign.TileBytes());

    i32 season_tile = 0x48;
    spring.DrawLabel(gText_FarmStatus_Spring);
    InsertHardwareDmaTransfer(GetHardwareDmaQueue(&menu->state), spring.TileData(),
        BG_VRAM_TILES[season_tile], spring.TileBytes());
    i32 summer_tile = 0x48 + SEASON_LABEL_WIDTH * 2;
    summer.DrawLabel(gText_FarmStatus_Summer);
    InsertHardwareDmaTransfer(GetHardwareDmaQueue(&menu->state), summer.TileData(),
        BG_VRAM_TILES[summer_tile], summer.TileBytes());
    i32 autumn_tile = 0x48 + SEASON_LABEL_WIDTH * 4;
    autumn.DrawLabel(gText_FarmStatus_Autumn);
    InsertHardwareDmaTransfer(GetHardwareDmaQueue(&menu->state), autumn.TileData(),
        BG_VRAM_TILES[autumn_tile], autumn.TileBytes());
    i32 winter_tile = 0x48 + SEASON_LABEL_WIDTH * 6;
    winter.DrawLabel(gText_FarmStatus_Winter);
    InsertHardwareDmaTransfer(GetHardwareDmaQueue(&menu->state), winter.TileData(),
        BG_VRAM_TILES[winter_tile], winter.TileBytes());

#if defined(REGION_JP)
    i32 month_tile = 0x58;
    month.DrawLabel(gText_FarmStatus_MonthSuffix);
    InsertHardwareDmaTransfer(GetHardwareDmaQueue(&menu->state), month.TileData(),
        BG_VRAM_TILES[month_tile], month.TileBytes());
    enum { YEAR_TILE = 0x60, INCOME_TILE = 0x68, EXPENSE_TILE = 0x70 };
#elif defined(REGION_US)
    enum { YEAR_TILE = 0x78, INCOME_TILE = 0x80, EXPENSE_TILE = 0x8C };
#endif
    i32 year_tile = YEAR_TILE;
    year.DrawLabel(gText_FarmStatus_YearLabel);
    InsertHardwareDmaTransfer(GetHardwareDmaQueue(&menu->state), year.TileData(),
        BG_VRAM_TILES[year_tile], year.TileBytes());
    i32 income_tile = INCOME_TILE;
    income.DrawLabel(gText_FarmStatus_Income);
    InsertHardwareDmaTransfer(GetHardwareDmaQueue(&menu->state), income.TileData(),
        BG_VRAM_TILES[income_tile], income.TileBytes());
    i32 expense_tile = EXPENSE_TILE;
    expenses.DrawLabel(gText_FarmStatus_Expenses);
    InsertHardwareDmaTransfer(GetHardwareDmaQueue(&menu->state), expenses.TileData(),
        BG_VRAM_TILES[expense_tile], expenses.TileBytes());

    InsertHardwareDmaTransfer(GetHardwareDmaQueue(&menu->state), gFarmStatusCreatureIcon11Tiles,
        OBJ_VRAM_TILES[16], 4 * TILE_SIZE_4BPP);
    InsertHardwareDmaTransfer(GetHardwareDmaQueue(&menu->state), gFarmStatusCreatureIcon11Palette,
        OBJ_PLTT_BANKS[2], PLTT_SIZE_4BPP);
    InsertHardwareDmaTransfer(GetHardwareDmaQueue(&menu->state), gUiNumberGlyphTiles,
        BG_VRAM_TILES[0x150], 13 * TILE_SIZE_4BPP);
    InsertHardwareDmaTransfer(GetHardwareDmaQueue(&menu->state), gFarmStatusEarningsTiles09C,
        BG_VRAM_TILES[INCOME_BAR_TILE], 9 * TILE_SIZE_4BPP);
    InsertHardwareDmaTransfer(GetHardwareDmaQueue(&menu->state), gFarmStatusEarningsTiles0A5,
        BG_VRAM_TILES[EXPENSE_BAR_TILE], 9 * TILE_SIZE_4BPP);
    InsertHardwareDmaTransfer(GetHardwareDmaQueue(&menu->state), gFarmStatusEarningsPagePalette,
        BG_PLTT_BANKS[2], PLTT_SIZE_4BPP);
    InsertHardwareDmaTransfer(GetHardwareDmaQueue(&menu->state), gFarmStatusHarvestSpriteTaskIconTiles,
        OBJ_VRAM_TILES[5], TILE_SIZE_4BPP);
    InsertHardwareDmaTransfer(GetHardwareDmaQueue(&menu->state), gFarmStatusHarvestSpriteTaskIconPalette,
        OBJ_PLTT_BANKS[1], PLTT_SIZE_4BPP);

    FarmStatusEarningsMarkerRow marker;
    i32 row = 4;
    GameDate date = save_image->clock.calendar.date;
    u32 display_year = save_image->clock.calendar.GetYear(200);
    // The accounting day changes at 06:00, including at the turn of the year.
    if (save_image->clock.calendar.time.clock_hour < 6) {
        --date;
        if (date.GetSeason() == SEASON_WINTER && date.GetDay() == 29)
            --display_year;
    }

    DrawFarmStatusNumber(display_year, &view->rows[row][6]);
    Fill2DGfxTilemapRect(&view->rows[row][7], static_cast<u16>(year_tile), 4, 2, 0, 32);
    Fill2DGfxTilemapRect(&view->rows[row][13],
        static_cast<u16>(season_tile + date.GetSeason() * SEASON_LABEL_WIDTH * 2),
        SEASON_LABEL_WIDTH, 2, 0, 32);
#if defined(REGION_JP)
    Fill2DGfxTilemapRect(&view->rows[row][15], static_cast<u16>(month_tile), 4, 2, 0, 32);
#endif
    Fill2DGfxTilemapRect(&view->rows[row + 3][5], static_cast<u16>(plus_tile), 2, 2, 0, 32);
    Fill2DGfxTilemapRect(&view->rows[row + 5][5], static_cast<u16>(minus_tile), 2, 2, 0, 32);
    u32 season_income = GetMoneyAccountSeasonalRecord(&save_image->money_account, 0)->income;
    u32 season_expense = GetMoneyAccountSeasonalRecord(&save_image->money_account, 0)->expense;
    DrawFarmStatusNumber(season_income, &view->rows[row + 3][26]);
    DrawFarmStatusNumber(season_expense, &view->rows[row + 5][26]);
    Fill2DGfxTilemapRect(&view->rows[row + 3][27], static_cast<u16>(gold_tile), 2, 2, 0, 32);
    Fill2DGfxTilemapRect(&view->rows[row + 5][27], static_cast<u16>(gold_tile), 2, 2, 0, 32);

    row += 8;
    marker.x = 16;
    marker.y = row * 8;
    income_markers.PushBack(marker);
    Fill2DGfxTilemapRect(&view->rows[row + 1][4], 0x15B, 1, 1, 0, 32);
    if (UsesLargeEarningsScale(save_image->money_account))
        DrawDecimalToTilemap(100000, &view->rows[row + 1][10], 0x150, 0, 32);
    else
        DrawDecimalToTilemap(10000, &view->rows[row + 1][9], 0x150, 0, 32);

#if defined(REGION_JP)
    enum { LABEL_ROW = 1, INCOME_COLUMN = 12, EXPENSE_COLUMN = 20 };
#elif defined(REGION_US)
    enum { LABEL_ROW = 0, INCOME_COLUMN = 10, EXPENSE_COLUMN = 18 };
#endif
    Fill2DGfxTilemapRect(&view->rows[row + LABEL_ROW][INCOME_COLUMN],
        static_cast<u16>(income_tile), INCOME_LABEL_WIDTH, 2, 0, 32);
    Fill2DGfxTilemapRect(&view->rows[row + LABEL_ROW][EXPENSE_COLUMN],
        static_cast<u16>(expense_tile), EXPENSE_LABEL_WIDTH, 2, 0, 32);
    row += 2;

    // Each bar spans ten tiles. Whole multiples of the scale are printed above it.
    u32 scale = UsesLargeEarningsScale(save_image->money_account) ? 100000 : 10000;
    for (u32 i = 0; i < save_image->money_account.daily_history.Size() && i < date.GetDay() + 1; ++i) {
        // Initializing the bar cursor before the date keeps the call operands in order.
        i32 bar = 0;
        u32 const day = date.GetDay() + 1;
        DrawFarmStatusNumber(day - i, &view->rows[row + 1][4]);
        Fill2DGfxTilemapRect(&view->rows[row + 1][5], static_cast<u16>(day_tile), 2, 2, 0, 32);

        marker.x = 64;
        marker.y = row * 8;
        income_markers.PushBack(marker);
        marker.x = 208;
        marker.y = row * 8;
        income_markers.PushBack(marker);
        marker.x = 64;
        marker.y = (row + 2) * 8;
        expense_markers.PushBack(marker);
        marker.x = 224;
        expense_markers.PushBack(marker);

        u32 received = GetMoneyAccountDailyRecord(&save_image->money_account, i)->income;
        i32 whole = received / scale;
        if (whole) {
            Fill2DGfxTilemapRect(&view->rows[row + 1][10], 0x15A, 1, 1, 0, 32);
            if (whole > 100)
                DrawDecimalToTilemap(whole, &view->rows[row + 1][15], 0x150, 0, 32);
            else if (whole > 10)
                DrawDecimalToTilemap(whole, &view->rows[row + 1][14], 0x150, 0, 32);
            else
                DrawDecimalToTilemap(whole, &view->rows[row + 1][13], 0x150, 0, 32);
        }

        i32 pixels = received % scale * 80 / scale;
        for (bar = 0; bar < pixels / 8; ++bar)
            Fill2DGfxTilemapRect(&view->rows[row + 2][17 - bar], INCOME_BAR_TILE + 8, 1, 1, 2, 32);
        if (bar < 10) {
            Fill2DGfxTilemapRect(&view->rows[row + 2][17 - bar],
                static_cast<u16>(INCOME_BAR_TILE + pixels % 8), 1, 1, 2, 32);
            for (++bar; bar < 10; ++bar)
                Fill2DGfxTilemapRect(&view->rows[row + 2][17 - bar], INCOME_BAR_TILE, 1, 1, 2, 32);
        }

        bar = 0;
        u32 expense = GetMoneyAccountDailyRecord(&save_image->money_account, i)->expense;
        // Retain the expense for the remainder across the division.
        u32 spent = expense;
        whole = expense / scale;
        if (whole) {
            Fill2DGfxTilemapRect(&view->rows[row + 1][25], 0x15A, 1, 1, 0, 32);
            DrawDecimalToTilemap(whole, &view->rows[row + 1][24], 0x150, 0, 32);
        }

        pixels = spent % scale * 80 / scale;
        for (; bar < pixels / 8; ++bar)
            Fill2DGfxTilemapRect(&view->rows[row + 2][18 + bar], EXPENSE_BAR_TILE + 8, 1, 1, 2, 32);
        if (bar < 10) {
            Fill2DGfxTilemapRect(&view->rows[row + 2][18 + bar],
                static_cast<u16>(EXPENSE_BAR_TILE + pixels % 8), 1, 1, 2, 32);
            for (++bar; bar < 10; ++bar)
                Fill2DGfxTilemapRect(&view->rows[row + 2][18 + bar], EXPENSE_BAR_TILE, 1, 1, 2, 32);
        }
        row += 3;
    }

    ++row;
    u32 i = 1;
    if (i < save_image->money_account.seasonal_history.Size()) {
        do {
            GameDate::SeasonValue previous(SEASON_SPRING);
            u8 current = date.GetSeason();
            // Keep the two-bit mask live in agbcp across the season conversion.
            u32 season = current & (NUM_SEASONS - 1);
            (void)season;
            previous.value = static_cast<Season>(current);
            u32 previous_season = (static_cast<u32>(previous.value) - i) & (NUM_SEASONS - 1);
            Fill2DGfxTilemapRect(&view->rows[row][2],
                static_cast<u16>(season_tile + previous_season * SEASON_LABEL_WIDTH * 2),
                SEASON_LABEL_WIDTH, 2, 0, 32);
            Fill2DGfxTilemapRect(&view->rows[row][SIGN_COLUMN], static_cast<u16>(plus_tile), 2, 2, 0, 32);
            Fill2DGfxTilemapRect(&view->rows[row + 2][SIGN_COLUMN],
                static_cast<u16>(minus_tile), 2, 2, 0, 32);

            u32 received = GetMoneyAccountSeasonalRecord(GetReportAccount(save_image), i)->income;
            u32 spent = GetMoneyAccountSeasonalRecord(GetReportAccount(save_image), i)->expense;
            DrawFarmStatusNumber(received, &view->rows[row][26]);
            DrawFarmStatusNumber(spent, &view->rows[row + 2][26]);
            Fill2DGfxTilemapRect(&view->rows[row][27], static_cast<u16>(gold_tile), 2, 2, 0, 32);
            Fill2DGfxTilemapRect(&view->rows[row + 2][27], static_cast<u16>(gold_tile), 2, 2, 0, 32);
            row += 5;
        } while (++i < save_image->money_account.seasonal_history.Size());
    }
    SetScrollBottomLimit(view, row * 8);
}

template <bool copper>
static inline void DrawToolExperienceBar(ScrollState * view, i32 row,
    u32 pixels, u32 first_tile, u32 palette)
{
    u32 tile = 0;
    for (; tile < pixels / 8; ++tile)
        Fill2DGfxTilemapRect(&view->rows[row][5 + tile],
            static_cast<u16>(first_tile + 8), 1, 1, static_cast<u16>(palette), 32);
    if (tile < 15) {
        u16 * dest = &view->rows[row][5 + tile];
#if defined(REGION_JP)
        // Reduce early to keep the partial tile in the pixel register at base 0x80.
        if (copper)
            pixels %= 8;
#endif
        Fill2DGfxTilemapRect(dest,
            static_cast<u16>(first_tile + pixels % 8), 1, 1, static_cast<u16>(palette), 32);
        for (++tile; tile < 15; ++tile)
            Fill2DGfxTilemapRect(&view->rows[row][5 + tile],
                static_cast<u16>(first_tile), 1, 1, static_cast<u16>(palette), 32);
    }
}

FarmStatusToolsPage::FarmStatusToolsPage(ScrollMenu * owner, GameStateSaveImage * image)
    : ScrollMenuPage(owner, image, 32, gText_FarmStatus_ToolLevelList),
      archive(&gCommonIndexedResourceArchive)
{
    ScrollState * view = scroll.Get();
    upgrade_status_label.DrawLabel(gText_FarmStatus_ToolUpgradeInProgress);
    i32 shop_tile = 0x38;
    InsertHardwareDmaTransfer(GetHardwareDmaQueue(&menu->state), upgrade_status_label.TileData(),
        BG_VRAM_TILES[shop_tile], upgrade_status_label.TileBytes());
    upgrade_offer_label.DrawLabel(gText_FarmStatus_ToolUpgradeAvailable);
    i32 offer_tile = 0x44;
    InsertHardwareDmaTransfer(GetHardwareDmaQueue(&menu->state), upgrade_offer_label.TileData(),
        BG_VRAM_TILES[offer_tile], upgrade_offer_label.TileBytes());
    percent_sign.DrawLabel(gText_FarmStatus_PercentSign);
    i32 percent_tile = 0x54;
    InsertHardwareDmaTransfer(GetHardwareDmaQueue(&menu->state), percent_sign.TileData(),
        BG_VRAM_TILES[percent_tile], percent_sign.TileBytes());

    i32 level_palette = 1;
    i32 copper_level = 0x58;
    InsertHardwareDmaTransfer(GetHardwareDmaQueue(&menu->state), gFarmStatusToolsTile058,
        BG_VRAM_TILES[copper_level], TILE_SIZE_4BPP);
    InsertHardwareDmaTransfer(GetHardwareDmaQueue(&menu->state), gFarmStatusToolsPaletteBank1,
        BG_PLTT_BANKS[level_palette], PLTT_SIZE_4BPP);
    i32 silver_level = 0x59;
    InsertHardwareDmaTransfer(GetHardwareDmaQueue(&menu->state), gFarmStatusToolsTile059,
        BG_VRAM_TILES[silver_level], TILE_SIZE_4BPP);
    i32 gold_level = 0x5A;
    InsertHardwareDmaTransfer(GetHardwareDmaQueue(&menu->state), gFarmStatusToolsTile05A,
        BG_VRAM_TILES[gold_level], TILE_SIZE_4BPP);
    i32 mystrile_level = 0x5B;
    InsertHardwareDmaTransfer(GetHardwareDmaQueue(&menu->state), gFarmStatusToolsTile05B,
        BG_VRAM_TILES[mystrile_level], TILE_SIZE_4BPP);

    i32 bar_palette = 2;
#if defined(REGION_JP)
    enum { BAR_TILE = 0x80 };
#elif defined(REGION_US)
    enum { BAR_TILE = 0x9C };
#endif
    i32 copper_bar = BAR_TILE;
    InsertHardwareDmaTransfer(GetHardwareDmaQueue(&menu->state), gFarmStatusToolsTiles09C,
        BG_VRAM_TILES[copper_bar], 9 * TILE_SIZE_4BPP);
    InsertHardwareDmaTransfer(GetHardwareDmaQueue(&menu->state), gFarmStatusToolsPagePalette,
        BG_PLTT_BANKS[bar_palette], PLTT_SIZE_4BPP);
    i32 silver_bar = BAR_TILE + 9;
    InsertHardwareDmaTransfer(GetHardwareDmaQueue(&menu->state), gFarmStatusToolsTiles0A5,
        BG_VRAM_TILES[silver_bar], 9 * TILE_SIZE_4BPP);
    i32 gold_bar = BAR_TILE + 18;
    InsertHardwareDmaTransfer(GetHardwareDmaQueue(&menu->state), gFarmStatusToolsTiles0AE,
        BG_VRAM_TILES[gold_bar], 9 * TILE_SIZE_4BPP);
    i32 mystrile_bar = BAR_TILE + 27;
    InsertHardwareDmaTransfer(GetHardwareDmaQueue(&menu->state), gFarmStatusToolsTiles0B7,
        BG_VRAM_TILES[mystrile_bar], 9 * TILE_SIZE_4BPP);

    // The order here is the farmer's experience array, with the hoe first.
    enum { HOE, SICKLE, AXE, HAMMER, WATERING_CAN, FISHING_ROD };
    bool const has_rod = (save_image->event_state.zack_gives_fishing_rod_event_state
        == EVENT_LIFECYCLE_COMPLETED);
    i32 row = has_rod ? 3 : 4;
    i32 const visible = has_rod ? FISHING_ROD + 1 : FISHING_ROD;
    // Keep the loop bound separate from the fishing rod selection in agbcp.
    i32 count = visible;

    for (i32 index = 0; index < count; ++index) {
        Farmer::ToolLevel const & tool = GetFarmerToolLevel(save_image->farmer, index);
        u32 experience = static_cast<u16>(GetToolUpgradeExperience(tool));
        i32 level = GetToolUpgradeLevel(tool);
        i32 icon_index = -1;

        switch (index) {
        case SICKLE:
            switch (level) {
            case Farmer::ToolLevel::LEVEL_0: icon_index = 413; break;
            case Farmer::ToolLevel::LEVEL_1: icon_index = 414; break;
            case Farmer::ToolLevel::LEVEL_2: icon_index = 415; break;
            case Farmer::ToolLevel::LEVEL_3: icon_index = 416; break;
            case Farmer::ToolLevel::LEVEL_4: icon_index = 417; break;
            case Farmer::ToolLevel::LEVEL_5: icon_index = 420; break;
            }
            break;
        case AXE:
            switch (level) {
            case Farmer::ToolLevel::LEVEL_0: icon_index =  13; break;
            case Farmer::ToolLevel::LEVEL_1: icon_index =  14; break;
            case Farmer::ToolLevel::LEVEL_2: icon_index =  15; break;
            case Farmer::ToolLevel::LEVEL_3: icon_index =  16; break;
            case Farmer::ToolLevel::LEVEL_4: icon_index =  17; break;
            case Farmer::ToolLevel::LEVEL_5: icon_index =  20; break;
            }
            break;
        case WATERING_CAN:
            switch (level) {
            case Farmer::ToolLevel::LEVEL_0: icon_index = 473; break;
            case Farmer::ToolLevel::LEVEL_1: icon_index = 474; break;
            case Farmer::ToolLevel::LEVEL_2: icon_index = 475; break;
            case Farmer::ToolLevel::LEVEL_3: icon_index = 476; break;
            case Farmer::ToolLevel::LEVEL_4: icon_index = 477; break;
            case Farmer::ToolLevel::LEVEL_5: icon_index = 480; break;
            }
            break;
        case HOE:
            switch (level) {
            case Farmer::ToolLevel::LEVEL_0: icon_index = 237; break;
            case Farmer::ToolLevel::LEVEL_1: icon_index = 238; break;
            case Farmer::ToolLevel::LEVEL_2: icon_index = 239; break;
            case Farmer::ToolLevel::LEVEL_3: icon_index = 240; break;
            case Farmer::ToolLevel::LEVEL_4: icon_index = 241; break;
            case Farmer::ToolLevel::LEVEL_5: icon_index = 244; break;
            }
            break;
        case HAMMER:
            switch (level) {
            case Farmer::ToolLevel::LEVEL_0: icon_index = 226; break;
            case Farmer::ToolLevel::LEVEL_1: icon_index = 227; break;
            case Farmer::ToolLevel::LEVEL_2: icon_index = 228; break;
            case Farmer::ToolLevel::LEVEL_3: icon_index = 229; break;
            case Farmer::ToolLevel::LEVEL_4: icon_index = 230; break;
            case Farmer::ToolLevel::LEVEL_5: icon_index = 233; break;
            }
            break;
        case FISHING_ROD:
            switch (level) {
            case Farmer::ToolLevel::LEVEL_0: icon_index = 151; break;
            case Farmer::ToolLevel::LEVEL_1: icon_index = 152; break;
            case Farmer::ToolLevel::LEVEL_2: icon_index = 153; break;
            case Farmer::ToolLevel::LEVEL_3: icon_index = 154; break;
            case Farmer::ToolLevel::LEVEL_4: icon_index = 155; break;
            case Farmer::ToolLevel::LEVEL_5: icon_index = 158; break;
            }
            break;
        }

        if (icon_index != -1) {
            IndexedResourceGroupResult group = ResolveIndexedResourceGroup(&archive, icon_index);
            ScrollMenuSpriteRow icon;
            icon.x = 16;
            icon.y = row * 8;
            icon.tiles = group.tiles.GetData()->bytes;
            icon.palette = group.palettes.GetData()->colors;
            sprites.PushBack(icon);
        }

        enum {
            COPPER_EXP = ITEM_TOOL_EXPERIENCE_REQUIRED_FOR_COPPER,
            SILVER_EXP = ITEM_TOOL_EXPERIENCE_REQUIRED_FOR_SILVER,
            GOLD_EXP = ITEM_TOOL_EXPERIENCE_REQUIRED_FOR_GOLD,
            MYSTRILE_EXP = ITEM_TOOL_EXPERIENCE_REQUIRED_FOR_MYSTRILE_OR_MYTHIC,
        };

        if (experience == MYSTRILE_EXP) {
            for (u32 tile = 0; tile < 15; ++tile)
                Fill2DGfxTilemapRect(&view->rows[row][5 + tile],
                    static_cast<u16>(mystrile_bar + 8), 1, 1, static_cast<u16>(bar_palette), 32);
            if (level < Farmer::ToolLevel::LEVEL_4 && !HasPendingToolUpgrade(tool))
                Fill2DGfxTilemapRect(&view->rows[row][21], static_cast<u16>(offer_tile), 8, 2, 0, 32);
            else if (HasPendingToolUpgrade(tool))
                Fill2DGfxTilemapRect(&view->rows[row][21], static_cast<u16>(shop_tile), 6, 2, 0, 32);
        } else if (experience >= GOLD_EXP) {
            // agbcp assigns the long division result at a different depth in JP.
            u32 pixels;
#if defined(REGION_JP)
            THUMB_REGISTER_SCOPE(2, pixels = (experience - GOLD_EXP) * 120 / (MYSTRILE_EXP - GOLD_EXP));
#elif defined(REGION_US)
            THUMB_REGISTER_SCOPE(5, pixels = (experience - GOLD_EXP) * 120 / (MYSTRILE_EXP - GOLD_EXP));
#endif
            DrawToolExperienceBar<false>(view, row, pixels, mystrile_bar, bar_palette);
            if (level < Farmer::ToolLevel::LEVEL_3 && !HasPendingToolUpgrade(tool))
                Fill2DGfxTilemapRect(&view->rows[row][21], static_cast<u16>(offer_tile), 8, 2, 0, 32);
            else if (HasPendingToolUpgrade(tool))
                Fill2DGfxTilemapRect(&view->rows[row][21], static_cast<u16>(shop_tile), 6, 2, 0, 32);
            else if (level == Farmer::ToolLevel::LEVEL_3 && !HasPendingToolUpgrade(tool)) {
                u16 * digits = &view->rows[row][25];
#if defined(REGION_JP)
                DrawDecimalTo2x2Tilemap((experience - GOLD_EXP) * 100 / (MYSTRILE_EXP - GOLD_EXP),
                    digits, 0x120, 0, 32);
#elif defined(REGION_US)
                DrawDecimalTo1x2Tilemap((experience - GOLD_EXP) * 100 / (MYSTRILE_EXP - GOLD_EXP),
                    digits, 0x120, 0, 32);
#endif
                Fill2DGfxTilemapRect(&view->rows[row][26], static_cast<u16>(percent_tile), 2, 2, 0, 32);
            }
        } else if (experience >= SILVER_EXP) {
            u32 pixels;
#if defined(REGION_JP)
            pixels = (experience - SILVER_EXP) / 150;
#elif defined(REGION_US)
            // Keep the bar length live across the tile fills in agbcp.
            THUMB_REGISTER_SCOPE(2, pixels = (experience - SILVER_EXP) / 150);
#endif
            DrawToolExperienceBar<false>(view, row, pixels, gold_bar, bar_palette);
            if (level < Farmer::ToolLevel::LEVEL_2 && !HasPendingToolUpgrade(tool))
                Fill2DGfxTilemapRect(&view->rows[row][21], static_cast<u16>(offer_tile), 8, 2, 0, 32);
            else if (HasPendingToolUpgrade(tool))
                Fill2DGfxTilemapRect(&view->rows[row][21], static_cast<u16>(shop_tile), 6, 2, 0, 32);
            else if (level == Farmer::ToolLevel::LEVEL_2 && !HasPendingToolUpgrade(tool)) {
                u16 * digits = &view->rows[row][25];
#if defined(REGION_JP)
                DrawDecimalTo2x2Tilemap((experience - SILVER_EXP) / 180, digits, 0x120, 0, 32);
#elif defined(REGION_US)
                DrawDecimalTo1x2Tilemap((experience - SILVER_EXP) / 180, digits, 0x120, 0, 32);
#endif
                Fill2DGfxTilemapRect(&view->rows[row][26], static_cast<u16>(percent_tile), 2, 2, 0, 32);
            }
        } else if (experience >= COPPER_EXP) {
            u32 pixels;
#if defined(REGION_JP)
            pixels = (experience - COPPER_EXP) / 100;
#elif defined(REGION_US)
            // Keep the bar length live across the tile fills in agbcp.
            THUMB_REGISTER_SCOPE(2, pixels = (experience - COPPER_EXP) / 100);
#endif
            DrawToolExperienceBar<false>(view, row, pixels, silver_bar, bar_palette);
            if (level < Farmer::ToolLevel::LEVEL_1 && !HasPendingToolUpgrade(tool))
                Fill2DGfxTilemapRect(&view->rows[row][21], static_cast<u16>(offer_tile), 8, 2, 0, 32);
            else if (HasPendingToolUpgrade(tool))
                Fill2DGfxTilemapRect(&view->rows[row][21], static_cast<u16>(shop_tile), 6, 2, 0, 32);
            else if (level == Farmer::ToolLevel::LEVEL_1 && !HasPendingToolUpgrade(tool)) {
                u16 * digits = &view->rows[row][25];
#if defined(REGION_JP)
                DrawDecimalTo2x2Tilemap((experience - COPPER_EXP) / 120, digits, 0x120, 0, 32);
#elif defined(REGION_US)
                DrawDecimalTo1x2Tilemap((experience - COPPER_EXP) / 120, digits, 0x120, 0, 32);
#endif
                Fill2DGfxTilemapRect(&view->rows[row][26], static_cast<u16>(percent_tile), 2, 2, 0, 32);
            }
        } else {
            u32 pixels;
#if defined(REGION_JP)
            pixels = experience / 50;
#elif defined(REGION_US)
            // Keep the bar length live across the tile fills in agbcp.
            THUMB_REGISTER_SCOPE(2, pixels = experience / 50);
#endif
            DrawToolExperienceBar<true>(view, row, pixels, copper_bar, bar_palette);
            if (level == Farmer::ToolLevel::LEVEL_0 && !HasPendingToolUpgrade(tool)) {
                u16 * digits = &view->rows[row][25];
#if defined(REGION_JP)
                DrawDecimalTo2x2Tilemap(experience / 60, digits, 0x120, 0, 32);
#elif defined(REGION_US)
                DrawDecimalTo1x2Tilemap(experience / 60, digits, 0x120, 0, 32);
#endif
                Fill2DGfxTilemapRect(&view->rows[row][26], static_cast<u16>(percent_tile), 2, 2, 0, 32);
            }
        }

        if (experience >= COPPER_EXP) {
            i32 next = row + 1;
            Fill2DGfxTilemapRect(&view->rows[next][5],
                static_cast<u16>(copper_level), 1, 1, static_cast<u16>(level_palette), 32);
            if (experience >= SILVER_EXP) {
                Fill2DGfxTilemapRect(&view->rows[next][6],
                    static_cast<u16>(silver_level), 1, 1, static_cast<u16>(level_palette), 32);
                if (experience >= GOLD_EXP) {
                    Fill2DGfxTilemapRect(&view->rows[next][7],
                        static_cast<u16>(gold_level), 1, 1, static_cast<u16>(level_palette), 32);
                    if (experience == MYSTRILE_EXP)
                        Fill2DGfxTilemapRect(&view->rows[next][8],
                            static_cast<u16>(mystrile_level), 1, 1, static_cast<u16>(level_palette), 32);
                }
            }
        }
        if (index + 1 < count)
            row += 3;
        else
            row += 2;
    }
    SetScrollBottomLimit(view, row * 8);
}

void FarmStatusScreenCore::SelectPage(u32 page)
{
    ScrollMenuPageOwner selected;
    switch (page) {
    case PAGE_OVERVIEW:
        selected = new FarmStatusOverviewPage(this, save);
        break;
    case PAGE_CHICKENS:
        selected = new FarmStatusChickenPage(this, save);
        break;
    case PAGE_COWS:
        selected = new FarmStatusCowPage(this, save);
        break;
    case PAGE_SHEEP:
        selected = new FarmStatusSheepPage(this, save);
        break;
    case PAGE_HARVEST_SPRITES:
        selected = new FarmStatusHarvestSpritesPage(this, save);
        break;
    case PAGE_EARNINGS:
        selected = new FarmStatusEarningsPage(this, save);
        break;
    case PAGE_TOOLS:
        selected = new FarmStatusToolsPage(this, save);
        break;
    }
    SetScrollMenuPage(this, selected);
}

void FarmStatusScreenCore::ChangePage(i32 direction)
{
    pages[selected_page].scroll_position = GetScrollMenuPosition(this);
    ClearScrollMenuPage(this);
    switch (direction) {
    case 0:
        ++selected_page;
        if (selected_page == pages.count)
            selected_page = 0;
        break;
    case 1:
    {
        u32 previous = selected_page;
        if (previous == 0)
            previous = pages.count;
        selected_page = previous - 1;
        break;
    }
    }
    SelectPage(pages[selected_page].page);
    SetScrollMenuPosition(this, pages[selected_page].scroll_position);
}

FarmStatusScreenScene::FarmStatusScreenScene(SceneTransitionOwner next, GameStateSaveImage * image, u8 argument)
    : core(new FarmStatusScreenCore(image, argument)), continuation(next)
{
}

FarmStatusScreenScene::~FarmStatusScreenScene()
{
}

SceneTransitionOwner FarmStatusScreenScene::Run()
{
    RunScrollMenu(core.Get());
    return continuation;
}

bool FarmStatusScreenCore::HasSheep() const
{
    return save->farm.barn.CountSheeps() != 0;
}

bool FarmStatusScreenCore::HasCows() const
{
    return save->farm.barn.CountCows() != 0;
}

bool FarmStatusScreenCore::HasChickens() const
{
    return save->farm.coop.CountChickens() != 0;
}

#include FOMT_TEXT_INCLUDE(farm_status_screen.cc)
