#include "generated/maps/placements.h"
#include "constants/articles.h"
#include "constants/calendar.h"
#include "constants/characters.h"
#include "constants/doors.h"
#include "constants/festivals.h"
#include "constants/maps.h"
#include "constants/tools.h"
#include "constants/weather.h"
#include <algorithm>
#include "hardware_blend.hh"
#include "resource_archive.hh"
#include "calendar.hh"
#include "map_terrain.hh"
#include "world_saved_map.hh"
#include "marriage_candidate_data.hh"
#include "map_patch_flags.hh"
#include "compression.hh"
#include "game_state.hh"
#include "mfomt_scripts.h"
#include "map_data.hh"
#include "map_selection.h"
#include "field_render_rect_descriptors.hh"
#include "field_render_resource_data.hh"
#include "hardware_dma.hh"
#include "hardware_context.hh"
#include "hardware_dma_queue.hh"
#include "resource_archive_lifetimes.hh"
#include "saved_map_graphics.hh"
#include "time_of_day_types.hh"
#include "gbasvc.h"
#include "gbaio.h"
#include <string.h>

extern u8 const gFarmMailboxStylePaletteBanks[3];
extern u8 const gFarmDoghouseStylePaletteBanks[3];
extern u8 const gFarmWinterMailboxStylePaletteBanks[3];

EXTERN_C
void ResetSavedMapTree(SavedMapTree * tree, u32 first_tile_index, u32 first_palette_index);
// The fall apple uses the farm's reserved graphics. Other kinds share
// one cached slot per kind, allocated on first use.
SavedMapGraphicsSlot GetOrAllocateSavedMapGraphicsSlot(SavedMapTree * tree, FieldItemKind kind);
SavedMapTreeNode * GetFirstSavedMapTreeNode(SavedMapTree * tree);
SavedMapTreeNode * GetSavedMapTreeEnd(SavedMapTree * tree);
bool ShouldDisplaySupermarketBlueFeather(GameSceneSavedMap const * map);
EXTERN_C_END

GameSceneSavedMap::GameSceneSavedMap(GameStateSaveImage * image)
    : GameSceneWorldMap(), save(image), stocking_tile_refresh_pending(false), saved_tree(),
      harvest_festival_soup_animation(), harvest_festival_fire_animation()
{
}

void GameSceneSavedMap::Update()
{
    GameSceneWorldMap::Update();
    GameStateSaveImage * save = this->save;
    if (this->map == MAP_ROSE_SQUARE
        && static_cast<i32>(save->event_state.harvest_festival_active) == FESTIVAL_PHASE_INITIAL) {
        this->harvest_festival_soup_animation.Tick(gRoseSquareHarvestFestivalSoupAnimation);
        this->harvest_festival_fire_animation.Tick(gRoseSquareHarvestFestivalFireAnimation);
    }
}

void GameSceneSavedMap::Draw(HardwareDmaQueue & queue,
    HardwareDisplayState & display, HardwareLinkedList & commands)
{
    GameSceneWorldMap::Draw(queue, display, commands);
    GameStateSaveImage * save = this->save;
    switch (this->map) {
    case MAP_FARMHOUSE:
        if (this->stocking_tile_refresh_pending) {
            this->stocking_tile_refresh_pending = false;
            if (this->save->farm.farm_house.HasStocking()) {
                if (this->save->farm.farm_house.GetStockingArticleId() == ITEM_ARTICLE_NONE)
                    QueueMapTilePatch(this, gFarmhouseStockingTilePatch, 1, queue);
                else
                    QueueMapTilePatch(this, gFarmhouseStockingTilePatch, 2, queue);
            } else {
                QueueMapTilePatch(this, gFarmhouseStockingTilePatch, 0, queue);
            }
        }
        break;
    case MAP_ROSE_SQUARE:
        if (static_cast<i32>(save->event_state.harvest_festival_active) == FESTIVAL_PHASE_INITIAL) {
            QueueMapAnimationFrame(this->harvest_festival_soup_animation, this,
                gRoseSquareHarvestFestivalSoupAnimation, queue);
            QueueMapAnimationFrame(this->harvest_festival_fire_animation, this,
                gRoseSquareHarvestFestivalFireAnimation, queue);
        }
        break;
    }
}

void GameSceneSavedMap::RefreshAppearance(i32 period,
    u32 first_weight, u32 second_weight)
{
    GameSceneWorldMap::RefreshAppearance(period, first_weight, second_weight);
    this->harvest_festival_soup_animation.ResetFrame();
    this->harvest_festival_fire_animation.ResetFrame();
}

EC void RebuildSavedMapFieldItemGraphics(GameSceneSavedMap * map);

static inline void RefreshFarmFieldTiles(GameSceneSavedMap * map)
{
    for (u32 y = 0; y < Farm::FIELD_HEIGHT; ++y) {
        for (u32 x = 0; x < Farm::FIELD_WIDTH; ++x) {
            RefreshFieldPlotTiles(map, x * 2 + 34, y * 2 + 22, &map->save->farm.field.PlotAt(x, y),
                map->save->farm.field.PlotRenderDataAt(x, y));
        }
    }
}

