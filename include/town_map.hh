#ifndef TOWN_MAP_HH
#define TOWN_MAP_HH

#include "constants/maps.h"
#include "prelude.h"
#include "gbaio.h"
#include "red_black_tree.hh"
#include "allocation_failure.hh"
#include "utility/fixed_str.hh"
#include <stdlib.h>

// Both lookup records and tree keys store a four-byte-aligned pair of
// screen coordinates. The final two bytes are padding, not another field.
struct ALIGN(4) TownMapMarkerPosition {
    u8 x;
    u8 y;

    bool operator<(TownMapMarkerPosition const & other) const
    {
        return x < other.x || (!(other.x < x) && y < other.y);
    }
};

EXTERN_C

struct TownMapHotspot
{
    char const * primary_text;
    char const * alternate_text;
    u32 map_id;
    u16 map_x;
    u16 map_y;
    u8 min_cursor_x;
    u8 min_cursor_y;
    u8 max_cursor_x;
    u8 max_cursor_y;
};

// Native Town Map selection scans each subtable until its all-zero record.
struct TownMapAreaBounds
{
    u16 min_x;
    u16 min_y;
    u16 max_x;
    u16 max_y;
    TownMapMarkerPosition marker_position;
};

enum
{
    TOWN_MAP_MARKER_SPACING = 8,
    TOWN_MAP_DISPLAY_FLAGS =
        DISPCNT_BG2_ON | DISPCNT_BG3_ON | DISPCNT_OBJ_ON | DISPCNT_OBJ_1D_MAP,
    TOWN_MAP_CLOCK_BLOCK = 28,
    TOWN_MAP_OVERLAY_BLOCK = 29,
    TOWN_MAP_BASE_BLOCK = 30,
    TOWN_MAP_AREA_LOOKUP_COUNT = MAP_SPRING_MINE_FLOOR_0,
};

enum TownMapHotspotIndex {
    TOWN_MAP_HOTSPOT_MOUNTAIN_COTTAGE = 0,
    TOWN_MAP_HOTSPOT_SEASIDE_COTTAGE = 1,
    TOWN_MAP_HOTSPOT_TOWN_COTTAGE = 2,
    TOWN_MAP_HOTSPOT_CLOCK_SEASON = 3,
    TOWN_MAP_HOTSPOT_CLOCK_DATE = 4,
    TOWN_MAP_HOTSPOT_CLOCK_WEEKDAY = 5,
    TOWN_MAP_HOTSPOT_CLOCK_TIME = 6,
    TOWN_MAP_HOTSPOT_CLOCK_WEATHER = 7,
    TOWN_MAP_HOTSPOT_CLOCK = 8,
    TOWN_MAP_HOTSPOT_BASIL_HOUSE = 9,
    TOWN_MAP_HOTSPOT_LIBRARY = 10,
    TOWN_MAP_HOTSPOT_ELLEN_HOUSE = 11,
    TOWN_MAP_HOTSPOT_MAYOR_HOUSE = 12,
    TOWN_MAP_HOTSPOT_SUPERMARKET = 13,
    TOWN_MAP_HOTSPOT_CLINIC = 14,
    TOWN_MAP_HOTSPOT_CHURCH = 15,
    TOWN_MAP_HOTSPOT_WINERY = 16,
    TOWN_MAP_HOTSPOT_WINE_CELLAR = 17,
    TOWN_MAP_HOTSPOT_INN = 18,
    TOWN_MAP_HOTSPOT_HARVEST_SPRITES_HOME = 19,
    TOWN_MAP_HOTSPOT_ZACK_HOUSE = 20,
    TOWN_MAP_HOTSPOT_SEASIDE_LODGE = 21,
    TOWN_MAP_HOTSPOT_BLACKSMITH = 22,
    TOWN_MAP_HOTSPOT_YODEL_RANCH = 23,
    TOWN_MAP_HOTSPOT_POULTRY_FARM = 24,
    TOWN_MAP_HOTSPOT_WOODCUTTER_HOUSE = 25,
    TOWN_MAP_HOTSPOT_LAKE_MINE = 26,
    TOWN_MAP_HOTSPOT_SPRING_MINE = 27,
    TOWN_MAP_HOTSPOT_HOT_SPRING = 28,
    TOWN_MAP_HOTSPOT_FARM = 29,
    TOWN_MAP_HOTSPOT_NORTH_SIDE_TOWN = 30,
    TOWN_MAP_HOTSPOT_BEHIND_CHURCH = 31,
    TOWN_MAP_HOTSPOT_ROSE_SQUARE = 32,
    TOWN_MAP_HOTSPOT_MINERAL_BEACH = 33,
    TOWN_MAP_HOTSPOT_SOUTH_SIDE_TOWN_UPPER = 34,
    TOWN_MAP_HOTSPOT_SOUTH_SIDE_TOWN_LOWER = 35,
    TOWN_MAP_HOTSPOT_FOREST_UPPER = 36,
    TOWN_MAP_HOTSPOT_FOREST_LOWER = 37,
    TOWN_MAP_HOTSPOT_MOTHERS_HILL_SUMMIT = 38,
    TOWN_MAP_HOTSPOT_MOTHERS_HILL_MIDDLE = 39,
    TOWN_MAP_HOTSPOT_COUNT,
};

