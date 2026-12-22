#ifndef WORLD_SAVED_MAP_HH
#define WORLD_SAVED_MAP_HH

#include "world_map.hh"

struct FieldPlot;
struct FieldPlotRenderData;

EXTERN_C
void RefreshFieldPlotTiles(GameSceneWorldMap * map, u32 x, u32 y,
    FieldPlot const * plot, FieldPlotRenderData const * render_data);
EXTERN_C_END

#endif // WORLD_SAVED_MAP_HH
