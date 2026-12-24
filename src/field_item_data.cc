#include "field_item_data.hh"
#include "actor_bounds.hh"
#include "constants/articles.h"
#include "constants/calendar.h"
#include "constants/food.h"

FieldItemState::FieldItemState() {}

void FieldItemState::Reset()
{
    for (int i = 0; i < AVAILABILITY_BYTES; ++i)
        availability[i].bits = 0xFF;

    shared_durability_00 = LARGE_STONE_OR_STUMP_DURABILITY;
    shared_durability_01 = LARGE_STONE_OR_STUMP_DURABILITY;
    shared_durability_02 = LARGE_STONE_OR_STUMP_DURABILITY;
    shared_durability_03 = LARGE_STONE_OR_STUMP_DURABILITY;
    shared_durability_04 = LARGE_STONE_OR_STUMP_DURABILITY;
    shared_durability_05 = LARGE_STONE_OR_STUMP_DURABILITY;
    shared_durability_06 = LARGE_STONE_OR_STUMP_DURABILITY;
    shared_durability_07 = LARGE_STONE_OR_STUMP_DURABILITY;
    shared_durability_08 = LARGE_STONE_OR_STUMP_DURABILITY;
    shared_durability_09 = LARGE_STONE_OR_STUMP_DURABILITY;
    shared_durability_10 = LARGE_STONE_OR_STUMP_DURABILITY;
    shared_durability_11 = LARGE_STONE_OR_STUMP_DURABILITY;
    shared_durability_12 = LARGE_STONE_OR_STUMP_DURABILITY;
    shared_durability_13 = HUGE_STONE_DURABILITY;
    shared_durability_14 = HUGE_STONE_DURABILITY;
}

RucksackItem FieldItemState::PickUp(u32 map, Box const & area, int season)
{
    RucksackItem item;
    int index = Find(map, area, season);
    if (index < 0)
        return item;

    i32 kind = gFieldItemRecords[index].kind;
    if (kind > FIELD_ITEM_BRANCHES)
        return item;

    if (kind <= FIELD_ITEM_APPLE)
    {
        u32 id = ITEM_FOOD_BAMBOO_SHOOT;
        switch (kind)
        {
        case FIELD_ITEM_BAMBOO_SHOOT: id = ITEM_FOOD_BAMBOO_SHOOT; break;
        case FIELD_ITEM_WILD_GRAPES: id = ITEM_FOOD_WILD_GRAPES; break;
        case FIELD_ITEM_MUSHROOM: id = ITEM_FOOD_MUSHROOM; break;
        case FIELD_ITEM_POISONOUS_MUSHROOM: id = ITEM_FOOD_POISONOUS_MUSHROOM; break;
        case FIELD_ITEM_TRUFFLE: id = ITEM_FOOD_TRUFFLE; break;
        case FIELD_ITEM_BLUE_GRASS: id = ITEM_FOOD_BLUE_GRASS; break;
        case FIELD_ITEM_GREEN_GRASS: id = ITEM_FOOD_GREEN_GRASS; break;
        case FIELD_ITEM_RED_GRASS: id = ITEM_FOOD_RED_GRASS; break;
        case FIELD_ITEM_YELLOW_GRASS: id = ITEM_FOOD_YELLOW_GRASS; break;
        case FIELD_ITEM_ORANGE_GRASS: id = ITEM_FOOD_ORANGE_GRASS; break;
        case FIELD_ITEM_PURPLE_GRASS: id = ITEM_FOOD_PURPLE_GRASS; break;
        case FIELD_ITEM_INDIGO_GRASS: id = ITEM_FOOD_INDIGO_GRASS; break;
        case FIELD_ITEM_WHITE_GRASS: id = ITEM_FOOD_WHITE_GRASS; break;
        case FIELD_ITEM_APPLE: id = ITEM_FOOD_APPLE; break;
        }
        item = RucksackItem(Food(id));
    }
    else
    {
        u32 id = ITEM_ARTICLE_FLOWER_MOON_DROP;
        switch (kind)
        {
        case FIELD_ITEM_MOON_DROP: id = ITEM_ARTICLE_FLOWER_MOON_DROP; break;
        case FIELD_ITEM_PINK_CAT: id = ITEM_ARTICLE_FLOWER_PINK_CAT; break;
        case FIELD_ITEM_MAGIC_BLUE: id = ITEM_ARTICLE_FLOWER_MAGIC_BLUE; break;
        case FIELD_ITEM_TOY: id = ITEM_ARTICLE_FLOWER_TOY; break;
        case FIELD_ITEM_BRANCHES: id = ITEM_ARTICLE_BRANCHES; break;
        }
        item = RucksackItem(Article(id));
    }
    ClearAvailability(index, season);
    return item;
}

