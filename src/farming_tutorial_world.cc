#include "utility/algorithm.hh"
#include "constants/entities.h"
#include "constants/maps.h"
#include <new>
#include <iterator>
#include "hardware_dma_queue.hh"
#include "thumb_register_scope.h"
#include "world_sprite_buffer.hh"
#include "farming_tutorial_world.hh"
#include "farming_tutorial_player.hh"
#include "world_prop_entities.hh"
#include "scene_sprite_indexed.hh"
#include "world_sprite_effects.hh"
#include "entity_auxiliary_sprites.hh"
#include "map_data.hh"
#include "map_selection.h"

FarmingTutorialWorld::FarmingTutorialWorld(GameSceneWorldMapOwner map)
    : data(map)
{
    data.map->SetLocation(Location(MAP_TUTORIAL_CROP_FIELD, 0, 0), 0, 0, 30);
    data.entity_auxiliary_sprites = new EntityAuxiliarySprites(this);
    data.sprite_effects = nullptr;
    data.sprite_effects = new WorldSpriteEffects(this, data.map->map_data_id);
    for (u32 index = 0; index < ARRAY_COUNT(data.entities); ++index)
        RebuildEntity(index);
}

void FarmingTutorialWorld::Update(GameObjectUpdateContext const & input)
{
    data.map->Update();
    if (data.sprite_effects.Get() != nullptr)
        data.sprite_effects->Update();
    bool has_sprite = data.item_landing_graphic.sprite.Get() != nullptr;
    if (has_sprite) {
        WorldItemLandingGraphic & landing = data.item_landing_graphic;
        if (landing.timed) {
            if (--landing.remaining_frames == 0)
                landing.sprite = nullptr;
            else {
                GameSceneIndexedSprite * sprite = landing.sprite.Get();
                if (sprite->first_frame_pending == 0) {
                    if (UpdateIndexedResourceHandle(&sprite->handle).flags.group_changed)
                        sprite->tiles_pending_upload = 1;
                } else
                    sprite->first_frame_pending = 0;
            }
            landing.flicker_phase = (landing.flicker_phase + 1) & 7;
        } else if (landing.sprite->UpdateAnimation().flags.wrapped)
            landing.sprite = nullptr;
    }
    AEntity ** current = data.entities;
    AEntity ** end = data.EntitiesEnd();
    EntityUpdateContext context(input.input, false);
    for (; current != end; ++current) {
        AEntity * entity = *current;
        if (entity != nullptr)
            entity->UpdateWhileSuspended(context);
    }
}

