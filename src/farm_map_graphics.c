#include "hardware_sprite_buffer.hh"
#include "player_outfit_palettes.h"
#include "resource_archive_records.h"
#include "graphics/others/farm_map_styles.h"

#include "graphics/archives/navigation_arrow/navigation_arrow.c"

const u8 gFarmMapBg3TilemapLz[] = INCBIN_U8("graphics/others/farm_status_secondary_tilemaps/secondary_00.map.lz");

const u8 gFarmMapBg2TilemapLz[] = INCBIN_U8("graphics/others/farm_status_secondary_tilemaps/secondary_01.map.lz");

const u8 gFarmMapBg1TilemapLz[] = INCBIN_U8("graphics/others/farm_status_secondary_tilemaps/secondary_02.map.lz");

const u8 gFarmMapBackgroundTilesLz[] = INCBIN_U8("graphics/others/farm_status/base_tiles.4bpp.lz");

const u16 gFarmMapBackgroundPalette[] = INCBIN_U16("graphics/others/farm_status/base_palettes.gbapal");

const struct FarmMapDoghouseStyleTiles gFarmMapDoghouseStyleTiles = {
    .header = {
        .tiles_per_frame = INCBIN_SIZE("graphics/others/farm_status_exterior_styles_doghouse/doghouse_style_00.4bpp") / 32,
        .frame_count = sizeof(gFarmMapDoghouseStyleTiles.tiles)
            / INCBIN_SIZE("graphics/others/farm_status_exterior_styles_doghouse/doghouse_style_00.4bpp"),
    },
    .tiles = INCBIN_U8(FARM_MAP_DOGHOUSE_STYLE_TILES_FRAME_FILES),
};

const u16 gFarmMapCoopLevel1PrimaryTilemap[] = INCBIN_U16("graphics/others/farm_status_tilemaps/coop_level_1_primary.map");

const u16 gFarmMapCoopLevel0PrimaryTilemap[] = INCBIN_U16("graphics/others/farm_status_tilemaps/coop_level_0_primary.map");

const struct FarmMapMailboxStyleTiles gFarmMapMailboxStyleTiles = {
    .header = {
        .tiles_per_frame = INCBIN_SIZE("graphics/others/farm_status_exterior_styles_mailbox/mailbox_style_00.4bpp") / 32,
        .frame_count = sizeof(gFarmMapMailboxStyleTiles.tiles)
            / INCBIN_SIZE("graphics/others/farm_status_exterior_styles_mailbox/mailbox_style_00.4bpp"),
    },
    .tiles = INCBIN_U8(FARM_MAP_MAILBOX_STYLE_TILES_FRAME_FILES),
};

const u16 gFarmMapHouseLevel2PrimaryTilemap[] = INCBIN_U16("graphics/others/farm_status_tilemaps/farm_house_level_2_primary.map");

const u16 gFarmMapHouseLevel1PrimaryTilemap[] = INCBIN_U16("graphics/others/farm_status_tilemaps/farm_house_level_1_primary.map");

const u16 gFarmMapHouseLevel0PrimaryTilemap[] = INCBIN_U16("graphics/others/farm_status_tilemaps/farm_house_level_0_primary.map");

const struct FarmMapWindowStyleTiles gFarmMapWindowStyleTiles = {
    .header = {
        .tiles_per_frame = INCBIN_SIZE("graphics/others/farm_status_exterior_styles_window/window_style_00.4bpp") / 32,
        .frame_count = sizeof(gFarmMapWindowStyleTiles.tiles)
            / INCBIN_SIZE("graphics/others/farm_status_exterior_styles_window/window_style_00.4bpp"),
    },
    .tiles = INCBIN_U8(FARM_MAP_WINDOW_STYLE_TILES_FRAME_FILES),
};

const u16 gFarmMapBarnLevel1PrimaryTilemap[] = INCBIN_U16("graphics/others/farm_status_tilemaps/barn_level_1_primary.map");