void GameSceneSavedMap::LoadTilemaps()
{
    GameSceneWorldMap::LoadTilemaps();
    Season season = static_cast<Season>(GetCalendarEffectiveSeason(save->clock.calendar));
    switch (static_cast<i32>(map)) {
    case MAP_MOTHERS_HILL_SUMMIT_CLEAR:
        break;
    case MAP_MOTHERS_HILL_SUMMIT_RAIN:
    case MAP_MOTHERS_HILL_SUMMIT_SNOW:
        season = SEASON_SUMMER;
        break;
    case MAP_MOTHERS_HILL_SUMMIT_WINTER:
        season = SEASON_WINTER;
        break;
    }

    GameEventState const & events = save->event_state;
    switch (static_cast<i32>(map)) {
    case MAP_MINERAL_BEACH:
        if (events.beach_day_festival_active == FESTIVAL_PHASE_INITIAL)
            ApplyMapTilePatch(this, gMineralBeachFrisbeeCounterPatch, PLACEMENT_MINERAL_BEACH_FRISBEE_COUNTER);
        break;
    case MAP_ROSE_SQUARE:
        if (events.new_years_eve_noodle_festival_event_state == FESTIVAL_PHASE_INITIAL)
            ApplyMapTilePatch(this, gRoseSquareNewYearsEveNoodlesVisual.tile_patch, PLACEMENT_ROSE_SQUARE_WINTER_NEW_YEARS_EVE_NOODLES);
        if (events.harvest_festival_active == FESTIVAL_PHASE_INITIAL)
            ApplyMapTilePatch(this, gRoseSquareHarvestFestivalVisual.tile_patch, PLACEMENT_ROSE_SQUARE_HARVEST_FESTIVAL);
        if (events.cooking_festival_active == FESTIVAL_PHASE_INITIAL)
            ApplyMapTilePatch(this, gRoseSquareCookingFestivalVisual.tile_patch, PLACEMENT_ROSE_SQUARE_COOKING_FESTIVAL);
        if (events.cooking_festival_completed == FESTIVAL_PHASE_INITIAL)
            ApplyMapTilePatch(this, gRoseSquareCookingFestivalVisual.tile_patch, PLACEMENT_ROSE_SQUARE_COOKING_FESTIVAL);
        if (events.spring_festival_horse_race_festival_active == FESTIVAL_PHASE_INITIAL) {
            ApplyMapTilePatch(this, gRoseSquareContestReceptionVisual.tile_patch, PLACEMENT_ROSE_SQUARE_CONTEST_RECEPTION);
            ApplyMapTilePatch(this, gRoseSquareHorseRaceVisual.tile_patch, PLACEMENT_ROSE_SQUARE_HORSE_RACE);
        }
        if (events.chicken_festival_active == FESTIVAL_PHASE_INITIAL)
            ApplyMapTilePatch(this, gRoseSquareChickenFestivalVisual.tile_patch, PLACEMENT_ROSE_SQUARE_CHICKEN_FESTIVAL);
        if (events.cow_festival_session_state == FESTIVAL_PHASE_INITIAL)
            ApplyMapTilePatch(this, gRoseSquareContestReceptionVisual.tile_patch, PLACEMENT_ROSE_SQUARE_CONTEST_RECEPTION);
        if (events.fall_festival_horse_race_festival_active == FESTIVAL_PHASE_INITIAL) {
            ApplyMapTilePatch(this, gRoseSquareContestReceptionVisual.tile_patch, PLACEMENT_ROSE_SQUARE_CONTEST_RECEPTION);
            ApplyMapTilePatch(this, gRoseSquareHorseRaceVisual.tile_patch, PLACEMENT_ROSE_SQUARE_HORSE_RACE);
        }
        if (events.sheep_festival_active == FESTIVAL_PHASE_INITIAL)
            ApplyMapTilePatch(this, gRoseSquareContestReceptionVisual.tile_patch, PLACEMENT_ROSE_SQUARE_CONTEST_RECEPTION);
        if (events.new_year_rice_cake_festival_event_state == FESTIVAL_PHASE_INITIAL) {
            ApplyMapTilePatch(this, gRoseSquareRiceCakeFestivalVisual.tile_patch, PLACEMENT_ROSE_SQUARE_RICE_CAKE_FESTIVAL);
            ApplyMapTilePatch(this, gRoseSquareCookingFestivalVisual.tile_patch, PLACEMENT_ROSE_SQUARE_COOKING_FESTIVAL);
        }
        break;
    case MAP_SOUTH_SIDE_TOWN:
        break;
    }

    switch (map_data_id) {
    case MAP_DATA_MINERAL_BEACH:
        if (season == SEASON_SUMMER)
            ApplyMapTilePatch(this, gMineralBeachParasolsPatch, PLACEMENT_MINERAL_BEACH_PARASOLS);
        if (save->HasSeasideCottage())
            ApplyMapTilePatch(this, gBeachCottageExteriorPatch, PLACEMENT_MINERAL_BEACH_COTTAGE_EXTERIOR);
        break;
    case MAP_DATA_MINERAL_BEACH_WINTER:
        if (save->HasSeasideCottage())
            ApplyMapTilePatch(this, gBeachCottageExteriorWinterPatch, PLACEMENT_MINERAL_BEACH_WINTER_COTTAGE_EXTERIOR);
        break;
    case MAP_DATA_AJA_WINERY_2F:
        RefreshWorldDoorPatch(this, DOOR_AJA_WINERY_MANNA_ROOM);
        break;
    case MAP_DATA_INN_1F:
        RefreshWorldDoorPatch(this, DOOR_INN_BACK_ROOM);
        break;
    case MAP_DATA_INN_BACK_ROOM:
        RefreshWorldDoorPatch(this, DOOR_INN_DOUG_ROOM);
        RefreshWorldDoorPatch(this, DOOR_INN_ANN_ROOM);
        break;
    case MAP_DATA_MINERAL_CLINIC_2F:
        RefreshWorldDoorPatch(this, DOOR_CLINIC_ELLI_ROOM);
        RefreshWorldDoorPatch(this, DOOR_CLINIC_DOCTOR_ROOM);
        break;
    case MAP_DATA_BLACKSMITH:
        RefreshWorldDoorPatch(this, DOOR_SAIBARA_PRIVATE_ROOM);
        break;
    case MAP_DATA_INN_2F:
        if (static_cast<i32>(save->event_state.van_introduction_event_state) == 2
            && save->clock.calendar.GetWeekday().value == DAY_OF_WEEK_WEDNESDAY)
            ApplyMapTilePatch(this, gInn2FVanCounterPatch, PLACEMENT_INN_2F_VAN_COUNTER);
        RefreshWorldDoorPatch(this, DOOR_INN_2F_EAST);
        RefreshWorldDoorPatch(this, DOOR_INN_2F_WEST);
        break;
    case MAP_DATA_MINE_STARTING_FLOOR:
    case MAP_DATA_MINE_FLOOR_MULTIPLE_OF_FIVE:
    case MAP_DATA_MINE_FLOOR_MULTIPLE_OF_THREE:
    case MAP_DATA_MINE_STANDARD_FLOOR:
    case MAP_DATA_LAKE_MINE_UNDERGROUND_LAKE: {
        // Each mine layout selects the same tile row through its own switch entry.
        u32 top;
        switch (map_data_id) {
        case MAP_DATA_MINE_STARTING_FLOOR:
            top = 7;
            break;
        case MAP_DATA_MINE_STANDARD_FLOOR:
            top = 7;
            break;
        case MAP_DATA_MINE_FLOOR_MULTIPLE_OF_THREE:
            top = 7;
            break;
        case MAP_DATA_MINE_FLOOR_MULTIPLE_OF_FIVE:
            top = 7;
            break;
        case MAP_DATA_LAKE_MINE_UNDERGROUND_LAKE:
        default:
            top = 7;
            break;
        }
        MineFloorState const & mine = save->mine_floor;
        for (u32 y = 0; y < mine.GetHeight(); ++y) {
            for (u32 x = 0; x < mine.GetWidth(); ++x) {
                u32 cell = mine.GetCellType(x, y);
                u16 const * tiles = mine.GetCellTilemap(x, y);
                RefreshMineCellTiles(this, x * 2 + 2, y * 2 + top, cell, tiles);
            }
        }
        break;
    }
    case MAP_DATA_CHURCH:
        RefreshWorldDoorPatch(this, DOOR_CHURCH_BACK);
        RefreshWorldDoorPatch(this, DOOR_CHURCH_CONFESSIONAL);
        break;
    case MAP_DATA_SUPERMARKET:
        RefreshWorldDoorPatch(this, DOOR_SUPERMARKET_BACK_ROOM);
        switch (save->farmer.rucksack.GetUpgradeLevel()) {
        case Rucksack::LEVEL_0:
            ApplyMapTilePatch(this, gSupermarketRucksackDisplayPatch, PLACEMENT_SUPERMARKET_RUCKSACK);
            break;
        case Rucksack::LEVEL_1:
            if (GetDaysSinceFirstRucksackUpgrade(save->farmer) == 7)
                ApplyMapTilePatch(this, gSupermarketRucksackDisplayPatch, PLACEMENT_SUPERMARKET_RUCKSACK);
            break;
        }
        if (ShouldDisplaySupermarketBlueFeather(this))
            ApplyMapTilePatch(this, gSupermarketBlueFeatherDisplayPatch, PLACEMENT_SUPERMARKET_BLUE_FEATHER);
        switch (season) {
        case SEASON_SPRING:
            ApplyMapTilePatch(this, gSupermarketSpringDisplayPatch, PLACEMENT_SUPERMARKET_SEASONAL);
            break;
        case SEASON_SUMMER:
            ApplyMapTilePatch(this, gSupermarketSummerDisplayPatch, PLACEMENT_SUPERMARKET_SEASONAL);
            break;
        case SEASON_FALL:
            ApplyMapTilePatch(this, gSupermarketFallDisplayPatch, PLACEMENT_SUPERMARKET_SEASONAL);
            break;
        }
        break;
    case MAP_DATA_SOUTH_SIDE_TOWN:
        if (save->HasTownCottage())
            ApplyMapTilePatch(this, gTownCottageExteriorPatch, PLACEMENT_SOUTH_SIDE_TOWN_COTTAGE_EXTERIOR);
        break;
    case MAP_DATA_SOUTH_SIDE_TOWN_WINTER:
        if (save->HasTownCottage())
            ApplyMapTilePatch(this, gTownCottageExteriorWinterPatch, PLACEMENT_SOUTH_SIDE_TOWN_WINTER_COTTAGE_EXTERIOR);
        break;
    case MAP_DATA_FARM:
        RefreshFarmFieldTiles(this);
        switch (save->farm.farm_house.GetUpgradeLevel()) {
        case 0:
            ApplyMapTilePatch(this, gFarmHouseLevel0Patch, PLACEMENT_FARM_FARMHOUSE_LEVEL_0);
            break;
        case 1:
            ApplyMapTilePatch(this, gFarmHouseLevel1Patch, PLACEMENT_FARM_FARMHOUSE_LEVEL_1);
            break;
        case 2:
            ApplyMapTilePatch(this, gFarmHouseLevel2Patch, PLACEMENT_FARM_FARMHOUSE_LEVEL_2);
            break;
        }
        switch (save->farm.barn.GetUpgradeLevel()) {
        case 0:
            ApplyMapTilePatch(this, gBarnLevel0Patch, PLACEMENT_FARM_BARN);
            break;
        case 1:
            ApplyMapTilePatch(this, gBarnLevel1Patch, PLACEMENT_FARM_BARN);
            break;
        }
        switch (save->farm.coop.GetUpgradeLevel()) {
        case 0:
            ApplyMapTilePatch(this, gCoopLevel0Patch, PLACEMENT_FARM_COOP);
            break;
        case 1:
            ApplyMapTilePatch(this, gCoopLevel1Patch, PLACEMENT_FARM_COOP);
            break;
        }
        break;
    case MAP_DATA_FARM_WINTER:
        RefreshFarmFieldTiles(this);
        switch (save->farm.farm_house.GetUpgradeLevel()) {
        case 0:
            ApplyMapTilePatch(this, gFarmHouseLevel0WinterPatch, PLACEMENT_FARM_WINTER_FARMHOUSE_LEVEL_0);
            break;
        case 1:
            ApplyMapTilePatch(this, gFarmHouseLevel1WinterPatch, PLACEMENT_FARM_WINTER_FARMHOUSE_LEVEL_1);
            break;
        case 2:
            ApplyMapTilePatch(this, gFarmHouseLevel2WinterPatch, PLACEMENT_FARM_WINTER_FARMHOUSE_LEVEL_2);
            break;
        }
        switch (save->farm.barn.GetUpgradeLevel()) {
        case 0:
            ApplyMapTilePatch(this, gBarnLevel0WinterPatch, PLACEMENT_FARM_WINTER_BARN);
            break;
        case 1:
            ApplyMapTilePatch(this, gBarnLevel1WinterPatch, PLACEMENT_FARM_WINTER_BARN);
            break;
        }
        switch (save->farm.coop.GetUpgradeLevel()) {
        case 0:
            ApplyMapTilePatch(this, gCoopLevel0WinterPatch, PLACEMENT_FARM_WINTER_COOP);
            break;
        case 1:
            ApplyMapTilePatch(this, gCoopLevel1WinterPatch, PLACEMENT_FARM_WINTER_COOP);
            break;
        }
        break;
    case MAP_DATA_FARMHOUSE: {
        ApplyMapTilePatch(this, gFarmHouseClockRestorePatch, PLACEMENT_FARMHOUSE_CLOCK_MENU);
        RecordPlayer const * record = static_cast<FarmHouse const &>(save->farm.farm_house).GetRecordPlayer();
        if (record) {
            if (record->HasAlbum())
                ApplyMapTilePatch(this, gFarmHouseRecordPlayerWithAlbumPatch, PLACEMENT_FARMHOUSE_RECORD_PLAYER);
            else
                ApplyMapTilePatch(this, gFarmHouseRecordPlayerEmptyPatch, PLACEMENT_FARMHOUSE_RECORD_PLAYER);
        } else {
            ApplyMapTilePatch(this, gFarmHouseRecordPlayerAbsentPatch, PLACEMENT_FARMHOUSE_RECORD_PLAYER);
        }
        if (save->farm.farm_house.HasVase())
            ApplyMapTilePatch(this, gFarmHouseVasePatch, PLACEMENT_FARMHOUSE_VASE);
        if (save->farm.farm_house.HasMirror())
            ApplyMapTilePatch(this, gFarmHouseMirrorPatch, PLACEMENT_FARMHOUSE_MIRROR);
        if (save->farm.farm_house.HasClock())
            ApplyMapTilePatch(this, gFarmHouseClockPatch, PLACEMENT_FARMHOUSE_CLOCK);
        break;
    }
    case MAP_DATA_FARMHOUSE_UPGRADE_1: {
        ApplyMapTilePatch(this, gFarmHouseClockRestorePatch, PLACEMENT_FARMHOUSE_UPGRADE_1_CLOCK_MENU);
        if (save->farm.farm_house.HasKitchen())
            ApplyMapTilePatch(this, gFarmHouseKitchenPatch, PLACEMENT_FARMHOUSE_UPGRADE_1_KITCHEN);
        if (static_cast<FarmHouse const &>(save->farm.farm_house).GetFridge())
            ApplyMapTilePatch(this, gFarmHouseCookingRestorePatch, PLACEMENT_FARMHOUSE_UPGRADE_1_COOKING);
        if (static_cast<FarmHouse const &>(save->farm.farm_house).GetShelf())
            ApplyMapTilePatch(this, gFarmHouseRecipeRestorePatch, PLACEMENT_FARMHOUSE_UPGRADE_1_RECIPE);
        RecordPlayer const * record = static_cast<FarmHouse const &>(save->farm.farm_house).GetRecordPlayer();
        if (record) {
            if (record->HasAlbum())
                ApplyMapTilePatch(this, gFarmHouseRecordPlayerWithAlbumPatch, PLACEMENT_FARMHOUSE_UPGRADE_1_RECORD_PLAYER);
            else
                ApplyMapTilePatch(this, gFarmHouseRecordPlayerEmptyPatch, PLACEMENT_FARMHOUSE_UPGRADE_1_RECORD_PLAYER);
        } else {
            ApplyMapTilePatch(this, gFarmHouseRecordPlayerAbsentPatch, PLACEMENT_FARMHOUSE_UPGRADE_1_RECORD_PLAYER);
        }
        if (save->farm.farm_house.HasCarpet())
            ApplyMapTilePatch(this, gFarmHouseCarpetPatch, PLACEMENT_FARMHOUSE_UPGRADE_1_CARPET);
        if (save->farm.farm_house.HasVase())
            ApplyMapTilePatch(this, gFarmHouseVasePatch, PLACEMENT_FARMHOUSE_UPGRADE_1_VASE);
        if (save->farm.farm_house.HasMirror())
            ApplyMapTilePatch(this, gFarmHouseMirrorPatch, PLACEMENT_FARMHOUSE_UPGRADE_1_MIRROR);
        if (save->farm.farm_house.HasClock())
            ApplyMapTilePatch(this, gFarmHouseClockPatch, PLACEMENT_FARMHOUSE_UPGRADE_1_CLOCK);
        break;
    }
    case MAP_DATA_FARMHOUSE_UPGRADE_2: {
        ApplyMapTilePatch(this, gFarmHouseClockRestorePatch, PLACEMENT_FARMHOUSE_UPGRADE_2_CLOCK_MENU);
        if (save->farm.farm_house.HasKitchen())
            ApplyMapTilePatch(this, gFarmHouseKitchenPatch, PLACEMENT_FARMHOUSE_UPGRADE_2_KITCHEN);
        if (static_cast<FarmHouse const &>(save->farm.farm_house).GetFridge())
            ApplyMapTilePatch(this, gFarmHouseCookingRestorePatch, PLACEMENT_FARMHOUSE_UPGRADE_2_COOKING);
        if (static_cast<FarmHouse const &>(save->farm.farm_house).GetShelf())
            ApplyMapTilePatch(this, gFarmHouseRecipeRestorePatch, PLACEMENT_FARMHOUSE_UPGRADE_2_RECIPE);
        RecordPlayer const * record = static_cast<FarmHouse const &>(save->farm.farm_house).GetRecordPlayer();
        if (record) {
            if (record->HasAlbum())
                ApplyMapTilePatch(this, gFarmHouseRecordPlayerWithAlbumPatch, PLACEMENT_FARMHOUSE_UPGRADE_2_RECORD_PLAYER);
            else
                ApplyMapTilePatch(this, gFarmHouseRecordPlayerEmptyPatch, PLACEMENT_FARMHOUSE_UPGRADE_2_RECORD_PLAYER);
        } else {
            ApplyMapTilePatch(this, gFarmHouseRecordPlayerAbsentPatch, PLACEMENT_FARMHOUSE_UPGRADE_2_RECORD_PLAYER);
        }
        ApplyMapTilePatch(this, gFarmHouseFireplacePatch, PLACEMENT_FARMHOUSE_UPGRADE_2_FIREPLACE);
        if (save->farm.farm_house.HasLargeBed())
            ApplyMapTilePatch(this, gFarmHouseLargeBedPatch, PLACEMENT_FARMHOUSE_UPGRADE_2_LARGE_BED);
        if (save->farm.farm_house.HasCarpet())
            ApplyMapTilePatch(this, gFarmHouseCarpetPatch, PLACEMENT_FARMHOUSE_UPGRADE_2_CARPET);
        if (save->farm.farm_house.HasVase())
            ApplyMapTilePatch(this, gFarmHouseVasePatch, PLACEMENT_FARMHOUSE_UPGRADE_2_VASE);
        if (save->farm.farm_house.HasMirror())
            ApplyMapTilePatch(this, gFarmHouseMirrorPatch, PLACEMENT_FARMHOUSE_UPGRADE_2_MIRROR);
        if (save->farm.farm_house.HasClock())
            ApplyMapTilePatch(this, gFarmHouseClockPatch, PLACEMENT_FARMHOUSE_UPGRADE_2_CLOCK);
        if (save->farm.farm_house.HasBathroom())
            RefreshWorldDoorPatch(this, DOOR_FARMHOUSE_BATHROOM);
        break;
    }
    case MAP_DATA_CHICKEN_COOP: {
        Coop const & coop = save->farm.coop;
        for (u32 index = 0; index < coop.GetCapacity(); ++index)
            if (coop.HasBushelForStall(index))
                RefreshCoopFeedTrough(this, index);
        if (save->farm.coop.IsIncubatorOccupied(0))
            RefreshWorldMapCoopIncubator(this, 0);
        break;
    }
    case MAP_DATA_CHICKEN_COOP_UPGRADE_1: {
        Coop const & coop = save->farm.coop;
        for (u32 index = 0; index < coop.GetCapacity(); ++index)
            if (coop.HasBushelForStall(index))
                RefreshCoopFeedTrough(this, index);
        if (coop.HasMayonnaiseMaker())
            ApplyMapTilePatch(this, gCoopMayonnaiseMakerPatch, PLACEMENT_CHICKEN_COOP_UPGRADE_1_MAYONNAISE_MAKER);
        if (save->farm.coop.IsIncubatorOccupied(0))
            RefreshWorldMapCoopIncubator(this, 0);
        if (save->farm.coop.IsIncubatorOccupied(1))
            RefreshWorldMapCoopIncubator(this, 1);
        break;
    }
    case MAP_DATA_BARN: {
        Barn const & barn = save->farm.barn;
        for (u32 index = 0; index < barn.GetCapacity(); ++index)
            if (barn.HasBushelForStall(index))
                RefreshBarnFeedTrough(this, index);
        for (u32 index = 0; index < barn.GetPregnancyStallCapacity(); ++index)
            if (barn.HasBushelForPregnancyStall(index))
                RefreshBarnFeedTrough(this, index + 16);
        break;
    }
    case MAP_DATA_BARN_UPGRADE_1: {
        Barn const & barn = save->farm.barn;
        for (u32 index = 0; index < barn.GetCapacity(); ++index)
            if (barn.HasBushelForStall(index))
                RefreshBarnFeedTrough(this, index);
        for (u32 index = 0; index < barn.GetPregnancyStallCapacity(); ++index)
            if (barn.HasBushelForPregnancyStall(index))
                RefreshBarnFeedTrough(this, index + 16);
        if (barn.HasCheeseMaker())
            ApplyMapTilePatch(this, gBarnCheeseMakerPatch, PLACEMENT_BARN_UPGRADE_1_CHEESE_MAKER);
        if (barn.HasYarnMaker())
            ApplyMapTilePatch(this, gBarnYarnMakerPatch, PLACEMENT_BARN_UPGRADE_1_YARN_MAKER);
        break;
    }
    case MAP_DATA_MOTHERS_HILL_MIDDLE:
        if (save->HasMountainCottage())
            ApplyMapTilePatch(this, gMountainCottageExteriorPatch, PLACEMENT_MOTHERS_HILL_MIDDLE_COTTAGE_EXTERIOR);
        break;
    case MAP_DATA_MOTHERS_HILL_MIDDLE_WINTER:
        ApplyMapTilePatch(this, gMothersHillFrozenLakePatch, PLACEMENT_MOTHERS_HILL_MIDDLE_WINTER_FROZEN_LAKE);
        if (save->HasMountainCottage())
            ApplyMapTilePatch(this, gMountainCottageExteriorWinterPatch, PLACEMENT_MOTHERS_HILL_MIDDLE_WINTER_COTTAGE_EXTERIOR);
        break;
    }
    RebuildSavedMapFieldItemGraphics(this);
}

