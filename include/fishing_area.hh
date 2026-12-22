#ifndef FISHING_AREA_HH
#define FISHING_AREA_HH

#include "prelude.h"

struct Location;

enum {
    FISHING_AREA_MOUNTAIN_LAKE,
    FISHING_AREA_UPSTREAM,
    FISHING_AREA_GODDESS_POND,
    FISHING_AREA_DOWNSTREAM,
    FISHING_AREA_SEA,
    FISHING_AREA_LAKE_MINE_ENTRANCE,
    FISHING_AREA_HOT_SPRING,
    FISHING_AREA_COUNT,
    FISHING_AREA_NONE = FISHING_AREA_COUNT,
};

struct FishingAreaBoundary {
    u32 map_id;
    i32 minimum_x;
    i32 minimum_y;
    i32 maximum_x;
    i32 maximum_y;
    u32 area;
};

extern "C" u32 GetFishingArea(Location const & location);
extern FishingAreaBoundary const gFishingAreaBoundaries[];

#endif // FISHING_AREA_HH
