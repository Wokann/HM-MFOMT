#ifndef WORLD_SAVED_MAP_HH
#define WORLD_SAVED_MAP_HH

#include "world_map.hh"
#include "saved_map_tree.hh"

struct GameStateSaveImage;
struct FieldPlot;
struct FieldPlotRenderData;

#pragma interface "saved_map_tree.hh"
struct GameSceneSavedMap : GameSceneWorldMap {
    virtual ~GameSceneSavedMap() asm("DestroySavedWorldMap");
    virtual void Update();
    virtual void Draw(HardwareDmaQueue & queue, HardwareDisplayState & display,
        HardwareLinkedList & commands);
    virtual void RefreshAppearance(i32 period, u32 first_weight, u32 second_weight);
    virtual u32 SelectMapData();
    virtual void LoadTiles(HardwareDmaQueue & queue);
    virtual void LoadTilemaps();
    virtual void LoadTimeOfDayPalette(i32 period, u32 buffer_index);

    /* +0x94 */ GameStateSaveImage * save;
    /* +0x98 */ bool stocking_tile_refresh_pending;
    /* +0x9C */ SavedMapTree saved_tree;
    /* +0xB4 */ MapTilePatchAnimationState harvest_festival_soup_animation;
    /* +0xB8 */ MapTilePatchAnimationState harvest_festival_fire_animation;

    GameSceneSavedMap(GameStateSaveImage * image);
};

EXTERN_C
void RefreshWorldDoorPatch(GameSceneSavedMap * map, u32 index);
void ClearSupermarketRucksackDisplay(GameSceneWorldMap * map);
void ClearSupermarketBlueFeatherDisplay(GameSceneWorldMap * map);
void QueueFarmhouseStockingTileRefresh(GameSceneSavedMap * map);
void RefreshFieldPlotTiles(GameSceneWorldMap * map, u32 x, u32 y,
    FieldPlot const * plot, FieldPlotRenderData const * render_data);
EXTERN_C_END

#endif // WORLD_SAVED_MAP_HH