EC u8 const gFarmWinterFieldBaseTiles[];
EC u8 const gFarmSummerFieldDetailTiles[];
EC u8 const gFarmFallFieldDetailTiles[];

enum SavedMapTileDestination {
    FARMHOUSE_KITCHEN_WHISK_TILE = 0x22D,
    FARMHOUSE_KITCHEN_KNIFE_TILE = 0x231,
    FARMHOUSE_KITCHEN_POT_TILE = 0x235,
    FARMHOUSE_KITCHEN_FRYING_PAN_TILE = 0x239,
    FARMHOUSE_KITCHEN_OVEN_TILE = 0x23D,
    FARMHOUSE_KITCHEN_ROLLING_PIN_TILE = 0x241,
    FARMHOUSE_KITCHEN_MIXER_TILE = 0x245,
    FARMHOUSE_KITCHEN_SEASONING_SET_TILE = 0x249,
    ELLEN_HOUSE_SEASONAL_TILE = 0x180,
    TOWN_SEASONAL_TILE = 0x3E0,
    SOUTH_TOWN_SUMMER_TILE_COPY_SOURCE = 0x3E8,
    SOUTH_TOWN_SUMMER_TILE_COPY_DESTINATION = 0x3E4,
};

enum SavedMapArchiveSelection {
    MAP_TILE_ARCHIVE_KITCHEN_WHISK = 0x1E3,
    MAP_TILE_ARCHIVE_KITCHEN_KNIFE = 0x10C,
    MAP_TILE_ARCHIVE_KITCHEN_POT = 0x15E,
    MAP_TILE_ARCHIVE_KITCHEN_FRYING_PAN = 0x0CF,
    MAP_TILE_ARCHIVE_KITCHEN_OVEN = 0x14B,
    MAP_TILE_ARCHIVE_KITCHEN_ROLLING_PIN = 0x13D,
    MAP_TILE_ARCHIVE_KITCHEN_MIXER = 0x040,
    MAP_TILE_ARCHIVE_KITCHEN_SEASONING_SET = 0x19A,
    MAP_TILE_ARCHIVE_SPRING = 0x133,
    MAP_TILE_ARCHIVE_SUMMER = 0x155,
    MAP_TILE_ARCHIVE_FALL = 0x114,
};

enum {
    SOUTH_TOWN_SUMMER_TILE_COPY_COUNT = 4,
};

static inline void QueueSavedMapArchiveTiles(HardwareDmaQueue & queue,
    IndexedResourceGroupResult const & group, u32 destination)
{
    QueueHardwareDmaTransfer(&queue, group.tiles.GetData(), BG_VRAM_TILES[destination],
        group.tiles.GetByteCount());
}

static inline void UnpackFestivalBgTiles(FestivalMapVisual const & visual)
{
    if (visual.tiles_lz != nullptr)
        Unpack(visual.tiles_lz, BG_VRAM_TILES[visual.destination_tile]);
}

