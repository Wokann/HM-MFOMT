#ifndef GRAPHICS_MAP_TILE_PATCH_FRAMES_H
#define GRAPHICS_MAP_TILE_PATCH_FRAMES_H

#include "map_tile_patch_frame_header.h"

// Each frame stream owns its full tile array after the header.
#define DECLARE_TILE_PATCH_FRAMES(asset, files) \
    extern const struct asset##Record { \
        struct MapTilePatchFrameHeader header; \
        u8 tiles[INCBIN_SIZE(files)]; \
    } asset

#define MOTHERS_HILL_HOT_SPRING_ANIMATION_FRAMES_FRAME_FILES \
    "graphics/maps/animations/mothers_hill_middle/hot_spring_animation_frame_00.4bpp", \
    "graphics/maps/animations/mothers_hill_middle/hot_spring_animation_frames_01_onward.4bpp"
DECLARE_TILE_PATCH_FRAMES(gMothersHillHotSpringAnimationFrames, MOTHERS_HILL_HOT_SPRING_ANIMATION_FRAMES_FRAME_FILES);

#define MOTHERS_HILL_WATER_SURFACE_ANIMATION_FRAMES_FRAME_FILES \
    "graphics/maps/animations/mothers_hill_middle/water_surface_animation_frame_00.4bpp", \
    "graphics/maps/animations/mothers_hill_middle/water_surface_animation_frames_01_onward.4bpp"
DECLARE_TILE_PATCH_FRAMES(gMothersHillWaterSurfaceAnimationFrames, MOTHERS_HILL_WATER_SURFACE_ANIMATION_FRAMES_FRAME_FILES);

#define MOTHERS_HILL_WATERFALL_ANIMATION_FRAMES_FRAME_FILES \
    "graphics/maps/animations/mothers_hill_middle/waterfall_animation_frame_00.4bpp", \
    "graphics/maps/animations/mothers_hill_middle/waterfall_animation_frames_01_onward.4bpp"
DECLARE_TILE_PATCH_FRAMES(gMothersHillWaterfallAnimationFrames, MOTHERS_HILL_WATERFALL_ANIMATION_FRAMES_FRAME_FILES);

#define MOTHERS_HILL_HOT_SPRING_WINTER_ANIMATION_FRAMES_FRAME_FILES \
    "graphics/maps/animations/mothers_hill_middle_winter/hot_spring_animation_frame_00.4bpp", \
    "graphics/maps/animations/mothers_hill_middle_winter/hot_spring_animation_frames_01_onward.4bpp"
DECLARE_TILE_PATCH_FRAMES(gMothersHillHotSpringWinterAnimationFrames, MOTHERS_HILL_HOT_SPRING_WINTER_ANIMATION_FRAMES_FRAME_FILES);

#define MOTHERS_HILL_WATER_SURFACE_WINTER_ANIMATION_FRAMES_FRAME_FILES \
    "graphics/maps/animations/mothers_hill_middle_winter/water_surface_animation_frame_00.4bpp", \
    "graphics/maps/animations/mothers_hill_middle_winter/water_surface_animation_frames_01_onward.4bpp"
DECLARE_TILE_PATCH_FRAMES(gMothersHillWaterSurfaceWinterAnimationFrames, MOTHERS_HILL_WATER_SURFACE_WINTER_ANIMATION_FRAMES_FRAME_FILES);

#define MOTHERS_HILL_WATERFALL_WINTER_ANIMATION_FRAMES_FRAME_FILES \
    "graphics/maps/animations/mothers_hill_middle_winter/waterfall_animation_frame_00.4bpp", \
    "graphics/maps/animations/mothers_hill_middle_winter/waterfall_animation_frames_01_onward.4bpp"
DECLARE_TILE_PATCH_FRAMES(gMothersHillWaterfallWinterAnimationFrames, MOTHERS_HILL_WATERFALL_WINTER_ANIMATION_FRAMES_FRAME_FILES);

