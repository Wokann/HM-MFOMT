#include "farm_terrain.hh"
#include "farm.hh"

#include <iterator>

EC void ApplyMapTerrainPatch(FieldRenderTileAttributes * destination, u32 width,
    FieldRenderRectDescriptor const & patch, u32 x, u32 y)
{
    if (destination == nullptr || width == 0)
        return;
    u8 const * indices = patch.terrain_indices;
    if (indices == nullptr)
        return;
    FieldRenderTileAttributes const * attributes = patch.terrain_attributes;
    if (attributes == nullptr)
        return;

    u32 columns = patch.width;
    if (x + columns > width)
        return;

    u8 const * cursor = indices;
    u8 * row_bytes = reinterpret_cast<u8 *>(destination + x + width * y);
    u32 height = patch.height;
    u32 row = 0;
    if (row < height) {
        u32 row_stride = width * sizeof(*destination);
        do {
            u32 column = 0;
            if (column < columns) {
                FieldRenderTileAttributes const * lookup = attributes;
                FieldRenderTileAttributes * cell = reinterpret_cast<FieldRenderTileAttributes *>(row_bytes);
                do {
                    *cell++ = lookup[*cursor++];
                    ++column;
                } while (column < columns);
            }
            std::advance(row_bytes, row_stride);
            ++row;
        } while (row < height);
    }
}


EC void InitializeFarmTerrain(FieldRenderTileAttributes * destination,
    Farm const & farm, u8 winter)
{
    MapData const * data = GetMapData(winter != 0);
    u32 width = data->width;
    u32 height = data->height;
    for (u32 index = 0; index < width * height; ++index)
        destination[index] = data->terrain_attributes[data->GetTerrainIndices()[index]];

    for (u32 row = 0; row < Farm::FIELD_HEIGHT; ++row) {
        u32 y = row * 2 + 22;
        for (u32 column = 0; column < Farm::FIELD_WIDTH; ++column) {
            u32 x = column * 2 + 34;
            u32 offset = x + y * width;
            destination[offset].fields.blocks_movement =
                destination[offset + 1].fields.blocks_movement =
                destination[offset + width].fields.blocks_movement =
                destination[offset + width + 1].fields.blocks_movement =
                    farm.field.PlotAt(column, row).IsTerrainBlocking();
        }
    }

    switch (farm.farm_house.GetUpgradeLevel()) {
    case 0:
        ApplyMapTerrainPatch(destination, width,
            winter ? gFarmHouseLevel0WinterPatch : gFarmHouseLevel0Patch, 26, 3);
        break;
    case 1:
        ApplyMapTerrainPatch(destination, width,
            winter ? gFarmHouseLevel1WinterPatch : gFarmHouseLevel1Patch, 18, 3);
        break;
    case 2:
        ApplyMapTerrainPatch(destination, width,
            winter ? gFarmHouseLevel2WinterPatch : gFarmHouseLevel2Patch, 10, 2);
        break;
    }
    switch (farm.barn.GetUpgradeLevel()) {
    case 0:
        ApplyMapTerrainPatch(destination, width,
            winter ? gBarnLevel0WinterPatch : gBarnLevel0Patch, 58, 2);
        break;
    case 1:
        ApplyMapTerrainPatch(destination, width,
            winter ? gBarnLevel1WinterPatch : gBarnLevel1Patch, 58, 2);
        break;
    }
    switch (farm.coop.GetUpgradeLevel()) {
    case 0:
        ApplyMapTerrainPatch(destination, width,
            winter ? gCoopLevel0WinterPatch : gCoopLevel0Patch, 14, 52);
        break;
    case 1:
        ApplyMapTerrainPatch(destination, width,
            winter ? gCoopLevel1WinterPatch : gCoopLevel1Patch, 14, 52);
        break;
    }
}