void FarmingTutorialWorld::Draw(GameObjectDrawContext const & input)
{
    FillN(data.palette_cache.encoded_palette_banks,
        static_cast<i32>(ARRAY_COUNT(data.palette_cache.encoded_palette_banks)), 0);
    data.map->Draw(*input.queue, *input.display, *input.commands);

    EntityAuxiliarySprites * auxiliary = data.entity_auxiliary_sprites.Get();
    HardwareDmaQueue * dma = input.queue;
    if (auxiliary->resources_pending) {
        auxiliary->PrepareResources(*dma);
        auxiliary->resources_pending = 0;
    }

    data.palette_cache.BeginFrame();
    // Fetch the sprite buffer again after the map and auxiliary sprites have drawn.
    u32 capacity = 124 - input.sprites->sprite_count;
    if (capacity <= 128) {
        WorldSpriteDrawBuffer buffer;
        EntityDrawContext draw;
        i32 x = GetCameraX();
        i32 y = GetCameraY();
        draw.Set(input.queue, input.display, &buffer, x, y);

        // Keep the entity base in a register for the later circular scan.
        AEntity ** entities;
        THUMB_REGISTER_SCOPE(3, entities = data.entities);
        AEntity ** player = entities + ENTITY_TUTORIAL_PLAYER;
        if (*player)
            (*player)->Draw(draw);

        WorldSpriteEffects * effects = data.sprite_effects.Get();
        if (effects)
            effects->Draw(&buffer, *draw.queue);

        WorldItemLandingGraphic & landing = data.item_landing_graphic;
        if (landing.HasSprite()) {
            GameSceneSpriteDrawContext const sprites(draw.queue, draw.buffer);
            i32 camera_x = GetCameraX();
            i32 camera_y = GetCameraY();
            GameSceneSpriteDrawContext const & context = sprites;
            if (landing.HasSprite()) {
                if (landing.timed) {
                    if (landing.flicker_phase > 2) {
                        landing.sprite->Draw(context, landing.position.x - camera_x,
                            landing.position.y - camera_y, 0xAA, 0x8000 - landing.position.y);
                    }
                } else {
                    landing.sprite->Draw(context, landing.position.x - camera_x,
                        landing.position.y - camera_y, 0xAA, 0x8000 - landing.position.y);
                }
            }
        }

        u32 cursor = data.entity_draw_cursor;
        u32 count = ARRAY_COUNT(data.entities);
        if (cursor >= count)
            cursor = 0;
        AEntity ** start = entities + cursor;
        AEntity ** end = data.EntitiesEnd();
        AEntity ** current = start;
        // The shared entry test and full-lap exit preserve the original Thumb spill order.
        goto check_capacity;
        do {
            // The folded guard keeps the queue reference in the original Thumb allocation.
            if (static_cast<u16>(cursor) >> 16)
                draw.queue = input.queue;
            if (current != player && *current)
                (*current)->Draw(draw);
            if (++current == end)
                current = entities;
            if (current == start)
                goto finished;
        check_capacity:;
        } while (buffer.count < capacity);
        cursor = 0;
        std::distance(entities, current, cursor);
    finished:
        data.entity_draw_cursor = cursor;
        buffer.WriteSprites(*input.sprites);
    }

    // Upload dirty palettes before releasing the slots left over from the previous frame.
    {
        GameScenePaletteCache * cache = &data.palette_cache;
        HardwareDmaQueue * queue = input.queue;
        u32 i = 0;
        u32 count = cache->used_slots;
        for (; i < count; ++i) {
            GameScenePaletteSlot * slots = cache->slot_pool.entries;
            GameScenePaletteSlot * entry = slots + i;
            if (static_cast<u8>(entry->resource_index) >> 7)
                continue;
            i32 index = entry->resource_index;
            GameScenePaletteResource * resources = cache->resources;
            GameScenePaletteResource * palette = resources + index;
            if (!palette->palette_dirty && entry->uploaded)
                continue;

            DmaTransferDescriptor transfer;
            // Keep the destination in a low register during descriptor setup.
            do {
                transfer.SetCopy(&palette->base_palette,
                    OBJ_PLTT_BANKS[entry->palette_bank], PLTT_SIZE_4BPP);
            } while (0);
            queue->PushBack(transfer);
            palette->palette_dirty = false;
            if (!entry->uploaded && !(static_cast<u8>(entry->resource_index) >> 7))
                entry->uploaded = true;
        }
    }
    data.palette_cache.ReleaseUnusedSlots();
}

void FarmingTutorialWorld::ChangeMap(Location const & location)
{
    AEntity ** current = data.entities;
    AEntity ** end = data.EntitiesEnd();
    for (; current != end; ++current) {
        AEntity * entity = *current;
        if (entity != nullptr)
            entity->ReleaseVisualController();
    }
    data.entity_auxiliary_sprites = nullptr;
    data.sprite_effects = nullptr;
    data.map->SetLocation(location, 0, 0, 30);
    data.entity_auxiliary_sprites = new EntityAuxiliarySprites(this);
    data.sprite_effects = new WorldSpriteEffects(this, data.map->map_data_id);
    current = data.entities;
    end = data.EntitiesEnd();
    for (; current != end; ++current) {
        AEntity * entity = *current;
        if (entity != nullptr)
            entity->RefreshVisualController();
    }
}

inline FarmingTutorialActor::FarmingTutorialActor(FarmingTutorialWorldBase * world)
    : AActorEntity(world, ActorLocation(Location(MAP_NONE, 0, 0), FACING_DOWN), 2, 0)
{
}

