#include "prelude.h"
#include <algorithm>
#include "entity_actor.hh"
#include "world_runtime.hh"
#include "game_world.hh"
#include "entity_auxiliary_sprites.hh"
#include "world_sprite_effects.hh"
#include "scene_sprite.hh"

inline WorldItemLandingGraphic::WorldItemLandingGraphic()
    : position(0, 0), remaining_frames(0) {}

GameSceneWorldData::GameSceneWorldData(GameSceneWorldMapOwner source)
    : map(source), entity_draw_cursor(0), actor_archive(&gActorIndexedResourceArchive),
      object_icon_archive(&gCommonIndexedResourceArchive),
      television_program_archive(&gWorldTelevisionProgramArchive),
      fireplace_sprite_archive(&gWorldFireplaceSpriteArchive),
      emotion_bubble_archive(&gCharacterEmotionBubbleArchive),
      snow_archive(&gWorldSnowSpriteArchive),
      rain_archive(&gWorldRainSpriteArchive),
      map_sprite_archive(&gWorldMapSpriteArchive),
      new_year_sunrise_archive(&gNewYearSunriseSpriteArchive),
      moon_viewing_archive(&gMoonViewingSpriteArchive),
      event_star_sparkle_archive(&gEventStarSparkleSpriteArchive),
      event_scrolling_sprite_archive(&gEventScrollingSpriteArchive),
      beach_house_sprite_archive(&gWorldBeachHouseSpriteArchive)
{
    std::fill(entities, EntitiesEnd(), static_cast<AEntity *>(nullptr));
}

GameSceneWorldData::~GameSceneWorldData()
{
    u32 index = 0;
    AEntity ** current = entities;
    for (; index < ARRAY_COUNT(entities); ++index) {
        delete *current;
        ++current;
    }
}

i32 GameScenePaletteCache::AcquirePaletteBank(u32 index)
{
    GameScenePaletteResource * resource = resources;
    resource += index;
    if (resource->HasRetainedSlot())
        return slot_pool[resource->palette_slot].palette_bank;
    u32 capacity = ARRAY_COUNT(slot_pool.entries);
    u32 occupied = used_slots;
    if (occupied < capacity) {
        u8 slot_index = occupied;
        used_slots = slot_index + 1;
        GameScenePaletteSlot & slot = slot_pool[slot_index];
        if (slot.resource_index != index) {
            slot.resource_index = index;
            slot.uploaded = false;
        }
        if (resource->palette_slot != occupied)
            resource->palette_slot = occupied;
        return slot.palette_bank;
    }
    return -1;
}
