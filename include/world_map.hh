#ifndef WORLD_MAP_HH
#define WORLD_MAP_HH

#include "prelude.h"
#include "utility/vec2.hh"
#include "hardware_linked_list.hh"
#include "field_render_farm_house_data.hh"

union FieldRenderTileAttributes;
struct FieldRenderRectDescriptor;
struct Location;
struct HardwareDmaQueue;
struct HardwareDisplayState;
struct IndexedResourcePaletteBank;

// The map controller stores Q16.16 camera coordinates. Native integer
// readers sign-extend their high halfwords; movement writes the whole word.
union GameSceneCameraCoordinate {
    GameSceneCameraCoordinate() : q16(0) {}
    i32 q16;
    struct {
        u16 fraction;
        i16 integer;
    } parts;
};

struct MapTilePatchAnimationState {
    MapTilePatchAnimationState() : frame(0), update_pending(false), elapsed_frames(0) {}
    u8 frame;
    bool update_pending;
    u8 elapsed_frames;
    void Tick(FarmHouseTilePatchAnimationDescriptor const & animation);
    void ResetFrame();
};

// One GBA text background entry. Tile patches replace the whole halfword,
// while house styles update only the palette in the high byte.
struct PACKED ALIGN(2) WorldMapBgTile {
    u16 tile_index : 10;
    u16 flip_x : 1;
    u16 flip_y : 1;
    u16 palette : 4;
};

// One DMA source/destination pair for a visible tilemap layer.
struct MapViewportTilemapTransfer {
    WorldMapBgTile const * source;
    u16 * destination;
};

#pragma interface "world_map_command_lifetimes.hh"
// The one-shot hardware command copies a 31x21 viewport into the
// 32-entry destination rows, then returns false to leave the list.
struct MapViewportTilemapCommand : HardwareLinkBase {
    virtual bool Run();

    MapViewportTilemapTransfer layers[3];
    u16 source_width;
};


#pragma interface "world_map.hh"

enum ShipmentBoxAnimation {
    SHIPMENT_BOX_REST_FRAME = 0,
    SHIPMENT_BOX_DEPOSIT_FRAME = 1,
    SHIPMENT_BOX_DEPOSIT_TICKS = 10,
    SHIPMENT_BOX_ANIMATION_TICKS = 20,
};

// The base map owns three tile grids, time-of-day palettes and tile attributes.
// The move routine writes per-frame Q16.16 steps and a frame countdown.
struct GameSceneWorldMap {
    u32 map;
    u32 map_data_id;
    GameSceneCameraCoordinate x;
    GameSceneCameraCoordinate y;
    WorldMapBgTile * tile_layers[3];
    enum { TIME_PALETTE_BANK_COUNT = 15 };
    IndexedResourcePaletteBank * time_palette_buffers[3];
    u8 tiles_changed;
    bool view_changed;
    bool time_palette_changed;
    FieldRenderTileAttributes * tile_attributes;
    // Each animated part of a map keeps its own frame and elapsed time.
    MapTilePatchAnimationState farm_river_animation;
    MapTilePatchAnimationState farm_west_riverbank_animation;
    MapTilePatchAnimationState south_town_river_animation;
    MapTilePatchAnimationState south_town_platform_animation;
    MapTilePatchAnimationState mothers_hill_water_animation;
    MapTilePatchAnimationState mothers_hill_waterfall_animation;
    MapTilePatchAnimationState mothers_hill_hot_spring_animation;
    MapTilePatchAnimationState mineral_beach_surf_animation;
    MapTilePatchAnimationState lake_mine_water_animation;
    MapTilePatchAnimationState church_side_wall_animation;
    u8 shipment_box_animation_frames;
    MapViewportTilemapCommand viewport_command;
    i32 step_x_q16;
    i32 step_y_q16;
    u32 movement_frames;
    virtual ~GameSceneWorldMap();
    virtual void Update();
    virtual void Draw(HardwareDmaQueue & queue, HardwareDisplayState & display, HardwareLinkedList & commands);
    virtual void RefreshAppearance(i32 period, u32 first_weight, u32 second_weight);
    virtual u32 SelectMapData();
    // The base ignores the queue; saved-map overrides enqueue extra tiles.
    virtual void LoadTiles(HardwareDmaQueue & queue);
    virtual void LoadTilemaps();
    virtual void LoadTimeOfDayPalette(i32 period, u32 buffer_index);

    void SetLocation(Location const & location, i32 period, u32 first_weight, u32 second_weight);
    void BlendTimeOfDayPalettes(u32 first_weight, u32 second_weight);

