#include "map_terrain.hh"
#include "unknown_types.hh"
#include "mfomt_scripts.h"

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

#include "data/maps/mothers_hill_middle/mountain_cottage_exterior_terrain.inc"

#include "data/maps/mothers_hill_middle/terrain.inc"

#include "data/maps/mothers_hill_middle/mothers_hill_frozen_lake_terrain.inc"

#include "data/maps/horse_stable/terrain.inc"

#include "data/maps/mineral_beach/terrain.inc"

#include "data/maps/mineral_beach/cottage_and_parasol_terrain.inc"


#include "data/maps/poultry_farm_house_1f/terrain.inc"

#include "data/maps/poultry_farm_house_2f/terrain.inc"

FieldRenderTileAttributes const gMapChurchConfessionalDoorClosedTerrainAttributes[] = {
    { { true, false, 0x0000, EventScript_0147_LocationInteraction_ChurchConfessional } },
};

u8 const gMapChurchConfessionalDoorClosedTerrainGrid[][3] ALIGN(4) = {
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
};

FieldRenderTileAttributes const gMapChurchBackDoorClosedTerrainAttributes[] = {
    { { true, false, 0x0000, EventScript_0144_LocationTransition_EnterBehindChurchWithAccessGuard } },
};

u8 const gMapChurchBackDoorClosedTerrainGrid[][3] ALIGN(4) = {
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
};

#include "data/maps/church/terrain.inc"

#include "data/maps/zack_house/terrain.inc"

FieldRenderTileAttributes const gCoopLevel1PatchTerrainAttributes[] = {
    { { false, false, 0x0000, 0x0000 } },
    { { true, false, 0x0000, 0x0000 } },
    { { true, false, 0x0000, EventScript_0176_LocationTransition_EnterChickenCoopWithHorseRestriction } },
};

u8 const gCoopLevel1PatchTerrainGrid[][17] ALIGN(4) = {
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0 },
    { 1, 1, 1, 2, 2, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0 },
    { 1, 1, 1, 2, 2, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0 },
    { 1, 1, 1, 2, 2, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
};

FieldRenderTileAttributes const gCoopLevel0PatchTerrainAttributes[] = {
    { { false, false, 0x0000, 0x0000 } },
    { { true, false, 0x0000, 0x0000 } },
    { { true, false, 0x0000, EventScript_0176_LocationTransition_EnterChickenCoopWithHorseRestriction } },
};

