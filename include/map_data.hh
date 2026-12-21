#ifndef MAP_DATA_HH
#define MAP_DATA_HH

#include "prelude.h"
#include "map_selection.h"

union FieldRenderTileAttributes;

extern "C" {

enum MapEnvironment
{
    MAP_ENVIRONMENT_OUTDOOR_RULES,
    MAP_ENVIRONMENT_INDOOR_RULES,
};

struct MapData
{
    u8 const * tiles;
    u8 const * palettes[2];
    u8 const * tilemaps[3];
    FieldRenderTileAttributes const * terrain_attributes;
    void const * terrain_grid;
    u16 width;
    u16 height;
    // Tutorial fields and mine entrances also use indoor rules.
    u8 environment;
    u8 padding[3];

    // Terrain grids retain their declared row width at the resource definition.
    u8 const * GetTerrainIndices() const { return static_cast<u8 const *>(terrain_grid); }
};

// The chicken festival also decompresses these Rose Square layers directly.
extern u8 const gMapRoseSquareTilesLz[];
extern u8 const gMapRoseSquareDayPaletteLz[];
extern u8 const gMapRoseSquareTilemapLayer0Lz[];

extern MapData const gMapData[MAP_DATA_COUNT];

MapData const * GetMapData(u32 map_id);

}

#endif // MAP_DATA_HH
