#include "hardware_sprite_buffer.hh"
#include "resource_archive_records.h"

#define MINIGAME_FRISBEE_INTERFACE_TILE_FILES "graphics/archives/minigame_frisbee_interface/minigame_frisbee_interface_tiles.4bpp"
#define MINIGAME_FRISBEE_INTERFACE_PALETTE_FILES "graphics/archives/minigame_frisbee_interface/minigame_frisbee_interface_palettes.gbapal"

const struct MinigameFrisbeeInterfaceArchive
{
    u32 selection_count;
    struct IndexedResourceArchiveEntry selections[27];
    u32 group_count;
    struct IndexedResourceArchiveGroupDescriptor groups[27];
    u32 sprite_count;
    struct HardwareSpriteOamRecord sprites[6];
    u32 tile_count;
    u32 tiles[INCBIN_SIZE(MINIGAME_FRISBEE_INTERFACE_TILE_FILES) / sizeof(u32)];
    u32 palette_count;
    u32 palettes[INCBIN_SIZE(MINIGAME_FRISBEE_INTERFACE_PALETTE_FILES) / sizeof(u32)];
    u32 auxiliary_count;
    u32 frame_count;
    struct IndexedResourceEntry frames[27];
} gFrisbeeInterfaceSpriteArchive = {
    .selection_count = ARRAY_COUNT(gFrisbeeInterfaceSpriteArchive.selections),
    .selections = {
        // Frame count, first frame index
        { 1,  0 },
        { 1,  1 },
        { 1,  2 },
        { 1,  3 },
        { 1,  4 },
        { 1,  5 },
        { 1,  6 },
        { 1,  7 },
        { 1,  8 },
        { 1,  9 },
        { 1, 10 },
        { 1, 11 },
        { 1, 12 },
        { 1, 13 },
        { 1, 14 },
        { 1, 15 },
        { 1, 16 },
        { 1, 17 },
        { 1, 18 },
        { 1, 19 },
        { 1, 20 },
        { 1, 21 },
        { 1, 22 },
        { 1, 23 },
        { 1, 24 },
        { 1, 25 },
        { 1, 26 },
    },
    .group_count = ARRAY_COUNT(gFrisbeeInterfaceSpriteArchive.groups),
    .groups = {
        // OAM count/start, tile count/start, palette count/start, auxiliary count/start
        { 2, 0, 6,   0, 1, 0, 0, 0 },
        { 2, 0, 6,   6, 1, 0, 0, 0 },
        { 2, 0, 6,  12, 1, 0, 0, 0 },
        { 2, 0, 6,  18, 1, 0, 0, 0 },
        { 2, 0, 6,  24, 1, 0, 0, 0 },
        { 2, 0, 6,  30, 1, 0, 0, 0 },
        { 2, 0, 6,  36, 1, 0, 0, 0 },
        { 2, 0, 6,  42, 1, 0, 0, 0 },
        { 2, 0, 6,  48, 1, 0, 0, 0 },
        { 2, 0, 6,  54, 1, 0, 0, 0 },
        { 1, 2, 1,  60, 1, 0, 0, 0 },
        { 1, 0, 4,  61, 1, 0, 0, 0 },
        { 1, 3, 2,  65, 1, 0, 0, 0 },
        { 1, 3, 2,  67, 1, 0, 0, 0 },
        { 1, 3, 2,  69, 1, 0, 0, 0 },
        { 1, 3, 2,  71, 1, 0, 0, 0 },
        { 1, 3, 2,  73, 1, 0, 0, 0 },
        { 1, 3, 2,  75, 1, 0, 0, 0 },
        { 1, 3, 2,  77, 1, 0, 0, 0 },
        { 1, 3, 2,  79, 1, 0, 0, 0 },
        { 1, 3, 2,  81, 1, 0, 0, 0 },
        { 1, 3, 2,  83, 1, 0, 0, 0 },
        { 1, 2, 1,  85, 1, 0, 0, 0 },
        { 1, 3, 2,  86, 1, 0, 0, 0 },
        { 2, 4, 6,  88, 1, 0, 0, 0 },
        { 2, 4, 6,  94, 1, 0, 0, 0 },
        { 2, 4, 6, 100, 1, 0, 0, 0 },
    },
    .sprite_count = ARRAY_COUNT(gFrisbeeInterfaceSpriteArchive.sprites),
    .sprites = {
        { .size = ST_OAM_SIZE_1 },
        { .y = 16, .shape = ST_OAM_H_RECTANGLE, .tile_index = 4 },
        { 0 },
        { .shape = ST_OAM_V_RECTANGLE },
        { .size = ST_OAM_SIZE_1 },
        { .x = 16, .shape = ST_OAM_V_RECTANGLE, .tile_index = 4 },
    },
    .tile_count = sizeof(gFrisbeeInterfaceSpriteArchive.tiles) / 32,
    .tiles = INCBIN_U32(MINIGAME_FRISBEE_INTERFACE_TILE_FILES),
    .palette_count = sizeof(gFrisbeeInterfaceSpriteArchive.palettes) / 32,
    .palettes = INCBIN_U32(MINIGAME_FRISBEE_INTERFACE_PALETTE_FILES),
    .auxiliary_count = 0,
    .frame_count = ARRAY_COUNT(gFrisbeeInterfaceSpriteArchive.frames),
    .frames = {
        // Resource group, entry parameter
        {  0, 1 },
        {  1, 0 },
        {  2, 0 },
        {  3, 0 },
        {  4, 0 },
        {  5, 0 },
        {  6, 0 },
        {  7, 0 },
        {  8, 0 },
        {  9, 0 },
        { 10, 0 },
        { 11, 0 },
        { 12, 0 },
        { 13, 0 },
        { 14, 0 },
        { 15, 0 },
        { 16, 0 },
        { 17, 0 },
        { 18, 0 },
        { 19, 0 },
        { 20, 0 },
        { 21, 0 },
        { 22, 0 },
        { 23, 0 },
        { 24, 0 },
        { 25, 0 },
        { 26, 0 },
    },
};

#undef MINIGAME_FRISBEE_INTERFACE_TILE_FILES
#undef MINIGAME_FRISBEE_INTERFACE_PALETTE_FILES
