#ifndef FARM_TERRAIN_HH
#define FARM_TERRAIN_HH

#include "field_render_rect_descriptors.hh"
#include "map_terrain.hh"

struct Farm;

enum {
    FARM_FIRST_TILE_COLUMN = 34,
    FARM_FIRST_TILE_ROW = 22,
    FARM_TILES_PER_PLOT_SHIFT = 1,
    FARM_TILES_PER_PLOT = 1 << FARM_TILES_PER_PLOT_SHIFT,
    FARM_PLOT_PIXELS = FARM_TILES_PER_PLOT * 8,
    FARM_FIELD_LEFT = FARM_FIRST_TILE_COLUMN * 8,
    FARM_FIELD_TOP = FARM_FIRST_TILE_ROW * 8,
    FARM_FIRST_PLOT_CENTER_X = FARM_FIELD_LEFT + FARM_PLOT_PIXELS / 2,
    FARM_FIRST_PLOT_CENTER_Y = FARM_FIELD_TOP + FARM_PLOT_PIXELS / 2,
};

enum LargeObstacleQuadrant {
    OBSTACLE_TOP_LEFT,
    OBSTACLE_TOP_RIGHT,
    OBSTACLE_BOTTOM_LEFT,
    OBSTACLE_BOTTOM_RIGHT,
};

EXTERN_C
// The caller supplies enough destination rows for the patch.
void ApplyMapTerrainPatch(FieldRenderTileAttributes * destination, u32 width,
    FieldRenderRectDescriptor const & patch, u32 x, u32 y);
// Winter uses the low input byte; nonzero selects the alternate map and patches.
void InitializeFarmTerrain(FieldRenderTileAttributes * destination,
    Farm const & farm, u8 winter);
EXTERN_C_END

#endif // FARM_TERRAIN_HH