enum TownMapMarkerIndex {
    TOWN_MAP_MARKER_PLAYER,
    TOWN_MAP_MARKER_DOG,
    TOWN_MAP_MARKER_BALL,
    TOWN_MAP_MARKER_SHIPPING_BASKET,
    TOWN_MAP_MARKER_COUNT,
};

struct TownMapAreaLookup
{
    TownMapMarkerPosition marker_position;
    TownMapAreaBounds const * bounds;
};

extern TownMapHotspot const gTownMapHotspots[TOWN_MAP_HOTSPOT_COUNT];
extern u16 const gTownMapResourceIds[];
extern TownMapAreaLookup const gTownMapAreaLookup[TOWN_MAP_AREA_LOOKUP_COUNT];
extern TownMapAreaLookup const gTownMapAreaLookupFallback_SpringMine;
extern TownMapAreaLookup const gTownMapAreaLookupFallback_LakeMine;

void CopyBgMap30x13(void const *, u32 map_block, u16 const * source);

void CopyBgMapRect(
    void const *,
    u32 map_block,
    u32 x,
    u32 y,
    u32 width,
    u32 height,
    u16 const * source);

bool TownMapHotspotContains(
    void const *, u32 cursor_x, u32 cursor_y, TownMapHotspot const * hotspot);

EXTERN_C_END

