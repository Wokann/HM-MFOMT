#include "hardware_sprite_buffer.hh"
#include "resource_archive_records.h"

#define EMOTION_BUBBLES_TILE_FILES "graphics/archives/emotion_bubbles/emotion_bubbles_tiles.4bpp"
#define EMOTION_BUBBLES_PALETTE_FILES "graphics/archives/emotion_bubbles/emotion_bubbles_palettes.gbapal"

const struct EmotionBubblesArchive
{
    u32 selection_count;
    struct IndexedResourceArchiveEntry selections[11];
    u32 group_count;
    struct IndexedResourceArchiveGroupDescriptor groups[31];
    u32 sprite_count;
    struct HardwareSpriteOamRecord sprites[1];
    u32 tile_count;
    u32 tiles[INCBIN_SIZE(EMOTION_BUBBLES_TILE_FILES) / sizeof(u32)];
    u32 palette_count;
    u32 palettes[INCBIN_SIZE(EMOTION_BUBBLES_PALETTE_FILES) / sizeof(u32)];
    u32 auxiliary_count;
    u32 frame_count;
#if defined(LANGUAGE_JP)
    struct IndexedResourceEntry frames[46];
#elif defined(LANGUAGE_US)
    struct IndexedResourceEntry frames[43];
#endif
} gCharacterEmotionBubbleArchive = {
    .selection_count = ARRAY_COUNT(gCharacterEmotionBubbleArchive.selections),
    .selections = {
        // Frame count, first frame index
        { 1,  0 },
        { 4,  1 },
        { 3,  5 },
        { 4,  8 },
        { 3, 12 },
        { 8, 15 },
        { 4, 23 },
        { 1, 27 },
        { 6, 28 },
#if defined(LANGUAGE_JP)
        { 6, 34 },
        { 6, 40 },
#elif defined(LANGUAGE_US)
        { 5, 34 },
        { 4, 39 },
#endif
    },
    .group_count = ARRAY_COUNT(gCharacterEmotionBubbleArchive.groups),
    .groups = {
        // OAM count/start, tile count/start, palette count/start, auxiliary count/start
        { 1, 0, 4,   0, 1, 0, 0, 0 },
        { 1, 0, 4,   4, 1, 0, 0, 0 },
        { 1, 0, 4,   8, 1, 0, 0, 0 },
        { 1, 0, 4,  12, 1, 0, 0, 0 },
        { 1, 0, 4,  16, 1, 0, 0, 0 },
        { 1, 0, 4,  20, 1, 0, 0, 0 },
        { 1, 0, 4,  24, 1, 0, 0, 0 },
        { 1, 0, 4,  28, 1, 0, 0, 0 },
        { 1, 0, 4,  32, 1, 0, 0, 0 },
        { 1, 0, 4,  36, 1, 0, 0, 0 },
        { 1, 0, 4,  40, 1, 0, 0, 0 },
        { 1, 0, 4,  44, 1, 0, 0, 0 },
        { 1, 0, 4,  48, 1, 0, 0, 0 },
        { 1, 0, 4,  52, 1, 0, 0, 0 },
        { 1, 0, 4,  56, 1, 0, 0, 0 },
        { 1, 0, 4,  60, 1, 0, 0, 0 },
        { 1, 0, 4,  64, 1, 0, 0, 0 },
        { 1, 0, 4,  68, 1, 0, 0, 0 },
        { 1, 0, 4,  72, 1, 0, 0, 0 },
        { 1, 0, 4,  76, 1, 0, 0, 0 },
        { 1, 0, 4,  80, 1, 0, 0, 0 },
        { 1, 0, 4,  84, 1, 0, 0, 0 },
        { 1, 0, 4,  88, 1, 0, 0, 0 },
        { 1, 0, 4,  92, 1, 0, 0, 0 },
        { 1, 0, 4,  96, 1, 0, 0, 0 },
        { 1, 0, 4, 100, 1, 0, 0, 0 },
        { 1, 0, 4, 104, 1, 0, 0, 0 },
        { 1, 0, 4, 108, 1, 0, 0, 0 },
        { 1, 0, 4, 112, 1, 0, 0, 0 },
        { 1, 0, 4, 116, 1, 0, 0, 0 },
        { 1, 0, 4, 120, 1, 0, 0, 0 },
    },
    .sprite_count = ARRAY_COUNT(gCharacterEmotionBubbleArchive.sprites),
    .sprites = {
        { .size = ST_OAM_SIZE_1 },
    },
    .tile_count = sizeof(gCharacterEmotionBubbleArchive.tiles) / 32,
    .tiles = INCBIN_U32(EMOTION_BUBBLES_TILE_FILES),
    .palette_count = sizeof(gCharacterEmotionBubbleArchive.palettes) / 32,
    .palettes = INCBIN_U32(EMOTION_BUBBLES_PALETTE_FILES),
    .auxiliary_count = 0,
    .frame_count = ARRAY_COUNT(gCharacterEmotionBubbleArchive.frames),
    .frames = {
        // Resource group, entry parameter
        {  0, 59 },
        {  1, 15 },
        {  2, 15 },
        {  3, 15 },
        {  2, 14 },
        {  4,  4 },
        {  5,  4 },
        {  6, 51 },
        {  7, 36 },
        {  8,  8 },
        {  9,  8 },
        {  8,  7 },
        { 10, 20 },
        { 11, 16 },
        { 12, 23 },
        { 13,  8 },
        { 14,  7 },
        { 15,  8 },
        { 14,  7 },
        { 13,  8 },
        { 14,  7 },
        { 15,  8 },
        { 14,  6 },
        { 23,  4 },
        { 16,  8 },
        { 17,  8 },
        { 18, 39 },
        { 19, 59 },
        { 23, 10 },
        { 20, 15 },
        { 21, 15 },
        { 22, 20 },
        { 21, 20 },
        { 20,  9 },
#if defined(LANGUAGE_JP)
        { 23,  8 },
#endif
        { 24, 40 },
        { 25, 40 },
        { 26, 40 },
        { 27, 40 },
#if defined(LANGUAGE_JP)
        { 28, 59 },
        { 23,  8 },
        { 25, 40 },
#elif defined(LANGUAGE_US)
        { 30, 40 },
        { 28, 40 },
#endif
        { 29, 40 },
#if defined(LANGUAGE_JP)
        { 26, 40 },
        { 27, 40 },
        { 28, 59 },
#elif defined(LANGUAGE_US)
        { 27, 40 },
        { 30, 40 },
#endif
    },
};

#undef EMOTION_BUBBLES_TILE_FILES
#undef EMOTION_BUBBLES_PALETTE_FILES
