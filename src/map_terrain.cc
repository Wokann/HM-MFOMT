#include "map_terrain.hh"
#include "unknown_types.hh"
#include "mfomt_scripts.h"
#include "generated/maps/doors.h"

extern "C" bool IsMapTerrainBoxBlocked(MapTerrainView const & map, Box const & box)
{
    i32 left = box.x1 >> 3;
    i32 right = (box.x2 + 7) >> 3;
    i32 top = box.y1 >> 3;
    i32 bottom = (box.y2 + 7) >> 3;
    FieldRenderTileAttributes const * attributes = map.attributes;
    u32 width = map.width;
    if (attributes != nullptr && left >= 0 && right <= width && top >= 0 && bottom <= map.height) {
        u8 const * indices = map.indices;
        for (i32 y = top; y < bottom; ++y) {
            for (i32 x = left; x < right; ++x) {
                FieldRenderTileAttributes const & tile = attributes[indices != nullptr
                    ? indices[x + y * width] : x + y * width];
                if (tile.fields.blocks_movement || tile.fields.water)
                    return true;
            }
        }
        return false;
    }
    return true;
}

extern "C" void ClipMapTerrainMovement(MapTerrainView const & map, Box const & box,
    i32 * down, i32 * up, i32 * left, i32 * right)
{
    i32 first_x = box.x1 >> 3;
    i32 end_x = (box.x2 + 7) >> 3;
    i32 first_y = box.y1 >> 3;
    i32 end_y = (box.y2 + 7) >> 3;
    FieldRenderTileAttributes const * attributes = map.attributes;
    i32 width = map.width;
    u8 const * indices = map.indices;

    if (down != 0) {
        i32 limit = *down;
        i32 distance = (end_y << 3) - box.y2;
        if (distance < limit) {
            i32 last_row = map.height - 1;
            for (i32 y = end_y; y <= last_row; ++y) {
                for (i32 x = first_x; x < end_x; ++x) {
                    FieldRenderTileAttributes const & tile = attributes[indices != 0
                        ? indices[x + y * width] : x + y * width];
                    if (tile.fields.blocks_movement || tile.fields.water)
                        goto down_blocked;
                }
                distance += 8;
                if (distance >= limit)
                    goto down_done;
            }
down_blocked:
            *down = distance;
        }
    }
down_done:

    if (up != 0) {
        i32 limit = *up;
        i32 distance = (first_y << 3) - box.y1;
        if (distance > limit) {
            for (i32 y = first_y - 1; y >= 0; --y) {
                for (i32 x = first_x; x < end_x; ++x) {
                    FieldRenderTileAttributes const & tile = attributes[indices != 0
                        ? indices[x + y * width] : x + y * width];
                    if (tile.fields.blocks_movement || tile.fields.water)
                        goto up_blocked;
                }
                distance -= 8;
                if (distance <= limit)
                    goto up_done;
            }
up_blocked:
            *up = distance;
        }
    }
up_done:

    if (left != 0) {
        i32 limit = *left;
        i32 distance = (first_x << 3) - box.x1;
        if (distance > limit) {
            for (i32 x = first_x - 1; x >= 0; --x) {
                for (i32 y = first_y; y < end_y; ++y) {
                    FieldRenderTileAttributes const & tile = attributes[indices != 0
                        ? indices[x + y * width] : x + y * width];
                    if (tile.fields.blocks_movement || tile.fields.water)
                        goto left_blocked;
                }
                distance -= 8;
                if (distance <= limit)
                    goto left_done;
            }
left_blocked:
            *left = distance;
        }
    }
left_done:

    if (right != 0) {
        i32 limit = *right;
        i32 distance = (end_x << 3) - box.x2;
        if (distance < limit) {
            i32 last_column = width - 1;
            for (i32 x = end_x; x <= last_column; ++x) {
                for (i32 y = first_y; y < end_y; ++y) {
                    FieldRenderTileAttributes const & tile = attributes[indices != 0
                        ? indices[x + y * width] : x + y * width];
                    if (tile.fields.blocks_movement || tile.fields.water)
                        goto right_blocked;
                }
                distance += 8;
                if (distance >= limit)
                    goto right_done;
            }
right_blocked:
            *right = distance;
        }
    }
right_done:
    return;
}