const u16 gFarmMapBarnLevel0PrimaryTilemap[] ALIGN(4) = INCBIN_U16("graphics/others/farm_status_tilemaps/barn_level_0_primary.map");

const u8 gFarmMapWinterBg3TilemapLz[] = INCBIN_U8("graphics/others/farm_status_secondary_tilemaps/secondary_03.map.lz");

const u8 gFarmMapWinterBg2TilemapLz[] = INCBIN_U8("graphics/others/farm_status_secondary_tilemaps/secondary_04.map.lz");

const u8 gFarmMapWinterBg1TilemapLz[] = INCBIN_U8("graphics/others/farm_status_secondary_tilemaps/secondary_05.map.lz");

const u8 gFarmMapWinterBackgroundTilesLz[] = INCBIN_U8("graphics/others/farm_status_winter/farm_map_winter_tiles.4bpp.lz");

const u16 gFarmMapWinterBackgroundPalette[] = INCBIN_U16("graphics/others/farm_status_winter/background.gbapal");

#define FARM_MAP_WINTER_DOGHOUSE_STYLE_TILES_FRAME_FILES \
    "graphics/others/farm_status_winter_exterior_styles_doghouse/doghouse_style_00.4bpp", \
    "graphics/others/farm_status_winter_exterior_styles_doghouse/doghouse_style_01.4bpp", \
    "graphics/others/farm_status_winter_exterior_styles_doghouse/doghouse_style_02.4bpp"
const struct FarmMapDoghouseStyleTiles gFarmMapWinterDoghouseStyleTiles = {
    .header = {
        .tiles_per_frame = INCBIN_SIZE("graphics/others/farm_status_winter_exterior_styles_doghouse/doghouse_style_00.4bpp") / 32,
        .frame_count = INCBIN_SIZE(FARM_MAP_WINTER_DOGHOUSE_STYLE_TILES_FRAME_FILES)
            / INCBIN_SIZE("graphics/others/farm_status_winter_exterior_styles_doghouse/doghouse_style_00.4bpp"),
    },
    .tiles = INCBIN_U8(FARM_MAP_WINTER_DOGHOUSE_STYLE_TILES_FRAME_FILES),
};
#undef FARM_MAP_WINTER_DOGHOUSE_STYLE_TILES_FRAME_FILES

const u16 gFarmMapCoopLevel1AlternateTilemap[] = INCBIN_U16("graphics/others/farm_status_tilemaps/coop_level_1_alternate.map");

const u16 gFarmMapCoopLevel0AlternateTilemap[] = INCBIN_U16("graphics/others/farm_status_tilemaps/coop_level_0_alternate.map");

#define FARM_MAP_WINTER_MAILBOX_STYLE_TILES_FRAME_FILES \
    "graphics/others/farm_status_winter_exterior_styles_mailbox/mailbox_style_00.4bpp", \
    "graphics/others/farm_status_winter_exterior_styles_mailbox/mailbox_style_01.4bpp", \
    "graphics/others/farm_status_winter_exterior_styles_mailbox/mailbox_style_02.4bpp"
const struct FarmMapMailboxStyleTiles gFarmMapWinterMailboxStyleTiles = {
    .header = {
        .tiles_per_frame = INCBIN_SIZE("graphics/others/farm_status_winter_exterior_styles_mailbox/mailbox_style_00.4bpp") / 32,
        .frame_count = INCBIN_SIZE(FARM_MAP_WINTER_MAILBOX_STYLE_TILES_FRAME_FILES)
            / INCBIN_SIZE("graphics/others/farm_status_winter_exterior_styles_mailbox/mailbox_style_00.4bpp"),
    },
    .tiles = INCBIN_U8(FARM_MAP_WINTER_MAILBOX_STYLE_TILES_FRAME_FILES),
};
#undef FARM_MAP_WINTER_MAILBOX_STYLE_TILES_FRAME_FILES

const u16 gFarmMapHouseLevel2AlternateTilemap[] = INCBIN_U16("graphics/others/farm_status_tilemaps/farm_house_level_2_alternate.map");

