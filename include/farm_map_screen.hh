#ifndef FARM_MAP_SCREEN_HH
#define FARM_MAP_SCREEN_HH

#include "constants/field.h"
#include "prelude.h"
#include <stdlib.h>

#include "scene.hh"
#include "hardware_context.hh"
#include "map_markers.hh"
#include "resource_sprite_renderer.hh"

enum
{
    FARM_MAP_SCENERY_BLOCK = 20,
    FARM_MAP_CROP_BLOCK = 24,
    FARM_MAP_SOIL_BLOCK = 28,
    FARM_MAP_PLOT_ORIGIN_X = 17,
    FARM_MAP_PLOT_ORIGIN_Y = 11,
    FARM_MAP_TILLED_ENTRY = 0x9186,
    FARM_MAP_WATERED_ENTRY = 0x9187,
    FARM_MAP_LAST_PLOT_TYPE = FIELD_PLOT_HUGE_STONE_BOTTOM_RIGHT,
    FARM_MAP_WINDOW_TILE = 0,
    FARM_MAP_DOGHOUSE_TILE = 22,
    FARM_MAP_MAILBOX_TILE = 26,
};

// Selection indices in gFarmStatusMapIndexedResourceArchive.
enum FarmMapMarkerId
{
    FARM_MAP_MARKER_PLAYER = 0,
    FARM_MAP_MARKER_DOG = 1,
    FARM_MAP_MARKER_BALL = 2,
    FARM_MAP_MARKER_SHIPPING_BASKET = 3,
    FARM_MAP_MARKER_HORSE = 4,
    FARM_MAP_MARKER_CHICKEN = 5,
    FARM_MAP_MARKER_CHICK = 6,
    FARM_MAP_MARKER_COW = 7,
    FARM_MAP_MARKER_SHEEP = 8,
    FARM_MAP_MARKER_EGG = 9,
    FARM_MAP_MARKER_CHEF = 10,
    FARM_MAP_MARKER_NAPPY = 11,
    FARM_MAP_MARKER_TIMID = 12,
    FARM_MAP_MARKER_HOGGY = 13,
    FARM_MAP_MARKER_STAID = 14,
    FARM_MAP_MARKER_BOLD = 15,
    FARM_MAP_MARKER_AQUA = 16,
    FARM_MAP_MARKER_APPLE = 17,
    FARM_MAP_MARKER_HONEY = 18,
    FARM_MAP_MARKER_WILD_DOG = 19,
};

// Matches the indoor marker origins emitted by CompileFarmMap.
enum FarmMapIndoorLocation
{
    FARM_MAP_INDOOR_FARMHOUSE,
    FARM_MAP_INDOOR_CHICKEN_COOP,
    FARM_MAP_INDOOR_BARN,
    FARM_MAP_INDOOR_HORSE_STABLE,
    FARM_MAP_INDOOR_COUNT,
};

struct GameStateSaveImage;

// Each row owns a range; its stateless allocator and capacity form the final subobject.
struct FarmMapScreenIndoorMarkerRow
{
    struct Allocator {
        Allocator() {}
        Allocator(Allocator const &) {}
    };
    struct Allocation {
        Allocator allocator;
        u32 * end;
        Allocation(Allocator const & value) : allocator(value), end(nullptr) {}
    };

    FarmMapScreenIndoorMarkerRow(Allocator const & value = Allocator())
        : first(nullptr), last(nullptr), allocation(value) {}
    ~FarmMapScreenIndoorMarkerRow()
    {
        if (first != nullptr)
            free(first);
    }

    u32 const * Begin() const { return first; }
    u32 const * End() const { return last; }
    bool Empty() const
    {
        bool empty = false;
        if (Begin() == End())
            empty = true;
        return empty;
    }

    u32 * first;
    u32 * last;
    Allocation allocation;
};

