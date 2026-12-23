#ifndef GUARD_CONSTANTS_MINES_H
#define GUARD_CONSTANTS_MINES_H

/* Both mines start at floor 0. Their map IDs start at different offsets in each game.
 * 两座矿场均从第 0 层开始，地图起始编号因版本而异。 */
enum MineKind
{
    MINE_SPRING = 0,
    MINE_LAKE = 1,
};

enum MineSpecialFloor
{
    MINE_UNDERGROUND_LAKE_FLOOR = 9,
    MINE_BOTTOM_FLOOR = 255,
};

enum MineFloorInterval
{
    MINE_LARGE_FLOOR_INTERVAL = 5,
    MINE_MEDIUM_FLOOR_INTERVAL = 3,
};

#endif // GUARD_CONSTANTS_MINES_H
