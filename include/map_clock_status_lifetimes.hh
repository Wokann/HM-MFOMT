#ifndef MAP_CLOCK_STATUS_LIFETIMES_HH
#define MAP_CLOCK_STATUS_LIFETIMES_HH

#include "hardware_dma_copy.hh"
#include "obj_palette_collection.hh"
#include "obj_tile_collection.hh"
#include "resource_archive.hh"
#include <string.h>


// Confirmed by both native rendering paths: each buffer uploads eight OBJ
// tiles when dirty and when its DMA node is no longer linked.
// The state entry owns eight OBJ tiles; the DMA link follows its dirty byte.
struct MapClockStatusHudTileBuffer {
    u32 tiles[8][8];
    ObjTileCollectionEntry tile_allocation;
    u8 dirty;
    HardwareDmaCopyLink upload;

    MapClockStatusHudTileBuffer() : tile_allocation(3), dirty(1) {}
    void SetTile(u32 (&tile)[8], u8 const * glyph)
    {
        memcpy(tile, glyph, 32);
        dirty = 1;
    }
    void SetTile(u32 index, u8 const * glyph)
    {
        memcpy(tiles[index], glyph, 32);
        dirty = 1;
    }
};

// Weather, the equipped tool and its B button share the clock display.
struct MapClockStatusHudData {
    IndexedResourceArchive weather_and_button_archive;
    IndexedResourceArchive tool_icon_archive;
    ObjPaletteCollectionEntry palette;
    HardwareDmaCopyLink palette_upload;
    u8 palette_dirty;
    MapClockStatusHudTileBuffer date_tiles;
    MapClockStatusHudTileBuffer time_tiles;
    u8 weather;
    ObjTileCollectionEntry weather_tiles;
    HardwareDmaCopyLink weather_tile_upload;
    u8 weather_tiles_dirty;
    u8 tool_icon_visible;
    u16 tool_icon_id;
    ObjPaletteCollectionEntry tool_icon_palette;
    HardwareDmaCopyLink tool_palette_upload;
    ObjTileCollectionEntry tool_icon_tiles;
    HardwareDmaCopyLink tool_tile_upload;
    u8 tool_icon_dirty;
    ObjTileCollectionEntry tool_button_tiles;
    HardwareDmaCopyLink tool_button_upload;
    u8 tool_button_tiles_dirty;

    ~MapClockStatusHudData();

private:
    friend struct MapClockStatusHudContent;
    MapClockStatusHudData();
};


#endif // MAP_CLOCK_STATUS_LIFETIMES_HH