extern "C" void ClipMapTerrainMovementIgnoringWater(MapTerrainView const & map, Box const & box,
    i32 * down, i32 * up, i32 * left, i32 * right)
{
    i32 first_x = box.x1 >> 3;
    i32 end_x = (box.x2 + 7) >> 3;
    i32 first_y = box.y1 >> 3;
    i32 end_y = (box.y2 + 7) >> 3;
    FieldRenderTileAttributes const * attributes = map.attributes;
    i32 width = map.width;
    u8 const * indices = map.indices;

    if (down != 0) {
        i32 limit = *down;
        i32 distance = (end_y << 3) - box.y2;
        if (distance < limit) {
            i32 last_row = map.height - 1;
            for (i32 y = end_y; y <= last_row; ++y) {
                for (i32 x = first_x; x < end_x; ++x) {
                    FieldRenderTileAttributes const & tile = attributes[indices != 0
                        ? indices[x + y * width] : x + y * width];
                    if (tile.fields.blocks_movement)
                        goto down_blocked;
                }
                distance += 8;
                if (distance >= limit)
                    goto down_done;
            }
down_blocked:
            *down = distance;
        }
    }
down_done:

    if (up != 0) {
        i32 limit = *up;
        i32 distance = (first_y << 3) - box.y1;
        if (distance > limit) {
            for (i32 y = first_y - 1; y >= 0; --y) {
                for (i32 x = first_x; x < end_x; ++x) {
                    FieldRenderTileAttributes const & tile = attributes[indices != 0
                        ? indices[x + y * width] : x + y * width];
                    if (tile.fields.blocks_movement)
                        goto up_blocked;
                }
                distance -= 8;
                if (distance <= limit)
                    goto up_done;
            }
up_blocked:
            *up = distance;
        }
    }
up_done:

    if (left != 0) {
        i32 limit = *left;
        i32 distance = (first_x << 3) - box.x1;
        if (distance > limit) {
            for (i32 x = first_x - 1; x >= 0; --x) {
                for (i32 y = first_y; y < end_y; ++y) {
                    FieldRenderTileAttributes const & tile = attributes[indices != 0
                        ? indices[x + y * width] : x + y * width];
                    if (tile.fields.blocks_movement)
                        goto left_blocked;
                }
                distance -= 8;
                if (distance <= limit)
                    goto left_done;
            }
left_blocked:
            *left = distance;
        }
    }
left_done:

    if (right != 0) {
        i32 limit = *right;
        i32 distance = (end_x << 3) - box.x2;
        if (distance < limit) {
            i32 last_column = width - 1;
            for (i32 x = end_x; x <= last_column; ++x) {
                for (i32 y = first_y; y < end_y; ++y) {
                    FieldRenderTileAttributes const & tile = attributes[indices != 0
                        ? indices[x + y * width] : x + y * width];
                    if (tile.fields.blocks_movement)
                        goto right_blocked;
                }
                distance += 8;
                if (distance >= limit)
                    goto right_done;
            }
right_blocked:
            *right = distance;
        }
    }
right_done:
    return;
}

static inline i32 FootprintTileCoordinate(i32 pixel, i32 offset)
{
    return static_cast<i32>(static_cast<u32>(pixel) + static_cast<u32>(offset)) >> 3;
}

extern "C" bool IsMapTerrainFootprintOnWater(MapTerrainView const & map, i32 x, i32 y)
{
    // Shifting a signed pixel coordinate by three leaves a signed 29-bit row.
    struct TileRow {
        i32 index : 29;
    } first_row;
    first_row.index = FootprintTileCoordinate(y, -8);
    i32 top = first_row.index;
    i32 left = FootprintTileCoordinate(x, -6);
    i32 bottom = FootprintTileCoordinate(y, 3);
    i32 right = FootprintTileCoordinate(x, 5);
    if (top > bottom || left > right)
        return false;

    u16 row_width = map.width;
    if (top < 0 || left < 0 || static_cast<u32>(bottom) >= map.height || static_cast<u32>(right) >= row_width)
        return false;

    FieldRenderTileAttributes const * table = map.attributes;
    if (table == nullptr)
        return false;

    u8 const * index_table = map.indices;
    for (i32 row = top; row <= bottom; ++row) {
        for (i32 column = left; column <= right; ++column) {
            u32 index = static_cast<u32>(row) * row_width + static_cast<u32>(column);
            FieldRenderTileAttributes const & tile = table[index_table != nullptr
                ? index_table[index] : index];
            if (!tile.fields.water)
                return false;
        }
    }
    return true;
}