const u16 gFarmMapHouseLevel1AlternateTilemap[] = INCBIN_U16("graphics/others/farm_status_tilemaps/farm_house_level_1_alternate.map");

const u16 gFarmMapHouseLevel0AlternateTilemap[] = INCBIN_U16("graphics/others/farm_status_tilemaps/farm_house_level_0_alternate.map");

#define FARM_MAP_WINTER_WINDOW_STYLE_TILES_FRAME_FILES \
    "graphics/others/farm_status_winter_exterior_styles_window/window_style_00.4bpp", \
    "graphics/others/farm_status_winter_exterior_styles_window/window_style_01.4bpp", \
    "graphics/others/farm_status_winter_exterior_styles_window/window_style_02.4bpp"
const struct FarmMapWindowStyleTiles gFarmMapWinterWindowStyleTiles = {
    .header = {
        .tiles_per_frame = INCBIN_SIZE("graphics/others/farm_status_winter_exterior_styles_window/window_style_00.4bpp") / 32,
        .frame_count = INCBIN_SIZE(FARM_MAP_WINTER_WINDOW_STYLE_TILES_FRAME_FILES)
            / INCBIN_SIZE("graphics/others/farm_status_winter_exterior_styles_window/window_style_00.4bpp"),
    },
    .tiles = INCBIN_U8(FARM_MAP_WINTER_WINDOW_STYLE_TILES_FRAME_FILES),
};
#undef FARM_MAP_WINTER_WINDOW_STYLE_TILES_FRAME_FILES

const u16 gFarmMapBarnLevel1AlternateTilemap[] = INCBIN_U16("graphics/others/farm_status_tilemaps/barn_level_1_alternate.map");

const u16 gFarmMapBarnLevel0AlternateTilemap[] ALIGN(4) = INCBIN_U16("graphics/others/farm_status_tilemaps/barn_level_0_alternate.map");

#include "graphics/archives/dialogue_portraits/dialogue_portraits.c"

#if defined(REGION_US)
const u16 gPlayerOutfitPinkPalette[] =
    INCBIN_U16("graphics/archives/actors/player_outfit_pink.gbapal");

const u16 gPlayerOutfitPinkFatiguePalette[] =
    INCBIN_U16("graphics/archives/actors/player_outfit_pink_fatigue.gbapal");

const u16 gPlayerOutfitGreenPalette[] =
    INCBIN_U16("graphics/archives/actors/player_outfit_green.gbapal");

const u16 gPlayerOutfitGreenFatiguePalette[] =
    INCBIN_U16("graphics/archives/actors/player_outfit_green_fatigue.gbapal");

const u16 gPlayerOutfitOrangePalette[] =
    INCBIN_U16("graphics/archives/actors/player_outfit_orange.gbapal");

const u16 gPlayerOutfitOrangeFatiguePalette[] =
    INCBIN_U16("graphics/archives/actors/player_outfit_orange_fatigue.gbapal");

const u16 gPlayerOutfitWhitePalette[] =
    INCBIN_U16("graphics/archives/actors/player_outfit_white.gbapal");

const u16 gPlayerOutfitWhiteFatiguePalette[] =
    INCBIN_U16("graphics/archives/actors/player_outfit_white_fatigue.gbapal");

const u16 gPlayerOutfitRedPalette[] =
    INCBIN_U16("graphics/archives/actors/player_outfit_red.gbapal");

const u16 gPlayerOutfitRedFatiguePalette[] =
    INCBIN_U16("graphics/archives/actors/player_outfit_red_fatigue.gbapal");

const u16 gPlayerOutfitBluePalette[] =
    INCBIN_U16("graphics/archives/actors/player_outfit_blue.gbapal");
#endif

const u16 gPortraitArchivePaletteTrailer[] =
    INCBIN_U16("graphics/archives/dialogue_portraits/palette_trailer.gbapal");

#include "graphics/archives/actors/actors.c"

#include "graphics/archives/town_map_sprites/town_map_sprites.c"

#include "graphics/archives/object_icons/object_icons.c"
