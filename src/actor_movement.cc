#include "constants/entities.h"
#include "actor_movement.hh"

#include "random.hh"

extern "C" i32 GetRelativeFacing(i32 facing, i32 relative)
{
    // Invalid relative values fall through to the next absolute direction.
    switch (facing) {
    case FACING_DOWN:
        switch (relative) {
        case RELATIVE_FORWARD: return FACING_DOWN;
        case RELATIVE_LEFT: return FACING_RIGHT;
        case RELATIVE_RIGHT: return FACING_LEFT;
        case RELATIVE_BACK: return FACING_UP;
        }
    case FACING_UP:
        switch (relative) {
        case RELATIVE_FORWARD: return FACING_UP;
        case RELATIVE_LEFT: return FACING_LEFT;
        case RELATIVE_RIGHT: return FACING_RIGHT;
        case RELATIVE_BACK: return FACING_DOWN;
        }
    case FACING_LEFT:
        switch (relative) {
        case RELATIVE_FORWARD: return FACING_LEFT;
        case RELATIVE_LEFT: return FACING_DOWN;
        case RELATIVE_RIGHT: return FACING_UP;
        case RELATIVE_BACK: return FACING_RIGHT;
        }
    case FACING_RIGHT:
        switch (relative) {
        case RELATIVE_FORWARD: return FACING_RIGHT;
        case RELATIVE_LEFT: return FACING_UP;
        case RELATIVE_RIGHT: return FACING_DOWN;
        case RELATIVE_BACK: return FACING_LEFT;
        }
    }
    return facing;
}

u32 SelectActorBehaviorTimingIndex(ActorBehaviorTiming const * entries,
    u32 count)
{
    u32 value = RandomBelow(100);
    u32 index = 0;
    u32 sum = entries[0].weight;

    while (value >= sum)
    {
        index++;

        if (index < count)
            sum += entries[index].weight;
        else
        {
            index = 0;
            break;
        }
    }

    return index;
}

void ActorMovementBounds::RefreshDown()
{
    down_limit = max_distance;
    ClipMapTerrainMovement(terrain, box, &down_limit, 0, 0, 0);
    down_probe_clear = y_probe != 0 ? !IsMapTerrainBoxBlocked(terrain, box.Moved(0, down_limit + y_probe)) : false;
}

void ActorMovementBounds::RefreshUp()
{
    up_limit = -max_distance;
    ClipMapTerrainMovement(terrain, box, 0, &up_limit, 0, 0);
    up_probe_clear = y_probe != 0 ? !IsMapTerrainBoxBlocked(terrain, box.Moved(0, up_limit - y_probe)) : false;
}

void ActorMovementBounds::RefreshLeft()
{
    left_limit = -max_distance;
    ClipMapTerrainMovement(terrain, box, 0, 0, &left_limit, 0);
    left_probe_clear = x_probe != 0 ? !IsMapTerrainBoxBlocked(terrain, box.Moved(left_limit - x_probe, 0)) : false;
}

void ActorMovementBounds::RefreshRight()
{
    right_limit = max_distance;
    ClipMapTerrainMovement(terrain, box, 0, 0, 0, &right_limit);
    right_probe_clear = x_probe != 0 ? !IsMapTerrainBoxBlocked(terrain, box.Moved(right_limit + x_probe, 0)) : false;
}

ActorMovementBounds ActorMovementBounds::Empty()
{
    ActorMovementBounds result;
    result.down_probe_clear = true;
    result.up_probe_clear = true;
    result.left_probe_clear = true;
    result.right_probe_clear = true;
    return result;
}

void ActorMovementBounds::ClipAgainstBox(Box const & other, u32 clear_flags)
{
    if (box.x1 < other.x2 && other.x1 < box.x2) {
        i32 dy = box.y2 - other.y1;
        if (dy <= 0 && dy + GetDown() > 0) {
            down_limit = -dy;
            if (clear_flags == 1)
                down_probe_clear = false;
        }
        dy = box.y1 - other.y2;
        if (dy >= 0 && dy + GetUp() < 0) {
            up_limit = -dy;
            if (clear_flags == 1)
                up_probe_clear = false;
        }
    }
    if (box.y1 < other.y2 && other.y1 < box.y2) {
        i32 dx = box.x1 - other.x2;
        if (dx >= 0 && dx + GetLeft() < 0) {
            left_limit = -dx;
            if (clear_flags == 1)
                left_probe_clear = false;
        }
        dx = box.x2 - other.x1;
        if (dx <= 0 && dx + GetRight() > 0) {
            right_limit = -dx;
            if (clear_flags == 1)
                right_probe_clear = false;
        }
    }
}

void TerrainMovementBounds::RefreshDown()
{
    down_limit = max_distance;
    ClipMapTerrainMovementIgnoringWater(terrain, box, &down_limit, 0, 0, 0);
}

void TerrainMovementBounds::RefreshUp()
{
    up_limit = -max_distance;
    ClipMapTerrainMovementIgnoringWater(terrain, box, 0, &up_limit, 0, 0);
}

void TerrainMovementBounds::RefreshLeft()
{
    left_limit = -max_distance;
    ClipMapTerrainMovementIgnoringWater(terrain, box, 0, 0, &left_limit, 0);
}

void TerrainMovementBounds::RefreshRight()
{
    right_limit = max_distance;
    ClipMapTerrainMovementIgnoringWater(terrain, box, 0, 0, 0, &right_limit);
}