// Terrain attribute dictionaries and index grids follow their physical ROM order.
// Byte-grid tail alignment is not an extra row or an attribute record.

#include "generated/maps/mothers_hill_middle/scenes/cottage/mountain_cottage_exterior.terrain.inc"

#include "generated/maps/mothers_hill_middle/terrain.inc"

#include "generated/maps/mothers_hill_middle/scenes/frozen_lake/mothers_hill_frozen_lake.terrain.inc"

#include "generated/maps/horse_stable/layouts/normal/terrain.inc"

#include "generated/maps/mineral_beach/terrain.inc"

#include "generated/maps/mineral_beach/scenes/beach/parasols.terrain.inc"

#include "generated/maps/mineral_beach/scenes/beach/beach_cottage_exterior.terrain.inc"

#include "generated/maps/mineral_beach/scenes/beach/frisbee_counter.terrain.inc"


#include "generated/maps/poultry_farm_house_1f/layouts/normal/terrain.inc"

#include "generated/maps/poultry_farm_house_2f/layouts/normal/terrain.inc"

#include "data/maps/church/door_terrain.inc"

#include "generated/maps/church/layouts/normal/terrain.inc"

#include "generated/maps/zack_house/layouts/normal/terrain.inc"

#include "generated/maps/farm/scenes/buildings/coop_level_1.terrain.inc"

#include "generated/maps/farm/scenes/buildings/coop_level_0.terrain.inc"

#include "generated/maps/farm/terrain.inc"

#include "generated/maps/farm/scenes/buildings/farmhouse_level_2.terrain.inc"

#include "generated/maps/farm/scenes/buildings/farmhouse_level_1.terrain.inc"

#include "generated/maps/farm/scenes/buildings/farmhouse_level_0.terrain.inc"

#include "generated/maps/farm/scenes/buildings/barn_level_1.terrain.inc"

#include "generated/maps/farm/scenes/buildings/barn_level_0.terrain.inc"

#include "generated/maps/forest/terrain.inc"

#include "generated/maps/ellen_house/layouts/normal/terrain.inc"

#include "generated/maps/supermarket_back_room/layouts/normal/terrain.inc"

#include "generated/maps/supermarket/scenes/displays/blue_feather_display.terrain.inc"

#include "data/maps/supermarket/back_room_door_terrain.inc"

#include "generated/maps/supermarket/layouts/normal/terrain.inc"

#include "generated/maps/supermarket/scenes/displays/rucksack_display.terrain.inc"

#include "generated/maps/supermarket/scenes/displays/fall_display.terrain.inc"

#include "generated/maps/supermarket/scenes/displays/spring_display.terrain.inc"

#include "generated/maps/supermarket/scenes/displays/summer_display.terrain.inc"

#include "generated/maps/chicken_coop/scenes/mayonnaise_maker/coop_mayonnaise_maker.terrain.inc"

#include "generated/maps/chicken_coop/layouts/upgrade_1/terrain.inc"

#include "generated/maps/chicken_coop/layouts/normal/terrain.inc"

#include "generated/maps/mountain_cottage/layouts/normal/terrain.inc"

#include "generated/maps/mineral_clinic_1f/layouts/normal/terrain.inc"

#include "data/maps/mineral_clinic_2f/door_terrain.inc"

#include "generated/maps/mineral_clinic_2f/layouts/normal/terrain.inc"

#include "data/maps/inn_1f/door_terrain.inc"

#include "generated/maps/inn_1f/layouts/normal/terrain.inc"

#include "data/maps/inn_back_room/door_terrain.inc"

#include "generated/maps/inn_back_room/layouts/normal/terrain.inc"

#include "generated/maps/inn_2f/scenes/van_counter/van_counter.terrain.inc"

#include "data/maps/inn_2f/door_terrain.inc"

#include "generated/maps/inn_2f/layouts/normal/terrain.inc"

#include "generated/maps/basil_house_1f/layouts/normal/terrain.inc"

#include "generated/maps/basil_house_2f/layouts/normal/terrain.inc"

#include "generated/maps/library_1f/layouts/normal/terrain.inc"

#include "generated/maps/library_2f/layouts/normal/terrain.inc"

#include "generated/maps/harvest_sprites_hut/layouts/normal/terrain.inc"

#include "generated/maps/mayor_house/layouts/normal/terrain.inc"

#include "data/maps/farmhouse/bathroom_door_terrain.inc"

#include "generated/maps/farmhouse/scenes/furniture/large_bed.terrain.inc"