void FieldItemState::ClearAvailability(u32 index, int season)
{
    u32 bit = GetAvailabilityIndex(index, season);
    u32 byte = bit >> 3;
    if (byte <= 6)
        availability[byte].bits &= ~(1 << (bit & 7));
}

FieldItemInstance FieldItemState::GetRecord(u32 index) const
{
    FieldItemInstance result;
    result.kind = gFieldItemRecords[index].kind;
    result.map = gFieldItemRecords[index].map;
    result.x = gFieldItemRecords[index].x;
    result.y = gFieldItemRecords[index].y;
    switch (result.kind)
    {
    case FIELD_ITEM_LARGE_STONE:
    case FIELD_ITEM_STUMP: result.obstacle_kind = FieldItemInstance::OBSTACLE_LARGE_STONE_OR_STUMP; break;
    case FIELD_ITEM_HUGE_STONE: result.obstacle_kind = FieldItemInstance::OBSTACLE_HUGE_STONE; break;
    default: result.obstacle_kind = FieldItemInstance::OBSTACLE_DEFAULT; break;
    }
    return result;
}

int FieldItemState::Find(u32 map, Box const & area, int season) const
{
    int index = FIELD_ITEM_RECORD_SPRING_BEGIN;
    int end = FIELD_ITEM_RECORD_SPRING_END;
    switch (season)
    {
    case SEASON_SPRING: break;
    case SEASON_SUMMER: index = FIELD_ITEM_RECORD_SUMMER_BEGIN; end = FIELD_ITEM_RECORD_SUMMER_END; break;
    case SEASON_FALL: index = FIELD_ITEM_RECORD_FALL_BEGIN; end = FIELD_ITEM_RECORD_FALL_END; break;
    case SEASON_WINTER: index = FIELD_ITEM_RECORD_WINTER_BEGIN; end = FIELD_ITEM_RECORD_WINTER_END; break;
    }
    for (; index < end; ++index)
    {
        if (gFieldItemRecords[index].map == map)
        {
            Box box(gFieldItemRecords[index].x, gFieldItemRecords[index].y);
            box.x2 += 16;
            box.y2 += 16;
            if (box.Overlaps(area))
                break;
        }
    }
    if (index == end)
    {
        index = FIELD_ITEM_RECORD_SHARED_BEGIN;
        end = FIELD_ITEM_RECORD_SHARED_END;
        for (; index < end; ++index)
        {
            if (gFieldItemRecords[index].map == map)
            {
                int width = 32;
                int height = 32;
                if (gFieldItemRecords[index].kind == FIELD_ITEM_HUGE_STONE) width = 48;
                if (gFieldItemRecords[index].kind == FIELD_ITEM_BRANCHES)
                {
                    height = 16;
                    width = 16;
                }
                Box box(gFieldItemRecords[index].x, gFieldItemRecords[index].y);
                box.x2 += width;
                box.y2 += height;
                if (box.Overlaps(area))
                    break;
            }
        }
        if (index == end) index = -1;
    }
    // Preserve the first geometric match; an unavailable match is not skipped.
    if (index >= 0 && !IsAvailable(index, season))
        index = -1;
    return index;
}

u32 FieldItemState::GetAvailabilityIndex(u32 index, int season) const
{
    if (index < FIELD_ITEM_RECORD_SHARED_BEGIN)
    {
        switch (season)
        {
        case SEASON_SPRING: break;
        case SEASON_SUMMER: index -= FIELD_ITEM_RECORD_SUMMER_BEGIN; break;
        case SEASON_FALL: index -= FIELD_ITEM_RECORD_FALL_BEGIN; break;
        case SEASON_WINTER: index -= FIELD_ITEM_RECORD_WINTER_BEGIN; break;
        }
    }
    else
    {
        // The shared bits start after the largest seasonal range (fall).
        const u32 sharedBitBegin = FIELD_ITEM_RECORD_FALL_END - FIELD_ITEM_RECORD_FALL_BEGIN;
        index -= FIELD_ITEM_RECORD_SHARED_BEGIN - sharedBitBegin;
    }
    return index;
}

bool FieldItemState::IsAvailable(u32 index, int season) const
{
    u32 bit = GetAvailabilityIndex(index, season);
    return (availability[bit >> 3].bits >> (bit & 7)) & 1;
}