extern char const gText_TownMap_LibraryOpeningHours[];
extern char const gText_TownMap_KaiSeasideLodgeDescription_2[];
extern char const gText_TownMap_MineralBeachDescription_2[];
extern char const gText_TownMap_PlayerFarmNameSuffix[];
extern char const gText_TownMap_PlayerFarmDescription[];
extern char const gText_TownMap_PlayerFarmLabel[];
extern char const gText_TownMap_MountainCottageLabel[];
extern char const gText_TownMap_SeasideCottageLabel[];
extern char const gText_TownMap_TownCottageLabel[];
extern char const gText_TownMap_TimeWindowSeasonDescription[];
extern char const gText_TownMap_TimeWindowDateDescription[];
extern char const gText_TownMap_TimeWindowDayDescription[];
extern char const gText_TownMap_TimeWindowTimeDescription[];
extern char const gText_TownMap_TimeWindowWeatherDescription[];
extern char const gText_TownMap_TimeWindowLabel[];
extern char const gText_TownMap_BasilHouseLabel[];
extern char const gText_TownMap_MaryLibraryDescription[];
extern char const gText_TownMap_MaryLibraryHours[];
extern char const gText_TownMap_EllenHouseLabel[];
extern char const gText_TownMap_MayorHouseLabel[];
extern char const gText_TownMap_SupermarketDescription[];
extern char const gText_TownMap_SupermarketHours[];
extern char const gText_TownMap_MineralClinicDescription[];
extern char const gText_TownMap_MineralClinicHours[];
extern char const gText_TownMap_ChurchDescription[];
extern char const gText_TownMap_ChurchHours[];
extern char const gText_TownMap_AjaWineryDescription[];
extern char const gText_TownMap_AjaWineryHours[];
extern char const gText_TownMap_DukeCellarLabel[];
extern char const gText_TownMap_DougsInnDescription[];
extern char const gText_TownMap_DougsInnHours[];
extern char const gText_TownMap_HarvestSpritesHomeDescription[];
extern char const gText_TownMap_HarvestSpritesHomeHours[];
extern char const gText_TownMap_ZackHouseDescription[];
extern char const gText_TownMap_ZackHouseLabel[];
extern char const gText_TownMap_KaiSeasideLodgeDescription[];
extern char const gText_TownMap_KaiSeasideLodgeHours[];
extern char const gText_TownMap_SaibaraBlacksmithDescription[];
extern char const gText_TownMap_SaibaraBlacksmithHours[];
extern char const gText_TownMap_YodelFarmDescription[];
extern char const gText_TownMap_YodelFarmHours[];
extern char const gText_TownMap_PoultryFarmDescription[];
extern char const gText_TownMap_PoultryFarmHours[];
extern char const gText_TownMap_WoodcutterHouseDescription[];
extern char const gText_TownMap_WoodcutterHouseHours[];
extern char const gText_TownMap_LakeMineDescription[];
extern char const gText_TownMap_LakeMineLabel[];
extern char const gText_TownMap_SpringMineDescription[];
extern char const gText_TownMap_SpringMineLabel[];
extern char const gText_TownMap_HotSpringDescription[];
extern char const gText_TownMap_HotSpringLabel[];
extern char const gText_TownMap_Empty[];
extern char const gText_TownMap_NorthMineralTownDescription[];
extern char const gText_TownMap_NorthMineralTownLabel[];
extern char const gText_TownMap_RearChurchDescription[];
extern char const gText_TownMap_RearChurchLabel[];
extern char const gText_TownMap_RoseSquareDescription[];
extern char const gText_TownMap_RoseSquareLabel[];
extern char const gText_TownMap_MineralBeachDescription[];
extern char const gText_TownMap_MineralBeachLabel[];
extern char const gText_TownMap_SouthMineralTownDescription[];
extern char const gText_TownMap_SouthMineralTownLabel[];
extern char const gText_TownMap_ForestDescription[];
extern char const gText_TownMap_ForestLabel[];
extern char const gText_TownMap_MothersHillPeakDescription[];
extern char const gText_TownMap_MothersHillPeakLabel[];
extern char const gText_TownMap_MothersHillDescription[];
extern char const gText_TownMap_MothersHillLabel[];

// Plain inline container helpers are not part of the virtual interface's
// explicitly emitted standalone methods.
#include "map_markers.hh"

struct TownMapMarkerCountEntry {
    TownMapMarkerPosition position;
    u8 count;
};

struct TownMapMarkerStoredEntry {
    TownMapMarkerPosition const position;
    u8 count;
    TownMapMarkerStoredEntry(TownMapMarkerCountEntry const & value)
        : position(value.position), count(value.count) {}
    static void * operator new(size_t, void * storage) throw() { return storage; }
};

struct TownMapMarkerNode : RedBlackTreeNode {
    typedef TownMapMarkerStoredEntry StoredEntry;
    StoredEntry entry;
};

struct TownMapMarkerIterator;

struct TownMapMarkerCounts {
    inline ~TownMapMarkerCounts();
    TownMapMarkerIterator InsertWithHint(TownMapMarkerIterator const & hint,
        TownMapMarkerCountEntry const & entry);

