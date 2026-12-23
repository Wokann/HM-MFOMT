#include "constants/maps.h"
#include "fishing_area.hh"
#include "actor.hh"

FishingAreaBoundary const gFishingAreaBoundaries[] = {
#include "generated/maps/fishing.inc"
};

// Coordinates are signed pixels / 8; rectangles include both endpoints.
extern "C" u32 GetFishingArea(Location const & location)
{
    u32 result = FISHING_AREA_NONE;
    i32 x = location.x / 8;
    i32 y = location.y / 8;
    for (i32 index = 0; index < static_cast<i32>(ARRAY_COUNT(gFishingAreaBoundaries)); ++index) {
        if (location.map == gFishingAreaBoundaries[index].map_id
            && x >= gFishingAreaBoundaries[index].minimum_x
            && x <= gFishingAreaBoundaries[index].maximum_x
            && y >= gFishingAreaBoundaries[index].minimum_y
            && y <= gFishingAreaBoundaries[index].maximum_y) {
            result = gFishingAreaBoundaries[index].area;
            break;
        }
    }
    return result;
}
