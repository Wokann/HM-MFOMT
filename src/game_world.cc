#include "game_world.hh"
#include "game_state.hh"
#include "field_item_data.hh"
#include "constants/field.h"

enum LargeObstacleQuadrant {
    OBSTACLE_TOP_LEFT,
    OBSTACLE_TOP_RIGHT,
    OBSTACLE_BOTTOM_LEFT,
    OBSTACLE_BOTTOM_RIGHT,
};

EC i32 GetLargeFieldPlotQuadrant(FieldPlot const & plot)
{
    switch (plot.GetContentsType()) {
    case FIELD_PLOT_STUMP_TOP_LEFT:
    case FIELD_PLOT_LARGE_STONE_TOP_LEFT:
    case FIELD_PLOT_HUGE_STONE_TOP_LEFT:
    default:
        return OBSTACLE_TOP_LEFT;
    case FIELD_PLOT_STUMP_TOP_RIGHT:
    case FIELD_PLOT_LARGE_STONE_TOP_RIGHT:
    case FIELD_PLOT_HUGE_STONE_TOP_RIGHT:
        return OBSTACLE_TOP_RIGHT;
    case FIELD_PLOT_STUMP_BOTTOM_LEFT:
    case FIELD_PLOT_LARGE_STONE_BOTTOM_LEFT:
    case FIELD_PLOT_HUGE_STONE_BOTTOM_LEFT:
        return OBSTACLE_BOTTOM_LEFT;
    case FIELD_PLOT_STUMP_BOTTOM_RIGHT:
    case FIELD_PLOT_LARGE_STONE_BOTTOM_RIGHT:
    case FIELD_PLOT_HUGE_STONE_BOTTOM_RIGHT:
        return OBSTACLE_BOTTOM_RIGHT;
    }
}

EC u32 GetLargeFieldPlotObstacleKind(FieldPlot const & plot)
{
    switch (plot.GetContentsType()) {
    case FIELD_PLOT_STUMP_TOP_LEFT:
    case FIELD_PLOT_STUMP_TOP_RIGHT:
    case FIELD_PLOT_STUMP_BOTTOM_LEFT:
    case FIELD_PLOT_STUMP_BOTTOM_RIGHT:
    default:
        return 0;
    case FIELD_PLOT_LARGE_STONE_TOP_LEFT:
    case FIELD_PLOT_LARGE_STONE_TOP_RIGHT:
    case FIELD_PLOT_LARGE_STONE_BOTTOM_LEFT:
    case FIELD_PLOT_LARGE_STONE_BOTTOM_RIGHT:
        return 1;
    case FIELD_PLOT_HUGE_STONE_TOP_LEFT:
    case FIELD_PLOT_HUGE_STONE_TOP_RIGHT:
    case FIELD_PLOT_HUGE_STONE_BOTTOM_LEFT:
    case FIELD_PLOT_HUGE_STONE_BOTTOM_RIGHT:
        return 2;
    }
}

EC bool ApplyToolHitToFieldItem(Farm & farm, FieldItemState & items, u32 index, i32 season,
    i32 power, bool hammer, GameSceneFieldItemToolResult & result)
{
    FieldItemInstance const & record = items.GetRecord(index);
    i32 minimum = 0;
    i32 remaining;
    if (hammer) {
        switch (record.kind) {
        case FIELD_ITEM_LARGE_STONE: minimum = 2; break;
        case FIELD_ITEM_HUGE_STONE: minimum = 7; break;
        default: goto failure;
        }
    } else {
        switch (record.kind) {
        case FIELD_ITEM_BRANCHES: break;
        case FIELD_ITEM_STUMP: minimum = 1; break;
        default: goto failure;
        }
    }

    // A valid target is accepted even if this hit does not remove it.
    result.rejected = false;
    remaining = power - minimum;
    if (remaining <= 0)
        goto failure;
    if (record.kind != FIELD_ITEM_BRANCHES)
        items.DecreaseResourceValue(index, remaining);
    if (record.kind != FIELD_ITEM_BRANCHES && items.GetResourceValue(index) != 0)
        goto failure;

    items.ClearAvailability(index, season);
    result.removed = true;
    result.x = record.x;
    result.y = record.y;
    switch (record.kind) {
    case FIELD_ITEM_STUMP:
        farm.AddStoredLumber(6);
        result.kind = GameSceneFieldItemToolResult::KIND_STUMP;
        break;
    case FIELD_ITEM_BRANCHES:
        farm.AddStoredLumber(1);
        result.kind = GameSceneFieldItemToolResult::KIND_BRANCHES;
        break;
    case FIELD_ITEM_LARGE_STONE:
        result.kind = GameSceneFieldItemToolResult::KIND_LARGE_STONE;
        break;
    case FIELD_ITEM_HUGE_STONE:
        result.kind = GameSceneFieldItemToolResult::KIND_HUGE_STONE;
        break;
    }
    return true;
failure:
    return false;
}