u32 FieldItemState::GetObstacleDurability(u32 index) const
{
    u32 value = 0;
    if (index >= FIELD_ITEM_RECORD_SHARED_BEGIN)
    {
        switch (index)
        {
        case FIELD_ITEM_SHARED_SLOT_00: value = shared_durability_00; break;
        case FIELD_ITEM_SHARED_SLOT_01: value = shared_durability_01; break;
        case FIELD_ITEM_SHARED_SLOT_02: value = shared_durability_02; break;
        case FIELD_ITEM_SHARED_SLOT_03: value = shared_durability_03; break;
        case FIELD_ITEM_SHARED_SLOT_04: value = shared_durability_04; break;
        case FIELD_ITEM_SHARED_SLOT_05: value = shared_durability_05; break;
        case FIELD_ITEM_SHARED_SLOT_06: value = shared_durability_06; break;
        case FIELD_ITEM_SHARED_SLOT_07: value = shared_durability_07; break;
        case FIELD_ITEM_SHARED_SLOT_08: value = shared_durability_08; break;
        case FIELD_ITEM_SHARED_SLOT_09: value = shared_durability_09; break;
        case FIELD_ITEM_SHARED_SLOT_10: value = shared_durability_10; break;
        case FIELD_ITEM_SHARED_SLOT_11: value = shared_durability_11; break;
        case FIELD_ITEM_SHARED_SLOT_12: value = shared_durability_12; break;
        case FIELD_ITEM_SHARED_SLOT_13: value = shared_durability_13; break;
        case FIELD_ITEM_SHARED_SLOT_14: value = shared_durability_14; break;
        }
    }
    return value;
}

void FieldItemState::ReduceObstacleDurability(u32 index, i32 amount)
{
    if (index >= FIELD_ITEM_RECORD_SHARED_BEGIN)
    {
        switch (index)
        {
        case FIELD_ITEM_SHARED_SLOT_00: {
            i32 value = shared_durability_00 - amount;
            if (value < 0)
                value = 0;
            shared_durability_00 = value;
            break;
        }
        case FIELD_ITEM_SHARED_SLOT_01: {
            i32 value = shared_durability_01 - amount;
            if (value < 0)
                value = 0;
            shared_durability_01 = value;
            break;
        }
        case FIELD_ITEM_SHARED_SLOT_02: {
            i32 value = shared_durability_02 - amount;
            if (value < 0)
                value = 0;
            shared_durability_02 = value;
            break;
        }
        case FIELD_ITEM_SHARED_SLOT_03: {
            i32 value = shared_durability_03 - amount;
            if (value < 0)
                value = 0;
            shared_durability_03 = value;
            break;
        }
        case FIELD_ITEM_SHARED_SLOT_04: {
            i32 value = shared_durability_04 - amount;
            if (value < 0)
                value = 0;
            shared_durability_04 = value;
            break;
        }
        case FIELD_ITEM_SHARED_SLOT_05: {
            i32 value = shared_durability_05 - amount;
            if (value < 0)
                value = 0;
            shared_durability_05 = value;
            break;
        }
        case FIELD_ITEM_SHARED_SLOT_06: {
            i32 value = shared_durability_06 - amount;
            if (value < 0)
                value = 0;
            shared_durability_06 = value;
            break;
        }
        case FIELD_ITEM_SHARED_SLOT_07: {
            i32 value = shared_durability_07 - amount;
            if (value < 0)
                value = 0;
            shared_durability_07 = value;
            break;
        }
        case FIELD_ITEM_SHARED_SLOT_08: {
            i32 value = shared_durability_08 - amount;
            if (value < 0)
                value = 0;
            shared_durability_08 = value;
            break;
        }
        case FIELD_ITEM_SHARED_SLOT_09: {
            i32 value = shared_durability_09 - amount;
            if (value < 0)
                value = 0;
            shared_durability_09 = value;
            break;
        }
        case FIELD_ITEM_SHARED_SLOT_10: {
            i32 value = shared_durability_10 - amount;
            if (value < 0)
                value = 0;
            shared_durability_10 = value;
            break;
        }
        case FIELD_ITEM_SHARED_SLOT_11: {
            i32 value = shared_durability_11 - amount;
            if (value < 0)
                value = 0;
            shared_durability_11 = value;
            break;
        }
        case FIELD_ITEM_SHARED_SLOT_12: {
            i32 value = shared_durability_12 - amount;
            if (value < 0)
                value = 0;
            shared_durability_12 = value;
            break;
        }
        case FIELD_ITEM_SHARED_SLOT_13: {
            i32 value = shared_durability_13 - amount;
            if (value < 0)
                value = 0;
            shared_durability_13 = value;
            break;
        }
        case FIELD_ITEM_SHARED_SLOT_14: {
            i32 value = shared_durability_14 - amount;
            if (value < 0)
                value = 0;
            shared_durability_14 = value;
            break;
        }
        }
    }
}
