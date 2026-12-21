#include "hardware_sprite_buffer.hh"
#include "resource_archive_records.h"

#define MINIGAME_FRISBEE_DIRECTION_ARROW_TILE_FILES "graphics/archives/minigame_frisbee_direction_arrow/minigame_frisbee_direction_arrow_tiles.4bpp"
#define MINIGAME_FRISBEE_DIRECTION_ARROW_PALETTE_FILES "graphics/archives/minigame_frisbee_direction_arrow/minigame_frisbee_direction_arrow_palettes.gbapal"

const struct MinigameFrisbeeDirectionArrowArchive
{
    u32 selection_count;
    struct IndexedResourceArchiveEntry selections[1];
    u32 group_count;
    struct IndexedResourceArchiveGroupDescriptor groups[3];
    u32 sprite_count;
    struct HardwareSpriteOamRecord sprites[2];
    u32 tile_count;
    u32 tiles[INCBIN_SIZE(MINIGAME_FRISBEE_DIRECTION_ARROW_TILE_FILES) / sizeof(u32)];
    u32 palette_count;
    u32 palettes[INCBIN_SIZE(MINIGAME_FRISBEE_DIRECTION_ARROW_PALETTE_FILES) / sizeof(u32)];
    u32 auxiliary_count;
    u32 frame_count;
    struct IndexedResourceEntry frames[3];
} gFrisbeeDirectionArrowArchive = {
    .selection_count = ARRAY_COUNT(gFrisbeeDirectionArrowArchive.selections),
    .selections = {
        // Frame count, first frame index
        { 3, 0 },
    },
    .group_count = ARRAY_COUNT(gFrisbeeDirectionArrowArchive.groups),
    .groups = {
        // OAM count/start, tile count/start, palette count/start, auxiliary count/start
        { 2, 0, 2, 0, 1, 0, 0, 0 },
        { 2, 0, 2, 2, 1, 0, 0, 0 },
        { 2, 0, 2, 4, 1, 0, 0, 0 },
    },
    .sprite_count = ARRAY_COUNT(gFrisbeeDirectionArrowArchive.sprites),
    .sprites = {
        { .x = -16, .y = -8, .shape = ST_OAM_V_RECTANGLE },
        { .x = 8, .y = -8, .shape = ST_OAM_V_RECTANGLE, .horizontal_flip = 1 },
    },
    .tile_count = sizeof(gFrisbeeDirectionArrowArchive.tiles) / 32,
    .tiles = INCBIN_U32(MINIGAME_FRISBEE_DIRECTION_ARROW_TILE_FILES),
    .palette_count = sizeof(gFrisbeeDirectionArrowArchive.palettes) / 32,
    .palettes = INCBIN_U32(MINIGAME_FRISBEE_DIRECTION_ARROW_PALETTE_FILES),
    .auxiliary_count = 0,
    .frame_count = ARRAY_COUNT(gFrisbeeDirectionArrowArchive.frames),
    .frames = {
        // Resource group, entry parameter
        { 0, 4 },
        { 1, 4 },
        { 2, 4 },
    },
};

#undef MINIGAME_FRISBEE_DIRECTION_ARROW_TILE_FILES
#undef MINIGAME_FRISBEE_DIRECTION_ARROW_PALETTE_FILES