void GameSceneSavedMap::LoadTiles(HardwareDmaQueue & queue)
{
    GameSceneWorldMap::LoadTiles(queue);
    GameEventState const & events = save->event_state;
    Season season = static_cast<Season>(GetCalendarEffectiveSeason(save->clock.calendar));
    IndexedResourceArchive archive(&gCommonIndexedResourceArchive);

    switch (static_cast<i32>(map)) {
    case MAP_MOTHERS_HILL_SUMMIT_CLEAR:
        break;
    case MAP_MOTHERS_HILL_SUMMIT_RAIN:
    case MAP_MOTHERS_HILL_SUMMIT_SNOW:
        season = SEASON_SUMMER;
        break;
    case MAP_MOTHERS_HILL_SUMMIT_WINTER:
        season = SEASON_WINTER;
        break;
    }

    // Keep these row counters in the enclosing scope for the original Thumb spill order.
    u32 mailbox_y;
    u32 doghouse_y;
    u32 winter_mailbox_y;
    switch (static_cast<i32>(map_data_id)) {
    case MAP_DATA_FARMHOUSE_UPGRADE_1:
    case MAP_DATA_FARMHOUSE_UPGRADE_2: {
        IndexedResourceGroupResult group;
        FarmHouse const & farm_house = save->farm.farm_house;
        if (farm_house.HasKitchenWhisk()) {
            group = ResolveIndexedResourceGroup(&archive, MAP_TILE_ARCHIVE_KITCHEN_WHISK);
            QueueSavedMapArchiveTiles(queue, group, FARMHOUSE_KITCHEN_WHISK_TILE);
        }
        if (farm_house.HasKitchenKnife()) {
            group = ResolveIndexedResourceGroup(&archive, MAP_TILE_ARCHIVE_KITCHEN_KNIFE);
            QueueSavedMapArchiveTiles(queue, group, FARMHOUSE_KITCHEN_KNIFE_TILE);
        }
        if (farm_house.HasKitchenPot()) {
            group = ResolveIndexedResourceGroup(&archive, MAP_TILE_ARCHIVE_KITCHEN_POT);
            QueueSavedMapArchiveTiles(queue, group, FARMHOUSE_KITCHEN_POT_TILE);
        }
        if (farm_house.HasKitchenFryingPan()) {
            group = ResolveIndexedResourceGroup(&archive, MAP_TILE_ARCHIVE_KITCHEN_FRYING_PAN);
            QueueSavedMapArchiveTiles(queue, group, FARMHOUSE_KITCHEN_FRYING_PAN_TILE);
        }
        if (farm_house.HasKitchenOven()) {
            group = ResolveIndexedResourceGroup(&archive, MAP_TILE_ARCHIVE_KITCHEN_OVEN);
            QueueSavedMapArchiveTiles(queue, group, FARMHOUSE_KITCHEN_OVEN_TILE);
        }
        if (farm_house.HasKitchenRollingPin()) {
            group = ResolveIndexedResourceGroup(&archive, MAP_TILE_ARCHIVE_KITCHEN_ROLLING_PIN);
            QueueSavedMapArchiveTiles(queue, group, FARMHOUSE_KITCHEN_ROLLING_PIN_TILE);
        }
        if (farm_house.HasKitchenMixer()) {
            group = ResolveIndexedResourceGroup(&archive, MAP_TILE_ARCHIVE_KITCHEN_MIXER);
            QueueSavedMapArchiveTiles(queue, group, FARMHOUSE_KITCHEN_MIXER_TILE);
        }
        if (farm_house.HasKitchenSeasoningSet()) {
            group = ResolveIndexedResourceGroup(&archive, MAP_TILE_ARCHIVE_KITCHEN_SEASONING_SET);
            QueueSavedMapArchiveTiles(queue, group, FARMHOUSE_KITCHEN_SEASONING_SET_TILE);
        }
        break;
    }
    case MAP_DATA_FARM: {
        QueueHardwareDmaTransfer(&queue, gFarmNonWinterFieldBaseTiles,
            BG_VRAM_TILES[FARM_FIELD_BASE_TILE], FARM_FIELD_BASE_TILE_COUNT * TILE_SIZE_4BPP);
        switch (season) {
        case SEASON_SPRING:
            QueueHardwareDmaTransfer(&queue, gFarmSpringFieldDetailTiles,
                BG_VRAM_TILES[FARM_FIELD_DETAIL_TILE], FARM_FIELD_DETAIL_TILE_COUNT * TILE_SIZE_4BPP);
            break;
        case SEASON_SUMMER:
            QueueHardwareDmaTransfer(&queue, gFarmSummerFieldDetailTiles,
                BG_VRAM_TILES[FARM_FIELD_DETAIL_TILE], FARM_FIELD_DETAIL_TILE_COUNT * TILE_SIZE_4BPP);
            break;
        case SEASON_FALL:
            QueueHardwareDmaTransfer(&queue, gFarmFallFieldDetailTiles,
                BG_VRAM_TILES[FARM_FIELD_DETAIL_TILE], FARM_FIELD_DETAIL_TILE_COUNT * TILE_SIZE_4BPP);
            break;
        default:
            break;
        }

        QueueMapTilePatch(this, gFarmShipmentBoxDepositTilePatch, 0, queue);
        QueueMapTilePatch(this, gFarmMailboxStyleTilePatch,
            save->farm.farm_house.GetMailboxStyle(), queue);
        for (mailbox_y = 6; mailbox_y <= 8; ++mailbox_y) {
            for (u32 x = 34; x <= 35; ++x) {
                u8 styles[3];
                memcpy(styles, gFarmMailboxStylePaletteBanks, sizeof(styles));
                u32 tile = mailbox_y * GetMapData(map_data_id)->width + x;
                WorldMapBgTile * target = tile_layers[1] + tile;
                target->palette = styles[save->farm.farm_house.GetMailboxStyle()];
                target = tile_layers[2] + tile;
                target->palette = styles[save->farm.farm_house.GetMailboxStyle()];
            }
        }

        QueueMapTilePatch(this, gFarmDoghouseStyleTilePatch,
            save->farm.farm_house.GetDoghouseStyle(), queue);
        for (doghouse_y = 7; doghouse_y <= 10; ++doghouse_y) {
            for (u32 x = 49; x <= 51; ++x) {
                u8 styles[3];
                memcpy(styles, gFarmDoghouseStylePaletteBanks, sizeof(styles));
                u32 tile = doghouse_y * GetMapData(map_data_id)->width + x;
                WorldMapBgTile * target = tile_layers[1] + tile;
                target->palette = styles[save->farm.farm_house.GetDoghouseStyle()];
                target = tile_layers[2] + tile;
                target->palette = styles[save->farm.farm_house.GetDoghouseStyle()];
            }
        }

        QueueMapTilePatch(this, gFarmHouseWindowStyleTilePatch,
            save->farm.farm_house.GetWindowStyle(), queue);
        break;
    }
    case MAP_DATA_FARM_WINTER: {
        QueueHardwareDmaTransfer(&queue, gFarmWinterFieldBaseTiles,
            BG_VRAM_TILES[FARM_FIELD_BASE_TILE], FARM_FIELD_BASE_TILE_COUNT * TILE_SIZE_4BPP);

        QueueMapTilePatch(this, gFarmShipmentBoxDepositWinterTilePatch, 0, queue);
        QueueMapTilePatch(this, gFarmWinterMailboxStyleTilePatch,
            save->farm.farm_house.GetMailboxStyle(), queue);
        for (winter_mailbox_y = 6; winter_mailbox_y <= 8; ++winter_mailbox_y) {
            for (u32 x = 34; x <= 35; ++x) {
                u8 styles[3];
                memcpy(styles, gFarmWinterMailboxStylePaletteBanks, sizeof(styles));
                u32 tile = winter_mailbox_y * GetMapData(map_data_id)->width + x;
                WorldMapBgTile * target = tile_layers[1] + tile;
                target->palette = styles[save->farm.farm_house.GetMailboxStyle()];
                target = tile_layers[2] + tile;
                target->palette = styles[save->farm.farm_house.GetMailboxStyle()];
            }
        }

        QueueMapTilePatch(this, gFarmWinterDoghouseStyleTilePatch,
            save->farm.farm_house.GetDoghouseStyle(), queue);
        for (u32 winter_doghouse_y = 7; winter_doghouse_y <= 10; ++winter_doghouse_y) {
            for (u32 x = 49; x <= 51; ++x) {
                u8 styles[3];
                memcpy(styles, gFarmDoghouseStylePaletteBanks, sizeof(styles));
                u32 tile = winter_doghouse_y * GetMapData(map_data_id)->width + x;
                WorldMapBgTile * target = tile_layers[1] + tile;
                target->palette = styles[save->farm.farm_house.GetDoghouseStyle()];
                target = tile_layers[2] + tile;
                target->palette = styles[save->farm.farm_house.GetDoghouseStyle()];
            }
        }

        QueueMapTilePatch(this, gFarmWinterHouseWindowStyleTilePatch,
            save->farm.farm_house.GetWindowStyle(), queue);
        break;
    }
    case MAP_DATA_ELLEN_HOUSE: {
        IndexedResourceGroupResult group;
        switch (season) {
        case SEASON_SPRING:
            group = ResolveIndexedResourceGroup(&archive, MAP_TILE_ARCHIVE_SPRING);
            QueueSavedMapArchiveTiles(queue, group, ELLEN_HOUSE_SEASONAL_TILE);
            break;
        case SEASON_SUMMER:
            group = ResolveIndexedResourceGroup(&archive, MAP_TILE_ARCHIVE_SUMMER);
            QueueSavedMapArchiveTiles(queue, group, ELLEN_HOUSE_SEASONAL_TILE);
            break;
        case SEASON_FALL:
            group = ResolveIndexedResourceGroup(&archive, MAP_TILE_ARCHIVE_FALL);
            QueueSavedMapArchiveTiles(queue, group, ELLEN_HOUSE_SEASONAL_TILE);
            break;
        }
        break;
    }
    case MAP_DATA_SOUTH_SIDE_TOWN:
        if (season == SEASON_SUMMER)
            QueueHardwareDmaTransfer(&queue, BG_VRAM_TILES[SOUTH_TOWN_SUMMER_TILE_COPY_SOURCE],
                BG_VRAM_TILES[SOUTH_TOWN_SUMMER_TILE_COPY_DESTINATION],
                SOUTH_TOWN_SUMMER_TILE_COPY_COUNT * TILE_SIZE_4BPP);
        // North and south use the same seasonal graphics.
    case MAP_DATA_NORTH_SIDE_TOWN: {
        IndexedResourceGroupResult group;
        switch (season) {
        case SEASON_SPRING:
            group = ResolveIndexedResourceGroup(&archive, MAP_TILE_ARCHIVE_SPRING);
            QueueSavedMapArchiveTiles(queue, group, TOWN_SEASONAL_TILE);
            break;
        case SEASON_SUMMER:
            group = ResolveIndexedResourceGroup(&archive, MAP_TILE_ARCHIVE_SUMMER);
            QueueSavedMapArchiveTiles(queue, group, TOWN_SEASONAL_TILE);
            break;
        case SEASON_FALL:
            group = ResolveIndexedResourceGroup(&archive, MAP_TILE_ARCHIVE_FALL);
            QueueSavedMapArchiveTiles(queue, group, TOWN_SEASONAL_TILE);
            break;
        }
        break;
    }
    case MAP_DATA_CHICKEN_COOP:
    case MAP_DATA_CHICKEN_COOP_UPGRADE_1:
    case MAP_DATA_BARN:
    case MAP_DATA_BARN_UPGRADE_1:
        QueueMapTilePatch(this, gIndoorShipmentBoxDepositTilePatch, 0, queue);
        break;
    }

    switch (static_cast<i32>(map)) {
    case MAP_MOTHERS_HILL_SUMMIT:
        break;
    case MAP_FARMHOUSE:
        stocking_tile_refresh_pending = true;
        break;
    case MAP_ROSE_SQUARE:
        if (events.new_years_eve_noodle_festival_event_state == FESTIVAL_PHASE_INITIAL)
            UnpackFestivalBgTiles(gRoseSquareNewYearsEveNoodlesVisual);
        if (events.harvest_festival_active == FESTIVAL_PHASE_INITIAL)
            UnpackFestivalBgTiles(gRoseSquareHarvestFestivalVisual);
        if (events.cooking_festival_active == FESTIVAL_PHASE_INITIAL)
            UnpackFestivalBgTiles(gRoseSquareCookingFestivalVisual);
        if (events.cooking_festival_completed == FESTIVAL_PHASE_INITIAL)
            UnpackFestivalBgTiles(gRoseSquareCookingFestivalVisual);
        if (events.spring_festival_horse_race_festival_active == FESTIVAL_PHASE_INITIAL) {
            UnpackFestivalBgTiles(gRoseSquareContestReceptionVisual);
            UnpackFestivalBgTiles(gRoseSquareHorseRaceVisual);
        }
        if (events.chicken_festival_active == FESTIVAL_PHASE_INITIAL)
            UnpackFestivalBgTiles(gRoseSquareChickenFestivalVisual);
        if (events.cow_festival_session_state == FESTIVAL_PHASE_INITIAL)
            UnpackFestivalBgTiles(gRoseSquareContestReceptionVisual);
        if (events.fall_festival_horse_race_festival_active == FESTIVAL_PHASE_INITIAL) {
            UnpackFestivalBgTiles(gRoseSquareContestReceptionVisual);
            UnpackFestivalBgTiles(gRoseSquareHorseRaceVisual);
        }
        if (events.sheep_festival_active == FESTIVAL_PHASE_INITIAL)
            UnpackFestivalBgTiles(gRoseSquareContestReceptionVisual);
        if (events.new_year_rice_cake_festival_event_state == FESTIVAL_PHASE_INITIAL) {
            UnpackFestivalBgTiles(gRoseSquareRiceCakeFestivalVisual);
            UnpackFestivalBgTiles(gRoseSquareCookingFestivalVisual);
        }
        break;
    }

    SavedMapTreeNode * node = GetFirstSavedMapTreeNode(&saved_tree);
    SavedMapTreeNode * end = GetSavedMapTreeEnd(&saved_tree);

    // Compare the iterator result as a boolean to retain the Thumb loop test.
    while ((node != end) == true) {
        u16 selection = GetSavedMapFieldItemArchiveSelection(
            static_cast<FieldItemKind>(node->entry.key), 0);
        IndexedResourceGroupResult group = ResolveIndexedResourceGroup(&archive, selection);
        DmaTransferDescriptor transfer;
        IndexedResourceTileUnit const * data = group.tiles.GetData();
        u32 tile = node->entry.slot.tile_index;
        u32 count = group.tiles.GetByteCount();
        transfer.SetCopy(data, BG_VRAM_TILES[tile], count);

        // The zero displacement keeps the descriptor address separate across SetCopy.
        u32 const offset = static_cast<u16>(reinterpret_cast<uptr>(&queue)) >> 16;
        queue.PushBack(*(&transfer + offset));
        node = static_cast<SavedMapTreeNode *>(NextRedBlackTreeNode(node));
    }
}