#define MINERAL_BEACH_SURF_ANIMATION_FRAMES_FRAME_FILES \
    "graphics/maps/animations/mineral_beach/surf_animation_frame_00.4bpp", \
    "graphics/maps/animations/mineral_beach/surf_animation_frames_01_onward.4bpp"
DECLARE_TILE_PATCH_FRAMES(gMineralBeachSurfAnimationFrames, MINERAL_BEACH_SURF_ANIMATION_FRAMES_FRAME_FILES);

#define MINERAL_BEACH_SURF_WINTER_ANIMATION_FRAMES_FRAME_FILES \
    "graphics/maps/animations/mineral_beach_winter/surf_animation_frame_00.4bpp", \
    "graphics/maps/animations/mineral_beach_winter/surf_animation_frames_01_onward.4bpp"
DECLARE_TILE_PATCH_FRAMES(gMineralBeachSurfWinterAnimationFrames, MINERAL_BEACH_SURF_WINTER_ANIMATION_FRAMES_FRAME_FILES);

#define INDOOR_SHIPMENT_BOX_DEPOSIT_FRAMES_FRAME_FILES \
    "graphics/maps/animations/farmhouse/indoor_shipment_box_deposit_frame_00.4bpp", \
    "graphics/maps/animations/farmhouse/indoor_shipment_box_deposit_frames_01_onward.4bpp"
DECLARE_TILE_PATCH_FRAMES(gIndoorShipmentBoxDepositFrames, INDOOR_SHIPMENT_BOX_DEPOSIT_FRAMES_FRAME_FILES);

#define CHURCH_SIDE_WALL_ANIMATION_FRAMES_FRAME_FILES \
    "graphics/maps/animations/church/church_side_wall_animation_frame_00.4bpp", \
    "graphics/maps/animations/church/church_side_wall_animation_frames_01_onward.4bpp"
DECLARE_TILE_PATCH_FRAMES(gChurchSideWallAnimationFrames, CHURCH_SIDE_WALL_ANIMATION_FRAMES_FRAME_FILES);

#define UNK_FARM_HOUSE_TILE_PATCH_RESOURCE_002_FRAME_FILES \
    "graphics/maps/animations/farm/doghouse_style_frame_00.4bpp", \
    "graphics/maps/animations/farm/doghouse_style_frames_01_onward.4bpp"
DECLARE_TILE_PATCH_FRAMES(gFarmDoghouseStyleFrames, UNK_FARM_HOUSE_TILE_PATCH_RESOURCE_002_FRAME_FILES);

#define UNK_FARM_HOUSE_TILE_PATCH_RESOURCE_000_FRAME_FILES \
    "graphics/maps/animations/farm/mailbox_style_frame_00.4bpp", \
    "graphics/maps/animations/farm/mailbox_style_frames_01_onward.4bpp"
DECLARE_TILE_PATCH_FRAMES(gFarmMailboxStyleFrames, UNK_FARM_HOUSE_TILE_PATCH_RESOURCE_000_FRAME_FILES);

#define FARM_RIVER_ANIMATION_FRAMES_FRAME_FILES \
    "graphics/maps/animations/farm/river_animation_frame_00.4bpp", \
    "graphics/maps/animations/farm/river_animation_frames_01_onward.4bpp"
DECLARE_TILE_PATCH_FRAMES(gFarmRiverAnimationFrames, FARM_RIVER_ANIMATION_FRAMES_FRAME_FILES);

#define FARM_SHIPMENT_BOX_DEPOSIT_FRAMES_FRAME_FILES \
    "graphics/maps/animations/farm/shipment_box_deposit_frame_00.4bpp", \
    "graphics/maps/animations/farm/shipment_box_deposit_frames_01_onward.4bpp"
DECLARE_TILE_PATCH_FRAMES(gFarmShipmentBoxDepositFrames, FARM_SHIPMENT_BOX_DEPOSIT_FRAMES_FRAME_FILES);

#define FARM_WEST_RIVERBANK_ANIMATION_FRAMES_FRAME_FILES \
    "graphics/maps/animations/farm/west_riverbank_animation_frame_00.4bpp", \
    "graphics/maps/animations/farm/west_riverbank_animation_frames_01_onward.4bpp"
