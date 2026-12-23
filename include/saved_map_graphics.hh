#ifndef SAVED_MAP_GRAPHICS_HH
#define SAVED_MAP_GRAPHICS_HH

#include "prelude.h"
#include "constants/calendar.h"
#include "field_item_records.h"

struct GameSceneSavedMap;
struct GameSceneWorldMap;

// agbcp pads an ordinary two-u8 aggregate. The ROM stores each range in two
// bytes, so keep the necessary layout constraint directly at the type.
struct __attribute__((packed)) FieldRenderSeasonalRecordRange
{
    u8 first_record_index;
    u8 past_last_record_index;
};

extern FieldRenderSeasonalRecordRange const gFieldRenderSeasonalRecordRanges[NUM_SEASONS];
extern u16 const gSavedMapFieldItemArchiveSelections[FIELD_ITEM_TOY + 1][2];

enum SavedMapTileIndex {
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

enum SavedMapArchiveGroup {
    MAP_TILE_ARCHIVE_KITCHEN_WHISK = 0x1E3,
    MAP_TILE_ARCHIVE_KITCHEN_KNIFE = 0x10C,
    MAP_TILE_ARCHIVE_KITCHEN_POT = 0x15E,
    MAP_TILE_ARCHIVE_KITCHEN_FRYING_PAN = 0x0CF,
    MAP_TILE_ARCHIVE_KITCHEN_OVEN = 0x14B,
    MAP_TILE_ARCHIVE_KITCHEN_ROLLING_PIN = 0x13D,
    MAP_TILE_ARCHIVE_KITCHEN_MIXER = 0x040,
    MAP_TILE_ARCHIVE_KITCHEN_SEASONING_SET = 0x19A,
    MAP_TILE_ARCHIVE_SPRING_DAY = 0x133,
    MAP_TILE_ARCHIVE_SPRING_NIGHT = MAP_TILE_ARCHIVE_SPRING_DAY + 1,
    MAP_TILE_ARCHIVE_SUMMER_DAY = 0x155,
    MAP_TILE_ARCHIVE_SUMMER_NIGHT = MAP_TILE_ARCHIVE_SUMMER_DAY + 1,
    MAP_TILE_ARCHIVE_FALL_DAY = 0x114,
    MAP_TILE_ARCHIVE_FALL_NIGHT = MAP_TILE_ARCHIVE_FALL_DAY + 1,
};

enum {
    SOUTH_TOWN_SUMMER_TILE_COPY_COUNT = 4,
    TOWN_SEASONAL_PALETTE_BANK = 11,
    ELLEN_HOUSE_SEASONAL_PALETTE_BANK = 11,
    FARMHOUSE_KITCHEN_KNIFE_PALETTE_BANK = 10,
    FARMHOUSE_KITCHEN_OVEN_PALETTE_BANK = 11,
    FARMHOUSE_KITCHEN_MIXER_PALETTE_BANK = 12,
    FARMHOUSE_KITCHEN_SEASONING_SET_PALETTE_BANK = 13,
};

// The autumn farm already includes the apple tiles and palette.
enum {
    FARM_FALL_APPLE_FIRST_TILE = 0x3E6,
    FARM_FALL_APPLE_PALETTE_BANK = 11,
    SAVED_MAP_FIELD_ITEM_TILE_COUNT = 4,
};

// Both the farm and the tutorial crop field load these BG tile ranges.
enum {
    FARM_FIELD_BASE_TILE = 766,
    FARM_FIELD_DETAIL_TILE = 881,
    FARM_FIELD_BASE_TILE_COUNT = 115,
    FARM_FIELD_DETAIL_TILE_COUNT = 143,
};

EXTERN_C
extern u8 const gFarmNonWinterFieldBaseTiles[];
extern u8 const gFarmSpringFieldDetailTiles[];
extern u16 const gFarmDayPalette[];
extern u16 const gFarmSpringPalette[];

u16 GetSavedMapFieldItemArchiveSelection(FieldItemKind kind, u8 use_night_palette);
void CopyFarmMapTileAttributes(GameSceneWorldMap * map, u32 destination);
u8 GetWorldMapEnvironment(GameSceneWorldMap * map);
EXTERN_C_END

#endif // SAVED_MAP_GRAPHICS_HH