EC u8 const gSummitBadWeatherDayPaletteLz[];
EC u8 const gSummitBadWeatherNightPaletteLz[];
EC u8 const gSummitNewYearSunrisePaletteLz[];
EC u8 const gSummitWinterBadWeatherDayPaletteLz[];
EC u8 const gSummitWinterBadWeatherNightPaletteLz[];
EC u16 const gFarmNightPalette[];
EC u16 const gFarmSummerPalette[];
EC u16 const gFarmFallPalette[];
EC u16 const gFarmWinterPalette[];
EC u16 const gForestSpringDayPalette[];
EC u16 const gForestFallDayPalette[];
EC u16 const gForestSpringNightPalette[];
EC u16 const gForestFallNightPalette[];
EC void ApplySavedWorldMapPaletteTint(GameSceneSavedMap * map, i32 period, u32 buffer_index);

static inline void BlendFarmPalette(IndexedResourcePaletteBank * base,
    Rgb5BlendWeights const & weights, u32 first, u32 last)
{
    u32 color = RGB(5, 5, 5);
    IndexedResourcePaletteBank tint;
    std::fill(tint.colors, tint.colors + ARRAY_COUNT(tint.colors), color);
    u32 i = first;
    IndexedResourcePaletteBank * bank = base + i;
    for (; i < last; ++bank, ++i)
        BlendRgb5PaletteBank(bank->colors, tint.colors, bank->colors, weights);
}

static inline void CopyMapPalette(IndexedResourceGroupResult const & group,
    GameSceneSavedMap * map, u32 index, u32 bank)
{
    CopyHardwareDma3(group.palettes.GetData(), map->time_palette_buffers[index] + bank,
        group.palettes.GetByteCount());
}

static inline void CopyFestivalPalette(GameSceneSavedMap * map, u32 buffer,
    FestivalMapVisual const & visual)
{
    if (visual.palettes[0]) {
        u8 count = visual.palette_bank_count;
        CopyHardwareDma3(visual.palettes[0],
            map->time_palette_buffers[buffer] + static_cast<u32>(visual.first_palette_bank - 1),
            count * sizeof(IndexedResourcePaletteBank));
    }
}

static inline void CopyTimedFestivalPalette(GameSceneSavedMap * map, u32 buffer,
    i32 period, FestivalMapVisual const & visual)
{
    if (visual.palettes[period == TIME_OF_DAY_PERIOD_NIGHT]) {
        u32 bits = visual.palette_bank_count * sizeof(IndexedResourcePaletteBank) * 8;
        CopyHardwareDma3(visual.palettes[period == TIME_OF_DAY_PERIOD_NIGHT],
            map->time_palette_buffers[buffer] + static_cast<u32>(visual.first_palette_bank - 1),
            bits / 8);
    }
}

