#include "farming_tutorial_map.hh"
#include "saved_map_graphics.hh"
#include "map_data.hh"
#include "map_terrain.hh"
#include "map_selection.h"
#include "compression.hh"
#include "hardware_dma.hh"
#include "hardware_dma_queue.hh"
#include "resource_archive.hh"
#include "gbaio.h"
#include <string.h>

FarmingTutorialMap::FarmingTutorialMap()
{
}

void FarmingTutorialMap::LoadTimeOfDayPalette(i32 period, u32 buffer_index)
{
    Unpack(GetMapData(map_data_id)->palettes[0], time_palette_buffers[buffer_index]);
    if (map_data_id == MAP_DATA_TUTORIAL_CROP_FIELD) {
        CopyHardwareDma3(gFarmDayPalette, time_palette_buffers[buffer_index] + 8,
            3 * sizeof(IndexedResourcePaletteBank));
        CopyHardwareDma3(gFarmSpringPalette, time_palette_buffers[buffer_index] + 11,
            4 * sizeof(IndexedResourcePaletteBank));
    }
}

void FarmingTutorialMap::LoadTilemaps()
{
    GameSceneWorldMap::LoadTilemaps();
    if (map_data_id == MAP_DATA_TUTORIAL_CROP_FIELD) {
        for (u32 y = 0; y < 7; ++y)
            for (u32 x = 0; x < 12; ++x)
                DrawPlot(x * 2, y * 2 + 7, field.PlotAt(x, y),
                    field.PlotRenderDataAt(x, y));
    }
}

void FarmingTutorialMap::LoadTiles(HardwareDmaQueue & queue)
{
    GameSceneWorldMap::LoadTiles(queue);
    if (map_data_id == MAP_DATA_TUTORIAL_CROP_FIELD) {
        QueueHardwareDmaTransfer(&queue, gFarmNonWinterFieldBaseTiles,
            BG_VRAM_TILES[FARM_FIELD_BASE_TILE], FARM_FIELD_BASE_TILE_COUNT * TILE_SIZE_4BPP);
        QueueHardwareDmaTransfer(&queue, gFarmSpringFieldDetailTiles,
            BG_VRAM_TILES[FARM_FIELD_DETAIL_TILE], FARM_FIELD_DETAIL_TILE_COUNT * TILE_SIZE_4BPP);
    }
}

void FarmingTutorialMap::DrawPlot(i32 x, i32 y, FieldPlot const & plot,
    FieldPlotRenderData const * render_data)
{
    u32 width = GetMapData(map_data_id)->width;
    u16 const * ground = plot.GetGroundTiles();
    if (ground != nullptr) {
        memcpy(tile_layers[0] + x + y * width, ground, 4);
        memcpy(tile_layers[0] + x + (y + 1) * width, ground + 2, 4);
        view_changed = true;
    }
    if (render_data != nullptr) {
        memcpy(tile_layers[2] + x + (y - 1) * width, render_data->tiles[0], 4);
        memcpy(tile_layers[1] + x + y * width, render_data->tiles[1], 4);
        memcpy(tile_layers[1] + x + (y + 1) * width, render_data->tiles[2], 4);
        view_changed = true;
    }
    tile_attributes[x + y * width].fields.blocks_movement =
        tile_attributes[x + 1 + y * width].fields.blocks_movement =
        tile_attributes[x + (y + 1) * width].fields.blocks_movement =
        tile_attributes[x + 1 + (y + 1) * width].fields.blocks_movement = plot.IsTerrainBlocking();
}

void FarmingTutorialMap::SetPlot(i32 x, i32 y, FieldPlot const & plot)
{
    field.PlotAt(x, y) = plot;
    if (field.TryPlotAt(x, y - 1) != nullptr)
        DrawPlot(x * 2, (y - 1) * 2 + 7, field.PlotAt(x, y - 1),
            field.PlotRenderDataAt(x, y - 1));
    DrawPlot(x * 2, y * 2 + 7, field.PlotAt(x, y), field.PlotRenderDataAt(x, y));
    if (field.TryPlotAt(x, y + 1) != nullptr)
        DrawPlot(x * 2, (y + 1) * 2 + 7, field.PlotAt(x, y + 1),
            field.PlotRenderDataAt(x, y + 1));
}
