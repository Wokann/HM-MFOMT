#include "constants/maps.h"
#include "fishing_area.hh"
#include "actor.hh"

FishingAreaBoundary const gFishingAreaBoundaries[] = {
    { MAP_MOTHERS_HILL_MIDDLE,  33 , 42,  72, 68, FISHING_AREA_MOUNTAIN_LAKE      },
    { MAP_MOTHERS_HILL_MIDDLE,  53 , 32, 125, 41, FISHING_AREA_UPSTREAM           },
    { MAP_MOTHERS_HILL_MIDDLE,  117, 42, 149, 51, FISHING_AREA_GODDESS_POND       },
    { MAP_FARM               ,  0  , 47, 127, 87, FISHING_AREA_DOWNSTREAM         },
    { MAP_MINERAL_BEACH      ,  25 ,  0,  63, 73, FISHING_AREA_SEA                },
    { MAP_LAKE_MINE_ENTRANCE ,  1  ,  0,  28, 10, FISHING_AREA_LAKE_MINE_ENTRANCE },
    { MAP_MOTHERS_HILL_MIDDLE,  110, 56, 117, 61, FISHING_AREA_HOT_SPRING         },
    { MAP_SOUTH_SIDE_TOWN    ,  32 , 58, 172, 63, FISHING_AREA_DOWNSTREAM         },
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