void GameSceneSavedMap::LoadTimeOfDayPalette(i32 period, u32 index)
{
    GameEventState const & events = save->event_state;
    MapData const * definition = GetMapData(map_data_id);
    i32 season = GetCalendarEffectiveSeason(save->clock.calendar);
    i32 weather = save->clock.weather_today;
    IndexedResourceArchive archive(&gCommonIndexedResourceArchive);

    switch (static_cast<i32>(map)) {
    case MAP_MOTHERS_HILL_SUMMIT_CLEAR:
        break;
    case MAP_MOTHERS_HILL_SUMMIT_RAIN:
    case MAP_MOTHERS_HILL_SUMMIT_SNOW:
        season = SEASON_SUMMER;
        period = TIME_OF_DAY_PERIOD_AFTERNOON;
        weather = WEATHER_SUNNY;
        break;
    case MAP_MOTHERS_HILL_SUMMIT_WINTER:
        season = SEASON_WINTER;
        period = TIME_OF_DAY_PERIOD_AFTERNOON;
        weather = WEATHER_SNOWSTORM;
        break;
    }

    switch (map_data_id) {
    case MAP_DATA_MOTHERS_HILL_SUMMIT:
        switch (period) {
        case TIME_OF_DAY_PERIOD_MORNING:
        case TIME_OF_DAY_PERIOD_AFTERNOON:
        case TIME_OF_DAY_PERIOD_EVENING:
            if (weather == WEATHER_SUNNY)
                Unpack(definition->palettes[0], time_palette_buffers[index]);
            else
                Unpack(gSummitBadWeatherDayPaletteLz, time_palette_buffers[index]);
            break;
        case TIME_OF_DAY_PERIOD_NIGHT:
            if (weather == WEATHER_SUNNY)
                Unpack(definition->palettes[1], time_palette_buffers[index]);
            else
                Unpack(gSummitBadWeatherNightPaletteLz, time_palette_buffers[index]);
            break;
        }
        break;
    case MAP_DATA_MOTHERS_HILL_SUMMIT_WINTER:
        if (events.new_year_sunrise_event_state == FESTIVAL_PHASE_INITIAL) {
            Unpack(gSummitNewYearSunrisePaletteLz, time_palette_buffers[index]);
            break;
        }
        switch (period) {
        case TIME_OF_DAY_PERIOD_MORNING:
        case TIME_OF_DAY_PERIOD_AFTERNOON:
        case TIME_OF_DAY_PERIOD_EVENING:
            if (weather == WEATHER_SUNNY)
                Unpack(definition->palettes[0], time_palette_buffers[index]);
            else
                Unpack(gSummitWinterBadWeatherDayPaletteLz, time_palette_buffers[index]);
            break;
        case TIME_OF_DAY_PERIOD_NIGHT:
            if (weather == WEATHER_SUNNY)
                Unpack(definition->palettes[1], time_palette_buffers[index]);
            else
                Unpack(gSummitWinterBadWeatherNightPaletteLz, time_palette_buffers[index]);
            break;
        }
        break;
    default:
        switch (period) {
        case TIME_OF_DAY_PERIOD_MORNING:
        case TIME_OF_DAY_PERIOD_AFTERNOON:
        case TIME_OF_DAY_PERIOD_EVENING:
            Unpack(definition->palettes[0], time_palette_buffers[index]);
            break;
        case TIME_OF_DAY_PERIOD_NIGHT:
            Unpack(definition->palettes[1], time_palette_buffers[index]);
            break;
        }
        break;
    }

    switch (map_data_id) {
    case MAP_DATA_FARM:
        if (period != TIME_OF_DAY_PERIOD_NIGHT)
            CopyHardwareDma3(gFarmDayPalette, time_palette_buffers[index] + 8,
                3 * sizeof(IndexedResourcePaletteBank));
        else
            CopyHardwareDma3(gFarmNightPalette, time_palette_buffers[index] + 8,
                3 * sizeof(IndexedResourcePaletteBank));
        switch (season) {
        case SEASON_SPRING:
            CopyHardwareDma3(gFarmSpringPalette, time_palette_buffers[index] + 11,
                4 * sizeof(IndexedResourcePaletteBank));
            break;
        case SEASON_SUMMER:
            CopyHardwareDma3(gFarmSummerPalette, time_palette_buffers[index] + 11,
                4 * sizeof(IndexedResourcePaletteBank));
            break;
        case SEASON_FALL:
            CopyHardwareDma3(gFarmFallPalette, time_palette_buffers[index] + 11,
                4 * sizeof(IndexedResourcePaletteBank));
            break;
        }
        if (period == TIME_OF_DAY_PERIOD_NIGHT) {
            // Resolve the destination slot before loading the bank and the blend weights.
            IndexedResourcePaletteBank ** buffers = time_palette_buffers;
            IndexedResourcePaletteBank ** destination = &buffers[index];
            Rgb5BlendWeights weights;
            weights.Set(10, 20);
            BlendFarmPalette(*destination, weights, 9, GameSceneWorldMap::TIME_PALETTE_BANK_COUNT);
        }
        break;
    case MAP_DATA_FARM_WINTER:
        CopyHardwareDma3(gFarmWinterPalette, time_palette_buffers[index] + 8,
            3 * sizeof(IndexedResourcePaletteBank));
        if (period == TIME_OF_DAY_PERIOD_NIGHT) {
            // Resolve the destination slot before loading the bank and the blend weights.
            IndexedResourcePaletteBank ** buffers = time_palette_buffers;
            IndexedResourcePaletteBank ** destination = &buffers[index];
            Rgb5BlendWeights weights;
            weights.Set(10, 20);
            BlendFarmPalette(*destination, weights, 8, GameSceneWorldMap::TIME_PALETTE_BANK_COUNT);
        }
        break;
    case MAP_DATA_FOREST:
        if (period != TIME_OF_DAY_PERIOD_NIGHT) {
            switch (season) {
            case SEASON_SPRING:
                CopyHardwareDma3(gForestSpringDayPalette, time_palette_buffers[index] + 6,
                    sizeof(IndexedResourcePaletteBank));
                break;
            case SEASON_FALL:
                CopyHardwareDma3(gForestFallDayPalette, time_palette_buffers[index] + 6,
                    sizeof(IndexedResourcePaletteBank));
                break;
            }
        } else {
            switch (season) {
            case SEASON_SPRING:
                CopyHardwareDma3(gForestSpringNightPalette, time_palette_buffers[index] + 6,
                    sizeof(IndexedResourcePaletteBank));
                break;
            case SEASON_FALL:
                CopyHardwareDma3(gForestFallNightPalette, time_palette_buffers[index] + 6,
                    sizeof(IndexedResourcePaletteBank));
                break;
            }
        }
        break;
    case MAP_DATA_ELLEN_HOUSE: {
        IndexedResourceGroupResult group;
        switch (season) {
        case SEASON_SPRING:
            group = ResolveIndexedResourceGroup(&archive, MAP_TILE_ARCHIVE_SPRING);
            CopyMapPalette(group, this, index, 11);
            break;
        case SEASON_SUMMER:
            group = ResolveIndexedResourceGroup(&archive, MAP_TILE_ARCHIVE_SUMMER);
            CopyMapPalette(group, this, index, 11);
            break;
        case SEASON_FALL:
            group = ResolveIndexedResourceGroup(&archive, MAP_TILE_ARCHIVE_FALL);
            CopyMapPalette(group, this, index, 11);
            break;
        }
        break;
    }
    // Each town season has a day entry followed by its night variant.
    case MAP_DATA_NORTH_SIDE_TOWN:
    case MAP_DATA_SOUTH_SIDE_TOWN: {
        IndexedResourceGroupResult group;
        switch (season) {
        case SEASON_SPRING: {
            u16 selection = MAP_TILE_ARCHIVE_SPRING + 1;
            if (period != TIME_OF_DAY_PERIOD_NIGHT)
                --selection;
            group = ResolveIndexedResourceGroup(&archive, selection);
            CopyMapPalette(group, this, index, 11);
            break;
        }
        case SEASON_SUMMER: {
            u16 selection = MAP_TILE_ARCHIVE_SUMMER + 1;
            if (period != TIME_OF_DAY_PERIOD_NIGHT)
                --selection;
            group = ResolveIndexedResourceGroup(&archive, selection);
            CopyMapPalette(group, this, index, 11);
            break;
        }
        case SEASON_FALL: {
            u16 selection = MAP_TILE_ARCHIVE_FALL + 1;
            if (period != TIME_OF_DAY_PERIOD_NIGHT)
                --selection;
            group = ResolveIndexedResourceGroup(&archive, selection);
            CopyMapPalette(group, this, index, 11);
            break;
        }
        }
        break;
    }
    case MAP_DATA_FARMHOUSE_UPGRADE_1:
    case MAP_DATA_FARMHOUSE_UPGRADE_2: {
        IndexedResourceGroupResult group;
        group = ResolveIndexedResourceGroup(&archive, MAP_TILE_ARCHIVE_KITCHEN_KNIFE);
        CopyMapPalette(group, this, index, 10);
        group = ResolveIndexedResourceGroup(&archive, MAP_TILE_ARCHIVE_KITCHEN_OVEN);
        CopyMapPalette(group, this, index, 11);
        group = ResolveIndexedResourceGroup(&archive, MAP_TILE_ARCHIVE_KITCHEN_MIXER);
        CopyMapPalette(group, this, index, 12);
        group = ResolveIndexedResourceGroup(&archive, MAP_TILE_ARCHIVE_KITCHEN_SEASONING_SET);
        CopyMapPalette(group, this, index, 13);
        break;
    }
    }

    if (map == MAP_ROSE_SQUARE) {
        if (events.new_years_eve_noodle_festival_event_state == FESTIVAL_PHASE_INITIAL)
            CopyTimedFestivalPalette(this, index, period, gRoseSquareNewYearsEveNoodlesVisual);
        if (events.harvest_festival_active == FESTIVAL_PHASE_INITIAL)
            CopyFestivalPalette(this, index, gRoseSquareHarvestFestivalVisual);
        if (events.cooking_festival_active == FESTIVAL_PHASE_INITIAL)
            CopyFestivalPalette(this, index, gRoseSquareCookingFestivalVisual);
        if (events.cooking_festival_completed == FESTIVAL_PHASE_INITIAL)
            CopyFestivalPalette(this, index, gRoseSquareCookingFestivalVisual);
        if (events.spring_festival_horse_race_festival_active == FESTIVAL_PHASE_INITIAL) {
            CopyFestivalPalette(this, index, gRoseSquareContestReceptionVisual);
            CopyFestivalPalette(this, index, gRoseSquareHorseRaceVisual);
        }
        if (events.chicken_festival_active == FESTIVAL_PHASE_INITIAL)
            CopyFestivalPalette(this, index, gRoseSquareChickenFestivalVisual);
        if (events.cow_festival_session_state == FESTIVAL_PHASE_INITIAL)
            CopyFestivalPalette(this, index, gRoseSquareContestReceptionVisual);
        if (events.fall_festival_horse_race_festival_active == FESTIVAL_PHASE_INITIAL) {
            CopyFestivalPalette(this, index, gRoseSquareContestReceptionVisual);
            CopyFestivalPalette(this, index, gRoseSquareHorseRaceVisual);
        }
        if (events.sheep_festival_active == FESTIVAL_PHASE_INITIAL)
            CopyFestivalPalette(this, index, gRoseSquareContestReceptionVisual);
        if (events.new_year_rice_cake_festival_event_state == FESTIVAL_PHASE_INITIAL) {
            CopyTimedFestivalPalette(this, index, period, gRoseSquareRiceCakeFestivalVisual);
            CopyTimedFestivalPalette(this, index, period, gRoseSquareCookingFestivalVisual);
        }
    }

    SavedMapTreeNode * it = GetFirstSavedMapTreeNode(&saved_tree);
    SavedMapTreeNode * end = GetSavedMapTreeEnd(&saved_tree);
    // Materialize the iterator comparison before branching.
    for (; (it != end) == true; it = static_cast<SavedMapTreeNode *>(NextRedBlackTreeNode(it))) {
        FieldItemKind kind = static_cast<FieldItemKind>(it->entry.key);
        SavedMapGraphicsSlot const & slot = it->entry.slot;
        u16 id = GetSavedMapFieldItemArchiveSelection(kind, period == TIME_OF_DAY_PERIOD_NIGHT);
        IndexedResourceGroupResult group = ResolveIndexedResourceGroup(&archive, id);
        CopyHardwareDma3(group.palettes.GetData(), time_palette_buffers[index] + slot.palette_index,
            group.palettes.GetByteCount());
    }
    ApplySavedWorldMapPaletteTint(this, period, index);
}