DECLARE_TILE_PATCH_FRAMES(gFarmWestRiverbankAnimationFrames, FARM_WEST_RIVERBANK_ANIMATION_FRAMES_FRAME_FILES);

#define UNK_FARM_HOUSE_TILE_PATCH_RESOURCE_004_FRAME_FILES \
    "graphics/maps/animations/farm/house_window_style_frame_00.4bpp", \
    "graphics/maps/animations/farm/house_window_style_frames_01_onward.4bpp"
DECLARE_TILE_PATCH_FRAMES(gFarmHouseWindowStyleFrames, UNK_FARM_HOUSE_TILE_PATCH_RESOURCE_004_FRAME_FILES);

#define UNK_FARM_HOUSE_TILE_PATCH_RESOURCE_003_FRAME_FILES \
    "graphics/maps/animations/farm_winter/doghouse_style_frame_00.4bpp", \
    "graphics/maps/animations/farm_winter/doghouse_style_frames_01_onward.4bpp"
DECLARE_TILE_PATCH_FRAMES(gFarmWinterDoghouseStyleFrames, UNK_FARM_HOUSE_TILE_PATCH_RESOURCE_003_FRAME_FILES);

#define UNK_FARM_HOUSE_TILE_PATCH_RESOURCE_001_FRAME_FILES \
    "graphics/maps/animations/farm_winter/mailbox_style_frame_00.4bpp", \
    "graphics/maps/animations/farm_winter/mailbox_style_frames_01_onward.4bpp"
DECLARE_TILE_PATCH_FRAMES(gFarmWinterMailboxStyleFrames, UNK_FARM_HOUSE_TILE_PATCH_RESOURCE_001_FRAME_FILES);

#define FARM_RIVER_WINTER_ANIMATION_FRAMES_FRAME_FILES \
    "graphics/maps/animations/farm_winter/river_animation_frame_00.4bpp", \
    "graphics/maps/animations/farm_winter/river_animation_frames_01_onward.4bpp"
DECLARE_TILE_PATCH_FRAMES(gFarmRiverWinterAnimationFrames, FARM_RIVER_WINTER_ANIMATION_FRAMES_FRAME_FILES);

#define FARM_SHIPMENT_BOX_DEPOSIT_WINTER_FRAMES_FRAME_FILES \
    "graphics/maps/animations/farm_winter/shipment_box_deposit_frame_00.4bpp", \
    "graphics/maps/animations/farm_winter/shipment_box_deposit_frames_01_onward.4bpp"
DECLARE_TILE_PATCH_FRAMES(gFarmShipmentBoxDepositWinterFrames, FARM_SHIPMENT_BOX_DEPOSIT_WINTER_FRAMES_FRAME_FILES);

#define FARM_WEST_RIVERBANK_WINTER_ANIMATION_FRAMES_FRAME_FILES \
    "graphics/maps/animations/farm_winter/west_riverbank_animation_frame_00.4bpp", \
    "graphics/maps/animations/farm_winter/west_riverbank_animation_frames_01_onward.4bpp"
DECLARE_TILE_PATCH_FRAMES(gFarmWestRiverbankWinterAnimationFrames, FARM_WEST_RIVERBANK_WINTER_ANIMATION_FRAMES_FRAME_FILES);

#define UNK_FARM_HOUSE_TILE_PATCH_RESOURCE_005_FRAME_FILES \
    "graphics/maps/animations/farm_winter/house_window_style_frame_00.4bpp", \
    "graphics/maps/animations/farm_winter/house_window_style_frames_01_onward.4bpp"
DECLARE_TILE_PATCH_FRAMES(gFarmWinterHouseWindowStyleFrames, UNK_FARM_HOUSE_TILE_PATCH_RESOURCE_005_FRAME_FILES);

#define FARMHOUSE_STOCKING_FRAMES_FRAME_FILES \
    "graphics/maps/animations/farmhouse/farmhouse_stocking_frame_00.4bpp", \
    "graphics/maps/animations/farmhouse/farmhouse_stocking_frames_01_onward.4bpp"
