#pragma implementation "world_sprite_effects.hh"
#include "world_sprite_effects.hh"
#include "constants/object_icons.h"
#include "new.hh"
#include "gbaio.h"
#include "scene_sprite.hh"
#include "hardware_dma_queue.hh"

#include <new>
#include <string.h>

namespace {

struct WorldEffectFrameLoad {
    u8 frame_storage[sizeof(WorldSpriteEffectFrames)] ALIGN(__alignof__(WorldSpriteEffectFrames));
    u8 group_storage[sizeof(IndexedResourceGroupResult)] ALIGN(__alignof__(IndexedResourceGroupResult));
};

// GetGroupData receives the hidden result pointer before the archive receiver.
typedef void (*ResolveEffectGroup)(IndexedResourceGroupResult *, IndexedResourceArchive const *, u32);
}

WorldSpriteEffects::WorldSpriteEffects(GameObjectBase *world, i32 map_data)
{
    WorldEffectFrameLoad load;
    // Cursor declaration order affects the stack slots for frame and palette addresses.
    WorldSpriteEffectFrames * destination;
    WorldSpriteEffectFrames * loading;
    IndexedResourceGroupResult * group;
    u16 range_bytes;
    bool use_snow_resources;
    ResolveEffectGroup * archive_vtable;
    IndexedResourceArchive * archive;
    u32 group_index;

    WorldSpriteEffectFrames * frame_cursor;
    u32 const frame_count = ARRAY_COUNT(state->frames);
    i32 const last_frame = frame_count - 1;
    u32 const instance_count = ARRAY_COUNT(state->instances);
    i32 const last_instance = instance_count - 1;
    u32 const group_count = ARRAY_COUNT(state->frames[0].groups);
    i32 const last_group = group_count - 1;
    u32 const palette_capacity = ARRAY_COUNT(state->palettes.resource_indices);
    i32 const scene_palette_kind = WORLD_PALETTE_WORLD_EFFECT;

    WorldSpriteEffectsState * effects =
        static_cast<WorldSpriteEffectsState *>(::operator new(sizeof(*effects)));
    effects->world = world;
    u32 palettes_offset = offsetof(WorldSpriteEffectsState, palettes);
    u32 instances_offset = offsetof(WorldSpriteEffectsState, instances);
    switch (map_data) {
    default:
        use_snow_resources = false;
        break;
    case MAP_DATA_FARM_WINTER:
    case MAP_DATA_FOREST_WINTER:
    case MAP_DATA_MOTHERS_HILL_MIDDLE_WINTER:
        use_snow_resources = true;
        break;
    }
    effects->use_snow_resources = use_snow_resources;
    effects->tiles_upload_pending = 0;
    effects->palette_upload_pending = 0;

    frame_cursor = effects->frames;
    for (i32 remaining = last_frame; remaining != -1; remaining--) {
        new (InPlace, frame_cursor) WorldSpriteEffectFrames;
        ++frame_cursor;
    }

    u32 frame_index;

    // Take the palette address independently on each side of the archive calls.
    new (InPlace, reinterpret_cast<u8 *>(effects) + palettes_offset) GameScenePaletteIndices;

    WorldSpriteEffectInstance * instance =
        reinterpret_cast<WorldSpriteEffectInstance *>(reinterpret_cast<u8 *>(effects) + instances_offset);
    for (i32 remaining = last_instance; remaining != -1; --remaining) {
        new (InPlace, instance) WorldSpriteEffectInstance;
        ++instance;
    }

    archive = world->GetObjectIconArchive();
    for (frame_index = WORLD_SPRITE_EFFECT_CUT_VEGETATION; frame_index < frame_count; frame_index++) {
        destination = &effects->frames[frame_index];
        loading = reinterpret_cast<WorldSpriteEffectFrames *>(load.frame_storage);
        u32 resource_index;
        if (effects->use_snow_resources) {
            switch (frame_index) {
            case WORLD_SPRITE_EFFECT_CUT_VEGETATION:
                resource_index = ICON_EFFECT_CUT_VEGETATION;
                break;
            case WORLD_SPRITE_EFFECT_BREAK_LUMBER:
                resource_index = ICON_EFFECT_BREAK_LUMBER_SNOW;
                break;
            case WORLD_SPRITE_EFFECT_BREAK_GOLDEN_LUMBER:
                resource_index = ICON_EFFECT_BREAK_GOLDEN_LUMBER_SNOW;
                break;
            case WORLD_SPRITE_EFFECT_BREAK_SMALL_STONE:
                resource_index = ICON_EFFECT_BREAK_SMALL_STONE_SNOW;
                break;
            case WORLD_SPRITE_EFFECT_BREAK_BRANCH:
                resource_index = ICON_EFFECT_BREAK_BRANCH_SNOW;
                break;
            case WORLD_SPRITE_EFFECT_BREAK_MINE_ROCK:
                resource_index = ICON_EFFECT_BREAK_MINE_ROCK;
                break;
            case WORLD_SPRITE_EFFECT_BREAK_LARGE_STONE:
                resource_index = ICON_EFFECT_BREAK_LARGE_STONE_SNOW;
                break;
            case WORLD_SPRITE_EFFECT_BREAK_STUMP:
                resource_index = ICON_EFFECT_BREAK_STUMP_SNOW;
                break;
            case WORLD_SPRITE_EFFECT_BREAK_LARGE_PLOT_STONE:
                resource_index = ICON_EFFECT_BREAK_LARGE_PLOT_STONE_SNOW;
                break;
            case WORLD_SPRITE_EFFECT_BREAK_HUGE_STONE:
                resource_index = ICON_EFFECT_BREAK_HUGE_STONE_SNOW;
                break;
            default:
                resource_index = 0;
                break;
            }
        } else {
            switch (frame_index) {
            case WORLD_SPRITE_EFFECT_CUT_VEGETATION:
                resource_index = ICON_EFFECT_CUT_VEGETATION;
                break;
            case WORLD_SPRITE_EFFECT_BREAK_LUMBER:
                resource_index = ICON_EFFECT_BREAK_LUMBER;
                break;
            case WORLD_SPRITE_EFFECT_BREAK_GOLDEN_LUMBER:
                resource_index = ICON_EFFECT_BREAK_GOLDEN_LUMBER;
                break;
            case WORLD_SPRITE_EFFECT_BREAK_SMALL_STONE:
                resource_index = ICON_EFFECT_BREAK_SMALL_STONE;
                break;
            case WORLD_SPRITE_EFFECT_BREAK_BRANCH:
                resource_index = ICON_EFFECT_BREAK_BRANCH;
                break;
            case WORLD_SPRITE_EFFECT_BREAK_MINE_ROCK:
                resource_index = ICON_EFFECT_BREAK_MINE_ROCK;
                break;
            case WORLD_SPRITE_EFFECT_BREAK_LARGE_STONE:
                resource_index = ICON_EFFECT_BREAK_LARGE_STONE;
                break;
            case WORLD_SPRITE_EFFECT_BREAK_STUMP:
                resource_index = ICON_EFFECT_BREAK_STUMP;
                break;
            case WORLD_SPRITE_EFFECT_BREAK_LARGE_PLOT_STONE:
                resource_index = ICON_EFFECT_BREAK_LARGE_PLOT_STONE;
                break;
            case WORLD_SPRITE_EFFECT_BREAK_HUGE_STONE:
                resource_index = ICON_EFFECT_BREAK_HUGE_STONE;
                break;
            default:
                resource_index = 0;
                break;
            }
        }

        // Construct members separately to save the frame address before the icon index.
        WorldSpriteEffectFrames * frame = loading;
        u32 const icon_index = resource_index;
        frame->tiles_allocated = false;
        frame->tiles_upload_pending = false;
        group = frame->groups;
        for (i32 remaining = last_group; remaining != -1; --remaining) {
            new (InPlace, group) IndexedResourceGroupResult;
            ++group;
        }

        ObjTileCollectionEntry * tile = frame->tiles;
        for (i32 remaining = ARRAY_COUNT(frame->tiles) - 1; remaining != -1; --remaining) {
            new (InPlace, tile) ObjTileCollectionEntry;
            ++tile;
        }

        // Reload the cursor here to preserve the frame pointer across both virtual calls.
        loading = frame;

        for (group_index = 0, group = loading->groups;
             group_index < group_count; group++, group_index++) {
            // Cache the virtual table across Resolve and GetGroupData. The zero offsets prevent the
            // compiler from merging the return and copy addresses too early.
            archive_vtable = *reinterpret_cast<ResolveEffectGroup **>(archive);
            {
                u32 const index = archive->Resolve(icon_index)[group_index].group_index;
                archive_vtable[4](
                    reinterpret_cast<IndexedResourceGroupResult *>(
                        load.group_storage + (static_cast<u16>(index) >> 16)),
                    archive, index);
            }
            {
                // The archive virtual return uses this buffer for both sides
                // of the copy emitted by the original compiler.
                u32 const group_offset = static_cast<u16>(group_index) >> 16;
                u8 * result = load.group_storage + group_offset;
                memcpy(result, load.group_storage + group_offset, sizeof(load.group_storage));
            }
            *group = *reinterpret_cast<IndexedResourceGroupResult const *>(load.group_storage);

            if (group->tiles.GetData() != 0)
                range_bytes = group->tiles.byte_count;
            else
                range_bytes = 0;
            if (range_bytes == 0)
                break;

            if (group->palettes.GetData() != 0)
                range_bytes = group->palettes.byte_count;
            else
                range_bytes = 0;
            if (range_bytes == 0)
                break;
        }

        // Recover the frame base separately for assignment and destruction.
        WorldSpriteEffectFrames * loaded = reinterpret_cast<WorldSpriteEffectFrames *>(load.frame_storage);
        *destination = *loaded;
        loaded->~WorldSpriteEffectFrames();
    }

    u32 palette_index = world->ClaimSpritePaletteResource(scene_palette_kind);
    GameScenePaletteIndices * palettes =
        reinterpret_cast<GameScenePaletteIndices *>(reinterpret_cast<u8 *>(effects) + palettes_offset);
    if (palettes->count < palette_capacity) {
        u8 * palette_slot = palettes->End();
        if (palette_slot)
            *palette_slot = palette_index;
        palettes->count++;
    }
    state = effects;
}