#include "generated/maps/farmhouse/scenes/furniture/clock.terrain.inc"

#include "generated/maps/farmhouse/scenes/furniture/kitchen.terrain.inc"

#include "generated/maps/farmhouse/layouts/upgrade_2/terrain.inc"

#include "generated/maps/farmhouse/scenes/furniture/mirror.terrain.inc"

#include "generated/maps/farmhouse/layouts/upgrade_1/terrain.inc"

#include "generated/maps/farmhouse/scenes/furniture/record_player_absent.terrain.inc"

#include "generated/maps/farmhouse/scenes/furniture/record_player_empty.terrain.inc"

#include "generated/maps/farmhouse/scenes/furniture/record_player_with_album.terrain.inc"

#include "generated/maps/farmhouse/scenes/furniture/cooking_restore.terrain.inc"

#include "generated/maps/farmhouse/scenes/furniture/cooking_menu.terrain.inc"

#include "generated/maps/farmhouse/scenes/furniture/recipe_restore.terrain.inc"

#include "generated/maps/farmhouse/scenes/furniture/recipe_menu.terrain.inc"

#include "generated/maps/farmhouse/scenes/furniture/fireplace.terrain.inc"

#include "generated/maps/farmhouse/layouts/normal/terrain.inc"

#include "generated/maps/farmhouse/scenes/furniture/tool_chest_restore.terrain.inc"

#include "generated/maps/farmhouse/scenes/furniture/tool_chest_menu.terrain.inc"

#include "generated/maps/farmhouse/scenes/furniture/vase.terrain.inc"

#include "generated/maps/behind_church/terrain.inc"

#include "generated/maps/north_side_town/terrain.inc"

#include "generated/maps/aja_winery_1f/layouts/normal/terrain.inc"

#include "data/maps/aja_winery_2f/door_terrain.inc"

#include "generated/maps/aja_winery_2f/layouts/normal/terrain.inc"

#include "generated/maps/mine/layouts/starting_floor/terrain.inc"

#include "generated/maps/mine/layouts/floor_multiple_of_five/terrain.inc"

#include "generated/maps/mine/layouts/floor_multiple_of_three/terrain.inc"

#include "generated/maps/mine/layouts/standard_floor/terrain.inc"

#include "generated/maps/lake_mine_entrance/layouts/normal/terrain.inc"

#include "generated/maps/mine/layouts/underground_lake/terrain.inc"

#include "generated/maps/rose_square/scenes/festivals/contest_reception.terrain.inc"

#include "generated/maps/rose_square/terrain.inc"

#include "generated/maps/rose_square/scenes/festivals/festival_counter.terrain.inc"

#include "generated/maps/rose_square/scenes/festivals/rice_cake_festival.terrain.inc"

#include "generated/maps/rose_square/scenes/festivals/harvest_festival.terrain.inc"

#include "generated/maps/rose_square/scenes/festivals/chicken_festival.terrain.inc"

#include "generated/maps/rose_square/scenes/festivals/horse_race.terrain.inc"

#include "generated/maps/aja_winery_storage_1f/layouts/normal/terrain.inc"

#include "generated/maps/aja_winery_storage_b1f/layouts/normal/terrain.inc"

#include "generated/maps/beach_house/layouts/normal/terrain.inc"

#include "generated/maps/kai_restaurant/layouts/normal/terrain.inc"

#include "generated/maps/barn/scenes/equipment/cheese_maker.terrain.inc"

#include "generated/maps/barn/layouts/upgrade_1/terrain.inc"

#include "generated/maps/barn/layouts/normal/terrain.inc"

#include "generated/maps/barn/scenes/equipment/yarn_maker.terrain.inc"

#include "data/maps/blacksmith/door_terrain.inc"

#include "generated/maps/blacksmith/layouts/normal/terrain.inc"

#include "generated/maps/south_side_town/terrain.inc"

#include "generated/maps/south_side_town/scenes/cottage/town_cottage_exterior.terrain.inc"

#include "generated/maps/mothers_hill_summit/terrain.inc"

#include "generated/maps/town_cottage/layouts/normal/terrain.inc"

#include "generated/maps/tutorial_crop_field/layouts/normal/terrain.inc"

#include "generated/maps/gotz_house/layouts/normal/terrain.inc"

#include "generated/maps/yodel_ranch_house_1f/layouts/normal/terrain.inc"

#include "generated/maps/yodel_ranch_house_2f/layouts/normal/terrain.inc"