void FarmingTutorialWorld::RebuildEntity(u32 entity_id)
{
    AEntity ** entry = data.entities;
    std::advance(entry, entity_id);
    if (*entry != nullptr) {
        delete *entry;
        *entry = nullptr;
    }

    AEntity * entity = nullptr;
    switch (entity_id) {
    case ENTITY_TUTORIAL_PLAYER:
        entity = CreateFarmingTutorialPlayer(this);
        break;
    case ENTITY_TUTORIAL_ADULT_ANIMAL_SLOT_1:
    case ENTITY_TUTORIAL_ADULT_ANIMAL_SLOT_2:
    case ENTITY_TUTORIAL_YOUNG_ANIMAL:
        entity = new FarmingTutorialActor(this);
        break;
    case ENTITY_TUTORIAL_EGG_SLOT_1:
    case ENTITY_TUTORIAL_EGG_SLOT_2:
        entity = new CoopEggEntity(this, Location(MAP_NONE, 0, 0));
        break;
    }
    if (entity) {
        AEntity ** entry = data.entities;
        std::advance(entry, entity_id);
        *entry = entity;
        entity->RefreshVisualController();
    }
}

u32 FarmingTutorialWorld::ClaimSpritePaletteResource(i32 kind)
{
    switch (static_cast<u32>(kind)) {
    case WORLD_PALETTE_PLAYER: return 0;
    case WORLD_PALETTE_HELD_ITEM:
    case WORLD_PALETTE_TOOL_ICON:
    case WORLD_PALETTE_SHARED_ICON_4: return 1;
    case WORLD_PALETTE_WORLD_EFFECT:
    case WORLD_PALETTE_PLAYER_EFFECT: return 2;
    case WORLD_PALETTE_EMOTION_BUBBLE: return 3;
    case WORLD_PALETTE_ACTOR_AUXILIARY:
    case WORLD_PALETTE_SNOW:
    case WORLD_PALETTE_RAIN:
    case WORLD_PALETTE_FOOTPRINT: return 4;
    case WORLD_PALETTE_DOG:
    case WORLD_PALETTE_DOG_BALL:
    case WORLD_PALETTE_SHIPPING_BASKET:
    case WORLD_PALETTE_MOLE: return 5;
    }
    for (u32 index = 6; index < data.palette_cache.ResourceCount(); ++index) {
        u8 & claimed = data.palette_cache.resources[index].claimed;
        if (claimed == 0) {
            claimed = 1;
            return index;
        }
    }
    return data.palette_cache.ResourceCount() - 1;
}

MapTerrainView FarmingTutorialWorld::GetMapTerrain(u32 map_id)
{
    if (map_id > MAP_LAKE_MINE_FLOOR_255)
        return MapTerrainView(nullptr, nullptr, 0, 0);
    GameSceneWorldMap * current = data.map.value;
    u32 current_map = current->map;
    u32 data_id = current_map == map_id
        ? current->map_data_id : SelectMapDataId(map_id, 1, 0, 0, 0);
    MapData const * descriptor = GetMapData(data_id);
    u32 width = descriptor->width;
    u32 height = descriptor->height;
    if (current_map == map_id) {
        GameSceneWorldMap * active = data.map.value;
        // The native active-map path performs this lookup before reading its grid.
        GetMapData(active->map_data_id);
        u8 const * indices = nullptr;
        FieldRenderTileAttributes const * attributes = active->tile_attributes;
        return MapTerrainView(attributes, indices, width, height);
    }
    u8 const * indices = descriptor->GetTerrainIndices();
    FieldRenderTileAttributes const * attributes = descriptor->terrain_attributes;
    return MapTerrainView(attributes, indices, width, height);
}

extern "C" SmartPtr<FarmingTutorialWorldBase> CreateFarmingTutorialWorld()
{
    GameSceneWorldMap * map = new FarmingTutorialMap;
    return SmartPtr<FarmingTutorialWorldBase>(new FarmingTutorialWorld(GameSceneWorldMapOwner(map)));
}

extern "C" GameSceneWorldMap * GetTutorialWorldMapPointer(FarmingTutorialWorld * world)
{
    return world->data.map.value;
}

extern "C" GameSceneWorldMap * GetTutorialWorldMapPointer_2(FarmingTutorialWorld * world)
{
    return world->data.map.value;
}

u32 FarmingTutorialWorld::ShowItemLanding(Location const & location, u16 resource_index)
{
    MapTerrainView terrain = GetMapTerrain(location.map);
    bool on_land = !IsMapTerrainFootprintOnWater(terrain, location.x, location.y);
    Vec2 position(location.x, location.y);
    return data.item_landing_graphic.Reset(GetObjectIconArchive(), resource_index, this, position, on_land);
}