WorldSpriteEffects::~WorldSpriteEffects()
{
    delete state;
}


void WorldSpriteEffects::Update()
{
    state->Update();
}

inline void WorldSpriteEffectFrames::PrepareResources(HardwareDmaQueue & queue)
{
    for (u32 index = 0; index < ARRAY_COUNT(groups); ++index) {
        IndexedResourceTileUnit const * source = groups[index].tiles.GetData();
        u32 tile_index = tiles[index].GetTileIndex();
        u32 byte_count = groups[index].tiles.GetByteCount();
        QueueHardwareDmaTransfer(&queue, source, OBJ_VRAM_TILES[tile_index], byte_count);
    }
    tiles_upload_pending = false;
}

inline void WorldSpriteEffectsState::Draw(WorldSpriteDrawBuffer * buffer, HardwareDmaQueue & queue)
{
    WorldSpriteEffectsState * data = this;
    GameObjectBase * world = data->world;
    if (data->tiles_upload_pending) {
        for (u32 kind = 0; kind < ARRAY_COUNT(data->frames); ++kind) {
            WorldSpriteEffectFrames & frame = data->frames[kind];
            if (frame.tiles_allocated && frame.tiles_upload_pending) {
                frame.PrepareResources(queue);
            }
        }
        data->tiles_upload_pending = false;
    }
    if (data->palette_upload_pending) {
        world->SetSpritePaletteColors(
            data->frames[data->palette_source_kind].groups[0].palettes.GetData()->colors,
            data->palettes[0], 1);
        data->palette_upload_pending = false;
    }
    i32 camera_x = world->GetCameraX();
    i32 camera_y = world->GetCameraY();
    u32 index = 0;
    GameScenePaletteIndices const & palette_indices = data->palettes;
    for (; index < ARRAY_COUNT(data->instances); ++index) {
        WorldSpriteEffectInstance & instance = data->instances[index];
        if (instance.active) {
            WorldSpriteEffectFrames & frame = data->frames[instance.kind];
            u32 frame_index = 0;
            if (instance.lifetime <= 6)
                frame_index = 1;
            i32 world_y = instance.y;
            u32 sort_key = 0x8000 - world_y;
            i32 x = instance.x - camera_x;
            i32 y = world_y - camera_y;
            IndexedResourceGroupResult & group = frame.groups[frame_index];
            ObjTileCollectionEntry const & tile = frame.tiles[frame_index];
            u32 tile_index = tile.GetTileIndex();
            SubmitWorldSpriteRecords(buffer, x, y, 0xAA, sort_key,
                group.sprites, world, tile_index, palette_indices);
        }
    }
}

