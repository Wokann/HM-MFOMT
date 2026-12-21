#ifndef MAP_TILE_PATCH_FRAME_HEADER_H
#define MAP_TILE_PATCH_FRAME_HEADER_H

#include "types.h"

struct MapTilePatchFrameHeader {
    u16 tiles_per_frame;
    u16 frame_count;
};

#endif // MAP_TILE_PATCH_FRAME_HEADER_H