extern "C" i32 SelectApproachFacing(i32 x, i32 y, i32 target_x, i32 target_y,
    ActorMovementBounds & limits, i32 facing)
{
    i32 dx = target_x - x;
    i32 dy = target_y - y;
    i32 abs_x = dx >= 0 ? dx : -dx;
    i32 abs_y = dy >= 0 ? dy : -dy;
    // Bias towards an axis only when its displacement exceeds the 3:2 ratio.
    i32 axis_bias = 0;
    if (abs_x * 2 > abs_y * 3)
        axis_bias = 1;
    else if (abs_x * 3 < abs_y * 2)
        axis_bias = -1;
    i32 choices[RELATIVE_FACING_COUNT];
    i32 best_score = 0x7FFFFFFF;
    u32 choice_count = 0;
    for (i32 next_relative = RELATIVE_FORWARD; next_relative < RELATIVE_FACING_COUNT; ++next_relative) {
        i32 relative = next_relative;
        i32 direction = GetRelativeFacing(facing, relative);
        bool wrong_direction = true;
        bool dominant_axis = false;
        bool blocked = true;
        switch (direction) {
        case FACING_DOWN:
            wrong_direction = dy <= 0;
            dominant_axis = axis_bias < 0;
            blocked = limits.GetDown() == 0 && !limits.GetDownProbeFlag();
            break;
        case FACING_UP:
            wrong_direction = dy >= 0;
            dominant_axis = axis_bias < 0;
            blocked = limits.GetUp() == 0 && !limits.GetUpProbeFlag();
            break;
        case FACING_LEFT:
            wrong_direction = dx >= 0;
            dominant_axis = axis_bias > 0;
            blocked = limits.GetLeft() == 0 && !limits.GetLeftProbeFlag();
            break;
        case FACING_RIGHT:
            wrong_direction = dx <= 0;
            dominant_axis = axis_bias > 0;
            blocked = limits.GetRight() == 0 && !limits.GetRightProbeFlag();
            break;
        }
        i32 sign = wrong_direction ? 1 : -1;
        i32 penalty = blocked ? 8 : 0;
        i32 order_penalty;
        switch (relative) {
        case RELATIVE_FORWARD: order_penalty = 0; break;
        case RELATIVE_LEFT:
        case RELATIVE_RIGHT: order_penalty = 1; break;
        case RELATIVE_BACK:
        default: order_penalty = 2; break;
        }
        i32 score = penalty + (dominant_axis ? sign * 2 : sign) + order_penalty;
        if (score == best_score) {
            choices[choice_count++] = direction;
        } else if (score < best_score) {
            choices[0] = direction;
            choice_count = 1;
            best_score = score;
        }
    }
    return choices[choice_count > 1 ? RandomBelow(choice_count) : 0];
}

extern "C" i32 SelectRetreatFacing(i32 x, i32 y, i32 target_x, i32 target_y,
    ActorMovementBounds & limits, i32 facing)
{
    i32 dx = target_x - x;
    i32 dy = target_y - y;
    i32 abs_x = dx >= 0 ? dx : -dx;
    i32 abs_y = dy >= 0 ? dy : -dy;
    i32 axis_bias = 0;
    if (abs_x * 2 > abs_y * 3)
        axis_bias = 1;
    else if (abs_x * 3 < abs_y * 2)
        axis_bias = -1;
    i32 choices[RELATIVE_FACING_COUNT];
    i32 best_score = 0x7FFFFFFF;
    u32 choice_count = 0;
    for (i32 next_relative = RELATIVE_FORWARD; next_relative < RELATIVE_FACING_COUNT; ++next_relative) {
        i32 relative = next_relative;
        i32 direction = GetRelativeFacing(facing, relative);
        bool wrong_direction = true;
        bool dominant_axis = false;
        bool blocked = true;
        switch (direction) {
        case FACING_DOWN:
            wrong_direction = dy <= 0;
            dominant_axis = axis_bias < 0;
            blocked = limits.GetDown() == 0 && !limits.GetDownProbeFlag();
            break;
        case FACING_UP:
            wrong_direction = dy >= 0;
            dominant_axis = axis_bias < 0;
            blocked = limits.GetUp() == 0 && !limits.GetUpProbeFlag();
            break;
        case FACING_LEFT:
            wrong_direction = dx >= 0;
            dominant_axis = axis_bias > 0;
            blocked = limits.GetLeft() == 0 && !limits.GetLeftProbeFlag();
            break;
        case FACING_RIGHT:
            wrong_direction = dx <= 0;
            dominant_axis = axis_bias > 0;
            blocked = limits.GetRight() == 0 && !limits.GetRightProbeFlag();
            break;
        }
        i32 sign = wrong_direction ? -1 : 1;
        i32 penalty = blocked ? 8 : 0;
        i32 order_penalty;
        switch (relative) {
        case RELATIVE_FORWARD: order_penalty = 0; break;
        case RELATIVE_LEFT:
        case RELATIVE_RIGHT: order_penalty = 1; break;
        case RELATIVE_BACK:
        default: order_penalty = 2; break;
        }
        i32 score = penalty + (dominant_axis ? sign * 2 : sign) + order_penalty;
        if (score == best_score) {
            choices[choice_count++] = direction;
        } else if (score < best_score) {
            choices[0] = direction;
            choice_count = 1;
            best_score = score;
        }
    }
    return choices[choice_count > 1 ? RandomBelow(choice_count) : 0];
}
