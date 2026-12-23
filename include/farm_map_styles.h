#ifndef FARM_MAP_STYLES_H
#define FARM_MAP_STYLES_H

#include "map_tile_patch_frame_header.h"

// Winter and regular styles use the same frame layout for each feature.
#define FARM_MAP_DOGHOUSE_STYLE_TILES_FRAME_FILES \
    "graphics/others/farm_status_exterior_styles_doghouse/doghouse_style_00.4bpp", \
    "graphics/others/farm_status_exterior_styles_doghouse/doghouse_style_01.4bpp", \
    "graphics/others/farm_status_exterior_styles_doghouse/doghouse_style_02.4bpp"

#define FARM_MAP_WINTER_DOGHOUSE_STYLE_TILES_FRAME_FILES \
    "graphics/others/farm_status_winter_exterior_styles_doghouse/doghouse_style_00.4bpp", \
    "graphics/others/farm_status_winter_exterior_styles_doghouse/doghouse_style_01.4bpp", \
    "graphics/others/farm_status_winter_exterior_styles_doghouse/doghouse_style_02.4bpp"

struct FarmMapDoghouseStyleTiles {
    struct MapTilePatchFrameHeader header;
    u8 tiles[INCBIN_SIZE(FARM_MAP_DOGHOUSE_STYLE_TILES_FRAME_FILES)];
};

#define FARM_MAP_MAILBOX_STYLE_TILES_FRAME_FILES \
    "graphics/others/farm_status_exterior_styles_mailbox/mailbox_style_00.4bpp", \
    "graphics/others/farm_status_exterior_styles_mailbox/mailbox_style_01.4bpp", \
    "graphics/others/farm_status_exterior_styles_mailbox/mailbox_style_02.4bpp"

#define FARM_MAP_WINTER_MAILBOX_STYLE_TILES_FRAME_FILES \
    "graphics/others/farm_status_winter_exterior_styles_mailbox/mailbox_style_00.4bpp", \
    "graphics/others/farm_status_winter_exterior_styles_mailbox/mailbox_style_01.4bpp", \
    "graphics/others/farm_status_winter_exterior_styles_mailbox/mailbox_style_02.4bpp"

struct FarmMapMailboxStyleTiles {
    struct MapTilePatchFrameHeader header;
    u8 tiles[INCBIN_SIZE(FARM_MAP_MAILBOX_STYLE_TILES_FRAME_FILES)];
};

#define FARM_MAP_WINDOW_STYLE_TILES_FRAME_FILES \
    "graphics/others/farm_status_exterior_styles_window/window_style_00.4bpp", \
    "graphics/others/farm_status_exterior_styles_window/window_style_01.4bpp", \
    "graphics/others/farm_status_exterior_styles_window/window_style_02.4bpp"

#define FARM_MAP_WINTER_WINDOW_STYLE_TILES_FRAME_FILES \
    "graphics/others/farm_status_winter_exterior_styles_window/window_style_00.4bpp", \
    "graphics/others/farm_status_winter_exterior_styles_window/window_style_01.4bpp", \
    "graphics/others/farm_status_winter_exterior_styles_window/window_style_02.4bpp"

struct FarmMapWindowStyleTiles {
    struct MapTilePatchFrameHeader header;
    u8 tiles[INCBIN_SIZE(FARM_MAP_WINDOW_STYLE_TILES_FRAME_FILES)];
};

#ifdef __cplusplus
extern "C" {
#endif

extern const struct FarmMapDoghouseStyleTiles gFarmMapDoghouseStyleTiles;
extern const struct FarmMapMailboxStyleTiles gFarmMapMailboxStyleTiles;
extern const struct FarmMapWindowStyleTiles gFarmMapWindowStyleTiles;
extern const struct FarmMapDoghouseStyleTiles gFarmMapWinterDoghouseStyleTiles;
extern const struct FarmMapMailboxStyleTiles gFarmMapWinterMailboxStyleTiles;
extern const struct FarmMapWindowStyleTiles gFarmMapWinterWindowStyleTiles;

#ifdef __cplusplus
}
#endif

#endif // FARM_MAP_STYLES_H
