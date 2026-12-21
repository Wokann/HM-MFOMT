#include "hardware_sprite_buffer.hh"
#include "resource_archive_records.h"

#define DIALOGUE_CHOICE_CURSOR_TILE_FILES \
    "graphics/archives/dialogue_choice_cursor/dialogue_choice_cursor_000.4bpp", \
    "graphics/archives/dialogue_choice_cursor/dialogue_choice_cursor_001.4bpp", \
    "graphics/archives/dialogue_choice_cursor/dialogue_choice_cursor_002.4bpp"
#define DIALOGUE_CHOICE_CURSOR_PALETTE_FILES "graphics/archives/dialogue_choice_cursor/dialogue_choice_cursor_000.gbapal"

const struct DialogueChoiceCursorArchive
{
    u32 selection_count;
    struct IndexedResourceArchiveEntry selections[1];
    u32 group_count;
    struct IndexedResourceArchiveGroupDescriptor groups[3];
    u32 sprite_count;
    struct HardwareSpriteOamRecord sprites[1];
    u32 tile_count;
    u32 tiles[INCBIN_SIZE(DIALOGUE_CHOICE_CURSOR_TILE_FILES) / sizeof(u32)];
    u32 palette_count;
    u32 palettes[INCBIN_SIZE(DIALOGUE_CHOICE_CURSOR_PALETTE_FILES) / sizeof(u32)];
    u32 auxiliary_count;
    u32 frame_count;
    struct IndexedResourceEntry frames[3];
} gDialogueChoiceCursorArchive = {
    .selection_count = ARRAY_COUNT(gDialogueChoiceCursorArchive.selections),
    .selections = {
        // Frame count, first frame index
        { 3, 0 },
    },
    .group_count = ARRAY_COUNT(gDialogueChoiceCursorArchive.groups),
    .groups = {
        // OAM count/start, tile count/start, palette count/start, auxiliary count/start
        { 1, 0, 1, 0, 1, 0, 0, 0 },
        { 1, 0, 1, 1, 1, 0, 0, 0 },
        { 1, 0, 1, 2, 1, 0, 0, 0 },
    },
    .sprite_count = ARRAY_COUNT(gDialogueChoiceCursorArchive.sprites),
    .sprites = {
        { .x = -3, .y = -8 },
    },
    .tile_count = sizeof(gDialogueChoiceCursorArchive.tiles) / 32,
    .tiles = INCBIN_U32(DIALOGUE_CHOICE_CURSOR_TILE_FILES),
    .palette_count = sizeof(gDialogueChoiceCursorArchive.palettes) / 32,
    .palettes = INCBIN_U32(DIALOGUE_CHOICE_CURSOR_PALETTE_FILES),
    .auxiliary_count = 0,
    .frame_count = ARRAY_COUNT(gDialogueChoiceCursorArchive.frames),
    .frames = {
        // Resource group, entry parameter
        { 0, 8 },
        { 1, 8 },
        { 2, 8 },
    },
};

#undef DIALOGUE_CHOICE_CURSOR_TILE_FILES
#undef DIALOGUE_CHOICE_CURSOR_PALETTE_FILES
