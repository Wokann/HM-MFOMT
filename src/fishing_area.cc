#include "constants/maps.h"
#include "fishing_area.hh"

extern char const gFishingAreaBadAlloc[] = "bad_alloc";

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