EC void ApplySavedWorldMapPaletteTint(GameSceneSavedMap * map, i32 period, u32 buffer_index)
{
    i32 season = GetCalendarEffectiveSeason(map->save->clock.calendar);
    u32 weather;
    MapId current_map = static_cast<MapId>(map->map);
    GameStateClock * clock = &map->save->clock;
    // An enum switch keeps agbcp from using ASCII costs for summit map IDs 0x2C-0x2F.
    switch (current_map) {
    case MAP_MOTHERS_HILL_SUMMIT_CLEAR:
    case MAP_MOTHERS_HILL_SUMMIT_RAIN:
        weather = WEATHER_SUNNY;
        break;
    case MAP_MOTHERS_HILL_SUMMIT_SNOW:
        weather = WEATHER_RAIN;
        break;
    case MAP_MOTHERS_HILL_SUMMIT_WINTER:
        weather = WEATHER_SNOW;
        break;
    default:
        weather = clock->weather_today;
        break;
    }

    u32 time_tint = GetMapData(map->map_data_id)->environment ^ 1;
    u32 season_tint = GetMapData(map->map_data_id)->environment ^ 1;
    bool bad_weather = false;
    if (GetMapData(map->map_data_id)->environment == MAP_ENVIRONMENT_OUTDOOR_RULES
        && weather - WEATHER_RAIN <= WEATHER_SNOW - WEATHER_RAIN)
        bad_weather = true;

    IndexedResourcePaletteBank fill;
    u32 index;
    IndexedResourcePaletteBank * bank;

// Scale the buffer index before forming the palette table address.
// Capture the weights after loading the bank, before filling the tint colors.
#define TINT_SAVED_MAP(tint_weight, map_weight, tint_color) \
    { \
        u32 offset = buffer_index * sizeof(*map->time_palette_buffers); \
        IndexedResourcePaletteBank ** buffers = map->time_palette_buffers; \
        IndexedResourcePaletteBank ** slot = reinterpret_cast<IndexedResourcePaletteBank **>( \
            reinterpret_cast<u8 *>(buffers) + offset); \
        Rgb5BlendWeights weights; \
        u32 second = (map_weight); \
        weights.Set(tint_weight, second); \
        IndexedResourcePaletteBank * start = *slot; \
        Rgb5BlendWeights const & active = weights; \
        u32 color = (tint_color); \
        std::fill(fill.colors, fill.colors + ARRAY_COUNT(fill.colors), color); \
        index = 0; \
        bank = start; \
        u32 limit; \
        do { \
            BlendRgb5PaletteBank(bank->colors, fill.colors, bank->colors, active); \
            ++bank; \
            ++index; \
            limit = GameSceneWorldMap::TIME_PALETTE_BANK_COUNT; \
        } while (index < limit); \
    }

    if (bad_weather) {
        TINT_SAVED_MAP(10, 20, RGB(14, 13, 12));
        return;
    }

    if (time_tint) {
        switch (period) {
        case TIME_OF_DAY_PERIOD_MORNING:
            // The morning green channel reuses the shifted map weight (21 + 1).
            TINT_SAVED_MAP(9, 21, (second << 5) + RGB(3, 1, 0));
            break;
        case TIME_OF_DAY_PERIOD_AFTERNOON:
            break;
        case TIME_OF_DAY_PERIOD_EVENING:
            TINT_SAVED_MAP(3, 27, RGB(31, 0, 0));
            break;
        }
    }

    // Keep the season test separate from the time-of-day test.
    if (season_tint) {
        switch (season) {
        case SEASON_SPRING:
            TINT_SAVED_MAP(4, 26, RGB(31, 30, 0));
            break;
        case SEASON_SUMMER:
            break;
        case SEASON_FALL:
            TINT_SAVED_MAP(4, 26, RGB(31, 12, 21));
            break;
        }
    }

#undef TINT_SAVED_MAP
}

EC void RefreshMineCellTiles(GameSceneWorldMap * map, u32 x, u32 y,
    u32 cell_type, u16 const * tilemap)
{
    u32 width = GetMapData(map->map_data_id)->width;
    if (tilemap != nullptr) {
        memcpy(map->tile_layers[2] + x + (y - 1) * width, tilemap, 4);
        memcpy(map->tile_layers[1] + x + y * width, tilemap + 2, 4);
        memcpy(map->tile_layers[1] + x + (y + 1) * width, tilemap + 4, 4);
        map->view_changed = true;
    }
    bool blocked = false;
    switch (cell_type) {
    case MINE_CELL_DOWN_LADDER:
        map->tile_attributes[x + y * width].fields.step_script_id =
            map->tile_attributes[x + 1 + y * width].fields.step_script_id =
            map->tile_attributes[x + (y + 1) * width].fields.step_script_id =
            map->tile_attributes[x + 1 + (y + 1) * width].fields.step_script_id =
                EventScript_1046_MineEvent_DescendFloorAndReportDepth;
        blocked = false;
        break;
    case MINE_CELL_UP_LADDER:
        map->tile_attributes[x + y * width].fields.step_script_id =
            map->tile_attributes[x + 1 + y * width].fields.step_script_id =
            map->tile_attributes[x + (y + 1) * width].fields.step_script_id =
            map->tile_attributes[x + 1 + (y + 1) * width].fields.step_script_id =
                EventScript_1047_MineEvent_ReturnToSurfaceChoice;
        blocked = false;
        break;
    case MINE_CELL_ROCK:
        blocked = true;
        break;
    case MINE_CELL_SOIL:
    case MINE_CELL_DUG_SOIL:
    default:
        break;
    }
    map->tile_attributes[x + y * width].fields.blocks_movement =
        map->tile_attributes[x + 1 + y * width].fields.blocks_movement =
        map->tile_attributes[x + (y + 1) * width].fields.blocks_movement =
        map->tile_attributes[x + 1 + (y + 1) * width].fields.blocks_movement = blocked;
}

EC void RefreshFieldPlotTiles(GameSceneWorldMap * map, u32 x, u32 y,
    FieldPlot const * plot, FieldPlotRenderData const * render_data)
{
    u32 width = GetMapData(map->map_data_id)->width;
    u16 const * ground = plot->GetGroundTiles();
    if (ground != nullptr) {
        memcpy(map->tile_layers[0] + x + y * width, ground, 4);
        memcpy(map->tile_layers[0] + x + (y + 1) * width, ground + 2, 4);
        map->view_changed = true;
    }
    if (render_data != nullptr) {
        memcpy(map->tile_layers[2] + x + (y - 1) * width, render_data->tiles[0], 4);
        memcpy(map->tile_layers[1] + x + y * width, render_data->tiles[1], 4);
        memcpy(map->tile_layers[1] + x + (y + 1) * width, render_data->tiles[2], 4);
        map->view_changed = true;
    }
    map->tile_attributes[x + y * width].fields.blocks_movement =
        map->tile_attributes[x + 1 + y * width].fields.blocks_movement =
        map->tile_attributes[x + (y + 1) * width].fields.blocks_movement =
        map->tile_attributes[x + 1 + (y + 1) * width].fields.blocks_movement = plot->IsTerrainBlocking();
    map->tile_attributes[x + y * width].fields.interaction_script_id =
        map->tile_attributes[x + 1 + y * width].fields.interaction_script_id =
        map->tile_attributes[x + (y + 1) * width].fields.interaction_script_id =
        map->tile_attributes[x + 1 + (y + 1) * width].fields.interaction_script_id = plot->GetInteractionScriptId();
}

EC void RefreshWorldDoorPatch(GameSceneSavedMap * map, u32 index)
{
    Season season = static_cast<Season>(GetCalendarEffectiveSeason(map->save->clock.calendar));
    FieldRenderPatchPlacement placement = SelectMapDoorPatch(
        map->save->map_patch_flags, index, season == SEASON_WINTER);
    ApplyMapTilePatch(map, *placement.patch, placement.x, placement.y);
    map->view_changed = true;
}

EC void ClearSupermarketRucksackDisplay(GameSceneWorldMap * map)
{
    ApplyMapTilePatch(map, gSupermarketEmptyItemDisplayPatch, PLACEMENT_SUPERMARKET_RUCKSACK);
    map->view_changed = true;
}

EC void ClearSupermarketBlueFeatherDisplay(GameSceneWorldMap * map)
{
    ApplyMapTilePatch(map, gSupermarketEmptyItemDisplayPatch, PLACEMENT_SUPERMARKET_BLUE_FEATHER);
    map->view_changed = true;
}

EC void QueueFarmhouseStockingTileRefresh(GameSceneSavedMap * map)
{
    if (map->map == MAP_FARMHOUSE)
        map->stocking_tile_refresh_pending = true;
}

bool ShouldDisplaySupermarketBlueFeather(GameSceneSavedMap const * map)
{
    GameStateSaveImage * const & image = map->save;
    NpcCollection const & npcs = image->npcs;
    if (npcs.IsMarried() || npcs.GetPartnerCharacterId() != 0)
        return false;
    ToolStack const & held = image->farmer.held_tool;
    bool owns_feather = (!held.IsEmpty() && held.GetTool().GetId() == ITEM_TOOL_BLUE_FEATHER)
        || image->farmer.rucksack.GetFirstSlotWithTool(ITEM_TOOL_BLUE_FEATHER) != u32(-1)
        || image->farm.farm_house.tool_chest.GetFirstSlotWith(ITEM_TOOL_BLUE_FEATHER) != u32(-1);
    if (owns_feather)
        return false;
    u32 candidates[8];
    memcpy(candidates, gMarriageCandidateCharacterIds, sizeof(candidates));
    for (u32 index = 0; index < ARRAY_COUNT(candidates); ++index) {
        MarriageCandidate const * candidate = npcs.GetMarriageCandidate(candidates[index]);
        if (candidate && candidate->GetLove() >= LOVE_HEART_ORANGE_MIN
            && candidate->GetRivalEventCount() <= RIVAL_ROMANCE_EVENT_3)
            return true;
    }
    return false;
}

EC u16 const gForestBranchesTilemap[];
EC u16 const gForestStumpTilemap[];
EC u16 const gForestWinterBranchesTilemap[];
EC u16 const gForestWinterStumpTilemap[];
EC u16 const gMothersHillMiddleBranchesTilemap[];
EC u16 const gMothersHillMiddleHugeStoneTilemap[];
EC u16 const gMothersHillMiddleLargeStoneTilemap[];
EC u16 const gMothersHillMiddleStumpTilemap[];
EC u16 const gMothersHillMiddleWinterBranchesTilemap[];
EC u16 const gMothersHillMiddleWinterHugeStoneTilemap[];
EC u16 const gMothersHillMiddleWinterLargeStoneTilemap[];
EC u16 const gMothersHillMiddleWinterStumpTilemap[];