    u32 tree_prefix;
    RedBlackTreeNode * header;
    u32 node_count;
    u32 tree_trailer;
};

struct TownMapMarkerIterator {
    TownMapMarkerIterator() {}
    explicit TownMapMarkerIterator(RedBlackTreeNode * value) : node(value) {}
    TownMapMarkerIterator(TownMapMarkerIterator const & other) : node(other.node) {}
    RedBlackTreeNode * node;
};

inline bool operator==(TownMapMarkerIterator const & first, TownMapMarkerIterator const & second)
{
    return first.node == second.node;
}

struct TownMapMarkerInsertResult {
    TownMapMarkerInsertResult(TownMapMarkerIterator const & position, bool success)
        : iterator(position), inserted(success) {}
    TownMapMarkerIterator iterator;
    bool inserted;
};

#pragma interface "town_map.hh"
#include "scene.hh"
#include "actor.hh"
#include "hardware_context.hh"
#include "ui_state.hh"
#include "map_clock_status.hh"
#include "resource_sprite_renderer.hh"

struct GameStateSaveImage;
struct TownMapUiCore;

// The native UI owns its core and returns the result-bearing continuation.
struct TownMapUiScene : AScene {
    TownMapUiScene(GameStateSaveImage * image, SceneTransitionOwner next, u32 allow_teleport);
    virtual ~TownMapUiScene();
    virtual SceneTransitionOwner Run();
    TownMapUiCore * core;
};

// Construction is inlined in the native TownMapUiScene constructor. The core
// members own their containers and borrowed resource lifetimes.
struct TownMapUiCore : HardwareContext {

    GameStateSaveImage * save;
    SceneTransitionOwner continuation;
    u32 allow_teleport;
    u8 show_alternate_text;
    UiStateOwner ui;
    MapClockStatusHudContent clock;
    ResourceSpriteRenderer renderer;
    IndexedResourceArchive cursor_archive;
    IndexedResourceGroupResult cursor_group;
    IndexedResourceHandle cursor;
    i32 cursor_x;
    i32 cursor_y;
    i32 current_hotspot;
    // Appends are capped at 127 bytes, leaving the C string terminator.
    FixedStr<127> farm_description;
    FixedStr<127> farm_label;
    char const * description_text;
    IndexedResourceArchive marker_archive;
    MapMarkers markers;
    TownMapMarkerCounts marker_counts;
};


EXTERN_C

void FadeInTownMap(TownMapUiCore * core);
void FadeOutTownMap(TownMapUiCore * core);
void DrawTownMap(TownMapUiCore * core);
void UpdateTownMapUi(TownMapUiCore * core);

void AddTownMapMarker(TownMapUiCore * core, Location const * location, u32 resource_id);
void EraseTownMapMarkerNodes(TownMapMarkerCounts * counts, TownMapMarkerNode * node);
// The iterator copy constructor gives the native return-storage ABI.
TownMapMarkerIterator InsertTownMapMarkerNode(TownMapMarkerCounts * counts,
    RedBlackTreeNode * position, RedBlackTreeNode * parent,
    TownMapMarkerCountEntry const & entry, RedBlackTreeNode * right_hint);
TownMapMarkerInsertResult InsertTownMapMarkerCount(TownMapMarkerCounts * counts,
    TownMapMarkerCountEntry const * entry);


EXTERN_C_END


#include "town_map_transition.hh"


// Delay folding the legacy Thumb address dependencies until register allocation.
// These adjustments are zero and do not change the address or counter value.
#define TOWN_MAP_HALFWORD_DEPENDENCY(value) (((u32)(u16)(uptr)(value)) >> 16)
#define TOWN_MAP_BYTE_DEPENDENCY(value) (((u32)(u8)(uptr)(value)) >> 8)

// Location results reuse the cursor group storage once the markers have loaded.
#define TOWN_MAP_LOCATION_SLOT(state) ((state).cursor.cursor_group + offsetof(IndexedResourceGroupResult, tiles))

#endif // TOWN_MAP_HH