void FarmingTutorialWorld::SpawnEffect(i32 x, i32 y, u32 kind)
{
    i32 offset_x = 0;
    i32 offset_y = 0;
    switch (kind) {
    case WORLD_SPRITE_EFFECT_CUT_VEGETATION:
    case WORLD_SPRITE_EFFECT_BREAK_GOLDEN_LUMBER:
    case WORLD_SPRITE_EFFECT_BREAK_LUMBER:
    case WORLD_SPRITE_EFFECT_BREAK_SMALL_STONE:
        offset_x = TILE_PIXELS;
        offset_y = PLOT_PIXELS;
        break;
    case WORLD_SPRITE_EFFECT_BREAK_BRANCH:
        offset_x = TILE_PIXELS;
        offset_y = 11;
        break;
    case WORLD_SPRITE_EFFECT_BREAK_LARGE_STONE:
    case WORLD_SPRITE_EFFECT_BREAK_STUMP:
    case WORLD_SPRITE_EFFECT_BREAK_LARGE_PLOT_STONE:
        offset_x = PLOT_PIXELS;
        offset_y = 2 * PLOT_PIXELS;
        break;
    case WORLD_SPRITE_EFFECT_BREAK_MINE_ROCK:
    default:
        break;
    }
    WorldSpriteEffects * effects = data.sprite_effects.Get();
    i32 const pixel_x = x * PLOT_PIXELS + offset_x;
    i32 const plot_y = y * PLOT_PIXELS;
    offset_y += FIELD_TOP_PIXELS;
    SpawnWorldSpriteEffect(effects, pixel_x, plot_y + offset_y, kind);
}

void FarmingTutorialWorld::SetPlot(i32 x, i32 y, FieldPlot const & plot)
{
    ((FarmingTutorialMap *)data.map.value)->SetPlot(x, y, plot);
}

void FarmingTutorialWorld::RefreshChickenCoopIncubator(i32 incubator)
{
    RefreshWorldMapCoopIncubator(data.map.value, incubator);
}

i32 FarmingTutorialWorld::SwapRecordPlayerAlbum(i32 article)
{
    ShowWorldMapRecordPlayerWithAlbum(data.map.value);
    return 0;
}

i32 FarmingTutorialWorld::RemoveRecordPlayerAlbum()
{
    ShowWorldMapEmptyRecordPlayer(data.map.value);
    return 0;
}

void FarmingTutorialWorld::RefreshChickenFeedTrough(i32 trough)
{
    RefreshCoopFeedTrough(data.map.value, trough);
}

void FarmingTutorialWorld::RefreshBarnFeedTrough(i32 trough)
{
    ::RefreshBarnFeedTrough(data.map.value, trough);
}

void FarmingTutorialWorld::RestoreAfterRecipeMenu()
{
    RestoreWorldMapAfterRecipeMenu(data.map.value);
}

void FarmingTutorialWorld::PrepareRecipeMenuTransition()
{
    PrepareWorldMapRecipeMenu(data.map.value);
}

void FarmingTutorialWorld::RestoreAfterCookingMenu()
{
    RestoreWorldMapAfterCookingMenu(data.map.value);
}

void FarmingTutorialWorld::PrepareCookingMenuTransition()
{
    PrepareWorldMapCookingMenu(data.map.value);
}

void FarmingTutorialWorld::RestoreAfterToolChestMenu()
{
    RestoreWorldMapAfterToolChestMenu(data.map.value);
}

void FarmingTutorialWorld::PrepareToolChestMenuTransition()
{
    PrepareWorldMapToolChestMenu(data.map.value);
}

void FarmingTutorialWorld::StartShipmentBoxDepositAnimation()
{
    StartWorldMapShipmentBoxAnimation(data.map.value);
}

extern "C" IndexedResourceArchive * GetTutorialWorldBeachHouseSpriteArchive(FarmingTutorialWorld * world)
{
    return &world->data.beach_house_sprite_archive;
}

IndexedResourceArchive * FarmingTutorialWorld::GetEventScrollingSpriteArchive()
{
    return &data.event_scrolling_sprite_archive;
}

IndexedResourceArchive * FarmingTutorialWorld::GetEventStarSparkleArchive()
{
    return &data.event_star_sparkle_archive;
}

IndexedResourceArchive * FarmingTutorialWorld::GetMoonViewingArchive()
{
    return &data.moon_viewing_archive;
}