DECLARE_TILE_PATCH_FRAMES(gFarmhouseStockingFrames, FARMHOUSE_STOCKING_FRAMES_FRAME_FILES);

#define LAKE_MINE_ENTRANCE_WATER_ANIMATION_FRAMES_FRAME_FILES \
    "graphics/maps/animations/lake_mine_entrance/water_animation_frame_00.4bpp", \
    "graphics/maps/animations/lake_mine_entrance/water_animation_frames_01_onward.4bpp"
DECLARE_TILE_PATCH_FRAMES(gLakeMineEntranceWaterAnimationFrames, LAKE_MINE_ENTRANCE_WATER_ANIMATION_FRAMES_FRAME_FILES);

#define HARVEST_FESTIVAL_FIRE_FRAME_FILES \
    "graphics/maps/animations/rose_square/harvest_festival_fire_frame_00.4bpp", \
    "graphics/maps/animations/rose_square/harvest_festival_fire_frames_01_onward.4bpp"
DECLARE_TILE_PATCH_FRAMES(gRoseSquareHarvestFestivalFireFrames, HARVEST_FESTIVAL_FIRE_FRAME_FILES);

#define HARVEST_FESTIVAL_SOUP_FRAME_FILES \
    "graphics/maps/animations/rose_square/harvest_festival_soup_frame_00.4bpp", \
    "graphics/maps/animations/rose_square/harvest_festival_soup_frames_01_onward.4bpp"
DECLARE_TILE_PATCH_FRAMES(gRoseSquareHarvestFestivalSoupFrames, HARVEST_FESTIVAL_SOUP_FRAME_FILES);

#define SOUTH_TOWN_RIVER_ANIMATION_FRAMES_FRAME_FILES \
    "graphics/maps/animations/south_side_town/river_animation_frame_00.4bpp", \
    "graphics/maps/animations/south_side_town/river_animation_frames_01_onward.4bpp"
DECLARE_TILE_PATCH_FRAMES(gSouthTownRiverAnimationFrames, SOUTH_TOWN_RIVER_ANIMATION_FRAMES_FRAME_FILES);

#define SOUTH_TOWN_RIVERSIDE_PLATFORM_ANIMATION_FRAMES_FRAME_FILES \
    "graphics/maps/animations/south_side_town/riverside_platform_animation_frame_00.4bpp", \
    "graphics/maps/animations/south_side_town/riverside_platform_animation_frames_01_onward.4bpp"
DECLARE_TILE_PATCH_FRAMES(gSouthTownRiversidePlatformAnimationFrames, SOUTH_TOWN_RIVERSIDE_PLATFORM_ANIMATION_FRAMES_FRAME_FILES);

#define SOUTH_TOWN_RIVER_WINTER_ANIMATION_FRAMES_FRAME_FILES \
    "graphics/maps/animations/south_side_town_winter/river_animation_frame_00.4bpp", \
    "graphics/maps/animations/south_side_town_winter/river_animation_frames_01_onward.4bpp"
DECLARE_TILE_PATCH_FRAMES(gSouthTownRiverWinterAnimationFrames, SOUTH_TOWN_RIVER_WINTER_ANIMATION_FRAMES_FRAME_FILES);

#define SOUTH_TOWN_RIVERSIDE_PLATFORM_WINTER_ANIMATION_FRAMES_FRAME_FILES \
    "graphics/maps/animations/south_side_town_winter/riverside_platform_animation_frame_00.4bpp", \
    "graphics/maps/animations/south_side_town_winter/riverside_platform_animation_frames_01_onward.4bpp"
DECLARE_TILE_PATCH_FRAMES(gSouthTownRiversidePlatformWinterAnimationFrames, SOUTH_TOWN_RIVERSIDE_PLATFORM_WINTER_ANIMATION_FRAMES_FRAME_FILES);

#undef DECLARE_TILE_PATCH_FRAMES

#endif // GRAPHICS_MAP_TILE_PATCH_FRAMES_H
