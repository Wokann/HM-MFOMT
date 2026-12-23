#ifndef SCENE_SPRITE_HH
#define SCENE_SPRITE_HH

#include "prelude.h"
#include "game_object.hh"
#include "resource_handle.hh"
#include "obj_tile_collection_storage.hh"
#include <string.h>

struct GameObject;

// Zero marks an uncached bank. A failed lookup (-1) remains negative on decode.
enum {
    SPRITE_PALETTE_BANK_COUNT = 16,
    SPRITE_PALETTE_CACHE_BIAS = SPRITE_PALETTE_BANK_COUNT,
};

// Maps each source OAM palette number to a world palette resource index.
struct GameScenePaletteIndices {
private:
    void Initialize(u32 input_count, u8 const & initial)
    {
        count = 0;
        if (input_count <= ARRAY_COUNT(resource_indices)) {
            memset(resource_indices, initial, input_count);
            count = input_count;
        }
    }

public:
    GameScenePaletteIndices() : count(0) {}

    GameScenePaletteIndices(GameScenePaletteIndices const & other) : count(0)
    {
        u32 input_count = other.count;
        u8 const * first = other.resource_indices;
        u8 * destination = resource_indices;
        u8 const * last = first + input_count;
        if (last != first)
            memmove(destination, first, last - first);
        count = input_count;
    }

    explicit GameScenePaletteIndices(u32 input_count)
    {
        Initialize(input_count, 0);
    }

    u32 count;
    u8 resource_indices[SPRITE_PALETTE_BANK_COUNT];

    u8 * End() { return resource_indices + count; }

    u8 & operator[](u32 index) { return resource_indices[index]; }
};



#pragma interface "scene_sprite.hh"

struct HardwareDmaQueue;
struct WorldSpriteDrawBuffer;

struct GameSceneSpriteDrawContext {
    HardwareDmaQueue * queue;
    WorldSpriteDrawBuffer * buffer;

    GameSceneSpriteDrawContext(HardwareDmaQueue * queue, WorldSpriteDrawBuffer * buffer)
        : queue(queue), buffer(buffer) {}
};

// Native sprites own OBJ tiles and borrow the common world palette interface.
struct GameSceneSpriteBase {
    GameObjectBase * world;
    ObjTileCollectionEntry tiles;
    u16 tile_index;
    GameScenePaletteIndices palettes;

    GameSceneSpriteBase(GameObjectBase * world, u32 size_shift,
        i32 const * palette_kinds, u32 palette_count);
    GameSceneSpriteBase(GameObjectBase * world, u32 size_shift, i32 palette_kind);
    GameSceneSpriteBase(GameSceneSpriteBase const & other);
    virtual ~GameSceneSpriteBase();

    void QueueTileUpload(HardwareDmaQueue & queue, IndexedResourceTileRange const & range);
    void UploadPalettes(IndexedResourcePaletteRange const & range, u8 apply_environment_tint);

    u32 Submit(WorldSpriteDrawBuffer * buffer, i32 x, i32 y, u32 priorities,
        u32 sort_key, IndexedResourceSpriteRange const & range, GameObjectBase * palette_source) const;
};

EXTERN_C

// ARM entry in IWRAM, distinct from the direct hardware OAM submission path.
// priorities packs a two-bit destination priority for each source priority.
// sort_key occupies the high bits of each queued key; the low seven are the
// sprite index. The return counts visible records even when the queue is full.
u32 SubmitWorldSpriteRecords(WorldSpriteDrawBuffer * buffer, i32 x, i32 y,
    u32 priorities, u32 sort_key, IndexedResourceSpriteRange const & range,
    GameObjectBase * palette_source, u32 tile_offset,
    GameScenePaletteIndices const & palette_map)
#ifndef FOMT_ARM_CODE
    __attribute__((long_call))
#endif
    ;

EXTERN_C_END

static inline u32 SubmitGameSceneSprite(GameSceneSpriteBase const * sprite,
    WorldSpriteDrawBuffer * buffer, i32 x, i32 y, u32 priorities, u32 sort_key,
    IndexedResourceSpriteRange const & range, GameObjectBase * palette_source)
{
    bool has_handle = sprite->tiles.HasHandle();
    if (has_handle) {
        u32 first_tile = sprite->tile_index;
        GameScenePaletteIndices const & palette_indices = sprite->palettes;
        return SubmitWorldSpriteRecords(buffer, x, y, priorities, sort_key,
            range, palette_source, first_tile, palette_indices);
    }
    return 0;
}


#endif // SCENE_SPRITE_HH