u8 const gCoopLevel0PatchTerrainGrid[][9] ALIGN(4) = {
    { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 0 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 0 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 0 },
    { 1, 1, 1, 2, 2, 1, 1, 1, 0 },
    { 1, 1, 1, 2, 2, 1, 1, 1, 0 },
    { 1, 1, 1, 2, 2, 1, 1, 1, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
};

#include "data/maps/farm/terrain.inc"

FieldRenderTileAttributes const gFarmHouseLevel2PatchTerrainAttributes[] = {
    { { false, false, 0x0000, 0x0000 } },
    { { true, false, 0x0000, 0x0000 } },
    { { true, false, 0x0000, EventScript_0177_LocationTransition_EnterFarmhouseSecondExtensionWithDailyEventDispatch } },
};

u8 const gFarmHouseLevel2PatchTerrainGrid[][24] ALIGN(4) = {
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 2, 2, 2, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 2, 2, 2, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 2, 2, 2, 1, 1, 1, 1 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
};

FieldRenderTileAttributes const gFarmHouseLevel1PatchTerrainAttributes[] = {
    { { false, false, 0x0000, 0x0000 } },
    { { true, false, 0x0000, 0x0000 } },
    { { true, false, 0x0000, EventScript_0178_LocationTransition_EnterFarmhouseFirstExtensionWithHorseRestriction } },
};

u8 const gFarmHouseLevel1PatchTerrainGrid[][16] ALIGN(4) = {
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 2, 2, 2, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 2, 2, 2, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 2, 2, 2, 1, 1, 1, 1 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
};

FieldRenderTileAttributes const gFarmHouseLevel0PatchTerrainAttributes[] = {
    { { false, false, 0x0000, 0x0000 } },
    { { true, false, 0x0000, 0x0000 } },
    { { true, false, 0x0000, EventScript_0179_LocationTransition_EnterFarmhouseOriginalWithHorseRestriction } },
};

u8 const gFarmHouseLevel0PatchTerrainGrid[][8] ALIGN(4) = {
    { 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 2, 2, 2, 1, 1, 1, 1 },
    { 1, 2, 2, 2, 1, 1, 1, 1 },
    { 1, 2, 2, 2, 1, 1, 1, 1 },
    { 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0 },
};

FieldRenderTileAttributes const gBarnLevel1PatchTerrainAttributes[] = {
    { { false, false, 0x0000, 0x0000 } },
    { { true, false, 0x0000, 0x0000 } },
    { { true, false, 0x0000, EventScript_0180_LocationInteraction_BlockFarmExitWhileRidingHorse } },
};

u8 const gBarnLevel1PatchTerrainGrid[][22] ALIGN(4) = {
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0 },
    { 1, 1, 1, 2, 2, 2, 2, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0 },
    { 1, 1, 1, 2, 2, 2, 2, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0 },
    { 1, 1, 1, 2, 2, 2, 2, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
};

FieldRenderTileAttributes const gBarnLevel0PatchTerrainAttributes[] = {
    { { false, false, 0x0000, 0x0000 } },
    { { true, false, 0x0000, 0x0000 } },
    { { true, false, 0x0000, EventScript_0180_LocationInteraction_BlockFarmExitWhileRidingHorse } },
};

u8 const gBarnLevel0PatchTerrainGrid[][12] ALIGN(4) = {
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0 },
    { 1, 1, 1, 2, 2, 2, 2, 1, 1, 1, 0, 0 },
    { 1, 1, 1, 2, 2, 2, 2, 1, 1, 1, 0, 0 },
    { 1, 1, 1, 2, 2, 2, 2, 1, 1, 1, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
};

#include "data/maps/forest/terrain.inc"

#include "data/maps/ellen_house/terrain.inc"

#include "data/maps/supermarket_back_room/terrain.inc"

#include "data/maps/supermarket/supermarket_blue_feather_display_terrain.inc"

FieldRenderTileAttributes const gMapSupermarketBackRoomDoorClosedTerrainAttributes[] = {
    { { true, false, 0x0000, EventScript_0214_LocationTransition_EnterSupermarketBackRoomWithAccessGuard } },
};

u8 const gMapSupermarketBackRoomDoorClosedTerrainGrid[][3] ALIGN(4) = {
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
};

#include "data/maps/supermarket/terrain.inc"

#include "data/maps/supermarket/sale_display_terrain.inc"

#include "data/maps/chicken_coop/coop_mayonnaise_maker_terrain.inc"

#include "data/maps/chicken_coop_upgrade_1/terrain.inc"

#include "data/maps/chicken_coop/terrain.inc"

#include "data/maps/mountain_cottage/terrain.inc"

#include "data/maps/mineral_clinic_1f/terrain.inc"

FieldRenderTileAttributes const gMapClinicDoctorRoomDoorClosedTerrainAttributes[] = {
    { { true, false, 0x0000, EventScript_0248_LocationInteraction_ClinicDoctorRoomLocked } },
};

u8 const gMapClinicDoctorRoomDoorClosedTerrainGrid[][3] ALIGN(4) = {
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
};

FieldRenderTileAttributes const gMapClinicElliRoomDoorClosedTerrainAttributes[] = {
    { { true, false, 0x0000, EventScript_0249_LocationInteraction_ClinicElliRoomLocked } },
};

u8 const gMapClinicElliRoomDoorClosedTerrainGrid[][3] ALIGN(4) = {
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
};

#include "data/maps/mineral_clinic_2f/terrain.inc"

FieldRenderTileAttributes const gMapInnBackRoomDoorClosedTerrainAttributes[] = {
    { { true, false, 0x0000, EventScript_0280_LocationTransition_EnterInnBackRoomWithEventDispatch } },
};

u8 const gMapInnBackRoomDoorClosedTerrainGrid[][3] ALIGN(4) = {
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
};

#include "data/maps/inn_1f/terrain.inc"

FieldRenderTileAttributes const gMapInnAnnRoomDoorClosedTerrainAttributes[] = {
    { { true, false, 0x0000, EventScript_0267_LocationInteraction_InnAnnRoomLocked } },
};

u8 const gMapInnAnnRoomDoorClosedTerrainGrid[][3] ALIGN(4) = {
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
};

FieldRenderTileAttributes const gMapInnDougRoomDoorClosedTerrainAttributes[] = {
    { { true, false, 0x0000, EventScript_0268_LocationInteraction_InnDougRoomLocked } },
};

u8 const gMapInnDougRoomDoorClosedTerrainGrid[][3] ALIGN(4) = {
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
};

#include "data/maps/inn_back_room/terrain.inc"

#include "data/maps/inn_2f/inn_2f_van_counter_terrain.inc"

FieldRenderTileAttributes const gMapInn2FWestDoorClosedTerrainAttributes[] = {
    { { true, false, 0x0000, EventScript_0283_LocationInteraction_OpenInnDoorEntity05 } },
};

u8 const gMapInn2FWestDoorClosedTerrainGrid[][3] ALIGN(4) = {
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
};

FieldRenderTileAttributes const gMapInn2FEastDoorClosedTerrainAttributes[] = {
    { { true, false, 0x0000, EventScript_0284_LocationInteraction_OpenInnDoorEntity04 } },
};

u8 const gMapInn2FEastDoorClosedTerrainGrid[][3] ALIGN(4) = {
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
};

#include "data/maps/inn_2f/terrain.inc"

#include "data/maps/basil_house_1f/terrain.inc"

#include "data/maps/basil_house_2f/terrain.inc"

#include "data/maps/library_1f/terrain.inc"

#include "data/maps/library_2f/terrain.inc"

#include "data/maps/harvest_sprites_hut/terrain.inc"

#include "data/maps/mayor_house/terrain.inc"

FieldRenderTileAttributes const gMapFarmhouseBathroomDoorClosedTerrainAttributes[] = {
    { { true, false, 0x0000, EventScript_0350_LocationInteraction_FarmhouseBathroomUseAndFamilyExitChoice } },
};

u8 const gMapFarmhouseBathroomDoorClosedTerrainGrid[][3] ALIGN(4) = {
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
};

#include "data/maps/farmhouse/furniture_terrain.inc"

#include "data/maps/farmhouse_upgrade_2/terrain.inc"

#include "data/maps/farmhouse/farmhouse_mirror_terrain.inc"

#include "data/maps/farmhouse_upgrade_1/terrain.inc"

#include "data/maps/farmhouse/farmhouse_record_player_absent_terrain.inc"

FieldRenderTileAttributes const gFarmhouseRecordPlayerEmptyTerrainAttributes[] = {
    { { false, false, 0x0000, 0x0000 } },
    { { true, false, 0x0000, EventScript_0360_LocationInteraction_RecordPlayer } },
};

u8 const gFarmhouseRecordPlayerEmptyTerrainGrid[][4] ALIGN(4) = {
    { 0, 0, 0, 0 },
    { 1, 1, 1, 1 },
    { 1, 1, 1, 1 },
};

FieldRenderTileAttributes const gFarmhouseRecordPlayerWithAlbumTerrainAttributes[] = {
    { { false, false, 0x0000, 0x0000 } },
    { { true, false, 0x0000, EventScript_0360_LocationInteraction_RecordPlayer } },
};

u8 const gFarmhouseRecordPlayerWithAlbumTerrainGrid[][4] ALIGN(4) = {
    { 0, 0, 0, 0 },
    { 1, 1, 1, 1 },
    { 1, 1, 1, 1 },
};

FieldRenderTileAttributes const gFarmhouseCookingRestoreTerrainAttributes[] = {
    { { false, false, 0x0000, 0x0000 } },
    { { true, false, 0x0000, EventScript_0361_SystemMenu_OpenRefrigerator } },
};

u8 const gFarmhouseCookingRestoreTerrainGrid[][4] ALIGN(4) = {
    { 1, 1, 1, 1 },
    { 1, 1, 1, 1 },
    { 1, 1, 1, 1 },
    { 1, 1, 1, 1 },
    { 1, 1, 1, 1 },
    { 0, 0, 0, 0 },
};

FieldRenderTileAttributes const gFarmhouseCookingMenuTerrainAttributes[] = {
    { { false, false, 0x0000, 0x0000 } },
    { { true, false, 0x0000, 0x0000 } },
};

u8 const gFarmhouseCookingMenuTerrainGrid[][4] ALIGN(4) = {
    { 1, 1, 1, 1 },
    { 1, 1, 1, 1 },
    { 1, 1, 1, 1 },
    { 1, 1, 1, 1 },
    { 1, 1, 1, 1 },
    { 0, 0, 0, 0 },
};

FieldRenderTileAttributes const gFarmhouseRecipeRestoreTerrainAttributes[] = {
    { { false, false, 0x0000, 0x0000 } },
    { { true, false, 0x0000, EventScript_0362_SystemMenu_OpenShelf } },
};

u8 const gFarmhouseRecipeRestoreTerrainGrid[][4] ALIGN(4) = {
    { 1, 1, 1, 1 },
    { 1, 1, 1, 1 },
    { 1, 1, 1, 1 },
    { 1, 1, 1, 1 },
    { 1, 1, 1, 1 },
    { 1, 1, 1, 1 },
    { 0, 0, 0, 0 },
};

FieldRenderTileAttributes const gFarmhouseRecipeMenuTerrainAttributes[] = {
    { { false, false, 0x0000, 0x0000 } },
};

u8 const gFarmhouseRecipeMenuTerrainGrid[][4] ALIGN(4) = {
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
};

#include "data/maps/farmhouse/farmhouse_fireplace_terrain.inc"

#include "data/maps/farmhouse/terrain.inc"

FieldRenderTileAttributes const gFarmhouseClockRestoreTerrainAttributes[] = {
    { { false, false, 0x0000, 0x0000 } },
    { { true, false, 0x0000, EventScript_0366_SystemMenu_OpenToolChestWithRareOuchMessage } },
};

u8 const gFarmhouseClockRestoreTerrainGrid[][4] ALIGN(4) = {
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 1, 1, 1, 0 },
    { 1, 1, 1, 0 },
    { 1, 1, 1, 0 },
};

