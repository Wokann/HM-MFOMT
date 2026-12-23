#include "map_selection.h"
#include "constants/calendar.h"
#include "constants/maps.h"

u32 SelectMapDataId(i32 map, u32 season, u32 house, u32 coop, u32 barn)
{
    if (((u32)map - MAP_SPRING_MINE_FLOOR_0) <=
        MAP_LAKE_MINE_FLOOR_255 - MAP_SPRING_MINE_FLOOR_0) {
        u32 floor;
        u32 mine_type; // 0: Spring Mine, 1: Lake Mine.
        if (map > MAP_SPRING_MINE_FLOOR_255) {
            floor = map - MAP_LAKE_MINE_FLOOR_0;
            mine_type = 1;
        } else {
            floor = map - MAP_SPRING_MINE_FLOOR_0;
            mine_type = 0;
        }
        if (floor == 0)
            return MAP_DATA_MINE_STARTING_FLOOR;
        if (floor == 9 && mine_type == 1)
            return MAP_DATA_LAKE_MINE_UNDERGROUND_LAKE;
        if (floor % 5 == 0)
            return MAP_DATA_MINE_FLOOR_MULTIPLE_OF_FIVE;
        if (floor % 3 == 0)
            return MAP_DATA_MINE_FLOOR_MULTIPLE_OF_THREE;
        return MAP_DATA_MINE_STANDARD_FLOOR;
    }

    switch (map) {
#include "generated/maps/locations.inc"
    }
    return MAP_DATA_FARM;
}