void WorldSpriteEffects::Draw(WorldSpriteDrawBuffer * buffer, HardwareDmaQueue & queue)
{
    state->Draw(buffer, queue);
}

static inline u32 GetWorldEffectTileSizeShift(u32 kind)
{
    switch (kind) {
    case WORLD_SPRITE_EFFECT_BREAK_GOLDEN_LUMBER:
    case WORLD_SPRITE_EFFECT_BREAK_LUMBER:
        return 2;
    case WORLD_SPRITE_EFFECT_CUT_VEGETATION:
    case WORLD_SPRITE_EFFECT_BREAK_SMALL_STONE:
    case WORLD_SPRITE_EFFECT_BREAK_BRANCH:
    case WORLD_SPRITE_EFFECT_BREAK_MINE_ROCK:
    default:
        return 3;
    case WORLD_SPRITE_EFFECT_BREAK_LARGE_STONE:
    case WORLD_SPRITE_EFFECT_BREAK_STUMP:
        return 5;
    case WORLD_SPRITE_EFFECT_BREAK_LARGE_PLOT_STONE:
        return 4;
    case WORLD_SPRITE_EFFECT_BREAK_HUGE_STONE:
        return 6;
    }
}

static inline void AllocateWorldEffectTiles(WorldSpriteEffectFrames & frame, u32 size_shift)
{
    for (u32 index = 0; index < ARRAY_COUNT(frame.tiles); ++index) {
        frame.tiles[index].Reset(size_shift);
        if (!frame.tiles[index].HasHandle())
            return;
    }
    frame.tiles_allocated = true;
    frame.tiles_upload_pending = true;
}

static inline void PrepareWorldEffectPalette(WorldSpriteEffectsState & state, u32 kind)
{
    if (!(state.frames + kind)->tiles_allocated) {
        AllocateWorldEffectTiles(state.frames[kind], GetWorldEffectTileSizeShift(kind));
        state.tiles_upload_pending = true;
    }
    state.palette_upload_pending = true;
    state.palette_source_kind = kind;
}

extern "C" void SpawnWorldSpriteEffect(WorldSpriteEffects * effects, i32 x, i32 y, u32 kind)
{
    WorldSpriteEffectsState & state = *effects->state;
    for (u32 index = 0; index < ARRAY_COUNT(state.instances); ++index) {
        WorldSpriteEffectInstance & instance = state.instances[index];
        if (instance.active)
            continue;

        instance.x = x;
        instance.y = y;
        instance.active = true;
        instance.lifetime = 12;
        instance.kind = kind;

        PrepareWorldEffectPalette(state, kind);
        break;
    }
}
