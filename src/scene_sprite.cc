#include "prelude.h"
#include "gbaio.h"
#include "entity_actor.hh"
#include "world_runtime.hh"
#include "hardware_dma_queue.hh"

#include "scene_sprite.hh"
#include "scene_sprite_indexed.hh"

GameSceneSpriteBase::GameSceneSpriteBase(GameObjectBase * source, u32 size_shift,
    i32 const * palette_kinds, u32 palette_count)
    : world(source), tiles(size_shift), tile_index(tiles.GetTileIndex()),
      palettes(palette_count)
{
    i32 const * current = palette_kinds;
    for (u32 index = 0; index < palette_count; ++index)
        palettes[index] = source->ClaimSpritePaletteResource(*current++);
}

GameSceneSpriteBase::GameSceneSpriteBase(GameObjectBase * source, u32 size_shift, i32 palette_kind)
    : world(source), tiles(size_shift), tile_index(tiles.GetTileIndex()), palettes(1)
{
    palettes[0] = source->ClaimSpritePaletteResource(palette_kind);
}


GameSceneSpriteBase::~GameSceneSpriteBase()
{
    for (u32 index = 0; index < palettes.count; ++index)
        world->ClearSpritePaletteResourceFlag(palettes[index]);
}

void GameSceneSpriteBase::QueueTileUpload(HardwareDmaQueue & queue,
    IndexedResourceTileRange const & range)
{
    u32 byte_count = range.GetByteCount();
    if (byte_count != 0) {
        QueueHardwareDmaTransfer(&queue, range.GetData(), OBJ_VRAM_TILES[tiles.GetTileIndex()], byte_count);
    }
}

void GameSceneSpriteBase::UploadPalettes(IndexedResourcePaletteRange const & range,
    u8 apply_environment_tint)
{
    u32 byte_count = range.GetByteCount();
    if (byte_count != 0) {
        GameObjectBase * object = world;
        u32 count = byte_count / PLTT_SIZE_4BPP;
        IndexedResourcePaletteBank const * current = range.data;
        for (u32 index = 0; index < count; ++index, ++current) {
            object->SetSpritePaletteColors(current->colors, palettes[index], apply_environment_tint);
        }
    }
}

GameSceneIndexedSprite::GameSceneIndexedSprite(IndexedResourceProvider * resource,
    u32 index, GameObjectBase * world, u32 size_shift, i32 const * palette_kinds,
    u32 palette_count, bool refresh_palettes)
    : GameSceneSpriteBase(world, size_shift, palette_kinds, palette_count),
      handle(resource, index, 0x100), tiles_pending_upload(1),
      upload_palettes_each_group(refresh_palettes), palette_uploaded(0)
{
}

GameSceneIndexedSprite::GameSceneIndexedSprite(IndexedResourceProvider * resource,
    u32 index, GameObjectBase * world, u32 size_shift, i32 palette_kind, bool refresh_palettes)
    : GameSceneSpriteBase(world, size_shift, palette_kind),
      handle(resource, index, 0x100), tiles_pending_upload(1),
      upload_palettes_each_group(refresh_palettes), palette_uploaded(0)
{
}

u32 GameSceneSpriteBase::Submit(WorldSpriteDrawBuffer * buffer, i32 x, i32 y,
    u32 priorities, u32 sort_key, IndexedResourceSpriteRange const & range,
    GameObjectBase * palette_source) const
{
    if (tiles.HasHandle()) {
        u32 first_tile = tile_index;
        GameScenePaletteIndices const & palette_indices = palettes;
        return SubmitWorldSpriteRecords(buffer, x, y, priorities, sort_key,
            range, palette_source, first_tile, palette_indices);
    }
    return 0;
}