#pragma interface "farm_map_screen.hh"
struct FarmMapScreenIndoorMarkers
{
    FarmMapScreenIndoorMarkers();
    ~FarmMapScreenIndoorMarkers();
    // Three independently constructed rows; cleanup releases them in reverse order.
    FarmMapScreenIndoorMarkerRow general;
    FarmMapScreenIndoorMarkerRow livestock;
    FarmMapScreenIndoorMarkerRow poultry;
};

struct FarmMapScreenCore;

struct FarmMapScreenScene : AScene
{
    FarmMapScreenScene(GameStateSaveImage * image, SceneTransitionOwner next);
    virtual ~FarmMapScreenScene();
    virtual SceneTransitionOwner Run();
    FarmMapScreenCore * core;
};

struct FarmMapScreenCore : HardwareContext
{
    inline FarmMapScreenCore(GameStateSaveImage * image, SceneTransitionOwner next);
    void FadeIn();
    void FadeOut();
    void LoadTilemap(u32 screen_block, u8 const * compressed_tilemap);
    void CopyTilemapRect(u32 screen_block, u32 x, u32 y,
        u32 width, u32 height, u16 const * tilemap);
    void LoadGraphics();
    void ScrollAndDrawArrows(i32 dx, i32 dy);
    void AddLocationMarker(u32 map, i32 x, i32 y, u32 resource_entry);
    void AddIndoorMarkers(u32 building);
    void SetTilemapPalette(u32 screen_block, u32 x, u32 y,
        u32 width, u32 height, u32 palette);
    void RenderMarkers();

    GameStateSaveImage * save;
    SceneTransitionOwner continuation;
    i32 scroll_y;
    i32 scroll_x;
    ResourceSpriteRenderer renderer;
    IndexedResourceArchive arrow_archive;
    IndexedResourceHandle up_arrow;
    IndexedResourceHandle down_arrow;
    IndexedResourceHandle right_arrow;
    IndexedResourceHandle left_arrow;
    IndexedResourceArchive marker_archive;
    MapMarkers markers;
    // Farmhouse, chicken coop, barn, then horse stable; see AddLocationMarker.
    FarmMapScreenIndoorMarkers indoor_markers[FARM_MAP_INDOOR_COUNT];
};

struct FarmMapScreenIndoorMarkerOrigin
{
    u16 x;
    u16 y;
};

struct FarmMapScreenBuildingPreview
{
    u16 const * tilemaps[2]; // Regular and winter previews.
    u16 x;
    u16 y;
    u8 width;
    u8 height;
    u16 unused;
};

extern u16 const gFarmMapCoopLevel1PrimaryTilemap[];
extern u16 const gFarmMapCoopLevel0PrimaryTilemap[];
extern u16 const gFarmMapHouseLevel2PrimaryTilemap[];
extern u16 const gFarmMapHouseLevel1PrimaryTilemap[];
extern u16 const gFarmMapHouseLevel0PrimaryTilemap[];
extern u16 const gFarmMapBarnLevel1PrimaryTilemap[];
extern u16 const gFarmMapBarnLevel0PrimaryTilemap[];
extern u16 const gFarmMapCoopLevel1AlternateTilemap[];
extern u16 const gFarmMapCoopLevel0AlternateTilemap[];
extern u16 const gFarmMapHouseLevel2AlternateTilemap[];
extern u16 const gFarmMapHouseLevel1AlternateTilemap[];
extern u16 const gFarmMapHouseLevel0AlternateTilemap[];
extern u16 const gFarmMapBarnLevel1AlternateTilemap[];
extern u16 const gFarmMapBarnLevel0AlternateTilemap[];

extern FarmMapScreenIndoorMarkerOrigin const gFarmMapScreenIndoorMarkerOrigins[];
extern u16 const gFarmMapScreenTileLookup[];
extern FarmMapScreenBuildingPreview const gFarmMapScreenFarmHousePreviews[];
extern FarmMapScreenBuildingPreview const gFarmMapScreenCoopPreviews[];
extern FarmMapScreenBuildingPreview const gFarmMapScreenBarnPreviews[];

#endif // FARM_MAP_SCREEN_HH