FieldRenderTileAttributes const gFarmhouseClockMenuTerrainAttributes[] = {
    { { false, false, 0x0000, 0x0000 } },
    { { true, false, 0x0000, 0x0000 } },
};

u8 const gFarmhouseClockMenuTerrainGrid[][4] ALIGN(4) = {
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 1, 1, 1, 0 },
    { 1, 1, 1, 0 },
};

#include "data/maps/farmhouse/farmhouse_vase_terrain.inc"

#include "data/maps/behind_church/terrain.inc"

#include "data/maps/north_side_town/terrain.inc"

#include "data/maps/aja_winery_1f/terrain.inc"

FieldRenderTileAttributes const gMapAjaWineryMannaRoomDoorClosedTerrainAttributes[] = {
    { { true, false, 0x0000, EventScript_0404_LocationInteraction_AjaWineryMannaRoomLocked } },
};

u8 const gMapAjaWineryMannaRoomDoorClosedTerrainGrid[][3] ALIGN(4) = {
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
};

#include "data/maps/aja_winery_2f/terrain.inc"

#include "data/maps/mine_starting_floor/terrain.inc"

#include "data/maps/mine_floor_multiple_of_five/terrain.inc"

#include "data/maps/mine_floor_multiple_of_three/terrain.inc"

#include "data/maps/mine_standard_floor/terrain.inc"