IndexedResourceArchive * FarmingTutorialWorld::GetNewYearSunriseArchive()
{
    return &data.new_year_sunrise_archive;
}

extern "C" IndexedResourceArchive * GetTutorialWorldMapSpriteArchive(FarmingTutorialWorld * world)
{
    return &world->data.map_sprite_archive;
}

extern "C" IndexedResourceArchive * GetTutorialWorldRainArchive(FarmingTutorialWorld * world)
{
    return &world->data.rain_archive;
}

extern "C" IndexedResourceArchive * GetTutorialWorldSnowArchive(FarmingTutorialWorld * world)
{
    return &world->data.snow_archive;
}

IndexedResourceArchive * FarmingTutorialWorld::GetEmotionBubbleArchive()
{
    return &data.emotion_bubble_archive;
}

IndexedResourceArchive * FarmingTutorialWorld::GetFireplaceSpriteArchive()
{
    return &data.fireplace_sprite_archive;
}

IndexedResourceArchive * FarmingTutorialWorld::GetTelevisionProgramArchive()
{
    return &data.television_program_archive;
}

IndexedResourceArchive * FarmingTutorialWorld::GetObjectIconArchive()
{
    return &data.object_icon_archive;
}

IndexedResourceArchive * FarmingTutorialWorld::GetActorAnimationArchive()
{
    return &data.actor_archive;
}

EntityAuxiliarySprites * FarmingTutorialWorld::GetEntityAuxiliarySprites()
{
    return data.entity_auxiliary_sprites.Get();
}

i32 FarmingTutorialWorld::GetMapPixelHeight(u32 map_id)
{
    return GetMapData(SelectMapDataId(map_id, 1, 0, 0, 0))->height * 8;
}

i32 FarmingTutorialWorld::GetMapPixelWidth(u32 map_id)
{
    return GetMapData(SelectMapDataId(map_id, 1, 0, 0, 0))->width * 8;
}

void FarmingTutorialWorld::SetSpritePaletteColors(u16 const * colors, u32 index, u8 apply_environment_tint)
{
    GameScenePaletteResource * resource = data.palette_cache.resources;
    resource += index;
    memcpy(resource->base_palette.colors, colors, sizeof(resource->base_palette.colors));
    resource->palette_dirty = true;
    resource->apply_environment_tint = apply_environment_tint;
}

i32 FarmingTutorialWorld::GetSpritePaletteBank(u32 index)
{
    i32 bank = data.palette_cache.encoded_palette_banks[index] - SPRITE_PALETTE_CACHE_BIAS;
    if (bank < 0)
    {
        bank = data.palette_cache.AcquirePaletteBank(index);
        data.palette_cache.encoded_palette_banks[index] = bank + SPRITE_PALETTE_CACHE_BIAS;
    }
    return bank;
}

void FarmingTutorialWorld::ClearSpritePaletteResourceFlag(u32 index)
{
    data.palette_cache.resources[index].claimed = 0;
}

AEntity * FarmingTutorialWorld::GetEntity(u32 id) const
{
    AEntity *const * entries = data.entities;
    entries += id;
    return *entries;
}

AEntity * FarmingTutorialWorld::GetEntity(u32 id)
{
    AEntity ** entries = data.entities;
    entries += id;
    return *entries;
}

void FarmingTutorialWorld::RemoveEntity(u32 index)
{
    AEntity ** entry = data.entities;
    std::advance(entry, index);
    if (*entry != nullptr) {
        delete *entry;
        *entry = nullptr;
    }
}


bool FarmingTutorialWorld::IsCameraMovementComplete()
{
    return IsWorldMapCameraMovementComplete(data.map.value);
}

i32 FarmingTutorialWorld::GetCameraY()
{
    return data.map->y.parts.integer;
}

i32 FarmingTutorialWorld::GetCameraX()
{
    return data.map->x.parts.integer;
}

u32 FarmingTutorialWorld::GetCurrentMapId()
{
    return data.map->map;
}

void FarmingTutorialWorld::PanCameraTo(i32 x, i32 y, u32 speed)
{
    PanWorldMapCameraTo(data.map.value, x, y, speed);
}

void FarmingTutorialWorld::SetCameraPosition(i32 x, i32 y)
{
    SetWorldMapCameraPosition(data.map.value, x, y);
}