EC void ApplySavedMapFieldItemGraphics(GameSceneSavedMap * map, FieldItemInstance const * item)
{
    if (item->map != map->map)
        return;

    SavedMapGraphicsSlot slot;
    bool fixed_tiles = false;
    u16 const * tiles = nullptr;
    u32 width = 0;
    u32 height = 0;
    i32 interaction = EventScript_None;
    switch (item->kind) {
    case FIELD_ITEM_BAMBOO_SHOOT:
    case FIELD_ITEM_WILD_GRAPES:
    case FIELD_ITEM_MUSHROOM:
    case FIELD_ITEM_POISONOUS_MUSHROOM:
    case FIELD_ITEM_TRUFFLE:
    case FIELD_ITEM_BLUE_GRASS:
    case FIELD_ITEM_GREEN_GRASS:
    case FIELD_ITEM_RED_GRASS:
    case FIELD_ITEM_YELLOW_GRASS:
    case FIELD_ITEM_ORANGE_GRASS:
    case FIELD_ITEM_PURPLE_GRASS:
    case FIELD_ITEM_INDIGO_GRASS:
    case FIELD_ITEM_WHITE_GRASS:
    case FIELD_ITEM_APPLE:
    case FIELD_ITEM_MOON_DROP:
    case FIELD_ITEM_PINK_CAT:
    case FIELD_ITEM_MAGIC_BLUE:
    case FIELD_ITEM_TOY:
        slot = GetOrAllocateSavedMapGraphicsSlot(&map->saved_tree, static_cast<FieldItemKind>(item->kind));
        break;
    case FIELD_ITEM_LARGE_STONE:
        fixed_tiles = true;
        switch (static_cast<i32>(map->map_data_id)) {
        case MAP_DATA_MOTHERS_HILL_MIDDLE: tiles = gMothersHillMiddleLargeStoneTilemap; break;
        case MAP_DATA_MOTHERS_HILL_MIDDLE_WINTER: tiles = gMothersHillMiddleWinterLargeStoneTilemap; break;
        default: return;
        }
        width = 4;
        height = 4;
        interaction = EventScript_1039_LocationInteraction_InspectUnbreakableStone;
        break;
    case FIELD_ITEM_BRANCHES:
        fixed_tiles = true;
        switch (static_cast<i32>(map->map_data_id)) {
        case MAP_DATA_MOTHERS_HILL_MIDDLE: tiles = gMothersHillMiddleBranchesTilemap; break;
        case MAP_DATA_MOTHERS_HILL_MIDDLE_WINTER: tiles = gMothersHillMiddleWinterBranchesTilemap; break;
        case MAP_DATA_FOREST: tiles = gForestBranchesTilemap; break;
        case MAP_DATA_FOREST_WINTER: tiles = gForestWinterBranchesTilemap; break;
        default: return;
        }
        width = 2;
        height = 2;
        break;
    case FIELD_ITEM_STUMP:
        fixed_tiles = true;
        switch (static_cast<i32>(map->map_data_id)) {
        case MAP_DATA_MOTHERS_HILL_MIDDLE: tiles = gMothersHillMiddleStumpTilemap; break;
        case MAP_DATA_MOTHERS_HILL_MIDDLE_WINTER: tiles = gMothersHillMiddleWinterStumpTilemap; break;
        case MAP_DATA_FOREST: tiles = gForestStumpTilemap; break;
        case MAP_DATA_FOREST_WINTER: tiles = gForestWinterStumpTilemap; break;
        default: return;
        }
        width = 4;
        height = 4;
        interaction = EventScript_1040_LocationInteraction_InspectUncuttableStump;
        break;
    case FIELD_ITEM_HUGE_STONE:
        fixed_tiles = true;
        switch (static_cast<i32>(map->map_data_id)) {
        case MAP_DATA_MOTHERS_HILL_MIDDLE: tiles = gMothersHillMiddleHugeStoneTilemap; break;
        case MAP_DATA_MOTHERS_HILL_MIDDLE_WINTER: tiles = gMothersHillMiddleWinterHugeStoneTilemap; break;
        default: return;
        }
        width = 6;
        height = 4;
        interaction = EventScript_1037_LocationInteraction_InspectHugeStoneUnbreakableWithLevel5Hammer;
        break;
    }

    u32 map_width = GetMapData(map->map_data_id)->width;
    Vec2 position(item->x / 8, item->y / 8);
    // Both the tilemap and the generated item tiles replace complete screen entries.
    if (fixed_tiles) {
        if (tiles) {
            for (u32 y = 0; y < height; ++y) {
                u32 x = 0;
                if (x < width) {
                    u32 const row_index = y * width;
                    do {
                        u32 index = position.x + x + (position.y + y) * map_width;
                        u16 & destination = reinterpret_cast<u16 &>(map->tile_layers[1][index]);
                        destination = (tiles + x)[row_index];
                        map->tile_attributes[index].fields.blocks_movement = true;
                        map->tile_attributes[index].fields.interaction_script_id = interaction;
                    } while (++x < width);
                }
            }
        }
    } else {
        for (u32 y = 0; y < 2; ++y) {
            for (u32 x = 0; x < 2; ++x) {
                u32 index = position.x + x + (position.y + y) * map_width;
                u16 & destination = reinterpret_cast<u16 &>(map->tile_layers[1][index]);
                destination = (slot.tile_index + x + y * 2)
                    | ((slot.palette_index + 1) << 12);
                map->tile_attributes[index].fields.blocks_movement = true;
                map->tile_attributes[index].fields.interaction_script_id = interaction;
            }
        }
    }
    map->view_changed = true;
}

EC void RebuildSavedMapFieldItemGraphics(GameSceneSavedMap * map)
{
    i32 season = GetCalendarEffectiveSeason(map->save->clock.calendar);
    switch (map->map_data_id) {
    case MAP_DATA_MOTHERS_HILL_MIDDLE:
        ResetSavedMapTree(&map->saved_tree, 0x3C8, 9);
        break;
    case MAP_DATA_MOTHERS_HILL_MIDDLE_WINTER:
        ResetSavedMapTree(&map->saved_tree, 0x3E4, 9);
        break;
    case MAP_DATA_MINERAL_BEACH:
        ResetSavedMapTree(&map->saved_tree, 0x2C0, 9);
        break;
    case MAP_DATA_NORTH_SIDE_TOWN:
        ResetSavedMapTree(&map->saved_tree, 0x3E6, 12);
        break;
    case MAP_DATA_BEHIND_CHURCH:
    case MAP_DATA_FOREST:
        ResetSavedMapTree(&map->saved_tree, 0x3E0, 9);
        break;
    case MAP_DATA_BEHIND_CHURCH_WINTER:
    case MAP_DATA_FOREST_WINTER:
        ResetSavedMapTree(&map->saved_tree, 0x2B4, 9);
        break;
    case MAP_DATA_FARM:
        ResetSavedMapTree(&map->saved_tree, 0, 0);
        if (season == SEASON_FALL)
            break;
        return;
    default:
        ResetSavedMapTree(&map->saved_tree, 0, 0);
        return;
    }

    FieldItemState const & items = map->save->field_items;
    u32 first = gFieldRenderSeasonalRecordRanges[season].first_record_index;
    u32 end = gFieldRenderSeasonalRecordRanges[season].past_last_record_index;
    for (u32 index = first; index < end; ++index) {
        if (items.IsAvailable(index, season)) {
            FieldItemInstance item = items.GetRecord(index);
            ApplySavedMapFieldItemGraphics(map, &item);
        }
    }
    for (u32 index = FIELD_ITEM_RECORD_SHARED_BEGIN; index < FIELD_ITEM_RECORD_SHARED_END; ++index) {
        if (items.IsAvailable(index, season)) {
            FieldItemInstance item = items.GetRecord(index);
            ApplySavedMapFieldItemGraphics(map, &item);
        }
    }
}

EC void ResetSavedMapTree(SavedMapTree * tree, u32 first_tile_index, u32 first_palette_index)
{
    tree->next_tile_index = first_tile_index;
    tree->next_palette_index = first_palette_index;
    SavedMapTreeState * state = &tree->state;
    if (state->node_count != 0) {
        EraseSavedMapTreeNodes(state, static_cast<SavedMapTreeNode *>(state->header->parent));
        state->header->left = state->header;
        state->header->parent = nullptr;
        state->header->right = state->header;
        state->node_count = 0;
    }
}

// Fall farm graphics already provide the apple tiles and palette.
#define FARM_FALL_APPLE_FIRST_TILE          0x03E6
#define FARM_FALL_APPLE_PALETTE_ROW         11
#define SAVED_MAP_FIELD_ITEM_TILE_COUNT     4

static inline SavedMapTreeIterator FindSavedMapSlot(SavedMapTreeState const & state,
    FieldItemKind const & kind)
{
    SavedMapTreeNode * candidate = static_cast<SavedMapTreeNode *>(state.header);
    SavedMapTreeNode * current = static_cast<SavedMapTreeNode *>(candidate->parent);
    while (current != nullptr) {
        bool const below = (current->entry.key < kind);
        if (!below) {
            candidate = current;
            current = static_cast<SavedMapTreeNode *>(candidate->left);
        } else {
            current = static_cast<SavedMapTreeNode *>(current->right);
        }
    }
    bool missing;
    if (candidate == state.header)
        missing = true;
    else
        missing = (kind < candidate->entry.key);
    if (missing)
        candidate = static_cast<SavedMapTreeNode *>(state.header);
    return SavedMapTreeIterator(candidate);
}

// Keep the tree argument in r1 before forming the stored entry address in r2.
static inline SavedMapTreeInsertResult InsertReadySavedMapEntry(
    SavedMapTreeState * state, SavedMapTreeStoredEntry const & entry)
{
    return InsertSavedMapTreeEntry(state, entry);
}

extern "C" SavedMapGraphicsSlot GetOrAllocateSavedMapGraphicsSlot(SavedMapTree * tree, FieldItemKind kind)
{
    if (kind == FIELD_ITEM_APPLE)
        return SavedMapGraphicsSlot(FARM_FALL_APPLE_FIRST_TILE, FARM_FALL_APPLE_PALETTE_ROW);

    SavedMapTreeIterator found = FindSavedMapSlot(tree->state, kind);
    SavedMapTreeState * state = &tree->state;
    SavedMapTreeIterator end(static_cast<SavedMapTreeNode *>(state->header));
    if (found == end) {
        SavedMapTreeInsertResult result =
            InsertReadySavedMapEntry(state, SavedMapTreeEntry(kind,
                SavedMapGraphicsSlot(tree->next_tile_index, tree->next_palette_index)));
        found = result.iterator;
        tree->next_tile_index += SAVED_MAP_FIELD_ITEM_TILE_COUNT;
        ++tree->next_palette_index;
    }
    return found.node->entry.slot;
}


extern "C" SavedMapTreeNode * GetFirstSavedMapTreeNode(SavedMapTree * tree)
{
    SavedMapTreeIterator position(static_cast<SavedMapTreeNode *>(tree->state.header->left));
    return position.node;
}

extern "C" SavedMapTreeNode * GetSavedMapTreeEnd(SavedMapTree * tree)
{
    SavedMapTreeIterator position(static_cast<SavedMapTreeNode *>(tree->state.header));
    return position.node;
}


#include "data/maps/farm/farmhouse_style_palettes.inc"