    GameSceneWorldMap();
};

EXTERN_C
void ApplyMapTilePatch(GameSceneWorldMap * map,
    FieldRenderRectDescriptor const & patch, u32 x, u32 y);
void StartWorldMapShipmentBoxAnimation(GameSceneWorldMap * map);
void RefreshCoopFeedTrough(GameSceneWorldMap * map, u32 index);
void RefreshBarnFeedTrough(GameSceneWorldMap * map, u32 index);
void PrepareWorldMapToolChestMenu(GameSceneWorldMap * map);
void RestoreWorldMapAfterToolChestMenu(GameSceneWorldMap * map);
void PrepareWorldMapCookingMenu(GameSceneWorldMap * map);
void RestoreWorldMapAfterCookingMenu(GameSceneWorldMap * map);
void PrepareWorldMapRecipeMenu(GameSceneWorldMap * map);
void RestoreWorldMapAfterRecipeMenu(GameSceneWorldMap * map);
void ShowWorldMapEmptyRecordPlayer(GameSceneWorldMap * map);
void ShowWorldMapRecordPlayerWithAlbum(GameSceneWorldMap * map);
void RefreshWorldMapCoopIncubator(GameSceneWorldMap * map, u32 incubator);
FieldRenderTileAttributes * GetWorldMapTileAttributes(GameSceneWorldMap * map, u32 x, u32 y);
u32 GetWorldMapDataId(GameSceneWorldMap const * map);
u32 GetWorldMapId(GameSceneWorldMap const * map);
i32 GetWorldMapViewY(GameSceneWorldMap const * map);
i32 GetWorldMapViewX(GameSceneWorldMap const * map);
void QueueMapTilePatch(GameSceneWorldMap * map,
    FarmHouseTilePatchDescriptor const & patch, u32 frame, HardwareDmaQueue & queue);
bool CanLeaveBeachFootprints(GameSceneWorldMap * map, Location const & location);
void SetWorldMapTimeOfDayPalette(GameSceneWorldMap & map, i32 period);
void ClearWorldMapTileRectangle(GameSceneWorldMap * map, u32 layer,
    Vec2 const & position, u32 width, u32 height);

// A requested screen-center position is clamped to the map's camera origin.
// Set applies it immediately; Pan keeps the native integer frame arithmetic.
Vec2 ClampWorldMapCameraPosition(GameSceneWorldMap const * map, i32 x, i32 y);
void SetWorldMapCameraPosition(GameSceneWorldMap * map, i32 x, i32 y);
void PanWorldMapCameraTo(GameSceneWorldMap * map, i32 x, i32 y, u32 speed);
bool IsWorldMapCameraMovementComplete(GameSceneWorldMap const * map);

// Refresh the mine cell's three two-tile rows and its collision state.
void RefreshMineCellTiles(GameSceneWorldMap * map, u32 tile_x, u32 tile_y,
    u32 cell_type, u16 const * tilemap);

EXTERN_C_END

static inline bool AdvanceMapAnimationFrame(MapTilePatchAnimationState & state, u32 count)
{
    return ++state.frame == count;
}

static inline void QueueMapAnimationFrame(MapTilePatchAnimationState & state,
    GameSceneWorldMap * map, FarmHouseTilePatchAnimationDescriptor const & animation,
    HardwareDmaQueue & queue)
{
    if (state.update_pending) {
        state.update_pending = false;
        QueueMapTilePatch(map, animation.patch, state.frame, queue);
        MapTilePatchFrameHeader const * frames = animation.patch.frames;
        if (AdvanceMapAnimationFrame(state, frames->frame_count))
            state.frame = 0;
    }
}

inline void MapTilePatchAnimationState::Tick(FarmHouseTilePatchAnimationDescriptor const & animation)
{
    if (++elapsed_frames >= animation.frame_duration) {
        elapsed_frames = 0;
        update_pending = true;
    }
}

inline void MapTilePatchAnimationState::ResetFrame()
{
    frame = 0;
    update_pending = false;
}

// One independently addressed table for each viewport configuration field.
extern u32 const gWorldMapViewportScreenBlocks[3];
extern u32 const gWorldMapViewportPriorities[3];
extern u32 const gWorldMapViewportControlRegisters[3];
extern u32 const gWorldMapViewportHorizontalScrollRegisters[3];
extern u32 const gWorldMapViewportVerticalScrollRegisters[3];



#include "world_map_command_lifetimes.hh"

#endif // WORLD_MAP_HH
