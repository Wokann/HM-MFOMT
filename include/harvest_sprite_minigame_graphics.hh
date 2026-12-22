#ifndef HARVEST_SPRITE_MINIGAME_GRAPHICS_HH
#define HARVEST_SPRITE_MINIGAME_GRAPHICS_HH

#include "hardware_dma_queue_storage.hh"
#include "hardware_context.hh"
#include "sprite_oam.h"
#include "obj_tile_collection_storage.hh"
#include "resource_handle.hh"
#include "gbaio.h"
#include <string.h>

// Keep the queue live across descriptor setup and submit the local copy.
static inline void UploadMinigameTiles(HardwareDmaQueue * queue, void const * source,
    u32 tile, u16 bytes)
{
    DmaTransferDescriptor transfer;
    HardwareDmaQueue * destination = queue;
    transfer.SetCopy(source, OBJ_VRAM_TILES[tile], bytes);
    destination->PushBack(transfer);
}

static inline void UploadMinigamePalette(HardwareDmaQueue * queue,
    IndexedResourcePaletteRange const & range, void * address)
{
    DmaTransferDescriptor transfer;
    IndexedResourcePaletteBank const * const & palette = range.GetData();
    u32 const & bytes = range.GetByteCount();
    HardwareDmaQueue * destination = queue;
    transfer.SetCopy(palette, address, bytes);
    destination->PushBack(transfer);
}

template<class Core>
static inline void DrawMinigameTimer(Core * core)
{
    HardwareSpriteBufferState * buffer = GetHardwareSpriteBuffer(&core->state);
    HardwareSpriteOamEntry const & timer = core->timer_sprite;
    u32 count = buffer->sprite_count;
    if (count < ARRAY_COUNT(buffer->sprites)) {
        // Submit the two position attributes and the tile, leaving the affine coefficient intact.
        HardwareSpriteOamWords & target = buffer->sprites[count].words;
        memcpy(&target.position_and_mode, &timer, sizeof(target.position_and_mode));
        memcpy(&target.tile_palette, &core->timer_sprite.tile, sizeof(target.tile_palette));
        buffer->sprite_count = count + 1;
    }
}

// The queue, index and palette temporaries use const references to preserve DMA spill order.
// Look up the tile index after loading the tile data, before querying its size.
#define UPLOAD_MINIGAME_GROUP(state_slot, group, tile, palette) { \
    HardwareDmaQueue * const & queue = GetHardwareDmaQueue(state_slot); \
    IndexedResourceTileRange const & tiles = (group).tiles; \
    IndexedResourceTileUnit const * data = tiles.data; \
    u32 const & index = (tile).GetTileIndex(); \
    UploadMinigameTiles(queue, data, index, tiles.GetByteCount()); \
    UploadMinigamePalette(GetHardwareDmaQueue(state_slot), (group).palettes, OBJ_PLTT_BANKS[palette]); \
}

#endif // HARVEST_SPRITE_MINIGAME_GRAPHICS_HH
