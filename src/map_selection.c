#include "map_selection.h"
#include "constants/calendar.h"
#include "constants/maps.h"
#include "constants/mines.h"

u32 SelectMapDataId(i32 map, u32 season, u32 house, u32 coop, u32 barn)
{
    if (((u32)map - MAP_SPRING_MINE_FLOOR_0) <=
        MAP_LAKE_MINE_FLOOR_255 - MAP_SPRING_MINE_FLOOR_0) {
        u32 floor;
        enum MineKind mine_kind;
        if (map > MAP_SPRING_MINE_FLOOR_255) {
            floor = map - MAP_LAKE_MINE_FLOOR_0;
            mine_kind = MINE_LAKE;
        } else {
            floor = map - MAP_SPRING_MINE_FLOOR_0;
            mine_kind = MINE_SPRING;
        }
        if (floor == 0)
            return MAP_DATA_MINE_STARTING_FLOOR;
        if (floor == MINE_UNDERGROUND_LAKE_FLOOR && mine_kind == MINE_LAKE)
            return MAP_DATA_LAKE_MINE_UNDERGROUND_LAKE;
        if (floor % MINE_LARGE_FLOOR_INTERVAL == 0)
            return MAP_DATA_MINE_FLOOR_MULTIPLE_OF_FIVE;
        if (floor % MINE_MEDIUM_FLOOR_INTERVAL == 0)
            return MAP_DATA_MINE_FLOOR_MULTIPLE_OF_THREE;
        return MAP_DATA_MINE_STANDARD_FLOOR;
    }

    switch (map) {
#include "generated/maps/locations.inc"
    }
    return MAP_DATA_FARM;
}