#include "data/maps/lake_mine_entrance/terrain.inc"

#include "data/maps/lake_mine_underground_lake/terrain.inc"

#include "data/maps/rose_square/contest_reception_terrain.inc"

#include "data/maps/rose_square/terrain.inc"

#include "data/maps/rose_square/festival_terrain.inc"

#include "data/maps/aja_winery_storage_1f/terrain.inc"

#include "data/maps/aja_winery_storage_b1f/terrain.inc"

#include "data/maps/beach_house/terrain.inc"

#include "data/maps/kai_restaurant/terrain.inc"

#include "data/maps/barn/barn_cheese_maker_terrain.inc"

#include "data/maps/barn_upgrade_1/terrain.inc"

#include "data/maps/barn/terrain.inc"

#include "data/maps/barn/barn_yarn_maker_terrain.inc"

FieldRenderTileAttributes const gMapSaibaraPrivateRoomDoorClosedTerrainAttributes[] = {
    { { true, false, 0x0000, EventScript_0522_LocationInteraction_SaibaraPrivateRoomDoor } },
};

u8 const gMapSaibaraPrivateRoomDoorClosedTerrainGrid[][3] ALIGN(4) = {
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
};

#include "data/maps/blacksmith/terrain.inc"

#include "data/maps/south_side_town/terrain.inc"

#include "data/maps/south_side_town/town_cottage_exterior_terrain.inc"

#include "data/maps/mothers_hill_summit/terrain.inc"

#include "data/maps/town_cottage/terrain.inc"

#include "data/maps/tutorial_crop_field/terrain.inc"

#include "data/maps/gotz_house/terrain.inc"

#include "data/maps/yodel_ranch_house_1f/terrain.inc"

#include "data/maps/yodel_ranch_house_2f/terrain.inc"
