#include "utility/algorithm.hh"
#include "rucksack.hh"
#include "new.hh"
#include "prelude.h"
#include "event_state.hh"
#include "thumb_register_scope.h"
#include "game_world.hh"
#include "world_saved_map.hh"
#include "time_of_day.hh"
#include "calendar.hh"
#include "new_game_menu.hh"
#include <algorithm>
#include <new>
#include <iterator>
#include <string.h>
#include "world_palette_tint.hh"
#include "hardware_manager.hh"
#include "hardware_dma.hh"
#include "hardware_dma_queue.hh"
#include "world_sprite_buffer.hh"
#include "hardware_context.hh"
#include "game_state.hh"
#include "field_item_data.hh"
#include "animal_data.hh"
#include "generated/maps/farmhouse/relocation.hh"
#include "field_render_rect_descriptors.hh"
#include "field_render_farm_house_data.hh"
#include "field_render_resource_data.hh"
#include "map_patch_flags.hh"
#include "entity_actor.hh"
#include "npc_entity.hh"
#include "constants/animations.h"
#include "constants/articles.h"
#include "constants/calendar.h"
#include "constants/entities.h"
#include "constants/field.h"
#include "constants/food.h"
#include "constants/maps.h"
#include "constants/object_icons.h"
#include "constants/songs.h"
#include "constants/upgrades.h"
#include "constants/vars.h"
#include "constants/weather.h"
#include "mfomt_scripts.h"
#include "hardware_sound.hh"
#include "script_engine.hh"
#include "game_scene_script_queue.hh"
#include "font.hh"
#include "gbasvc.h"
#include "gbaio.h"

#include "game_scene.hh"
#include "game_scene_controller.hh"
#include "game_scene_state.hh"
#include "world_sprite_effects.hh"
#include "entity_auxiliary_sprites.hh"
#include "farm_terrain.hh"
#include "fishing_area.hh"
#include "npc_collection.hh"
#include "map_data.hh"
#include "map_selection.h"
#include "world_runtime.hh"
#include "scene_sprite.hh"
#include "player_actor.hh"
#include "world_prop_entities.hh"
#include "world_ambient_entity_factory.hh"
#include "roaming_npc_actor.hh"
#include "harvest_sprite_actor.hh"
#include "wild_dog_actor.hh"
#include "animal_actor.hh"

EC i32 GetLargeFieldPlotQuadrant(FieldPlot const & plot)
{
    switch (plot.GetContentsType()) {
    case FIELD_PLOT_STUMP_TOP_LEFT:
    case FIELD_PLOT_LARGE_STONE_TOP_LEFT:
    case FIELD_PLOT_HUGE_STONE_TOP_LEFT:
    default:
        return OBSTACLE_TOP_LEFT;
    case FIELD_PLOT_STUMP_TOP_RIGHT:
    case FIELD_PLOT_LARGE_STONE_TOP_RIGHT:
    case FIELD_PLOT_HUGE_STONE_TOP_RIGHT:
        return OBSTACLE_TOP_RIGHT;
    case FIELD_PLOT_STUMP_BOTTOM_LEFT:
    case FIELD_PLOT_LARGE_STONE_BOTTOM_LEFT:
    case FIELD_PLOT_HUGE_STONE_BOTTOM_LEFT:
        return OBSTACLE_BOTTOM_LEFT;
    case FIELD_PLOT_STUMP_BOTTOM_RIGHT:
    case FIELD_PLOT_LARGE_STONE_BOTTOM_RIGHT:
    case FIELD_PLOT_HUGE_STONE_BOTTOM_RIGHT:
        return OBSTACLE_BOTTOM_RIGHT;
    }
}

EC u32 GetLargeFieldPlotObstacleKind(FieldPlot const & plot)
{
    switch (plot.GetContentsType()) {
    case FIELD_PLOT_STUMP_TOP_LEFT:
    case FIELD_PLOT_STUMP_TOP_RIGHT:
    case FIELD_PLOT_STUMP_BOTTOM_LEFT:
    case FIELD_PLOT_STUMP_BOTTOM_RIGHT:
    default:
        return 0;
    case FIELD_PLOT_LARGE_STONE_TOP_LEFT:
    case FIELD_PLOT_LARGE_STONE_TOP_RIGHT:
    case FIELD_PLOT_LARGE_STONE_BOTTOM_LEFT:
    case FIELD_PLOT_LARGE_STONE_BOTTOM_RIGHT:
        return 1;
    case FIELD_PLOT_HUGE_STONE_TOP_LEFT:
    case FIELD_PLOT_HUGE_STONE_TOP_RIGHT:
    case FIELD_PLOT_HUGE_STONE_BOTTOM_LEFT:
    case FIELD_PLOT_HUGE_STONE_BOTTOM_RIGHT:
        return 2;
    }
}

EC bool ApplyToolHitToFieldItem(Farm & farm, FieldItemState & items, u32 index, i32 season,
    i32 power, bool hammer, GameSceneFieldItemToolResult & result)
{
    FieldItemInstance const & record = items.GetRecord(index);
    i32 resistance = 0;
    i32 damage;
    if (hammer) {
        switch (record.kind) {
        case FIELD_ITEM_LARGE_STONE: resistance = 2; break;
        case FIELD_ITEM_HUGE_STONE: resistance = 7; break;
        default: goto failure;
        }
    } else {
        switch (record.kind) {
        case FIELD_ITEM_BRANCHES: break;
        case FIELD_ITEM_STUMP: resistance = 1; break;
        default: goto failure;
        }
    }

    // A valid target is accepted even if this hit does not remove it.
    result.rejected = false;
    damage = power - resistance;
    if (damage <= 0)
        goto failure;
    if (record.kind != FIELD_ITEM_BRANCHES)
        items.ReduceObstacleDurability(index, damage);
    if (record.kind != FIELD_ITEM_BRANCHES && items.GetObstacleDurability(index) != 0)
        goto failure;

    items.ClearAvailability(index, season);
    result.removed = true;
    result.x = record.x;
    result.y = record.y;
    switch (record.kind) {
    case FIELD_ITEM_STUMP:
        farm.AddStoredLumber(6);
        result.kind = GameSceneFieldItemToolResult::KIND_STUMP;
        break;
    case FIELD_ITEM_BRANCHES:
        farm.AddStoredLumber(1);
        result.kind = GameSceneFieldItemToolResult::KIND_BRANCHES;
        break;
    case FIELD_ITEM_LARGE_STONE:
        result.kind = GameSceneFieldItemToolResult::KIND_LARGE_STONE;
        break;
    case FIELD_ITEM_HUGE_STONE:
        result.kind = GameSceneFieldItemToolResult::KIND_HUGE_STONE;
        break;
    }
    return true;
failure:
    return false;
}

static inline void ReplaceChangeMapIcon(SmartPtr<GameSceneGroupSprite> * owner, GameSceneGroupSprite * replacement)
{
    SmartPtr<GameSceneGroupSprite> * slot = owner;
    *slot = replacement;
    // Clear only the local pointer to preserve Thumb register allocation.
    owner = nullptr;
}

GameSceneWorld::GameSceneWorld(GameStateSaveImage * save, GameScene * scene,
    GameSceneWorldMapOwner map, bool update_audio)
    : data(map), save(save), updates_suspended(0), calendar(this->save->clock.calendar),
      time_of_day_period(GetWorldTimeOfDayPeriod(*this, calendar.Value().time.clock_hour)),
      time_palette_blend(GetTimeOfDayTransitionValue(calendar.Value().time.clock_hour,
          calendar.Value().time.clock_minute, GetCalendarEffectiveSeason(this->save->clock.calendar),
          static_cast<TimeOfDayPeriod>(time_of_day_period))),
      farm_tile_attributes(new FieldRenderTileAttributes[128 * 88]), scene(scene),
      dog_ball_removal_pending(0)
{
    data.map->SetLocation(this->save->farmer.GetLocation(), time_of_day_period,
        time_palette_blend, 30 - time_palette_blend);
    if (data.map->map != MAP_FARM)
        InitializeFarmTerrain(farm_tile_attributes, this->save->farm,
            GetCalendarEffectiveSeason(this->save->clock.calendar) == SEASON_WINTER);
    if (update_audio && (!this->save->event_state.HasRegisteredEvents()
        || !this->scene->IsBackgroundMusicActive()))
        UpdateWorldBackgroundAudio(*this);

    data.entity_auxiliary_sprites = new EntityAuxiliarySprites(this);
    data.sprite_effects = nullptr;
    data.sprite_effects = new WorldSpriteEffects(this, data.map->map_data_id);
    for (u32 index = 0; index < ARRAY_COUNT(data.entities); ++index)
        RebuildEntity(index);

    // Keep the weather slot address live across sprite and entity initialization.
    SmartPtr<GameSceneWeatherEffect> GameSceneWorld::* weather_slot = &GameSceneWorld::weather_effect;
    this->*weather_slot = nullptr;
    if (GetMapData(data.map->map_data_id)->environment == MAP_ENVIRONMENT_OUTDOOR_RULES) {
        MapId map_id = static_cast<MapId>(data.map->map);
        u32 const & saved_weather = this->save->clock.weather_today;
        u32 weather;
        // An enum switch keeps agbcp from using ASCII costs for summit map IDs 0x2C-0x2F.
        switch (map_id) {
        case MAP_MOTHERS_HILL_SUMMIT_CLEAR:
        case MAP_MOTHERS_HILL_SUMMIT_RAIN:
            weather = WEATHER_SUNNY;
            break;
        case MAP_MOTHERS_HILL_SUMMIT_SNOW:
            weather = WEATHER_RAIN;
            break;
        case MAP_MOTHERS_HILL_SUMMIT_WINTER:
            weather = WEATHER_SNOW;
            break;
        default:
            weather = saved_weather;
            break;
        }
        switch (weather) {
        case WEATHER_RAIN:
            SetWorldWeatherEffect(*this, GameSceneWeatherEffect::RAIN);
            break;
        case WEATHER_SNOW:
            SetWorldWeatherEffect(*this, GameSceneWeatherEffect::SNOW);
            break;
        }
    }

    RefreshWorldFireplaceSprite(*this);
    RefreshWorldVase(*this);
    RefreshWorldBeachHouseSprite(*this);
    RefreshWorldHillSeasonalSprites(*this);
    RefreshWorldWinterAndFireplaceSprites(*this);

    GameSceneScriptController const * controller = gCurrentGameSceneScriptController;
    u32 index = 0;
    IndexedResourceArchive * icon_archive = &data.object_icon_archive;
    GameSceneEventIconRecord const * icons = controller->event_icon_records;
    u32 icon_count;
    do {
        u8 const state = icons->state;
        if (state == EVENT_ICON_ACTIVE && icons->location.map == data.map->map) {
            SmartPtr<GameSceneGroupSprite> * slot = &event_icon_sprites[index];
            // Two scopes keep the group destination and icon owner in their original slots.
            THUMB_REGISTER_SCOPE(2,
                GameSceneGroupSprite * icon = new GameSceneGroupSprite(icon_archive,
                    icons->icon_id, this, 2, WORLD_PALETTE_DYNAMIC);
                icon->upload_pending = state;
                ReplaceChangeMapIcon(slot, icon);
            );
        }
        std::advance(icons, 1);
        ++index;
        // Compare with the count directly, without folding it to the last index.
        icon_count = ARRAY_COUNT(controller->event_icon_records);
    } while (index < icon_count);

    if (save->scripted_npc_control) {
        SuspendUpdates();
        ResumeUpdates();
    }
}

GameSceneWorld::~GameSceneWorld()
{
    if (dog_ball_removal_pending != 0) {
        save->farmer.ClearDogBallOwnership();
        Location const & location = save->ball_location;
        if (dog_ball_removal_missing_terrain == 0) {
            GetSongPlayerPool().FindAvailable()->Start(AUDIO_SFX_THROWN_ITEM_LANDS);
            if (GetFishingArea(location) != FISHING_AREA_GODDESS_POND) {
                save->npcs.ApplyDroppedItemFriendshipPenalty(location, save->event_state);
            } else {
                GameSceneScriptRequest request;
                GameSceneWorld::QueueScript(
                    request.Assign(EventScript_0580_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices, 0),
                    SCRIPT_PRIORITY_HIGH);
            }
        }
    }
    delete[] farm_tile_attributes;
}

bool GameSceneWorld::IsTimePaused() const
{
    GameSceneWorld const & world = *this;
    if (world.updates_suspended == 0
        && GetMapData(world.data.map.value->map_data_id)->environment == MAP_ENVIRONMENT_OUTDOOR_RULES)
        return false;
    return true;
}

inline void WorldItemLandingGraphic::Reset(IndexedResourceProvider * resource, u32 index,
    GameObject * world, Vec2 const & position)
{
    this->position = position;
    sprite = nullptr;
    timed = 0;
    sprite = new GameSceneIndexedSprite(resource, index, world, 2, WORLD_PALETTE_WORLD_EFFECT, false);
}

void GameSceneWorld::Update(GameObjectUpdateContext const & input)
{
    u32 previous_condition = GetFarmerFatigue(save->farmer);
    if (dog_ball_removal_pending != 0) {
        dog_ball_removal_pending = 0;
        RemoveEntity(ENTITY_BALL);
        save->farmer.ClearDogBallOwnership();
        Location const & location = save->ball_location;
        if (dog_ball_removal_missing_terrain == 0) {
            GetSongPlayerPool().FindAvailable()->Start(AUDIO_SFX_THROWN_ITEM_LANDS);
            if (GetFishingArea(location) != FISHING_AREA_GODDESS_POND) {
                save->npcs.ApplyDroppedItemFriendshipPenalty(location, save->event_state);
                Vec2 position(location.x, location.y);
                data.item_landing_graphic.Reset(GetObjectIconArchive(),
                    ICON_EFFECT_DOG_BALL_LANDING, this, position);
            } else {
                GameSceneScriptRequest request;
                QueueScript(
                    request.Assign(EventScript_0580_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices, 0),
                    SCRIPT_PRIORITY_HIGH);
            }
        }
    }

    PlayerActor * player = static_cast<PlayerActor *>(GetEntity(ENTITY_PLAYER));
    data.map->Update();
    u32 environment = GetMapData(data.map.value->map_data_id)->environment;
    u32 current_map = data.map.value->map;
    bool minute_advanced = false;
    if (!updates_suspended && !save->scripted_npc_control && environment == MAP_ENVIRONMENT_OUTDOOR_RULES && !player->IsClockPausedByAction()) {
        if (calendar.Tick(25)) {
            GameCalendar current = calendar.Value();
            u32 hour = current.time.clock_hour;
            u32 minute = current.time.clock_minute;
            if (hour == 6 && minute == 0) {
                if (!player->ChangeStaminaAndFatigue(0, 10)) {
                    GameSceneScriptRequest request;
                    QueueScript(
                        request.Assign(EventScript_1049_SystemEvent_ReturnHomeAndAdvanceToNextDay, 0),
                        SCRIPT_PRIORITY_LOW);
                }
            } else {
                UpdateWorldTimeOfDayPalettes(*this, hour, minute, 0);
                if (hour == 20 && minute == 0) {
                    scene->PlaySoundSequence(AUDIO_START, AUDIO_SFX_BELL);
                    UpdateWorldBackgroundAudio(*this);
                } else if (hour == 0 && minute == 0) {
                    player->ChangeStaminaAndFatigue(0, 3);
                } else if (hour == 2 && minute == 0) {
                    player->ChangeStaminaAndFatigue(0, 4);
                } else if (hour == 4 && minute == 0) {
                    player->ChangeStaminaAndFatigue(0, 5);
                }
            }
            minute_advanced = true;
        }
    }
    AEntity ** entity = data.entities;
    AEntity ** entity_end = data.entities + ARRAY_COUNT(data.entities);
    EntityUpdateContext context(input.input, minute_advanced);
    for (; entity != entity_end; ++entity) {
        AEntity * const value = *entity;
        if (value != nullptr) {
            if (value->IsNormalUpdateSuspended())
                value->UpdateWhileSuspended(context);
            else if (environment == MAP_ENVIRONMENT_OUTDOOR_RULES || current_map == value->GetMap())
                value->Update(context);
        }
    }
    if (weather_effect.Get() != nullptr)
        weather_effect->UpdateParticles();
    if (data.sprite_effects.Get() != nullptr)
        data.sprite_effects->Update();
    for (u32 index = 0; index < ARRAY_COUNT(hill_seasonal_sprites); ++index) {
        if (hill_seasonal_sprites[index].Get() != nullptr)
            hill_seasonal_sprites[index]->UpdateAnimation();
    }
    for (u32 index = 0; index < ARRAY_COUNT(winter_and_fireplace_sprites); ++index) {
        if (winter_and_fireplace_sprites[index].Get() != nullptr)
            winter_and_fireplace_sprites[index]->UpdateAnimation();
    }
    for (u32 index = 0; index < ARRAY_COUNT(farm_moles); ++index) {
        FarmMoleState & entry = farm_moles[index];
        if (entry.State() != MOLE_ACTIVE)
            continue;
        switch (entry.status.phase) {
        case MOLE_EMERGING:
            if (entry.sprite->UpdateAnimation().flags.wrapped) {
                entry.status.phase = MOLE_WAITING;
                GameSceneIndexedSprite * sprite = entry.sprite.Get();
                sprite->SetAnimation(ANIMATION_FARM_MOLE_WAIT);
                entry.remaining_frames = FarmMoleState::WAIT_FRAMES;
            }
            break;
        case MOLE_WAITING:
            if (--entry.remaining_frames == 0) {
                entry.status.phase = MOLE_FINISHING;
                GameSceneIndexedSprite * sprite = entry.sprite.Get();
                sprite->SetAnimation(ANIMATION_FARM_MOLE_HIT);
            }
            break;
        case MOLE_FINISHING:
            if (entry.sprite->UpdateAnimation().flags.wrapped) {
                entry.status.state = MOLE_INACTIVE;
                entry.sprite = nullptr;
            }
            break;
        }
    }
    if (!updates_suspended) {
        AEntity * player = data.entities[ENTITY_PLAYER];
        SetWorldMapCameraPosition(data.map.value, player->GetQ16X() >> 16, player->GetQ16Y() >> 16);
    }
    if (GetFarmerFatigue(save->farmer) != previous_condition && scene->IsBackgroundMusicActive()
        && !save->event_state.HasRegisteredEvents())
        UpdateWorldBackgroundAudio(*this);
}

static inline u32 WorldSpritePriority(u32 layer, u32 index)
{
    // Keep the four priority fields separate until agbcp allocates the draw buffer.
    do {
        layer = (layer & 3) << (index * 2);
    } while (0);
    return layer;
}

static inline u32 WorldSpritePriorities(u32 layer)
{
    return WorldSpritePriority(layer, 0) | WorldSpritePriority(layer, 1)
        | WorldSpritePriority(layer, 2) | WorldSpritePriority(layer, 3);
}

// Keep the selected sprite separate from the slot while evaluating both camera coordinates.
static inline GameSceneGroupSprite * WorldIconSprite(GameSceneGroupSprite * sprite)
{
    return sprite;
}

static inline void DrawWorldEventIcon(GameSceneGroupSprite * sprite,
    GameSceneSpriteDrawContext const & context, i32 x, i32 y, u32 priority, i32 order)
{
    u32 priorities = (priority << 2) | priority | (priority << 4) | (priority << 6);
    sprite->Draw(context, x, y, priorities, order, 1);
}

static inline void UploadWorldPalettes(GameScenePaletteCache & cache, HardwareDmaQueue * queue, u32 tinted)
{
    for (u32 i = 0, count = cache.used_slots; i < count; ++i) {
        GameScenePaletteSlot * slots = cache.slot_pool.entries;
        GameScenePaletteSlot & entry = slots[i];
        if (static_cast<u8>(entry.resource_index) >> 7)
            continue;
        i32 const index = entry.resource_index;
        GameScenePaletteResource * resources = cache.resources;
        GameScenePaletteResource & palette = resources[index];
        if (!palette.palette_dirty && entry.uploaded)
            continue;
        IndexedResourcePaletteBank * source = &palette.blended_palette;
        if (!tinted)
            source = &palette.base_palette;
        QueueHardwareDmaTransfer(queue, source, OBJ_PLTT_BANKS[entry.palette_bank], PLTT_SIZE_4BPP);
        palette.palette_dirty = false;
        if (!entry.uploaded && !(static_cast<u8>(entry.resource_index) >> 7))
            entry.uploaded = true;
    }
}

static inline void DrawWorldLandingSprite(WorldItemLandingGraphic & item,
    GameSceneSpriteDrawContext const & sprites, i32 x, i32 y)
{
    if (item.HasSprite()) {
        if (item.timed) {
            if (item.flicker_phase > 2)
                item.sprite->Draw(sprites, item.position.x - x, item.position.y - y,
                    WorldSpritePriorities(2), 0x8000 - item.position.y);
        } else {
            item.sprite->Draw(sprites, item.position.x - x, item.position.y - y,
                WorldSpritePriorities(2), 0x8000 - item.position.y);
        }
    }
}

void GameSceneWorld::Draw(GameObjectDrawContext const & context)
{
    FillN(data.palette_cache.encoded_palette_banks,
        static_cast<i32>(ARRAY_COUNT(data.palette_cache.encoded_palette_banks)), 0);

    EntityAuxiliarySprites * auxiliary = data.entity_auxiliary_sprites.Get();
    HardwareDmaQueue * queue = context.queue;
    if (auxiliary->resources_pending) {
        auxiliary->PrepareResources(*queue);
        auxiliary->resources_pending = 0;
    }

    GameSceneWeatherEffect * weather = weather_effect.Get();
    if (weather) {
        queue = context.queue;
        if (weather->resources_need_upload) {
            weather->PrepareResources(*queue);
            weather->resources_need_upload = 0;
        }
    }

    data.map->Draw(*context.queue, *context.display, *context.commands);
    data.palette_cache.BeginFrame();

    u32 capacity = 124 - context.sprites->sprite_count;
    if (capacity <= 128) {
        WorldSpriteDrawBuffer batch;
        EntityDrawContext draw;
        draw.Set(context.queue, context.display, &batch, GetCameraX(), GetCameraY());
        AEntity ** head = data.entities;
        AEntity ** entities = head;
        if (*entities)
            (*entities)->Draw(draw);
        if (weather_effect.Get())
            weather_effect->Draw(&batch);
        if (data.sprite_effects.Get())
            data.sprite_effects->Draw(&batch, *draw.queue);

        GameSceneSpriteDrawContext sprites(draw.queue, draw.buffer);
        GameSceneIndexedSprite * fireplace = fireplace_sprite.Get();
        if (fireplace) {
            if (fireplace->UpdateAnimation().flags.wrapped && fireplace_animation_pending) {
                fireplace_animation_pending = 0;
                fireplace_sprite->SetAnimation(1);
            }
            switch (static_cast<i32>(GetCurrentMapId()) - MAP_POULTRY_FARM_HOUSE_1F) {
            case MAP_FARMHOUSE - MAP_POULTRY_FARM_HOUSE_1F:
                fireplace_sprite->Draw(sprites, 48 - GetCameraX(), 48 - GetCameraY(),
                    WorldSpritePriorities(3), 0x1FFFFFF);
                break;
            case MAP_MOUNTAIN_COTTAGE - MAP_POULTRY_FARM_HOUSE_1F:
                fireplace_sprite->Draw(sprites, 104 - GetCameraX(), 48 - GetCameraY(),
                    WorldSpritePriorities(3), 0x1FFFFFF);
                break;
            case MAP_TOWN_COTTAGE - MAP_POULTRY_FARM_HOUSE_1F:
                fireplace_sprite->Draw(sprites, 24 - GetCameraX(), 48 - GetCameraY(),
                    WorldSpritePriorities(3), 0x1FFFFFF);
                break;
            case MAP_POULTRY_FARM_HOUSE_1F - MAP_POULTRY_FARM_HOUSE_1F:
                fireplace_sprite->Draw(sprites, 56 - GetCameraX(), 48 - GetCameraY(),
                    WorldSpritePriorities(3), 0x1FFFFFF);
                break;
            case MAP_BASIL_HOUSE_2F - MAP_POULTRY_FARM_HOUSE_1F:
                fireplace_sprite->Draw(sprites, 104 - GetCameraX(), 48 - GetCameraY(),
                    WorldSpritePriorities(3), 0x1FFFFFF);
                break;
            }
        }

        GameSceneIndexedSprite * beach = beach_house_sprite.Get();
        if (beach) {
            beach->UpdateAnimation();
            beach_house_sprite->Draw(sprites, 88 - GetCameraX(), 16 - GetCameraY(),
                WorldSpritePriorities(2), 0x1FFFFFF);
        }
        for (u32 i = 0; i < ARRAY_COUNT(hill_seasonal_sprites); ++i) {
            SmartPtr<GameSceneIndexedSprite> * slot = &hill_seasonal_sprites[i];
            if (slot->Get()) {
                i32 x = 888 + i * 40;
                slot->Get()->Draw(sprites, x - GetCameraX(), 480 - GetCameraY(), 0x55, 0x1FFFFFF);
            }
        }
        if (winter_and_fireplace_sprites[0].Get()) {
            switch (static_cast<i32>(GetCurrentMapId())) {
            case MAP_SOUTH_SIDE_TOWN:
                winter_and_fireplace_sprites[0]->Draw(sprites, 556 - GetCameraX(), 134 - GetCameraY(),
                    WorldSpritePriorities(1), 0x1FFFFFF);
                break;
            case MAP_FOREST:
                winter_and_fireplace_sprites[0]->Draw(sprites, 620 - GetCameraX(), 118 - GetCameraY(),
                    WorldSpritePriorities(1), 0x1FFFFFF);
                break;
            case MAP_MOTHERS_HILL_MIDDLE:
                winter_and_fireplace_sprites[0]->Draw(sprites, 352 - GetCameraX(), 35 - GetCameraY(),
                    WorldSpritePriorities(1), 0x1FFFFFF);
                break;
            case MAP_FARM:
                winter_and_fireplace_sprites[0]->Draw(sprites, 136 - GetCameraX(), 35 - GetCameraY(),
                    WorldSpritePriorities(1), 0x1FFFFFF);
                break;
            }
        }
        if (winter_and_fireplace_sprites[1].Get())
            winter_and_fireplace_sprites[1]->Draw(sprites, 565 - GetCameraX(), 19 - GetCameraY(),
                WorldSpritePriorities(1), 0x1FFFFFF);

        GameSceneIndexedSprite * television;
        // Keep the television handle live across the animation and house-level calls.
        THUMB_REGISTER_SCOPE(3, television = television_sprite.Get());
        if (television) {
            television->UpdateAnimation();
            u32 level = save->farm.farm_house.GetUpgradeLevel();
            switch (static_cast<i32>(GetCurrentMapId())) {
            case MAP_FARMHOUSE:
                television_sprite->Draw(sprites, gFarmHouseUpgradeDrawPositions[level].x * 8 - GetCameraX(),
                    gFarmHouseUpgradeDrawPositions[level].y * 8 - GetCameraY(),
                    WorldSpritePriorities(2), 0x1FFFFFF);
                break;
            case MAP_TOWN_COTTAGE:
                television_sprite->Draw(sprites, gFarmHouseUpgradeDrawPositions[0].x * 8 - GetCameraX(),
                    gFarmHouseUpgradeDrawPositions[0].y * 8 - GetCameraY(),
                    WorldSpritePriorities(2), 0x1FFFFFF);
                break;
            }
        }

        if (vase_sprite.Get() && GetCurrentMapId() == MAP_FARMHOUSE) {
            switch (save->farm.farm_house.GetUpgradeLevel()) {
            case FARMHOUSE_UPGRADE_ORIGINAL:
                vase_sprite->Draw(sprites, 160 - GetCameraX(), 48 - GetCameraY(),
                    WorldSpritePriorities(2), 0x1FFFFFF);
                break;
            case FARMHOUSE_UPGRADE_FIRST_EXTENSION:
                vase_sprite->Draw(sprites, 280 - GetCameraX(), 48 - GetCameraY(),
                    WorldSpritePriorities(2), 0x1FFFFFF);
                break;
            case FARMHOUSE_UPGRADE_SECOND_EXTENSION:
                vase_sprite->Draw(sprites, 344 - GetCameraX(), 48 - GetCameraY(),
                    WorldSpritePriorities(2), 0x1FFFFFF);
                break;
            }
        }

        if (data.item_landing_graphic.HasSprite()) {
            WorldItemLandingGraphic & item = data.item_landing_graphic;
            if (item.timed) {
                if (--item.remaining_frames == 0)
                    item.sprite = nullptr;
                else
                    item.sprite->UpdateAnimation();
                item.flicker_phase = (item.flicker_phase + 1) & 7;
            } else if (item.sprite->UpdateAnimation().flags.wrapped) {
                item.sprite = nullptr;
            }

            i32 x = GetCameraX();
            i32 y = GetCameraY();
            DrawWorldLandingSprite(data.item_landing_graphic, sprites, x, y);
        }

        for (u32 i = 0; i < ARRAY_COUNT(farm_moles); ++i) {
            if (farm_moles[i].status.state == MOLE_ACTIVE) {
                i32 x = farm_moles[i].tile.x * 8 + 8;
                i32 y = farm_moles[i].tile.y * 8 + 8;
                GameSceneIndexedSprite * sprite = farm_moles[i].sprite.Get();
                i32 draw_x = x - GetCameraX();
                i32 draw_y = y - GetCameraY();
                sprite->Draw(sprites, draw_x, draw_y, 0xAA, 0x8000 - y);
            }
        }

        GameSceneScriptController * script = gCurrentGameSceneScriptController;
        u32 icon_count = ARRAY_COUNT(event_icon_sprites.slots);
        for (u32 i = 0; i < icon_count; ++i) {
            GameSceneEventIconRecord & icon = script->event_icon_records[i];
            if (icon.State() == EVENT_ICON_ACTIVE && icon.location.map == GetCurrentMapId()) {
                i32 x = icon.location.GetX();
                i32 y = icon.location.y;
                u32 priority = icon.priority;
                GameSceneGroupSprite * sprite = event_icon_sprites[i].Get();
                i32 draw_x = x - GetCameraX();
                i32 draw_y = y - GetCameraY();
                DrawWorldEventIcon(WorldIconSprite(sprite), sprites, draw_x, draw_y, priority, 0x8000 - y);
            }
        }

        // Resume at the first deferred entity. The head has already drawn this frame.
        u32 cursor = data.entity_draw_cursor;
        u32 limit = ARRAY_COUNT(data.entities);
        if (cursor >= limit)
            cursor = 0;
        AEntity ** const & base = entities;
        AEntity ** start = base + cursor;
        AEntity ** end = data.EntitiesEnd();
        AEntity ** it = start;
        if (batch.count >= capacity) {
            cursor = it - entities;
        } else {
            do {
                if (it != head) {
                    AEntity * entity = *it;
                    if (entity) {
                        // Limit the context borrow to the virtual call so the loop cursor stays live.
                        EntityDrawContext * current;
                        entity->Draw(*(current = &draw));
                        current = nullptr;
                    }
                }
                if (++it == end)
                    it = entities;
                if (it == start)
                    break;
                if (batch.count >= capacity) {
                    cursor = it - entities;
                    break;
                }
            } while (true);
        }
        data.entity_draw_cursor = cursor;
        batch.WriteSprites(*context.sprites);
    }

    MapData const * map = GetMapData(data.map->map_data_id);
    UploadWorldPalettes(data.palette_cache, context.queue, map->environment ^ 1);
    data.palette_cache.ReleaseUnusedSlots();
}

void GameSceneWorld::RefreshMapTimeOfDayPalette()
{
    GameSceneWorld & world = *this;
    world.data.map.value->RefreshAppearance(world.time_of_day_period,
        world.time_palette_blend, 30 - world.time_palette_blend);
    if (GetMapData(world.data.map.value->map_data_id)->environment == MAP_ENVIRONMENT_OUTDOOR_RULES) {
        GameCalendar const & calendar = *world.calendar;
        UpdateWorldTimeOfDayPalettes(world, calendar.time.clock_hour,
            calendar.time.clock_minute, 1);
    }
}

extern "C" void RepositionBlockedFarmHouseEntities(GameSceneWorld & world);

void GameSceneWorld::ChangeMap(Location const & location, bool update_audio)
{
    u32 icon_index;
    u32 icon_state;
    {
        AEntity ** entity = data.entities;
        AEntity ** entity_end = data.EntitiesEnd();
        if (entity != entity_end)
            do
            {
                AEntity * current_entity = *entity;
                if (current_entity)
                    current_entity->ReleaseVisualController();
                entity++;
            } while (entity != entity_end);
    }
    GameSceneEventIconRecord const * icon_records = gCurrentGameSceneScriptController->event_icon_records;

    SmartPtr<GameSceneWeatherEffect> * weather_slot;
    AEntity ** first_entity;
    AEntity ** end_entity;
    {
        u32 slot_index = 0;
        first_entity = data.entities;
        end_entity = data.EntitiesEnd();
        weather_slot = &weather_effect;
        u32 slot_count;
        do
        {
            event_icon_sprites[slot_index] = nullptr;
            slot_index++;
            slot_count = ARRAY_COUNT(event_icon_sprites.slots);
        } while (slot_index < slot_count);
    }
    if (location.map != MAP_FARM)
    {
        GameSceneWorldMap * map = data.map.value;
        if (map->map == MAP_FARM)
        {
            FieldRenderTileAttributes * farm_tiles = farm_tile_attributes;
            if (farm_tiles)
                CopyHardwareDma3(map->tile_attributes, farm_tiles, 128 * 88 * sizeof(FieldRenderTileAttributes));
        }
    }
    {
        GameSceneWorldMap * map = data.map.value;
        map->SetLocation(
            location, time_of_day_period, time_palette_blend,
            30 - time_palette_blend);
    }
    data.entity_auxiliary_sprites = nullptr;
    {
        SmartPtr<GameSceneWeatherEffect> & weather = *weather_slot;
        weather = nullptr;
    }
    data.sprite_effects = nullptr;
    icon_index = 0;
    u32 icon_count;
    do
    {
        GameSceneEventIconRecord const * entry = &icon_records[icon_index];
        icon_state = entry->state;
        if (icon_state == EVENT_ICON_ACTIVE)
        {
            u32 icon_map = entry->location.map;
            if (icon_map == GetCurrentMapId())
            {
                SmartPtr<GameSceneGroupSprite> * slot = &event_icon_sprites[icon_index];
                // Keep the destination live across construction of the new icon.
                THUMB_REGISTER_SCOPE(2, ReplaceChangeMapIcon(slot, new GameSceneGroupSprite(
                    GetObjectIconArchive(), entry->icon_id, this, 2, WORLD_PALETTE_DYNAMIC)));
            }
        }

        icon_index++;
        icon_count = ARRAY_COUNT(event_icon_sprites.slots);
    } while (icon_index < icon_count);
    data.entity_auxiliary_sprites = new EntityAuxiliarySprites(this);
    if (GetMapData(data.map->map_data_id)->environment == MAP_ENVIRONMENT_OUTDOOR_RULES)
    {
        MapId map_id = static_cast<MapId>(data.map->map);
        u32 const * saved_weather = &save->clock.weather_today;
        i32 weather;
        switch (map_id)
        {
            case MAP_MOTHERS_HILL_SUMMIT_CLEAR:
            case MAP_MOTHERS_HILL_SUMMIT_RAIN:
                weather = WEATHER_SUNNY;
                break;
            case MAP_MOTHERS_HILL_SUMMIT_SNOW:
                weather = WEATHER_RAIN;
                break;
            case MAP_MOTHERS_HILL_SUMMIT_WINTER:
                weather = WEATHER_SNOW;
                break;
            default:
                weather = *saved_weather;
                break;
        }
        switch (weather)
        {
            case WEATHER_RAIN:
                SetWorldWeatherEffect(*this, GameSceneWeatherEffect::RAIN);
                break;
            case WEATHER_SNOW:
                SetWorldWeatherEffect(*this, GameSceneWeatherEffect::SNOW);
                break;
        }
    }
    data.sprite_effects = new WorldSpriteEffects(this, data.map->map_data_id);
    RefreshWorldFireplaceSprite(*this);
    RefreshWorldVase(*this);
    RefreshWorldBeachHouseSprite(*this);
    RefreshWorldHillSeasonalSprites(*this);
    RefreshWorldWinterAndFireplaceSprites(*this);
    RepositionBlockedFarmHouseEntities(*this);
    {
        AEntity ** entity = first_entity;
        AEntity ** entity_end = end_entity;
        if (entity != entity_end)
            do
            {
                AEntity * current_entity = *entity;
                if (current_entity)
                    current_entity->RefreshVisualController();
                entity++;
            } while (entity != entity_end);
    }
    if (update_audio &&
        (!save->event_state.HasRegisteredEvents() ||
         !scene->IsBackgroundMusicActive()))
        UpdateWorldBackgroundAudio(*this);
    if (GetMapData(data.map->map_data_id)->environment == MAP_ENVIRONMENT_OUTDOOR_RULES)
    {
        GameCalendar const & calendar = *this->calendar;
        UpdateWorldTimeOfDayPalettes(*this, calendar.time.clock_hour, calendar.time.clock_minute, 1);
    }
}

bool GameSceneWorld::CanLeaveFootprints(Location const & location)
{
    GameSceneWorld & world = *this;
    if (GetMapData(world.data.map.value->map_data_id)->environment != MAP_ENVIRONMENT_OUTDOOR_RULES
        || (GetCalendarEffectiveSeason(world.save->clock.calendar) != SEASON_WINTER
            && !CanLeaveBeachFootprints(world.data.map.value, location)))
        return false;
    return true;
}

i32 GameSceneWorld::GetMapPixelWidth(u32 map)
{
    GameSceneWorld & world = *this;
    u32 season = GetCalendarEffectiveSeason(world.save->clock.calendar);
    u32 house = world.save->farm.farm_house.GetUpgradeLevel();
    u32 coop = world.save->farm.coop.GetUpgradeLevel();
    u32 barn = world.save->farm.barn.GetUpgradeLevel();
    u32 data_id = SelectMapDataId(map, season, house, coop, barn);
    return GetMapData(data_id)->width * 8;
}

i32 GameSceneWorld::GetMapPixelHeight(u32 map)
{
    GameSceneWorld & world = *this;
    u32 season = GetCalendarEffectiveSeason(world.save->clock.calendar);
    u32 house = world.save->farm.farm_house.GetUpgradeLevel();
    u32 coop = world.save->farm.coop.GetUpgradeLevel();
    u32 barn = world.save->farm.barn.GetUpgradeLevel();
    u32 data_id = SelectMapDataId(map, season, house, coop, barn);
    return GetMapData(data_id)->height * 8;
}

MapTerrainView GameSceneWorld::GetMapTerrain(u32 map_id)
{
    if (map_id > MAP_LAKE_MINE_FLOOR_255)
        return MapTerrainView(nullptr, 0, 0);
    GameSceneWorldMap * current = this->data.map.value;
    u32 current_map = current->map;
    if (map_id == MAP_FARM && current_map != MAP_FARM)
        return MapTerrainView(this->farm_tile_attributes, 128, 88);

    u32 data_id;
    if (current_map == map_id) {
        data_id = current->map_data_id;
    } else {
        u32 season = GetCalendarEffectiveSeason(this->save->clock.calendar);
        u32 house = this->save->farm.farm_house.GetUpgradeLevel();
        u32 coop = this->save->farm.coop.GetUpgradeLevel();
        u32 barn = this->save->farm.barn.GetUpgradeLevel();
        data_id = SelectMapDataId(map_id, season, house, coop, barn);
    }
    MapData const * data = GetMapData(data_id);
    u32 width = data->width;
    u32 height = data->height;
    FieldRenderTileAttributes const * attributes;
    u8 const * indices;
    if (current_map == map_id) {
        GameSceneWorldMap * active = this->data.map.value;
        // The native branch performs this lookup even though its result is unused.
        GetMapData(active->map_data_id);
        indices = nullptr;
        attributes = active->tile_attributes;
    } else {
        indices = data->GetTerrainIndices();
        attributes = data->terrain_attributes;
    }
    return MapTerrainView(attributes, indices, width, height);
}

static inline Rgb5BlendWeights MakeSpritePaletteBlendWeights(u32 first_weight, u32 second_weight)
{
    Rgb5BlendWeights value;
    value.Set(first_weight, second_weight);
    return value;
}

// Keep the second bank relative to the first when both use the same source.
static inline IndexedResourcePaletteBank * NextSpritePaletteBank(IndexedResourcePaletteBank * bank)
{
    return bank + 1;
}

static inline void FillTransitionTint(u16 * first, u16 * last, u32 const & color)
{
    // Give the second fill its own store scope so its cursor survives the blend.
    for (; first != last; ++first)
        do {
            *first = color;
        } while (0);
}

EC void UpdateWorldTimeOfDayPalettes(GameSceneWorld & world, u32 hour, u32 minute, u8 force)
{
    IndexedResourcePaletteBank tint;
    TimeOfDayPeriod period = GetWorldTimeOfDayPeriod(world, hour);
    if (world.time_of_day_period != period || force) {
        world.time_of_day_period = period;
        SetWorldMapTimeOfDayPalette(*world.data.map.value, period);
        MapId map = static_cast<MapId>(world.data.map.value->map);
        GameStateClock const * clock = &world.save->clock;
        i32 lighting;
        switch (map) {
        case MAP_MOTHERS_HILL_SUMMIT_CLEAR:
        case MAP_MOTHERS_HILL_SUMMIT_RAIN:
            lighting = WEATHER_SUNNY;
            break;
        case MAP_MOTHERS_HILL_SUMMIT_SNOW:
            lighting = WEATHER_RAIN;
            break;
        case MAP_MOTHERS_HILL_SUMMIT_WINTER:
            lighting = WEATHER_SNOW;
            break;
        default:
            lighting = clock->weather_today;
            break;
        }
        GameScenePaletteCache * cache = &world.data.palette_cache;
        i32 phase = world.time_of_day_period;
        // Retain the selected weather separately while iterating over the palette cache.
        i32 weather = lighting;

        u32 count = cache->ResourceCount();
        for (u32 i = 0; i < count; ++i) {
            GameScenePaletteResource * resources = cache->resources;
            GameScenePaletteResource * resource = &resources[i];
            if (!resource->apply_environment_tint) {
                // Keep the base bank in r5 through both copies. A separate
                // assignment keeps the dirty flag address local to this branch.
                THUMB_REGISTER_SCOPE(11, {
                    resource->transition_palettes[0] = resource->base_palette;
                    resource->transition_palettes[1] = resource->base_palette;
                    GameScenePaletteResource * updated;
                    do {
                        updated = resource;
                    } while (0);
                    updated->palette_dirty = true;
                });
                continue;
            }

            switch (weather) {
            case WEATHER_SUNNY:
            case WEATHER_TYPHOON:
            case WEATHER_SNOWSTORM:
                switch (phase) {
                case TIME_OF_DAY_PERIOD_NIGHT: {
                    Rgb5BlendWeights weights;
                    weights.Set(10, 20);
                    u16 * destination = resource->transition_palettes[0].colors;
                    Rgb5BlendWeights const & packed_weights = weights;
                    u32 const color = RGB(9, 9, 9);
                    std::fill(tint.colors, tint.colors + ARRAY_COUNT(tint.colors), color);
                    BlendRgb5PaletteBank(destination, tint.colors, resource->base_palette.colors, packed_weights);
                    TINT_WORLD_BANK(tint, NextSpritePaletteBank(resource->transition_palettes)->colors,
                        resource, 9, 21, RGB(10, 29, 6), FillTransitionTint);
                    break;
                }
                case TIME_OF_DAY_PERIOD_MORNING:
                    TINT_WORLD_BANK(tint, resource->transition_palettes[0].colors,
                        resource, 9, 21, RGB(10, 29, 6), FillTransitionTint);
                    {
                        IndexedResourcePaletteBank * next;
                        // Preserve the bank address through the morning mixer call.
                        THUMB_REGISTER_SCOPE(8, THUMB_REGISTER_SCOPE(8,
                            next = NextSpritePaletteBank(resource->transition_palettes)));
                        // A byte buffer keeps the bank copy as a library call.
                        void const * const source = &resource->base_palette;
                        memcpy(next, source, sizeof(resource->base_palette));
                    }
                    break;
                case TIME_OF_DAY_PERIOD_AFTERNOON: {
                    void const * const source = &resource->base_palette;
                    memcpy(&resource->transition_palettes[0], source, sizeof(resource->base_palette));
                    TINT_WORLD_BANK(tint, NextSpritePaletteBank(resource->transition_palettes)->colors,
                        resource, 3, 27, WORLD_EVENING_TINT_COLOR, std::fill);
                    break;
                }
                case TIME_OF_DAY_PERIOD_EVENING:
                    // Keep the first blend separate from the night fill.
                    do {
                        Rgb5BlendWeights weights;
                        weights.Set(3, 27);
                        u16 * destination = resource->transition_palettes[0].colors;
                        Rgb5BlendWeights const & packed_weights = weights;
                        u32 const & color = WORLD_EVENING_TINT_COLOR;
                        u16 * first = tint.colors;
                        u16 * last;
                        // Retain the end address across the first blend.
                        THUMB_REGISTER_SCOPE(7, last = first + ARRAY_COUNT(tint.colors));
                        for (; first != last; ++first)
                            *first = color;
                        BlendRgb5PaletteBank(destination, tint.colors, resource->base_palette.colors, packed_weights);
                    } while (0);
                    TINT_WORLD_BANK(tint, NextSpritePaletteBank(resource->transition_palettes)->colors,
                        resource, 10, 20, RGB(9, 9, 9), FillTransitionTint);
                    break;
                }
                break;
            case WEATHER_RAIN:
            case WEATHER_SNOW:
                switch (phase) {
                case TIME_OF_DAY_PERIOD_NIGHT:
                    // Retain the first destination while preparing the second bank.
                    do {
                        TINT_WORLD_BANK(tint, resource->transition_palettes[0].colors,
                            resource, 10, 20, RGB(9, 9, 9), std::fill);
                    } while (0);
                    TINT_WORLD_BANK(tint, NextSpritePaletteBank(resource->transition_palettes)->colors,
                        resource, 10, 20, RGB(18, 17, 26), FillTransitionTint);
                    break;
                // Morning and afternoon use the same colors but have distinct bank slots on the stack.
                case TIME_OF_DAY_PERIOD_MORNING:
                    TINT_RAIN_BANK(tint, resource);
                    TINT_WORLD_BANK(tint, NextSpritePaletteBank(resource->transition_palettes)->colors,
                        resource, 10, 20, RGB(18, 17, 26), FillTransitionTint);
                    break;
                case TIME_OF_DAY_PERIOD_AFTERNOON:
                    TINT_RAIN_BANK(tint, resource);
                    TINT_WORLD_BANK(tint, NextSpritePaletteBank(resource->transition_palettes)->colors,
                        resource, 10, 20, RGB(18, 17, 26), FillTransitionTint);
                    break;
                case TIME_OF_DAY_PERIOD_EVENING:
                    TINT_WORLD_BANK(tint, resource->transition_palettes[0].colors,
                        resource, 10, 20, RGB(18, 17, 26), std::fill);
                    TINT_WORLD_BANK(tint, NextSpritePaletteBank(resource->transition_palettes)->colors,
                        resource, 10, 20, RGB(9, 9, 9), FillTransitionTint);
                    break;
                }
                break;
            }
            resource->palette_dirty = true;
        }
        force = 1;
    }

    u32 blend = static_cast<u8>(GetTimeOfDayTransitionValue(hour, minute,
        GetCalendarEffectiveSeason(world.save->clock.calendar), static_cast<TimeOfDayPeriod>(world.time_of_day_period)));
    if (world.time_palette_blend != blend || force) {
        world.time_palette_blend = blend;
        world.data.map.value->BlendTimeOfDayPalettes(world.time_palette_blend, 30 - world.time_palette_blend);
        u32 first = world.time_palette_blend;
        u32 second = 30 - first;
        u32 count = world.data.palette_cache.ResourceCount();
        for (u32 i = 0; i < count; ++i) {
            GameScenePaletteResource & resource = world.data.palette_cache.resources[i];
            Rgb5BlendWeights weights = MakeSpritePaletteBlendWeights(first, second);
            BlendRgb5PaletteBank(resource.blended_palette.colors, resource.transition_palettes[0].colors,
                resource.transition_palettes[1].colors, weights);
            resource.palette_dirty = true;
        }
    }
}


EC TimeOfDayPeriod GetWorldTimeOfDayPeriod(GameSceneWorld &, u32 hour)
{
    if (hour <= 5)
        return TIME_OF_DAY_PERIOD_NIGHT;
    else if (hour <= 11)
        return TIME_OF_DAY_PERIOD_MORNING;
    else if (hour > 17)
        return TIME_OF_DAY_PERIOD_EVENING;
    else
        return TIME_OF_DAY_PERIOD_AFTERNOON;
}

extern "C" PlayerActor * CreateWorldPlayerEntity(GameObject *, GameStateSaveImage *);

void GameSceneWorld::RebuildEntity(u32 entity_id)
{
    AEntity ** const slots = data.entities;
    AEntity ** const slot = slots + entity_id;
    if (AEntity * old_entity = *slot) {
        delete old_entity;
        *slot = 0;
    }

    AEntity * entity = 0;

    switch (entity_id) {
        case ENTITY_PLAYER:
            entity = CreateWorldPlayerEntity(this, save);
            break;
        case ENTITY_FARM_DOG:
        {
            if (save->event_state.frisbee_tournament_player_dog_entry_selected)
                break;
            HeldItem const & hand = save->farmer.held_item;
            if (!IsHeldItemEmpty(&hand) && hand.GetKind() == HELD_ITEM_KIND_DOG)
                break;
            entity = new DogActor(this, &save->dog, &save->ball_location);
            break;
        }
        case ENTITY_FARM_HORSE:
            if (!save->event_state.spring_horse_race_player_entry_selected &&
                !save->event_state.fall_horse_race_player_entry_selected)
                if (Horse * horse = save->farm.GetHorse())
                    entity = new HorseActor(this, horse);
            break;
        case ENTITY_ANIMAL_CHICKEN_SLOT_1:
        case ENTITY_ANIMAL_CHICKEN_SLOT_2:
        case ENTITY_ANIMAL_CHICKEN_SLOT_3:
        case ENTITY_ANIMAL_CHICKEN_SLOT_4:
        case ENTITY_ANIMAL_CHICKEN_SLOT_5:
        case ENTITY_ANIMAL_CHICKEN_SLOT_6:
        case ENTITY_ANIMAL_CHICKEN_SLOT_7:
        case ENTITY_ANIMAL_CHICKEN_SLOT_8:
        {
            u32 const index = entity_id - ENTITY_ANIMAL_CHICKEN_SLOT_1;
            HeldItem const & hand = save->farmer.held_item;
            if (!IsHeldItemEmpty(&hand) && hand.GetKind() == HELD_ITEM_KIND_CHICKEN &&
                GetHeldChickenSlot(&hand) == index)
                break;
            if (index == static_cast<u32>(save->farm.coop.GetContestAnimalIndex()))
                break;
            if (index >= save->farm.coop.GetCapacity())
                break;
            Chicken * chicken = save->farm.coop.GetChicken(index);
            if (chicken)
                entity = new ChickenActor(this, chicken);
        }
            break;
        case ENTITY_BARN_ANIMAL_SLOT_1:
        case ENTITY_BARN_ANIMAL_SLOT_2:
        case ENTITY_BARN_ANIMAL_SLOT_3:
        case ENTITY_BARN_ANIMAL_SLOT_4:
        case ENTITY_BARN_ANIMAL_SLOT_5:
        case ENTITY_BARN_ANIMAL_SLOT_6:
        case ENTITY_BARN_ANIMAL_SLOT_7:
        case ENTITY_BARN_ANIMAL_SLOT_8:
        case ENTITY_BARN_ANIMAL_SLOT_9:
        case ENTITY_BARN_ANIMAL_SLOT_10:
        case ENTITY_BARN_ANIMAL_SLOT_11:
        case ENTITY_BARN_ANIMAL_SLOT_12:
        case ENTITY_BARN_ANIMAL_SLOT_13:
        case ENTITY_BARN_ANIMAL_SLOT_14:
        case ENTITY_BARN_ANIMAL_SLOT_15:
        case ENTITY_BARN_ANIMAL_SLOT_16:
        {
            u32 const index = entity_id - ENTITY_BARN_ANIMAL_SLOT_1;
            if (index == static_cast<u32>(save->farm.barn.GetContestAnimalIndex()))
                break;
            if (index >= save->farm.barn.GetCapacity())
                break;
            if (Cow * cow = save->farm.barn.GetCow(index))
                entity = new CowActor(this, cow);
            else if (Sheep * sheep = save->farm.barn.GetSheep(index))
                entity = new SheepActor(this, sheep);
        }
            break;
        case ENTITY_COOP_EGG_SLOT_1:
        case ENTITY_COOP_EGG_SLOT_2:
        case ENTITY_COOP_EGG_SLOT_3:
        case ENTITY_COOP_EGG_SLOT_4:
        case ENTITY_COOP_EGG_SLOT_5:
        case ENTITY_COOP_EGG_SLOT_6:
        case ENTITY_COOP_EGG_SLOT_7:
        case ENTITY_COOP_EGG_SLOT_8:
        {
            u32 const index = entity_id - ENTITY_COOP_EGG_SLOT_1;
            if (index < save->farm.coop.GetCapacity())
                if (Coop::Egg const * egg = save->farm.coop.GetEgg(index))
                    entity = new CoopEggEntity(this, egg->location);
        }
            break;
        case ENTITY_BALL:
        {
            if (!save->farmer.HasDogBall())
                break;
            HeldItem const & hand = save->farmer.held_item;
            if (!IsHeldItemEmpty(&hand) && hand.GetKind() == HELD_ITEM_KIND_ARTICLE &&
                hand.GetArticle().GetId() == ITEM_ARTICLE_BALL)
                break;
            i32 missing = save->farmer.rucksack.GetFirstSlotWithArticle(ITEM_ARTICLE_BALL);
            if (missing != -1)
                break;
            if (Shelf * shelf = save->farm.farm_house.GetShelf())
                if (shelf->GetFirstSlotWith(ITEM_ARTICLE_BALL) != missing)
                    break;
            entity = new DogBallEntity(this, &save->ball_location);
            break;
        }
        case ENTITY_BASKET:
        {
            if (!save->farmer.HasShippingBasket())
                break;
            HeldItem const & hand = save->farmer.held_item;
            if (!IsHeldItemEmpty(&hand) && hand.GetKind() == HELD_ITEM_KIND_BASKET)
                break;
            entity = new ShippingBasketEntity(this, &save->shipping_basket);
            break;
        }
        case ENTITY_STAID:
            entity = new HarvestSpriteActor(this, HARVEST_SPRITE_STAID, &save->npcs, &save->farm);
            break;
        case ENTITY_NAPPY:
            entity = new HarvestSpriteActor(this, HARVEST_SPRITE_NAPPY, &save->npcs, &save->farm);
            break;
        case ENTITY_BOLD:
            entity = new HarvestSpriteActor(this, HARVEST_SPRITE_BOLD, &save->npcs, &save->farm);
            break;
        case ENTITY_CHEF:
            entity = new HarvestSpriteActor(this, HARVEST_SPRITE_CHEF, &save->npcs, &save->farm);
            break;
        case ENTITY_AQUA:
            entity = new HarvestSpriteActor(this, HARVEST_SPRITE_AQUA, &save->npcs, &save->farm);
            break;
        case ENTITY_HOGGY:
            entity = new HarvestSpriteActor(this, HARVEST_SPRITE_HOGGY, &save->npcs, &save->farm);
            break;
        case ENTITY_TIMID:
            entity = new HarvestSpriteActor(this, HARVEST_SPRITE_TIMID, &save->npcs, &save->farm);
            break;
        case ENTITY_LILLIA:
            entity = new LilliaNpcActor(this, &save->npcs.lillia, save);
            break;
        case ENTITY_RICK:
            entity = new RickNpcActor(this, &save->npcs.rick, save);
            break;
        case ENTITY_POPURI:
            entity = new PopuriNpcActor(this, &save->npcs.popuri, save);
            break;
        case ENTITY_BARLEY:
            entity = new BarleyNpcActor(this, &save->npcs.barley, save);
            break;
        case ENTITY_MAY:
            entity = new MayNpcActor(this, &save->npcs.may, save);
            break;
        case ENTITY_SAIBARA:
            entity = new SaibaraNpcActor(this, &save->npcs.saibara, save);
            break;
        case ENTITY_GRAY:
            entity = new GrayNpcActor(this, &save->npcs.gray, save);
            break;
        case ENTITY_DUKE:
            entity = new DukeNpcActor(this, &save->npcs.duke, save);
            break;
        case ENTITY_MANNA:
            entity = new MannaNpcActor(this, &save->npcs.manna, save);
            break;
        case ENTITY_BASIL:
            entity = new BasilNpcActor(this, &save->npcs.basil, save);
            break;
        case ENTITY_ANNA:
            entity = new AnnaNpcActor(this, &save->npcs.anna, save);
            break;
        case ENTITY_MARY:
            entity = new MaryNpcActor(this, &save->npcs.mary, save);
            break;
        case ENTITY_THOMAS:
            entity = new ThomasNpcActor(this, &save->npcs.thomas, save);
            break;
        case ENTITY_HARRIS:
            entity = new HarrisNpcActor(this, &save->npcs.harris, save);
            break;
        case ENTITY_ELLEN:
            entity = new EllenNpcActor(this, &save->npcs.ellen, save);
            break;
        case ENTITY_STU:
            entity = new StuNpcActor(this, &save->npcs.stu, save);
            break;
        case ENTITY_JEFF:
            entity = new JeffNpcActor(this, &save->npcs.jeff, save);
            break;
        case ENTITY_SASHA:
            entity = new SashaNpcActor(this, &save->npcs.sasha, save);
            break;
        case ENTITY_KAREN:
            entity = new KarenNpcActor(this, &save->npcs.karen, save);
            break;
        case ENTITY_DOCTOR:
            entity = new DoctorNpcActor(this, &save->npcs.doctor, save);
            break;
        case ENTITY_ELLI:
            entity = new ElliNpcActor(this, &save->npcs.elli, save);
            break;
        case ENTITY_CARTER:
            entity = new CarterNpcActor(this, &save->npcs.carter, save);
            break;
        case ENTITY_CLIFF:
            entity = new CliffNpcActor(this, &save->npcs.cliff, save);
            break;
        case ENTITY_DOUG:
            entity = new DougNpcActor(this, &save->npcs.doug, save);
            break;
        case ENTITY_ANN:
            entity = new AnnNpcActor(this, &save->npcs.ann, save);
            break;
        case ENTITY_KAI:
            entity = new KaiNpcActor(this, &save->npcs.kai, save);
            break;
        case ENTITY_GOTZ:
            entity = new GotzNpcActor(this, &save->npcs.gotz, save);
            break;
        case ENTITY_ZACK:
            entity = new ZackNpcActor(this, &save->npcs.zack, save);
            break;
        case ENTITY_WON:
            entity = new WonNpcActor(this, &save->npcs.won, save);
            break;
        case ENTITY_GOURMET:
            entity = new GourmetNpcActor(this, &save->npcs.gourmet, save);
            break;
        case ENTITY_HARVEST_GODDESS:
            entity = new HarvestGoddessNpcActor(this, &save->npcs.harvest_goddess, save);
            break;
        case ENTITY_KAPPA:
            entity = new KappaNpcActor(this, &save->npcs.kappa, save);
            break;
        case ENTITY_VAN:
            entity = new VanNpcActor(this, &save->npcs.van, save);
            break;
        case ENTITY_LOU_OR_RUBY:
            entity = new LouOrRubyNpcActor(this, &save->npcs.lou, save);
            break;
        case ENTITY_CHILD:
            if (Child * child = save->npcs.GetChild())
                entity = new ChildNpcActor(this, child, save);
            break;
        case ENTITY_AMBIENT:
            entity = CreateWorldAmbientEntity(this, &save->ambient_records);
            break;
        case ENTITY_WILD_DOG:
            entity = new WildDogActor(this, &save->wild_dog);
            break;
        case ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0:
        case ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_1:
        case ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_2:
        case ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_3:
        {
            u32 const index = entity_id - ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0;
            GameSceneControllerActorRecord * records = gCurrentGameSceneScriptController->actor_records;
            entity = new ScriptVisualEffectActor(this, records + index);
        }
            break;
        case ENTITY_SOUTH_TOWN_CHICKEN_SLOT_1:
        case ENTITY_SOUTH_TOWN_CHICKEN_SLOT_2:
        case ENTITY_SOUTH_TOWN_CHICKEN_SLOT_3:
        {
            u32 const index = entity_id - ENTITY_SOUTH_TOWN_CHICKEN_SLOT_1;
            entity = CreateSouthTownChicken(this, save->npcs.GetSouthTownChickenLocation(index), index);
        }
            break;
        case ENTITY_SOUTH_TOWN_COW_SLOT_1:
        case ENTITY_SOUTH_TOWN_COW_SLOT_2:
        case ENTITY_SOUTH_TOWN_COW_SLOT_3:
        {
            u32 const index = entity_id - ENTITY_SOUTH_TOWN_COW_SLOT_1;
            entity = CreateSouthTownCow(this, save->npcs.GetSouthTownCowLocation(index), index);
        }
            break;
        case ENTITY_HANNAH:
            entity = CreateHannahActor(this, save->npcs.GetHannahLocation());
            break;
        case ENTITY_INN_SECOND_FLOOR_VISITOR:
            entity = CreateInnSecondFloorRoamingNpc(this, save->npcs.GetInnSecondFloorNpcLocation());
            break;
        case ENTITY_EVENT_EFFECT_HOST:
            entity = new EntityEventEffectHost(this, &save->event_state);
            break;
    }

    if (!entity)
        return;
    AEntity ** finish = data.entities;
    std::advance(finish, entity_id);
    *finish = entity;
    entity->RefreshVisualController();
}


u32 GameSceneWorld::FindNearestOverlappingEntitySlot(Location const & location, Box const & bounds)
{
    u32 nearest = ARRAY_COUNT(data.entities);
    u32 id = 1;
    AEntity ** entities = data.entities;
    // Reuse the same return storage for every entity box.
    Box result;
    Box const & box = result;
    AEntity ** slot = entities;
    std::advance(slot, id);
    do {
        AEntity * entity = *slot;
        if (entity == nullptr || location.GetMap() != entity->GetMap())
            continue;
        new (&result) Box(entity->GetBox());
        if (((bounds.x1 - box.x2) & (box.x1 - bounds.x2)
            & (bounds.y1 - box.y2) & (box.y1 - bounds.y2)) >= 0)
            continue;
        if (nearest != ARRAY_COUNT(data.entities)) {
            AEntity ** previous_slot = entities;
            std::advance(previous_slot, nearest);
            AEntity * previous = *previous_slot;
            i32 previous_x = previous->GetQ16X() >> 16;
            i32 x = location.GetX();
            i32 dx = abs(previous_x - x);
            i32 previous_y = previous->GetQ16Y() >> 16;
            i32 y = location.GetY();
            i32 dy = abs(previous_y - y);
            i32 previous_distance = dx * dx + dy * dy;
            dx = abs((entity->GetQ16X() >> 16) - x);
            dy = abs((entity->GetQ16Y() >> 16) - y);
            if (previous_distance < dx * dx + dy * dy)
                continue;
        }
        nearest = id;
    } while (++slot, ++id < ARRAY_COUNT(data.entities));
    return nearest;
}


u32 GameSceneWorld::ClaimSpritePaletteResource(i32 kind)
{
    switch (kind) {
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

    u32 first = 6;
    switch (this->GetCurrentMapId()) {
    case MAP_FARM:
        switch (kind) {
        case WORLD_PALETTE_CHICKEN:
        case WORLD_PALETTE_EGG:
        case WORLD_PALETTE_SHEEP: return 6;
        case WORLD_PALETTE_COW: return 10;
        case WORLD_PALETTE_HORSE: return 11;
        case WORLD_PALETTE_STAID:
        case WORLD_PALETTE_BOLD:
        case WORLD_PALETTE_CHEF: return 7;
        case WORLD_PALETTE_NAPPY:
        case WORLD_PALETTE_AQUA:
        case WORLD_PALETTE_TIMID: return 8;
        case WORLD_PALETTE_HOGGY: return 9;
        default: first = 12;
        }
        break;
    case MAP_HARVEST_SPRITES_HUT:
        switch (kind) {
        case WORLD_PALETTE_STAID:
        case WORLD_PALETTE_BOLD:
        case WORLD_PALETTE_CHEF: return 6;
        case WORLD_PALETTE_NAPPY:
        case WORLD_PALETTE_AQUA:
        case WORLD_PALETTE_TIMID: return 7;
        case WORLD_PALETTE_HOGGY: return 8;
        default: first = 9;
        }
        break;
    case MAP_BARN:
        switch (kind) {
        case WORLD_PALETTE_CHICKEN:
        case WORLD_PALETTE_EGG:
        case WORLD_PALETTE_SHEEP: return 6;
        case WORLD_PALETTE_COW: return 10;
        case WORLD_PALETTE_STAID:
        case WORLD_PALETTE_BOLD:
        case WORLD_PALETTE_CHEF: return 7;
        case WORLD_PALETTE_NAPPY:
        case WORLD_PALETTE_AQUA:
        case WORLD_PALETTE_TIMID: return 8;
        case WORLD_PALETTE_HOGGY: return 9;
        default: first = 11;
        }
        break;
    case MAP_CHICKEN_COOP:
        switch (kind) {
        case WORLD_PALETTE_CHICKEN:
        case WORLD_PALETTE_EGG:
        case WORLD_PALETTE_SHEEP: return 6;
        case WORLD_PALETTE_STAID:
        case WORLD_PALETTE_BOLD:
        case WORLD_PALETTE_CHEF: return 7;
        case WORLD_PALETTE_NAPPY:
        case WORLD_PALETTE_AQUA:
        case WORLD_PALETTE_TIMID: return 8;
        case WORLD_PALETTE_HOGGY: return 9;
        default: first = 10;
        }
        break;
    case MAP_HORSE_STABLE:
        switch (kind) {
        case WORLD_PALETTE_CHICKEN:
        case WORLD_PALETTE_EGG:
        case WORLD_PALETTE_SHEEP: return 6;
        case WORLD_PALETTE_HORSE: return 7;
        default: first = 8;
        }
        break;
    case MAP_FARMHOUSE:
        switch (kind) {
        case WORLD_PALETTE_CHICKEN:
        case WORLD_PALETTE_EGG:
        case WORLD_PALETTE_SHEEP: return 6;
        default: first = 7;
        }
        break;
    case MAP_SOUTH_SIDE_TOWN:
        switch (kind) {
        case WORLD_PALETTE_CHICKEN:
        case WORLD_PALETTE_EGG:
        case WORLD_PALETTE_SHEEP: return 6;
        case WORLD_PALETTE_COW: return 7;
        case WORLD_PALETTE_WINTER_AND_FIREPLACE: return 8;
        default: first = 9;
        }
        break;
    case MAP_MOTHERS_HILL_SUMMIT: {
        if (kind == WORLD_PALETTE_EVENT_SCROLL)
            return 6;
        first = 7;
        u32 wish_state = this->save->event_state.shooting_star_wish_event_state;
        if (wish_state == 1) {
            if (kind == WORLD_PALETTE_STAR_SPARKLE)
                return 7;
            first = 8;
        }
        break;
    }
    case MAP_CHURCH:
        if (this->save->event_state.IsActiveRomanceEvent(VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE)) {
            switch (kind) {
            case WORLD_PALETTE_STAID:
            case WORLD_PALETTE_BOLD:
            case WORLD_PALETTE_CHEF: return 6;
            case WORLD_PALETTE_NAPPY:
            case WORLD_PALETTE_AQUA:
            case WORLD_PALETTE_TIMID: return 7;
            case WORLD_PALETTE_HOGGY: return 8;
            default: first = 9;
            }
        }
        break;
    case MAP_MOTHERS_HILL_MIDDLE:
        if (kind == WORLD_PALETTE_HILL_SEASONAL)
            return 6;
        first = 7;
        break;
    case MAP_KAI_RESTAURANT: {
        GameEventState const & events = this->save->event_state;
        u32 cafe_state = events.popuri_brings_customers_to_kais_beach_cafe_event_state;
        if (cafe_state == 1) {
            switch (kind) {
            case WORLD_PALETTE_STAID:
            case WORLD_PALETTE_BOLD:
            case WORLD_PALETTE_CHEF: return 6;
            case WORLD_PALETTE_NAPPY:
            case WORLD_PALETTE_AQUA:
            case WORLD_PALETTE_TIMID: return 7;
            case WORLD_PALETTE_HOGGY: return 8;
            default: first = 9;
            }
        }
        break;
    }
    case MAP_ROSE_SQUARE:
        if (kind == WORLD_PALETTE_DEFAULT_ACTOR)
            return 6;
        first = 7;
        break;
    case MAP_MINERAL_BEACH:
    case MAP_FOREST:
    case MAP_BEHIND_CHURCH:
    case MAP_NORTH_SIDE_TOWN:
    case MAP_POULTRY_FARM_HOUSE_1F:
    case MAP_POULTRY_FARM_HOUSE_2F:
    case MAP_ZACK_HOUSE:
    case MAP_ELLEN_HOUSE:
    case MAP_SUPERMARKET:
    case MAP_SUPERMARKET_BACK_ROOM:
    case MAP_MOUNTAIN_COTTAGE:
    case MAP_MINERAL_CLINIC_1F:
    case MAP_MINERAL_CLINIC_2F:
    case MAP_INN_1F:
    case MAP_INN_BACK_ROOM:
    case MAP_INN_2F:
    case MAP_LIBRARY_1F:
    case MAP_LIBRARY_2F:
    case MAP_BASIL_HOUSE_1F:
    case MAP_BASIL_HOUSE_2F:
    case MAP_MAYOR_HOUSE:
    case MAP_AJA_WINERY_1F:
    case MAP_AJA_WINERY_2F:
    case MAP_AJA_WINERY_STORAGE_1F:
    case MAP_AJA_WINERY_STORAGE_B1F:
    case MAP_BEACH_HOUSE:
    case MAP_BLACKSMITH:
    case MAP_TOWN_COTTAGE:
    case MAP_GOTZ_HOUSE:
    case MAP_YODEL_RANCH_HOUSE_1F:
    case MAP_YODEL_RANCH_HOUSE_2F:
    case MAP_LAKE_MINE_ENTRANCE:
    case MAP_MOTHERS_HILL_SUMMIT_CLEAR:
    case MAP_MOTHERS_HILL_SUMMIT_RAIN:
    case MAP_MOTHERS_HILL_SUMMIT_SNOW:
    case MAP_MOTHERS_HILL_SUMMIT_WINTER:
        break;
    }
    GameScenePaletteCache & cache = this->data.palette_cache;
    for (u32 index = first; index < cache.ResourceCount(); ++index) {
        GameScenePaletteResource & resource = cache.resources[index];
        if (resource.claimed == 0) {
            resource.claimed = 1;
            return index;
        }
    }
    return ARRAY_COUNT(cache.resources) - 1;
}

void GameSceneWorld::SetSpritePaletteColors(u16 const * colors, u32 palette_resource, u8 apply_environment_tint)
{
    // Use byte buffers for the library copies of complete banks.
    // Interior maps only receive the source bank.
    if (GetMapData(data.map.value->map_data_id)->environment != MAP_ENVIRONMENT_OUTDOOR_RULES)
    {
        GameScenePaletteResource * resources = data.palette_cache.resources;
        GameScenePaletteResource & resource = resources[palette_resource];
        void * const destination = resource.base_palette.colors;
        memcpy(destination, colors, sizeof(resource.base_palette.colors));
        resource.palette_dirty = true;
        resource.apply_environment_tint = apply_environment_tint;
        return;
    }

    u32 weather;
    {
        MapId map = static_cast<MapId>(data.map.value->map);
        u32 const * saved_weather = &save->clock.weather_today;
        // The summit maps select their weather independently of the saved weather.
        switch (map)
        {
            case MAP_MOTHERS_HILL_SUMMIT_CLEAR:
            case MAP_MOTHERS_HILL_SUMMIT_RAIN:
                weather = WEATHER_SUNNY;
                break;
            case MAP_MOTHERS_HILL_SUMMIT_SNOW:
                weather = WEATHER_RAIN;
                break;
            case MAP_MOTHERS_HILL_SUMMIT_WINTER:
                weather = WEATHER_SNOW;
                break;
            default:
                weather = *saved_weather;
                break;
        }
    }

    i32 period;
    GameScenePaletteCache * transition_base;
    u32 first_weight;
    u32 second_weight;
    {
        u32 const blend_factor = time_palette_blend;
        u32 transition_weight = 30;
        // Keep the transition-bank base and period in separate registers.
        THUMB_REGISTER_SCOPE(3, transition_base = &data.palette_cache);
        THUMB_REGISTER_SCOPE(5, period = time_of_day_period);
        first_weight = static_cast<u8>(blend_factor);
        second_weight = transition_weight - blend_factor;
    }

    GameScenePaletteResource * palette;
    {
        GameScenePaletteResource * resources = data.palette_cache.resources;
        GameScenePaletteResource & resource = resources[palette_resource];
        void * const destination = resource.base_palette.colors;
        memcpy(destination, colors, sizeof(resource.base_palette.colors));
        resource.palette_dirty = true;
        resource.apply_environment_tint = apply_environment_tint;
        palette = &resource;
    }

    IndexedResourcePaletteBank tint;
    if (apply_environment_tint == 0)
    {
        palette->transition_palettes[0] = palette->base_palette;
        palette->transition_palettes[1] = palette->base_palette;
        palette->palette_dirty = true;
    }
    else
    {
        // Scope the second bank separately to preserve the palette call registers.
        switch (weather)
        {
            case WEATHER_SUNNY:
            case WEATHER_TYPHOON:
            case WEATHER_SNOWSTORM:
            {
                // The afternoon ends and the evening begins with RGB(0, 9, 8).
                u32 tint_intensity;
                u32 green_step;
                switch (period)
                {
                    case TIME_OF_DAY_PERIOD_NIGHT:
                        TINT_WORLD_BANK(tint, palette->transition_palettes[0].colors, palette,
                                        10, 20, RGB(9, 9, 9), std::fill);
                        do {
                            TINT_WORLD_BANK(tint, NextSpritePaletteBank(palette->transition_palettes)->colors, palette,
                                9, 21, RGB(10, 29, 6), std::fill);
                        } while (0);
                        break;
                    case TIME_OF_DAY_PERIOD_MORNING:
                    {
                        Rgb5BlendWeights weights;
                        weights.Set(9, 21);
                        u16 * destination = palette->transition_palettes[0].colors;
                        {
                            Rgb5BlendWeights const & packed_weights = weights;
                            u32 color = RGB(10, 29, 6);
                            std::fill(tint.colors, tint.colors + ARRAY_COUNT(tint.colors), color);
                            BlendRgb5PaletteBank(destination, tint.colors, palette->base_palette.colors, packed_weights);
                        }
                        void const * const source = &palette->base_palette;
                        memcpy(NextSpritePaletteBank(palette->transition_palettes),
                            source, sizeof(palette->base_palette));
                        break;
                    }
                    case TIME_OF_DAY_PERIOD_AFTERNOON:
                    {
                        Rgb5BlendWeights weights;
                        void const * const source = &palette->base_palette;
                        memcpy(&palette->transition_palettes[0], source, sizeof(palette->base_palette));
                        weights.Set(3, 27);
                        u16 * destination = NextSpritePaletteBank(palette->transition_palettes)->colors;
                        Rgb5BlendWeights const & packed_weights = weights;
                        tint_intensity = 8;
                        u32 const green = RGB(0, tint_intensity, 0);
                        green_step = RGB(0, 1, 0);
                        u32 const color = green | green_step | RGB(0, 0, tint_intensity);
                        std::fill(tint.colors, tint.colors + ARRAY_COUNT(tint.colors), color);
                        BlendRgb5PaletteBank(destination, tint.colors, palette->base_palette.colors, packed_weights);
                        break;
                    }
                    case TIME_OF_DAY_PERIOD_EVENING:
                    {
                        Rgb5BlendWeights weights;
                        weights.Set(3, 27);
                        u16 * destination = palette->transition_palettes[0].colors;
                        Rgb5BlendWeights const & packed_weights = weights;
                        tint_intensity = 8;
                        u32 const green = RGB(0, tint_intensity, 0);
                        green_step = RGB(0, 1, 0);
                        u32 packed_tint = green | green_step;
                        packed_tint |= RGB(0, 0, tint_intensity);
                        u32 const color = packed_tint;
                        u16 * first_color = tint.colors;
                        u16 * const last_color = tint.colors + ARRAY_COUNT(tint.colors);
                        u32 const & tint_value = color;
                        for (; first_color != last_color; ++first_color)
                            *first_color = tint_value;
                        // This folded branch keeps the destination and tint cursors live during allocation.
                        if (((reinterpret_cast<uptr>(destination) & (1u << 6)) >> 7)) {
                            *destination = color;
                            tint.colors[0] = last_color - first_color;
                        }
                        BlendRgb5PaletteBank(
                            destination, tint.colors, palette->base_palette.colors, packed_weights);
                        do {
                            TINT_WORLD_BANK(tint, NextSpritePaletteBank(palette->transition_palettes)->colors, palette,
                                10, 20, RGB(9, 9, 9), std::fill);
                        } while (0);
                        break;
                    }
                }
                break;
            }
            case WEATHER_RAIN:
            case WEATHER_SNOW:
                switch (period)
                {
                    case TIME_OF_DAY_PERIOD_NIGHT:
                        TINT_WORLD_BANK(tint, palette->transition_palettes[0].colors, palette,
                                        10, 20, RGB(9, 9, 9), std::fill);
                        do {
                            TINT_WORLD_BANK(tint, NextSpritePaletteBank(palette->transition_palettes)->colors, palette,
                                10, 20, RGB(18, 17, 26), std::fill);
                        } while (0);
                        break;
                    case TIME_OF_DAY_PERIOD_MORNING:
                        TINT_WORLD_BANK(tint, palette->transition_palettes[0].colors, palette,
                                        10, 20, RGB(18, 17, 26), std::fill);
                        do {
                            TINT_WORLD_BANK(tint, NextSpritePaletteBank(palette->transition_palettes)->colors, palette,
                                10, 20, RGB(18, 17, 26), std::fill);
                        } while (0);
                        break;
                    case TIME_OF_DAY_PERIOD_AFTERNOON:
                        TINT_WORLD_BANK(tint, palette->transition_palettes[0].colors, palette,
                                        10, 20, RGB(18, 17, 26), std::fill);
                        do {
                            TINT_WORLD_BANK(tint, NextSpritePaletteBank(palette->transition_palettes)->colors, palette,
                                10, 20, RGB(18, 17, 26), std::fill);
                        } while (0);
                        break;
                    case TIME_OF_DAY_PERIOD_EVENING:
                        TINT_WORLD_BANK(tint, palette->transition_palettes[0].colors, palette,
                                        10, 20, RGB(18, 17, 26), std::fill);
                        do {
                            TINT_WORLD_BANK(tint, NextSpritePaletteBank(palette->transition_palettes)->colors, palette,
                                10, 20, RGB(9, 9, 9), std::fill);
                        } while (0);
                        break;
                }
                break;
        }
        palette->palette_dirty = true;
    }

    GameScenePaletteResource * output_resource;
    {
        GameScenePaletteResource * palette_base = transition_base->resources;
        THUMB_REGISTER_SCOPE(7, output_resource = &palette_base[palette_resource]);
        // The folded assignment keeps both palette pointers live without changing the selected bank.
        if (((reinterpret_cast<uptr>(output_resource) & (1u << 6)) >> 7)) {
            THUMB_REGISTER_SCOPE(7, output_resource = palette_base);
        }
    }
    BlendRgb5PaletteBank(
        output_resource->blended_palette.colors,
        output_resource->transition_palettes[0].colors,
        output_resource->transition_palettes[1].colors,
        MakeSpritePaletteBlendWeights(first_weight, second_weight));
    output_resource->palette_dirty = true;
}

void GameSceneWorld::QueueDogBallRemoval(u8 missing_terrain)
{
    GameSceneWorld & world = *this;
    world.dog_ball_removal_pending = 1;
    world.dog_ball_removal_missing_terrain = missing_terrain;
}

EC bool TryGetFarmPlotAtLocation(GameSceneWorld & world, Location const & location,
    GameSceneFarmPlotLocation & output)
{
    // Each farm plot spans two 8-pixel tiles from the field origin.
    u32 first_x = FARM_FIRST_TILE_COLUMN;
    u32 first_y = FARM_FIRST_TILE_ROW;
    bool found = false;
    if (location.GetMap() == MAP_FARM) {
        u32 x = location.GetX() / 8;
        u32 y = location.GetY() / 8;
        if (x >= first_x && y >= first_y &&
            x <= first_x + Farm::FIELD_WIDTH * FARM_TILES_PER_PLOT - 1 &&
            y <= first_y + Farm::FIELD_HEIGHT * FARM_TILES_PER_PLOT - 1) {
            u32 column = (x - first_x) / FARM_TILES_PER_PLOT;
            u32 row = (y - first_y) / FARM_TILES_PER_PLOT;
            output.plot = &world.save->farm.field.PlotAt(column, row);
            output.tile_x = column * FARM_TILES_PER_PLOT + first_x;
            output.tile_y = row * FARM_TILES_PER_PLOT + first_y;
            output.column = column;
            output.row = row;
            found = true;
        }
    }
    return found;
}

EC bool TryGetMineCellAtLocation(GameSceneWorld & world, Location const & location,
    GameSceneMineCellLocation & output)
{
    bool found = false;
    if (location.GetMap() - MAP_SPRING_MINE_FLOOR_0 <= MAP_LAKE_MINE_FLOOR_255 - MAP_SPRING_MINE_FLOOR_0) {
        MineFloorState & floor = world.save->mine_floor;
        u32 x = location.GetX() / 8;
        u32 y = location.GetY() / 8;
        u32 first_x;
        u32 first_y;
        // Every native layout currently uses this same tile origin.
        switch (floor.GetLayoutKind()) {
        case MINE_LAYOUT_TOP_FLOOR:
            first_x = MINE_FIRST_TILE_COLUMN;
            first_y = MINE_FIRST_TILE_ROW;
            break;
        case MINE_LAYOUT_LARGE:
            first_x = MINE_FIRST_TILE_COLUMN;
            first_y = MINE_FIRST_TILE_ROW;
            break;
        case MINE_LAYOUT_MEDIUM:
            first_x = MINE_FIRST_TILE_COLUMN;
            first_y = MINE_FIRST_TILE_ROW;
            break;
        case MINE_LAYOUT_SMALL:
            first_x = MINE_FIRST_TILE_COLUMN;
            first_y = MINE_FIRST_TILE_ROW;
            break;
        case MINE_LAYOUT_LAKE_B9:
        default:
            first_x = MINE_FIRST_TILE_COLUMN;
            first_y = MINE_FIRST_TILE_ROW;
            break;
        }
        if (x >= first_x && y >= first_y && floor.GetWidth() * 2 + first_x > x
            && first_y + floor.GetHeight() * 2 > y) {
            u32 column = (x - first_x) / 2;
            u32 row = (y - first_y) / 2;
            output.tile_x = column * 2 + first_x;
            output.tile_y = first_y + row * 2;
            output.column = column;
            output.row = row;
            found = true;
        }
    }
    return found;
}


u32 GameSceneWorld::DigFarmSoil(Location const & location)
{
    u32 result = FIELD_TILL_NO_EFFECT;
    GameSceneFarmPlotLocation hit;
    if (TryGetFarmPlotAtLocation(*this, location, hit)) {
        result = hit.plot->TillSoil(this->save->clock.weather_today == WEATHER_SUNNY);
        if (this->GetCurrentMapId() == location.GetMap()) {
            GameSceneWorldMap * map = this->data.map.value;
            FieldPlotRenderData const * render_data =
                this->save->farm.field.PlotRenderDataAt(hit.column, hit.row);
            RefreshFieldPlotTiles(map, hit.tile_x, hit.tile_y, hit.plot, render_data);
        }
        if (result == FIELD_TILL_MOLE) {
            for (u32 index = 0; index < ARRAY_COUNT(this->farm_moles); ++index) {
                if (this->farm_moles[index].status.state == MOLE_INACTIVE) {
                    this->farm_moles[index].status.state = MOLE_PENDING;
                    this->farm_moles[index].tile.x = hit.tile_x;
                    this->farm_moles[index].tile.y = hit.tile_y;
                    break;
                }
            }
        }
    }
    return result;
}

void GameSceneWorld::OnHoeSwingStart()
{
}

void GameSceneWorld::SpawnPendingFarmMoles()
{
    bool created = false;
    for (u32 index = 0; index < ARRAY_COUNT(farm_moles); ++index) {
        FarmMoleState & entry = farm_moles[index];
        if (entry.State() == MOLE_PENDING) {
            entry.status.state = MOLE_ACTIVE;
            entry.status.phase = MOLE_EMERGING;
            entry.sprite = new GameSceneIndexedSprite(GetActorAnimationArchive(),
                ANIMATION_FARM_MOLE_EMERGE, this, 3, WORLD_PALETTE_MOLE, false);
            created = true;
        }
    }
    if (created)
        StartActorSpriteEffect(*static_cast<AActorEntity *>(data.entities[ENTITY_PLAYER]), ENTITY_EMOTE_EXCLAMATION, false);
}

bool GameSceneWorld::DigMineSoil(Location const & location, u32 & item_code)
{
    item_code = 0;
    GameSceneMineCellLocation hit;
    if (TryGetMineCellAtLocation(*this, location, hit)) {
        MineFloorState & mine = save->mine_floor;
        u32 type = mine.GetCellType(hit.column, hit.row);
        bool was_soil = false;
        if (type == MINE_CELL_SOIL)
            was_soil = true;
        item_code = mine.DigSoil(hit.column, hit.row, *save);
        if (GetCurrentMapId() == location.GetMap()) {
            GameSceneWorldMap * map = data.map.value;
            u32 type = mine.GetCellType(hit.column, hit.row);
            u16 const * tilemap = mine.GetCellTilemap(hit.column, hit.row);
            RefreshMineCellTiles(map, hit.tile_x, hit.tile_y, type, tilemap);
        }
        return was_soil;
    }
    return false;
}

void GameSceneWorld::CreateEventIcon(i32 slot, i32 x, i32 y, i32 priority, u16 icon_id)
{
    GameSceneEventIconRecord * records = gCurrentGameSceneScriptController->event_icon_records;
    GameSceneEventIconRecord & record = records[slot];
    record.state = EVENT_ICON_ACTIVE;
    record.location.map = GetCurrentMapId();
    record.location.x = x;
    record.location.y = y;
    record.priority = priority;
    record.icon_id = icon_id;
    event_icon_sprites[slot] = new GameSceneGroupSprite(GetObjectIconArchive(), icon_id,
        this, 2, WORLD_PALETTE_DYNAMIC);
}

void GameSceneWorld::RemoveEventIcon(i32 slot)
{
    GameSceneEventIconRecord * records = gCurrentGameSceneScriptController->event_icon_records;
    GameSceneEventIconRecord & record = records[slot];
    record.state = EVENT_ICON_INACTIVE;
    event_icon_sprites[slot] = nullptr;
}

EC u32 ApplyHammerToFarmPlot(GameSceneWorld & world, i32 column, i32 row, i32 power)
{
    u32 result = FIELD_HAMMER_NO_EFFECT;
    if (world.GetCurrentMapId() == MAP_FARM) {
        u32 tile_x = column * FARM_TILES_PER_PLOT + FARM_FIRST_TILE_COLUMN;
        u32 tile_y = row * FARM_TILES_PER_PLOT + FARM_FIRST_TILE_ROW;
        bool handled = false;
        for (u32 index = 0; index < ARRAY_COUNT(world.farm_moles); ++index) {
            FarmMoleState & entry = world.farm_moles[index];
            if (entry.State() == MOLE_ACTIVE && tile_x == entry.tile.x && tile_y == entry.tile.y) {
                u8 const phase = entry.status.phase;
                if (phase != MOLE_FINISHING) {
                    world.scene->PlaySoundSequence(AUDIO_START, AUDIO_SFX_QUESTION_EMOTE);
                    entry.status.phase = MOLE_FINISHING;
                    entry.sprite->SetAnimation(ANIMATION_FARM_MOLE_HIT);
                    RecordFarmerMoleHit(world.save->farmer);
                }
                handled = true;
                break;
            }
        }
        if (!handled) {
            FieldPlot & plot = world.save->farm.field.PlotAt(column, row);
            result = plot.HitWithHammer(power);
            GameSceneWorldMap * map = world.data.map.value;
            FieldPlotRenderData const * render_data =
                world.save->farm.field.PlotRenderDataAt(column, row);
            RefreshFieldPlotTiles(map, tile_x, tile_y, &plot, render_data);
        }
    }
    return result;
}

static inline void GetLargeObstacleOrigin(FieldPlot const & plot, i32 & left, i32 & top)
{
    switch (GetLargeFieldPlotQuadrant(plot)) {
    case OBSTACLE_TOP_RIGHT:
        --left;
        break;
    case OBSTACLE_BOTTOM_LEFT:
        --top;
        break;
    case OBSTACLE_BOTTOM_RIGHT:
        --left;
        --top;
        break;
    case OBSTACLE_TOP_LEFT:
    default:
        break;
    }
}

EC bool HitFarmPlotWithHammer(GameSceneWorld & world, i32 column, i32 row, i32 power)
{
    FieldPlot const & plot = world.save->farm.field.PlotAt(column, row);
    i32 left = column;
    i32 top = row;
    i32 result;
    if (plot.HasLargeObstacle()) {
        GetLargeObstacleOrigin(plot, left, top);
        result = ApplyHammerToFarmPlot(world, left, top, power);
        ApplyHammerToFarmPlot(world, left + 1, top, power);
        ApplyHammerToFarmPlot(world, left, top + 1, power);
        ApplyHammerToFarmPlot(world, left + 1, top + 1, power);
    } else {
        result = ApplyHammerToFarmPlot(world, left, top, power);
    }
    if (world.GetCurrentMapId() == MAP_FARM) {
        switch (result) {
        case FIELD_HAMMER_BREAK_STONE:
            SpawnWorldSpriteEffect(world.data.sprite_effects.Get(),
                left * FARM_PLOT_PIXELS + FARM_FIRST_PLOT_CENTER_X,
                top * FARM_PLOT_PIXELS + FARM_FIELD_TOP + FARM_PLOT_PIXELS,
                WORLD_SPRITE_EFFECT_BREAK_SMALL_STONE);
            break;
        case FIELD_HAMMER_BREAK_GOLDEN_LUMBER:
            SpawnWorldSpriteEffect(world.data.sprite_effects.Get(),
                left * FARM_PLOT_PIXELS + FARM_FIRST_PLOT_CENTER_X,
                top * FARM_PLOT_PIXELS + FARM_FIELD_TOP + FARM_PLOT_PIXELS,
                WORLD_SPRITE_EFFECT_BREAK_GOLDEN_LUMBER);
            break;
        case FIELD_HAMMER_BREAK_LUMBER:
            SpawnWorldSpriteEffect(world.data.sprite_effects.Get(),
                left * FARM_PLOT_PIXELS + FARM_FIRST_PLOT_CENTER_X,
                top * FARM_PLOT_PIXELS + FARM_FIELD_TOP + FARM_PLOT_PIXELS,
                WORLD_SPRITE_EFFECT_BREAK_LUMBER);
            break;
        case FIELD_HAMMER_BREAK_LARGE_STONE:
            SpawnWorldSpriteEffect(world.data.sprite_effects.Get(),
                left * FARM_PLOT_PIXELS + FARM_FIELD_LEFT + FARM_PLOT_PIXELS,
                top * FARM_PLOT_PIXELS + FARM_FIELD_TOP + 2 * FARM_PLOT_PIXELS,
                WORLD_SPRITE_EFFECT_BREAK_LARGE_PLOT_STONE);
            break;
        case FIELD_HAMMER_BREAK_HUGE_STONE:
            SpawnWorldSpriteEffect(world.data.sprite_effects.Get(),
                left * FARM_PLOT_PIXELS + FARM_FIELD_LEFT + FARM_PLOT_PIXELS,
                top * FARM_PLOT_PIXELS + FARM_FIELD_TOP + 2 * FARM_PLOT_PIXELS,
                WORLD_SPRITE_EFFECT_BREAK_LARGE_STONE);
            break;
        case FIELD_HAMMER_NO_EFFECT:
        case FIELD_HAMMER_EMPTY_PLOT:
        case FIELD_HAMMER_OBSTACLE_REMAINS:
        case FIELD_HAMMER_BREAK_DECAYED_LUMBER:
        default:
            break;
        }
    }
    return false;
}



bool GameSceneWorld::UseHammerAtLocation(Location const & location, u32 level)
{
    GameSceneFarmPlotLocation hit;
    if (TryGetFarmPlotAtLocation(*this, location, hit)) {
        bool accepted = HitFarmPlotWithHammer(*this, hit.column, hit.row, gHammerPowerByChargeLevel[level]);
        return accepted;
    }

    GameSceneFieldItemToolResult result;
    ApplyFieldItemToolAtLocation(*this, location, gHammerPowerByChargeLevel[level], true, result);
    if (result.removed) {
        switch (result.kind) {
        case GameSceneFieldItemToolResult::KIND_LARGE_STONE:
            SpawnWorldSpriteEffect(data.sprite_effects.Get(), result.x + 16, result.y + 32, WORLD_SPRITE_EFFECT_BREAK_LARGE_STONE);
            break;
        case GameSceneFieldItemToolResult::KIND_HUGE_STONE:
            SpawnWorldSpriteEffect(data.sprite_effects.Get(), result.x + 24, result.y + 32, WORLD_SPRITE_EFFECT_BREAK_HUGE_STONE);
            break;
        default:
            return false;
        }
    }
    return !result.rejected;
}

bool GameSceneWorld::BreakMineRock(Location const & location, u32 & item_code)
{
    item_code = 0;
    GameSceneMineCellLocation hit;
    if (TryGetMineCellAtLocation(*this, location, hit)) {
        MineFloorState & mine = save->mine_floor;
        bool was_rock = mine.GetCellType(hit.column, hit.row) == MINE_CELL_ROCK;
        item_code = mine.BreakRock(hit.column, hit.row, *save);
        if (GetCurrentMapId() == location.GetMap()) {
            GameSceneWorldMap * map = data.map.value;
            u32 type = mine.GetCellType(hit.column, hit.row);
            u16 const * tilemap = mine.GetCellTilemap(hit.column, hit.row);
            RefreshMineCellTiles(map, hit.tile_x, hit.tile_y, type, tilemap);
            if (was_rock)
                SpawnWorldSpriteEffect(data.sprite_effects.Get(),
                    hit.tile_x * 8 + 8, hit.tile_y * 8 + 16, WORLD_SPRITE_EFFECT_BREAK_MINE_ROCK);
        }
        return was_rock;
    }
    return false;
}

bool GameSceneWorld::UseHammerAcrossMap(u32 map_id, u32 level)
{
    bool hit = false;
    if (map_id == MAP_FARM) {
        u32 row = 0;
        u8 const & power = gHammerPowerByChargeLevel[level];
        for (; row < Farm::FIELD_HEIGHT; ++row) {
            for (u32 column = 0; column < Farm::FIELD_WIDTH; ++column) {
                u32 effect = save->farm.field.PlotAt(column, row).HitWithHammer(power);
                hit |= effect != FIELD_HAMMER_NO_EFFECT;
            }
        }
    } else {
        i32 season = GetCalendarEffectiveSeason(save->clock.calendar);
        FieldItemState & items = save->field_items;
        for (u32 index = FIELD_ITEM_RECORD_SHARED_BEGIN; index < FIELD_ITEM_RECORD_SHARED_END; ++index) {
            if (items.IsAvailable(index, season)) {
                FieldItemInstance item = items.GetRecord(index);
                if (item.map == map_id) {
                    GameSceneFieldItemToolResult result;
                    ApplyToolHitToFieldItem(save->farm, save->field_items, index, season,
                        gHammerPowerByChargeLevel[level], true, result);
                    hit |= !result.rejected;
                }
            }
        }
    }
    if (hit) {
        GameSceneScriptRequest request;
        QueueScript(
            request.Assign(EventScript_1057_SystemEvent_PlayerAnimationAndScreenFlash_Entry02, 0),
            SCRIPT_PRIORITY_HIGH);
    }
    return hit;
}

EC u32 ApplyAxeToFarmPlot(GameSceneWorld & world, i32 column, i32 row, i32 power)
{
    FieldPlot & plot = world.save->farm.field.PlotAt(column, row);
    u32 result = plot.HitWithAxe(power);
    if (world.GetCurrentMapId() == MAP_FARM) {
        GameSceneWorldMap * map = world.data.map.value;
        FieldPlotRenderData const * render_data =
            world.save->farm.field.PlotRenderDataAt(column, row);
        RefreshFieldPlotTiles(map, column * FARM_TILES_PER_PLOT + FARM_FIRST_TILE_COLUMN,
            row * FARM_TILES_PER_PLOT + FARM_FIRST_TILE_ROW, &plot, render_data);
    }
    return result;
}

EC bool HitFarmPlotWithAxe(GameSceneWorld & world, i32 column, i32 row, i32 power)
{
    FieldPlot const & plot = world.save->farm.field.PlotAt(column, row);
    i32 left = column;
    i32 top = row;
    i32 result;
    if (plot.HasLargeObstacle()) {
        GetLargeObstacleOrigin(plot, left, top);
        result = ApplyAxeToFarmPlot(world, left, top, power);
        ApplyAxeToFarmPlot(world, left + 1, top, power);
        ApplyAxeToFarmPlot(world, left, top + 1, power);
        ApplyAxeToFarmPlot(world, left + 1, top + 1, power);
    } else {
        result = ApplyAxeToFarmPlot(world, left, top, power);
    }
    if (world.GetCurrentMapId() == MAP_FARM) {
        switch (result) {
        case FIELD_AXE_CUT_BRANCH:
            world.save->farm.AddStoredLumber(1);
            SpawnWorldSpriteEffect(world.data.sprite_effects.Get(),
                left * FARM_PLOT_PIXELS + FARM_FIRST_PLOT_CENTER_X,
                top * FARM_PLOT_PIXELS + FARM_FIELD_TOP + 11,
                WORLD_SPRITE_EFFECT_BREAK_BRANCH);
            break;
        case FIELD_AXE_CUT_STUMP:
            world.save->farm.AddStoredLumber(6);
            SpawnWorldSpriteEffect(world.data.sprite_effects.Get(),
                left * FARM_PLOT_PIXELS + FARM_FIELD_LEFT + FARM_PLOT_PIXELS,
                top * FARM_PLOT_PIXELS + FARM_FIELD_TOP + 2 * FARM_PLOT_PIXELS,
                WORLD_SPRITE_EFFECT_BREAK_STUMP);
            break;
        case FIELD_AXE_NO_EFFECT:
        default:
            break;
        }
    }
    return false;
}


bool GameSceneWorld::UseAxeAtLocation(Location const & location, u32 level)
{
    GameSceneFarmPlotLocation hit;
    if (TryGetFarmPlotAtLocation(*this, location, hit)) {
        bool accepted = HitFarmPlotWithAxe(*this, hit.column, hit.row, gAxePowerByChargeLevel[level]);
        return accepted;
    }

    GameSceneFieldItemToolResult result;
    ApplyFieldItemToolAtLocation(*this, location, gAxePowerByChargeLevel[level], false, result);
    if (result.removed) {
        switch (result.kind) {
        default:
            return false;
        case GameSceneFieldItemToolResult::KIND_STUMP:
            SpawnWorldSpriteEffect(data.sprite_effects.Get(), result.x + 16, result.y + 32, WORLD_SPRITE_EFFECT_BREAK_STUMP);
            break;
        case GameSceneFieldItemToolResult::KIND_BRANCHES:
            SpawnWorldSpriteEffect(data.sprite_effects.Get(), result.x + 8, result.y + 11, WORLD_SPRITE_EFFECT_BREAK_BRANCH);
            break;
        }
    }
    return !result.rejected;
}

bool GameSceneWorld::UseAxeAcrossMap(u32 map_id, u32 level)
{
    bool hit = false;
    if (map_id == MAP_FARM) {
        u32 row = 0;
        GameStateSaveImage * const & saveData = save;
        u8 const & power = gAxePowerByChargeLevel[level];
        for (; row < Farm::FIELD_HEIGHT; ++row) {
            for (u32 column = 0; column < Farm::FIELD_WIDTH; ++column) {
                u32 effect = saveData->farm.field.PlotAt(column, row).HitWithAxe(power);
                if (effect == FIELD_AXE_CUT_BRANCH || effect == FIELD_AXE_CUT_STUMP)
                    saveData->farm.AddStoredLumber(1);
                hit |= effect != FIELD_AXE_NO_EFFECT;
            }
        }
    } else {
        i32 season = GetCalendarEffectiveSeason(save->clock.calendar);
        FieldItemState & items = save->field_items;
        for (u32 index = FIELD_ITEM_RECORD_SHARED_BEGIN; index < FIELD_ITEM_RECORD_SHARED_END; ++index) {
            if (items.IsAvailable(index, season)) {
                FieldItemInstance item = items.GetRecord(index);
                if (item.map == map_id) {
                    GameSceneFieldItemToolResult result;
                    ApplyToolHitToFieldItem(save->farm, save->field_items, index, season,
                        gAxePowerByChargeLevel[level], false, result);
                    hit |= !result.rejected;
                }
            }
        }
    }
    if (hit) {
        GameSceneScriptRequest request;
        QueueScript(
            request.Assign(EventScript_1043_SystemEvent_PlayerAnimationAndScreenFlash_Entry01, 0),
            SCRIPT_PRIORITY_HIGH);
    }
    return hit;
}

extern "C" bool ApplyFieldItemToolAtLocation(GameSceneWorld & world, Location const & location,
    i32 power, bool hammer, GameSceneFieldItemToolResult & result)
{
    FieldItemState & items = world.save->field_items;
    i32 season = GetCalendarEffectiveSeason(world.save->clock.calendar);
    Box area(location.GetX(), location.GetY(), 1, 1);
    i32 index = items.Find(location.GetMap(), area, season);
    if (index != -1) {
        FieldItemInstance record = items.GetRecord(index);
        FieldItemInstance * record_data = &record;
        GameStateSaveImage * current = world.save;
        ApplyToolHitToFieldItem(current->farm, current->field_items, index, season, power, hammer, result);

        if (result.removed) {
            u32 requested_map = location.GetMap();
            GameSceneWorld * current_world = &world;
            GameSceneWorldMap * current_map = current_world->data.map.value;
            u32 actual_map = current_map->map;
            GameSceneWorldMap * map = current_map;
            if (requested_map == actual_map) {
                i32 width, height;
                switch (result.kind) {
                case GameSceneFieldItemToolResult::KIND_BRANCHES:
                    width = 2;
                    height = 2;
                    break;
                case GameSceneFieldItemToolResult::KIND_STUMP:
                    width = 4;
                    height = 4;
                    break;
                case GameSceneFieldItemToolResult::KIND_LARGE_STONE:
                    width = 4;
                    height = 4;
                    break;
                case GameSceneFieldItemToolResult::KIND_HUGE_STONE:
                    width = 6;
                    height = 4;
                    break;
                default:
                    goto failure;
                }
                Vec2 tile(record_data->x / 8, record_data->y / 8);
                ClearWorldMapTileRectangle(map, 1, tile, width, height);
            }
        }
        return true;
    }
failure:
    return false;
}


bool GameSceneWorld::UseSickleAtLocation(Location const & location)
{
    GameSceneFarmPlotLocation hit;
    if (TryGetFarmPlotAtLocation(*this, location, hit)) {
        i32 result = hit.plot->CutWithSickle();
        switch (result) {
        case FIELD_SICKLE_HARVEST_FODDER:
            save->farm.barn.AddStoredBushels(1);
        case FIELD_SICKLE_CLEAR_VEGETATION:
            if (GetCurrentMapId() == MAP_FARM)
                SpawnWorldSpriteEffect(data.sprite_effects.Get(), hit.tile_x * 8 + 8, hit.tile_y * 8 + 16, WORLD_SPRITE_EFFECT_CUT_VEGETATION);
            if (GetCurrentMapId() == location.GetMap()) {
                Farm & farm = save->farm;
                i32 column = hit.column;
                i32 row = hit.row;
                u32 tile_x = hit.tile_x;
                u32 tile_y = hit.tile_y;
                for (i32 offset = -1; offset <= 1; ++offset) {
                    if (FieldPlot const * plot = farm.field.TryPlotAt(column, row + offset)) {
                        GameSceneWorldMap * map = data.map.value;
                        FieldPlotRenderData const * render_data = farm.field.PlotRenderDataAt(column, row + offset);
                        RefreshFieldPlotTiles(map, tile_x, tile_y + offset * 2, plot, render_data);
                    }
                }
            }
            break;
        case FIELD_SICKLE_NO_EFFECT:
        default:
            break;
        }
        return result != FIELD_SICKLE_NO_EFFECT;
    }
    return false;
}



u32 GameSceneWorld::WaterFarmSoil(Location const & location)
{
    GameSceneWorld & world = *this;
    GameSceneFarmPlotLocation hit;
    if (TryGetFarmPlotAtLocation(world, location, hit)) {
        u32 result = hit.plot->WaterSoil();
        if (world.GetCurrentMapId() == location.GetMap()) {
            GameSceneWorldMap * map = world.data.map.value;
            FieldPlotRenderData const * render_data =
                world.save->farm.field.PlotRenderDataAt(hit.column, hit.row);
            RefreshFieldPlotTiles(map, hit.tile_x, hit.tile_y, hit.plot, render_data);
        }
        if (result == 1)
            return 1;
    }
    return 0;
}

void GameSceneWorld::SowSeedsAt(Location const & location, i32 crop)
{
    GameSceneWorld & world = *this;
    GameSceneFarmPlotLocation hit;
    if (TryGetFarmPlotAtLocation(world, location, hit)) {
        hit.plot->PlantSeeds(crop);
        if (world.GetCurrentMapId() == location.GetMap()) {
            GameSceneWorldMap * map = world.data.map.value;
            FieldPlotRenderData const * render_data =
                world.save->farm.field.PlotRenderDataAt(hit.column, hit.row);
            RefreshFieldPlotTiles(map, hit.tile_x, hit.tile_y, hit.plot, render_data);
        }
    }
}

void GameSceneWorld::PickUpItemAtLocation(Location const & location, RucksackItem & output)
{
    GameSceneWorld & world = *this;
    GameSceneFarmPlotLocation hit;
    if (TryGetFarmPlotAtLocation(world, location, hit)) {
        output = hit.plot->PickUpContents();
        if (world.GetCurrentMapId() == location.GetMap()) {
            GameSceneWorldMap * map = world.data.map.value;
            FieldPlotRenderData const * render_data =
                world.save->farm.field.PlotRenderDataAt(hit.column, hit.row);
            RefreshFieldPlotTiles(map, hit.tile_x, hit.tile_y, hit.plot, render_data);
        }
    } else {
        output = PickUpFieldItemAtLocation(world, location);
    }
}

EC RucksackItem PickUpFieldItemAtLocation(GameSceneWorld & world, Location const & location)
{
    FieldItemState & items = world.save->field_items;
    i32 season = GetCalendarEffectiveSeason(world.save->clock.calendar);
    Box area(location.GetX(), location.GetY(), 1, 1);
    i32 index = items.Find(location.GetMap(), area, season);
    RucksackItem item;
    if (index != -1) {
        item = items.PickUp(location.GetMap(), area, season);
        if (!item.IsEmpty() && location.GetMap() == world.data.map.value->map) {
            FieldItemInstance record = items.GetRecord(index);
            GameSceneWorldMap * map = world.data.map.value;
            Vec2 position(record.x / 8, record.y / 8);
            ClearWorldMapTileRectangle(map, 1, position, 2, 2);
        }
    }
    return item;
}

void GameSceneWorld::PlaceFarmPlotArticle(Location const & location, Article const & article)
{
    GameSceneWorld & world = *this;
    GameSceneFarmPlotLocation hit;
    if (TryGetFarmPlotAtLocation(world, location, hit)) {
        hit.plot->PlaceArticle(article);
        if (world.GetCurrentMapId() == location.GetMap()) {
            GameSceneWorldMap * map = world.data.map.value;
            FieldPlotRenderData const * render_data =
                world.save->farm.field.PlotRenderDataAt(hit.column, hit.row);
            RefreshFieldPlotTiles(map, hit.tile_x, hit.tile_y, hit.plot, render_data);
        }
    }
}

FarmPlotArticlePlacement GameSceneWorld::CheckFarmPlotArticlePlacement(Location const & location, Article const & article)
{
    GameSceneWorld & world = *this;
    GameSceneFarmPlotLocation hit;
    if (TryGetFarmPlotAtLocation(world, location, hit)) {
        if (hit.plot->CanPlaceArticle(article))
            return FARM_PLOT_ARTICLE_CAN_PLACE;
        return FARM_PLOT_ARTICLE_BLOCKED;
    }
    return FARM_PLOT_ARTICLE_OUTSIDE_PLOT;
}

void GameSceneWorld::SuspendUpdates()
{
    GameSceneWorld & world = *this;
    world.updates_suspended = 1;
    if (world.save->scripted_npc_control) {
        // The original control path still notifies every actor here.
        AEntity ** it = world.data.entities;
        AEntity ** end = world.data.entities + ARRAY_COUNT(world.data.entities);
        for (; it != end; ++it) {
            if (*it != nullptr)
                (*it)->SuspendNormalUpdates();
        }
    } else {
        AEntity ** it = world.data.entities;
        AEntity ** end = world.data.entities + ARRAY_COUNT(world.data.entities);
        for (; it != end; ++it) {
            if (*it != nullptr)
                (*it)->SuspendNormalUpdates();
        }
    }
}

void GameSceneWorld::ResumeUpdates()
{
    GameSceneWorld & world = *this;
    world.updates_suspended = 0;
    if (world.save->scripted_npc_control) {
        world.data.entities[0]->ResumeNormalUpdates();
    } else {
        AEntity ** it = world.data.entities;
        AEntity ** end = world.data.entities + ARRAY_COUNT(world.data.entities);
        for (; it != end; ++it) {
            if (*it != nullptr)
                (*it)->ResumeNormalUpdates();
        }
    }
}

void GameSceneWorld::QueueScript(GameSceneScriptRequest const & request, i32 priority)
{
    GameSceneWorld & world = *this;
    world.scene->QueueScript(request, priority);
}

u32 GameSceneWorld::GetDefaultAudioSequence()
{
    GameSceneWorld & world = *this;
    GameStateClock const & clock = world.save->clock;
    if (clock.weather_today == WEATHER_RAIN)
        return AUDIO_AMBIENCE_RAIN;
    if (clock.weather_today == WEATHER_TYPHOON || clock.weather_today == WEATHER_SNOWSTORM)
        return AUDIO_AMBIENCE_STORM;

    RecordPlayer * record_player = world.save->farm.farm_house.GetRecordPlayer();
    u32 map = world.GetCurrentMapId();
    if (map >= MAP_SPRING_MINE_FLOOR_0 && map <= MAP_LAKE_MINE_FLOOR_255)
        map = MAP_FARM;
    switch (map) {
    case MAP_MOTHERS_HILL_MIDDLE:
    case MAP_FARM:
    case MAP_FOREST:
    case MAP_MOTHERS_HILL_SUMMIT:
    case MAP_HORSE_STABLE:
    case MAP_CHICKEN_COOP:
    case MAP_MOUNTAIN_COTTAGE:
    case MAP_FARMHOUSE:
    case MAP_BARN:
    case MAP_LAKE_MINE_ENTRANCE:
    {
        u8 hour = clock.calendar.time.clock_hour;
        if (static_cast<u8>(hour - 6) <= 13) {
            if (record_player != nullptr && record_player->HasAlbum())
                return record_player->GetAudioSequenceId();
            switch (static_cast<i32>(GetCalendarEffectiveSeason(clock.calendar))) {
            case SEASON_SPRING:
            default:
                return AUDIO_BGM_SPRING;
            case SEASON_SUMMER:
                return AUDIO_BGM_SUMMER;
            case SEASON_FALL:
                return AUDIO_BGM_AUTUMN;
            case SEASON_WINTER:
                return AUDIO_BGM_WINTER;
            }
        }
        goto night;
    }
    case MAP_MINERAL_BEACH:
    case MAP_ZACK_HOUSE:
    case MAP_BEACH_HOUSE:
    case MAP_KAI_RESTAURANT:
        return AUDIO_AMBIENCE_BEACH;
    }
    {
        u8 hour = clock.calendar.time.clock_hour;
        if (static_cast<u8>(hour - 6) <= 13)
            return AUDIO_BGM_MINERAL_TOWN;
    }
night:
    return AUDIO_AMBIENCE_NIGHT;
}

GameSceneSongPlayerPool & GameSceneWorld::GetSongPlayerPool()
{
    return GetSceneSongPlayerPool(*scene);
}

EC void UpdateWorldBackgroundAudio(GameSceneWorld & world)
{
    GameSceneBgmSettings settings;
    i32 map = world.GetCurrentMapId();
    if ((map >= MAP_SPRING_MINE_FLOOR_0 && map <= MAP_LAKE_MINE_FLOOR_255)
        || map == MAP_LAKE_MINE_ENTRANCE) {
        i32 floor;
        if (map != MAP_LAKE_MINE_ENTRANCE) {
            if (map > MAP_SPRING_MINE_FLOOR_255)
                floor = map - MAP_LAKE_MINE_FLOOR_0;
            else
                floor = map - MAP_SPRING_MINE_FLOOR_0;
        } else {
            floor = 9;
        }
        i32 pitch = settings.pitch;
        settings.pitch = pitch + (-0xA00 - pitch) * (floor + 1) / 0x100;
    }
    i32 fatigue = GetFarmerFatigue(world.save->farmer);
    if (fatigue > 79) {
        settings.modulation_depth = fatigue - 79;
        settings.lfo_speed = 3;
    }
    GameScene * scene = world.scene;
    u32 sequence = world.GetDefaultAudioSequence();
    scene->PlayBGM(AUDIO_START_WEAK, sequence, settings);
}

void GameSceneWorld::SetTelevisionProgram(i32 index)
{
    GameSceneWorld & world = *this;
    GameSceneIndexedSprite * sprite = world.television_sprite.Get();
    if (sprite != nullptr) {
        sprite->SetAnimation(index);
    } else {
        world.television_sprite = new GameSceneIndexedSprite(
            world.GetTelevisionProgramArchive(),
            index, &world, 3, WORLD_PALETTE_DYNAMIC, true);
    }
}

void GameSceneWorld::EndTelevisionProgram()
{
    GameSceneWorld & world = *this;
    world.television_sprite = nullptr;
}

void GameSceneWorld::ProcessDailyShippingPickup()
{
    GameSceneWorld & world = *this;
    i32 value = world.save->farm.shipping_bin.GetValueShipped();
    world.save->CollectShippingRevenue();
    GameSceneScriptRequest request;
    world.QueueScript(
        request.Assign(EventScript_1055_FarmEvent_Zack_DailyShippingPickup, value),
        SCRIPT_PRIORITY_NORMAL);
}

void GameSceneWorld::PrepareToolChestMenuTransition()
{
    GameSceneWorld & world = *this;
    PrepareWorldMapToolChestMenu(world.data.map.value);
}

void GameSceneWorld::RestoreAfterToolChestMenu()
{
    GameSceneWorld & world = *this;
    RestoreWorldMapAfterToolChestMenu(world.data.map.value);
}

void GameSceneWorld::PrepareCookingMenuTransition()
{
    GameSceneWorld & world = *this;
    PrepareWorldMapCookingMenu(world.data.map.value);
}

void GameSceneWorld::RestoreAfterCookingMenu()
{
    GameSceneWorld & world = *this;
    RestoreWorldMapAfterCookingMenu(world.data.map.value);
}

void GameSceneWorld::PrepareRecipeMenuTransition()
{
    GameSceneWorld & world = *this;
    PrepareWorldMapRecipeMenu(world.data.map.value);
}

void GameSceneWorld::RestoreAfterRecipeMenu()
{
    GameSceneWorld & world = *this;
    RestoreWorldMapAfterRecipeMenu(world.data.map.value);
}

void GameSceneWorld::RefreshBarnFeedTrough(i32 index)
{
    GameSceneWorld & world = *this;
    ::RefreshBarnFeedTrough(world.data.map.value, index);
}

void GameSceneWorld::RefreshChickenFeedTrough(i32 index)
{
    GameSceneWorld & world = *this;
    RefreshCoopFeedTrough(world.data.map.value, index);
}

void GameSceneWorld::StartShipmentBoxDepositAnimation()
{
    GameSceneWorld & world = *this;
    StartWorldMapShipmentBoxAnimation(world.data.map.value);
}

i32 GameSceneWorld::RemoveRecordPlayerAlbum()
{
    GameSceneWorld & world = *this;
    RecordPlayer * record_player = world.save->farm.farm_house.GetRecordPlayer();
    ShowWorldMapEmptyRecordPlayer(world.data.map.value);
    ArticleStack album = record_player->RemoveAlbum();
    UpdateWorldBackgroundAudio(world);
    return album.GetArticle().GetId();
}

void GameSceneWorld::OpenDoor(i32 index)
{
    GameSceneWorld & world = *this;
    world.save->map_patch_flags.Set(index);
    RefreshWorldDoorPatch(static_cast<GameSceneSavedMap *>(world.data.map.value), index);
}

void GameSceneWorld::CloseDoor(i32 index)
{
    GameSceneWorld & world = *this;
    world.save->map_patch_flags.Clear(index);
    RefreshWorldDoorPatch(static_cast<GameSceneSavedMap *>(world.data.map.value), index);
}

void GameSceneWorld::RefreshChickenCoopIncubator(i32 incubator)
{
    GameSceneWorld & world = *this;
    RefreshWorldMapCoopIncubator(world.data.map.value, incubator);
}

void GameSceneWorld::RedrawRucksackShelfAfterPurchase()
{
    GameSceneWorld & world = *this;
    ClearSupermarketRucksackDisplay(world.data.map.value);
}

void GameSceneWorld::RedrawBlueFeatherShelfAfterPurchase()
{
    GameSceneWorld & world = *this;
    ClearSupermarketBlueFeatherDisplay(world.data.map.value);
}

void GameSceneWorld::RefreshFarmhouseStocking()
{
    GameSceneWorld & world = *this;
    QueueFarmhouseStockingTileRefresh(static_cast<GameSceneSavedMap *>(world.data.map.value));
}

i32 GameSceneWorld::SwapRecordPlayerAlbum(i32 article_id)
{
    GameSceneWorld & world = *this;
    RecordPlayer * record_player = world.save->farm.farm_house.GetRecordPlayer();
    ShowWorldMapRecordPlayerWithAlbum(world.data.map.value);
    ArticleStack album = record_player->SetAlbum(Article(article_id));
    UpdateWorldBackgroundAudio(world);
    return album.GetArticle().GetId();
}

static inline FieldPlot const * GetGrazingPlot(Field<Farm::FIELD_WIDTH, Farm::FIELD_HEIGHT> const & field,
    i32 column, i32 row, i32 index)
{
    return field.Contains(column, row) ? &field.plots[index] : nullptr;
}

static inline FieldPlot const * GetGrazingNeighbor(Field<Farm::FIELD_WIDTH, Farm::FIELD_HEIGHT> const & field,
    i32 column, i32 other_row, i32 width)
{
    // Keep the neighbor row separate from the redraw cursor until the bounds check.
    i32 row = other_row;
    return field.Contains(column, row) ? &field.plots[row * width + column] : nullptr;
}

static inline FieldPlotRenderData const * GetGrazingOverlay(Field<Farm::FIELD_WIDTH, Farm::FIELD_HEIGHT> const & field,
    i32 column, i32 row, i32 index, i32 width)
{
    FieldPlot const & center = field.plots[index];
    FieldPlot const * below = GetGrazingNeighbor(field, column, row + 1, width);
    --row;
    FieldPlot const * above = GetGrazingNeighbor(field, column, row, width);
    return center.GetOverlayTiles(below, above);
}

bool GameSceneWorld::GrazeNearestMatureGrass(Vec2 const & position)
{
    i32 best_distance = 0;
    i32 best_column = 0;
    i32 best_row = 0;

    // Reserve the redraw locals before the scan to keep the original spill order.
    u32 tile_x;
    GameSceneWorldMap * map;
    i32 remaining;

    bool found = false;
    u32 row = 0;
    FieldPlot const * plots = save->farm.field.plots;

    do {
        u32 column = 0;
        u32 next_row = row + 1;
        i32 x = FARM_FIRST_PLOT_CENTER_X;
        // Add the row stride first to preserve the Thumb operand order.
        FieldPlot const * plot = reinterpret_cast<FieldPlot const *>(
            row * sizeof(FieldPlot[Farm::FIELD_WIDTH]) + reinterpret_cast<uptr>(plots));
        i32 y = row * FARM_PLOT_PIXELS + FARM_FIRST_PLOT_CENTER_Y;
        do {
            if (plot->GetContentsType() == FIELD_PLOT_PASTURE_GRASS
                && plot->GetContentsStage() == FIELD_STAGE_MATURE) {
                i32 const dx = x - position.x;
                i32 const dy = y - position.y;
                i32 const distance = static_cast<i32>(static_cast<u32>(dx) * dx + static_cast<u32>(dy) * dy);
                // The comparison and the saved distance use separate registers.
                i32 const candidate = distance;
                if (!found || distance < best_distance) {
                    found = true;
                    best_column = column;
                    // Preserve the scan row across the inner loop.
                    do {
                        best_row = row;
                    } while (0);
                    best_distance = candidate;
                }
            }
            x += FARM_PLOT_PIXELS;
            ++plot;
            ++column;
        } while (column < Farm::FIELD_WIDTH);
        row = next_row;
    } while (row < Farm::FIELD_HEIGHT);

    if (found) {
        FieldPlot * field = save->farm.field.plots;
        i32 const selected = best_column + Farm::FIELD_WIDTH * best_row;
        field[selected].CutWithSickle();

        if (GetCurrentMapId() == MAP_FARM) {
            i32 width = Farm::FIELD_WIDTH;
            tile_x = best_column * FARM_TILES_PER_PLOT + FARM_FIRST_TILE_COLUMN;
            u32 first_tile_y = best_row * FARM_TILES_PER_PLOT + (FARM_FIRST_TILE_ROW - FARM_TILES_PER_PLOT);
            map = data.map.value;
            u32 tile_y = first_tile_y;

            // Redraw the row above the cut grass, the plot itself and the row below.
            i32 index = selected - Farm::FIELD_WIDTH;
            i32 redraw_row = best_row - 1;
            remaining = 2;
            do {
                FieldPlot const * plot = GetGrazingPlot(save->farm.field, best_column,
                    redraw_row, index);
                if (plot != nullptr) {
                    RefreshFieldPlotTiles(map, tile_x, tile_y, plot,
                        GetGrazingOverlay(save->farm.field, best_column, redraw_row, index, width));
                }
                tile_y += FARM_TILES_PER_PLOT;
                index += Farm::FIELD_WIDTH;
                // Keep the row advance independent of the neighbor calculation.
                i32 step;
                do {
                    step = 1;
                } while (0);
                redraw_row += step;
            } while (--remaining >= 0);
        }
        return true;
    }
    return false;
}

extern "C" void ClearWeedsUnderFarmEntities(GameSceneWorld & world);

static inline MapTerrainView * InitializeRecoveryTerrain(void * out, GameSceneWorld * world)
{
    MapData const * descriptor = GetMapData(world->data.map.value->map_data_id);
    u16 width = descriptor->width;
    u16 height = descriptor->height;
    GameSceneWorldMap * map = world->data.map.value;
    // The original refreshes the map lookup before borrowing its tile attributes.
    GetMapData(map->map_data_id);
    u8 const * indices = nullptr;
    FieldRenderTileAttributes const * attributes = map->tile_attributes;
    return new (InPlace, out) MapTerrainView(attributes, indices, width, height);
}

static inline void SetRecoveredActorLocation(AActorEntity * actor, void * storage,
    Location const & destination, u8 facing)
{
    ActorLocation * position = new (InPlace, storage) ActorLocation;
    // Keep the facing value in a word across the six-byte base assignment.
    u32 const direction = facing;
    Location & location = *position;
    location = destination;
    position->facing = direction;
    actor->SetLocation(*position);
}

static inline Location & PackRecoveryLocation(void * storage, u32 map, u32 x, u32 y)
{
    return *new (InPlace, storage) Location(map, x, y);
}

void GameSceneWorld::RecoverWorldEntitiesForNewDay()
{
    // Terrain checks finish before the actor and its source location reuse this storage.
    u8 recovery_storage[sizeof(MapTerrainView) + sizeof(Location)] ALIGN(4);
    ClearWeedsUnderFarmEntities(*this);
    bool map_changed = false;
    for (i32 slot = 0; slot < static_cast<i32>(ARRAY_COUNT(data.entities)); slot++)
    {
        // Keep the relocation slot across the virtual entity lookup.
        i32 slot_id = slot;
        AEntity * entity = GetEntity(slot);
        if (!entity)
            continue;
        bool needs_recovery = false;
        switch (slot)
        {
            case ENTITY_BALL:
                // Storms remove the ball without consulting the terrain.
                if (save->clock.weather_today - WEATHER_TYPHOON <= WEATHER_SNOWSTORM - WEATHER_TYPHOON)
                    goto RepositionEntity;
                // Fall through to the same terrain test as the animals.
            case ENTITY_FARM_DOG:
            case ENTITY_FARM_HORSE:
            case ENTITY_ANIMAL_CHICKEN_SLOT_1:
            case ENTITY_ANIMAL_CHICKEN_SLOT_2:
            case ENTITY_ANIMAL_CHICKEN_SLOT_3:
            case ENTITY_ANIMAL_CHICKEN_SLOT_4:
            case ENTITY_ANIMAL_CHICKEN_SLOT_5:
            case ENTITY_ANIMAL_CHICKEN_SLOT_6:
            case ENTITY_ANIMAL_CHICKEN_SLOT_7:
            case ENTITY_ANIMAL_CHICKEN_SLOT_8:
            case ENTITY_BARN_ANIMAL_SLOT_1:
            case ENTITY_BARN_ANIMAL_SLOT_2:
            case ENTITY_BARN_ANIMAL_SLOT_3:
            case ENTITY_BARN_ANIMAL_SLOT_4:
            case ENTITY_BARN_ANIMAL_SLOT_5:
            case ENTITY_BARN_ANIMAL_SLOT_6:
            case ENTITY_BARN_ANIMAL_SLOT_7:
            case ENTITY_BARN_ANIMAL_SLOT_8:
            case ENTITY_BARN_ANIMAL_SLOT_9:
            case ENTITY_BARN_ANIMAL_SLOT_10:
            case ENTITY_BARN_ANIMAL_SLOT_11:
            case ENTITY_BARN_ANIMAL_SLOT_12:
            case ENTITY_BARN_ANIMAL_SLOT_13:
            case ENTITY_BARN_ANIMAL_SLOT_14:
            case ENTITY_BARN_ANIMAL_SLOT_15:
            case ENTITY_BARN_ANIMAL_SLOT_16:
            case ENTITY_BASKET:
            case ENTITY_COOP_EGG_SLOT_1:
            case ENTITY_COOP_EGG_SLOT_2:
            case ENTITY_COOP_EGG_SLOT_3:
            case ENTITY_COOP_EGG_SLOT_4:
            case ENTITY_COOP_EGG_SLOT_5:
            case ENTITY_COOP_EGG_SLOT_6:
            case ENTITY_COOP_EGG_SLOT_7:
            case ENTITY_COOP_EGG_SLOT_8:
            {
                u32 entity_map = entity->location_map;
                if (entity_map == MAP_NONE)
                    goto RepositionEntity;
                GameSceneWorldMap * current_map = data.map.value;
                if (entity_map == current_map->map)
                {
                    MapTerrainView const * terrain = InitializeRecoveryTerrain(recovery_storage, this);
                    Box const box = entity->GetBox();
                    if (IsMapTerrainBoxBlocked(*terrain, box))
                        needs_recovery = true;
                }
                else if (entity_map == MAP_FARM)
                {
                    MapTerrainView const * terrain = new (InPlace, recovery_storage)
                        MapTerrainView(farm_tile_attributes, 128, 88);
                    Box const box = entity->GetBox();
                    if (IsMapTerrainBoxBlocked(*terrain, box))
                        needs_recovery = true;
                }
                else
                {
                    // Temporarily open the entity map so its terrain can be tested.
                    Location * origin = new (InPlace, recovery_storage) Location(entity_map, 0, 0);
                    current_map->SetLocation(*origin, 3, 0, 30);
                    map_changed = true;
                    MapTerrainView const * terrain = InitializeRecoveryTerrain(recovery_storage, this);
                    Box const box = entity->GetBox();
                    if (IsMapTerrainBoxBlocked(*terrain, box))
                        needs_recovery = true;
                }
                break;
            }
        }
        if (!needs_recovery)
            continue;
        // Missing map assignments and blocked terrain share the relocation cases.
    RepositionEntity:
        switch (slot_id)
        {
            case ENTITY_FARM_DOG:
                if (entity)
                {
                    // Only the dog uses the slot immediately after the full terrain view.
                    Location const & destination = PackRecoveryLocation(recovery_storage + sizeof(MapTerrainView),
                        MAP_FARM, 382, 82);
                    SetRecoveredActorLocation(static_cast<AActorEntity *>(entity), recovery_storage, destination, 0);
                }
                break;
            case ENTITY_FARM_HORSE:
                if (entity)
                {
                    Location const & destination = PackRecoveryLocation(recovery_storage + sizeof(ActorLocation),
                        MAP_FARM, 752, 132);
                    SetRecoveredActorLocation(static_cast<AActorEntity *>(entity), recovery_storage, destination, 0);
                }
                break;
            case ENTITY_ANIMAL_CHICKEN_SLOT_1:
            case ENTITY_ANIMAL_CHICKEN_SLOT_2:
            case ENTITY_ANIMAL_CHICKEN_SLOT_3:
            case ENTITY_ANIMAL_CHICKEN_SLOT_4:
            case ENTITY_ANIMAL_CHICKEN_SLOT_5:
            case ENTITY_ANIMAL_CHICKEN_SLOT_6:
            case ENTITY_ANIMAL_CHICKEN_SLOT_7:
            case ENTITY_ANIMAL_CHICKEN_SLOT_8:
                if (entity)
                {
                    if (entity->location_map == MAP_CHICKEN_COOP ||
                        entity->location_map == MAP_NONE)
                    {
                        i32 stall_index = slot_id - ENTITY_ANIMAL_CHICKEN_SLOT_1;
                        Vec2 stall_location;
                        stall_location = save->farm.coop.GetStallPosition(stall_index);
                        Location const & destination = PackRecoveryLocation(recovery_storage + sizeof(ActorLocation),
                            MAP_CHICKEN_COOP, stall_location.x, stall_location.y);
                        SetRecoveredActorLocation(static_cast<AActorEntity *>(entity), recovery_storage, destination, 1);
                    }
                    else
                    {
                        Location const & destination = PackRecoveryLocation(recovery_storage + sizeof(ActorLocation),
                            MAP_FARM, 143, 524);
                        SetRecoveredActorLocation(static_cast<AActorEntity *>(entity), recovery_storage, destination, 0);
                    }
                }
                break;
            case ENTITY_COOP_EGG_SLOT_1:
            case ENTITY_COOP_EGG_SLOT_2:
            case ENTITY_COOP_EGG_SLOT_3:
            case ENTITY_COOP_EGG_SLOT_4:
            case ENTITY_COOP_EGG_SLOT_5:
            case ENTITY_COOP_EGG_SLOT_6:
            case ENTITY_COOP_EGG_SLOT_7:
            case ENTITY_COOP_EGG_SLOT_8:
                if (entity)
                {
                    RemoveEntity(slot_id);
                    save->farm.coop.RemoveEgg(slot_id - ENTITY_COOP_EGG_SLOT_1);
                }
                break;
            case ENTITY_BARN_ANIMAL_SLOT_1:
            case ENTITY_BARN_ANIMAL_SLOT_2:
            case ENTITY_BARN_ANIMAL_SLOT_3:
            case ENTITY_BARN_ANIMAL_SLOT_4:
            case ENTITY_BARN_ANIMAL_SLOT_5:
            case ENTITY_BARN_ANIMAL_SLOT_6:
            case ENTITY_BARN_ANIMAL_SLOT_7:
            case ENTITY_BARN_ANIMAL_SLOT_8:
            case ENTITY_BARN_ANIMAL_SLOT_9:
            case ENTITY_BARN_ANIMAL_SLOT_10:
            case ENTITY_BARN_ANIMAL_SLOT_11:
            case ENTITY_BARN_ANIMAL_SLOT_12:
            case ENTITY_BARN_ANIMAL_SLOT_13:
            case ENTITY_BARN_ANIMAL_SLOT_14:
            case ENTITY_BARN_ANIMAL_SLOT_15:
            case ENTITY_BARN_ANIMAL_SLOT_16:
                if (entity)
                {
                    if (entity->location_map == MAP_BARN ||
                        entity->location_map == MAP_NONE)
                    {
                        i32 stall_index = slot_id - ENTITY_BARN_ANIMAL_SLOT_1;
                        Vec2 stall_location;
                        stall_location = save->farm.barn.GetStallPosition(stall_index);
                        Location const & destination = PackRecoveryLocation(recovery_storage + sizeof(ActorLocation),
                            MAP_BARN, stall_location.x, stall_location.y);
                        u32 const facing = (static_cast<u32>(stall_index) >> 2) & 1;
                        SetRecoveredActorLocation(static_cast<AActorEntity *>(entity), recovery_storage, destination, facing);
                    }
                    else
                    {
                        Location const & destination = PackRecoveryLocation(recovery_storage + sizeof(ActorLocation),
                            MAP_FARM, 504, 132);
                        SetRecoveredActorLocation(static_cast<AActorEntity *>(entity), recovery_storage, destination, 0);
                    }
                }
                break;
            case ENTITY_BASKET:
                entity->SetLocation(MAP_FARM, 224, 168);
                break;
            case ENTITY_BALL:
                RemoveEntity(slot_id);
                save->farmer.ClearDogBallOwnership();
                break;
        }
    }
    if (map_changed)
    {
        // Reuse the terrain slot for the player location during the map change.
        ChangeMap(*new (InPlace, recovery_storage) ActorLocation(save->farmer.GetLocation()), false);
    }
}


EC void RepositionBlockedFarmHouseEntities(GameSceneWorld & world)
{
    FarmHouseEntityPosition const * positions;
    u32 position_count;
    i32 map_data_id = world.data.map.value->map_data_id;
    switch (map_data_id) {
    case MAP_DATA_FARMHOUSE:
        positions = gFarmHouseOriginalRelocationPositions;
        position_count = ARRAY_COUNT(gFarmHouseOriginalRelocationPositions);
        break;
    case MAP_DATA_FARMHOUSE_UPGRADE_1:
        positions = gFarmHouseFirstExtensionRelocationPositions;
        position_count = ARRAY_COUNT(gFarmHouseFirstExtensionRelocationPositions);
        break;
    case MAP_DATA_FARMHOUSE_UPGRADE_2:
        positions = gFarmHouseSecondExtensionRelocationPositions;
        position_count = ARRAY_COUNT(gFarmHouseSecondExtensionRelocationPositions);
        break;
    default:
        return;
    }

    MapData const * descriptor = GetMapData(map_data_id);
    u32 width = descriptor->width;
    u32 height = descriptor->height;
    GameSceneWorldMap * active = world.data.map.value;
    // The active-grid lookup is also performed during normal terrain retrieval.
    GetMapData(active->map_data_id);
    u8 const * indices = nullptr;
    FieldRenderTileAttributes const * attributes = active->tile_attributes;
    MapTerrainView terrain(attributes, indices, width, height);

    for (i32 slot = 0; slot < static_cast<i32>(ARRAY_COUNT(world.data.entities)); ++slot) {
        u32 entity_id = slot;
        AEntity * entity = world.GetEntity(entity_id);
        if (entity == nullptr)
            continue;

        bool blocked = false;
        switch (slot) {
        case ENTITY_FARM_DOG:
        case ENTITY_ANIMAL_CHICKEN_SLOT_1:
        case ENTITY_ANIMAL_CHICKEN_SLOT_2:
        case ENTITY_ANIMAL_CHICKEN_SLOT_3:
        case ENTITY_ANIMAL_CHICKEN_SLOT_4:
        case ENTITY_ANIMAL_CHICKEN_SLOT_5:
        case ENTITY_ANIMAL_CHICKEN_SLOT_6:
        case ENTITY_ANIMAL_CHICKEN_SLOT_7:
        case ENTITY_ANIMAL_CHICKEN_SLOT_8:
        case ENTITY_BASKET:
        case ENTITY_BALL:
        case ENTITY_COOP_EGG_SLOT_1:
        case ENTITY_COOP_EGG_SLOT_2:
        case ENTITY_COOP_EGG_SLOT_3:
        case ENTITY_COOP_EGG_SLOT_4:
        case ENTITY_COOP_EGG_SLOT_5:
        case ENTITY_COOP_EGG_SLOT_6:
        case ENTITY_COOP_EGG_SLOT_7:
        case ENTITY_COOP_EGG_SLOT_8:
            if (entity->GetMap() == MAP_FARMHOUSE) {
                Box bounds = entity->GetBox();
                if (IsMapTerrainBoxBlocked(terrain, bounds))
                    blocked = true;
            }
            break;
        }
        if (!blocked)
            continue;

        // The original jump table checks the entity again in both handlers.
        switch (entity_id) {
        case ENTITY_FARM_DOG:
        case ENTITY_ANIMAL_CHICKEN_SLOT_1:
        case ENTITY_ANIMAL_CHICKEN_SLOT_2:
        case ENTITY_ANIMAL_CHICKEN_SLOT_3:
        case ENTITY_ANIMAL_CHICKEN_SLOT_4:
        case ENTITY_ANIMAL_CHICKEN_SLOT_5:
        case ENTITY_ANIMAL_CHICKEN_SLOT_6:
        case ENTITY_ANIMAL_CHICKEN_SLOT_7:
        case ENTITY_ANIMAL_CHICKEN_SLOT_8:
        case ENTITY_BASKET:
        case ENTITY_BALL:
        default:
            if (entity != nullptr) {
                u32 index = static_cast<u32>(rand()) % position_count;
                FarmHouseEntityPosition const & position = positions[index];
                entity->SetLocation(MAP_FARMHOUSE, position.x, position.y);
            }
            break;
        case ENTITY_COOP_EGG_SLOT_1:
        case ENTITY_COOP_EGG_SLOT_2:
        case ENTITY_COOP_EGG_SLOT_3:
        case ENTITY_COOP_EGG_SLOT_4:
        case ENTITY_COOP_EGG_SLOT_5:
        case ENTITY_COOP_EGG_SLOT_6:
        case ENTITY_COOP_EGG_SLOT_7:
        case ENTITY_COOP_EGG_SLOT_8:
            if (entity != nullptr) {
                world.RemoveEntity(entity_id);
                world.save->farm.coop.RemoveEgg(entity_id - ENTITY_COOP_EGG_SLOT_1);
            }
            break;
        }
    }
}


// Remove weeds from plots covered by farm entities, then refresh the terrain.
extern "C" void ClearWeedsUnderFarmEntities(GameSceneWorld & world)
{
    bool changed = false;
    for (i32 index = 0; index < static_cast<i32>(ARRAY_COUNT(world.data.entities)); ++index) {
        AEntity * entity = world.GetEntity(index);
        if (entity && entity->GetMap() == MAP_FARM) {
            Box const & bounds = entity->GetBox();
            i32 left = std::max(0, ((bounds.x1 >> 3) - FARM_FIRST_TILE_COLUMN) >> FARM_TILES_PER_PLOT_SHIFT);
            i32 right = std::min(Farm::FIELD_WIDTH - 1,
                    (((bounds.x2 - 1) >> 3) - FARM_FIRST_TILE_COLUMN) >> FARM_TILES_PER_PLOT_SHIFT);
            i32 top = std::max(0, ((bounds.y1 >> 3) - FARM_FIRST_TILE_ROW) >> FARM_TILES_PER_PLOT_SHIFT);
            i32 bottom = std::min(Farm::FIELD_HEIGHT - 1,
                    (((bounds.y2 - 1) >> 3) - FARM_FIRST_TILE_ROW) >> FARM_TILES_PER_PLOT_SHIFT);
            for (i32 y = top; y <= bottom; ++y) {
                for (i32 x = left; x <= right; ++x) {
                    FieldPlot & plot = world.save->farm.field.PlotAt(x, y);
                    if (plot.GetContentsType() == FIELD_PLOT_WEED) {
                        plot.PickUpContents();
                        changed = true;
                    }
                }
            }
        }
    }
    if (changed) {
        GameSceneWorldMap * map = world.data.map.value;
        if (map->map == MAP_FARM) {
            map->RefreshAppearance(world.time_of_day_period,
                world.time_palette_blend, 30 - world.time_palette_blend);
        } else {
            FieldRenderTileAttributes * attributes = world.farm_tile_attributes;
            Farm & farm = world.save->farm;
            bool winter = GetCalendarEffectiveSeason(world.save->clock.calendar) == SEASON_WINTER;
            InitializeFarmTerrain(attributes, farm, winter);
        }
    }
}

struct WorldClockEntityList
{
    u32 count;
    AEntity * entities[WORLD_ENTITY_SLOT_COUNT];
};

static inline void AppendClockCatchupEntity(WorldClockEntityList * list, AEntity * entity)
{
    if (list->count < ARRAY_COUNT(list->entities))
    {
        AEntity ** slot = &list->entities[list->count];
        if (slot != nullptr)
            *slot = entity;
        ++list->count;
    }
}

static inline AEntity ** ClockCatchupEntityEnd(WorldClockEntityList * list)
{
    return &list->entities[list->count];
}

static inline bool AdvanceCatchupClockTick(WorldCalendarSource * clock)
{
    // Keep the season and year-boundary date in separate native carry slots.
    GameDate next_season;
    u32 ticks_per_minute = 25;
    {
        u32 elapsed = clock->tick_count + 1;
        if (elapsed < ticks_per_minute)
        {
            clock->tick_count = elapsed;
            return false;
        }
    }

    clock->tick_count = 0;
    u32 updated_field;
    {
        u32 minute = clock->source->time.clock_minute + 1;
        {
            u32 minute_field_mask = 63;
            minute_field_mask &= minute;
            clock->source->time.clock_minute = minute_field_mask;
        }
        updated_field = minute;
    }
    if (static_cast<u8>(updated_field & 63u) > 59)
    {
        clock->source->time.clock_minute = 0;
        {
            u32 hour = clock->source->time.clock_hour + 1;
            clock->source->time.clock_hour = hour;
            updated_field = static_cast<u8>(hour) & 31;
        }
        if (updated_field > 23)
        {
            clock->source->time.clock_hour = 0;
            {
                GameDate * date = &clock->source->date;
                u32 day = date->day + 1;
                if (day == 30)
                {
                    next_season.season = date->season;
                    next_season.season = static_cast<Season>(next_season.season + 1);
                    date->season = next_season.season;
                    day = 0;
                }
                date->day = day;
            }
            GameDate const first_day(SEASON_SPRING, 0);
            GameCalendar * calendar = clock->source;
            if (calendar->date == first_day)
            {
                EncodedGameYear * year = &calendar->year;
                u32 remainder = year->digits.remainder + 1;
                if (remainder > 6)
                {
                    remainder = 0;
                    if ((year->encoded >> 3) <= 28)
                        year->digits.quotient++;
                }
                year->digits.remainder = remainder;
            }
        }
    }

    return true;
}

void GameSceneWorld::AdvanceClockTo(GameTime const & time)
{
    struct
    {
        WorldClockEntityList subminute;
        WorldClockEntityList minute;
    } frame;

    GameTime const & current = save->clock.calendar.time;
    u32 restore_suspension = updates_suspended;
    if (restore_suspension)
        ResumeUpdates();

    AEntity ** begin = data.entities;
    AEntity ** end = data.EntitiesEnd();
    AEntity ** cursor = begin;
    AEntity * minute_entity = nullptr;
    AEntity ** entity_slots = cursor;

    // Keep the packed time live through entity preparation for Thumb register allocation.
    u32 const target_time_bits = *reinterpret_cast<u16 const *>(&time);
    for (; cursor != end; ++cursor)
    {
        AEntity * entity = *cursor;
        if (entity)
        {
            // This zero step preserves the cursor register across the virtual call.
            u32 const adjustment = static_cast<u16>(target_time_bits + (end - cursor)) >> 16;
            entity->ReleaseVisualController();
            cursor += adjustment;
        }
    }

    frame.subminute.count = 0;
    {
        u32 slot_index = 0;
        AEntity ** entities = entity_slots;
        u32 const * slots = gWorldSubminuteTickEntitySlots;
        for (; slot_index <= 9; ++slots, ++slot_index)
        {
            AEntity * const * slot = entities + *slots;
            AEntity * entity = *slot;
            if (entity)
                AppendClockCatchupEntity(&frame.subminute, entity);
        }
    }
    AEntity ** subminute_end = ClockCatchupEntityEnd(&frame.subminute);

    frame.minute.count = 0;
    for (u32 slot_index = 0; slot_index <= 35; ++slot_index)
    {
        AEntity * const * slot = entity_slots + gWorldMinuteTickEntitySlots[slot_index];
        minute_entity = *slot;
        if (minute_entity)
            AppendClockCatchupEntity(&frame.minute, minute_entity);
    }
    AEntity ** minute_end = ClockCatchupEntityEnd(&frame.minute);

    EntityUpdateContext input(nullptr, false);
    for (;;)
    {
        while (!AdvanceCatchupClockTick(&calendar))
        {
            for (cursor = frame.subminute.entities; cursor != subminute_end; ++cursor)
                (*cursor)->Update(input);
        }
        input.minute_advanced = true;
        for (cursor = frame.minute.entities; cursor != minute_end; ++cursor)
            (*cursor)->Update(input);
        if (time.clock_hour == current.clock_hour && time.clock_minute == current.clock_minute)
            break;
        input.minute_advanced = false;
    }

    for (cursor = begin; cursor != end; ++cursor)
    {
        AEntity * entity = *cursor;
        if (entity)
            entity->RefreshVisualController();
    }

    if (restore_suspension)
        SuspendUpdates();
    if (GetMapData(data.map.value->map_data_id)->environment == MAP_ENVIRONMENT_OUTDOOR_RULES)
    {
        UpdateWorldTimeOfDayPalettes(
            *this,
            calendar.source->time.clock_hour,
            calendar.source->time.clock_minute, 0);
    }
    static_cast<PlayerActor *>(data.entities[ENTITY_PLAYER])->ResetToIdle();
    if (scene->IsBackgroundMusicActive() && !save->event_state.HasRegisteredEvents())
        UpdateWorldBackgroundAudio(*this);

    // Keep the first loop comparison on the saved cursor.
    minute_entity = *entity_slots;
}

u32 GameSceneWorld::ShowItemLanding(Location const & location, RucksackItem const & item)
{
    bool on_land = !IsMapTerrainFootprintOnWater(GetMapTerrain(location.map), location.x, location.y);
    i32 script = 0;
    bool litter = true;
    if (!on_land) {
        GetSongPlayerPool().FindAvailable()->Start(AUDIO_SFX_THROWN_ITEM_LANDS);
        switch (static_cast<i32>(GetFishingArea(location))) {
        case FISHING_AREA_SEA:
            if (item.GetKind() == RucksackItem::KIND_FOOD
                && item.GetFood().GetId() == ITEM_FOOD_SMALL_FISH)
                save->MarkSmallFishOfferedAtBeach();
            break;
        case FISHING_AREA_HOT_SPRING:
            if (item.GetKind() == RucksackItem::KIND_FOOD
                && item.GetFood().GetId() >= ITEM_FOOD_REGULAR_QUALITY_EGG
                && item.GetFood().GetId() <= ITEM_FOOD_X_EGG) {
                static_cast<PlayerActor *>(data.entities[ENTITY_PLAYER])->SetHeldItem(
                    RucksackItem(Food(ITEM_FOOD_SPA_BOILED_EGG)), false);
                litter = false;
            }
            break;
        case FISHING_AREA_GODDESS_POND:
            script = EventScript_0580_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices;
            litter = false;
            break;
        case FISHING_AREA_MOUNTAIN_LAKE:
            if (item.GetKind() == RucksackItem::KIND_FOOD
                && item.GetFood().GetId() == ITEM_FOOD_CUCUMBER) {
                script = EventScript_0581_NPCEvent_Kappa_CucumberOfferingAndStarryNightFestival;
                litter = false;
            }
            break;
        }
    }
    if (script) {
        GameSceneScriptRequest request;
        QueueScript(request.Assign(script, 0), SCRIPT_PRIORITY_HIGH);
    }
    if (litter)
        save->npcs.ApplyDroppedItemFriendshipPenalty(location, save->event_state);

    u32 icon;
    if (!item.IsWrapped()) {
        switch (item.GetKind()) {
        default:
        case RucksackItem::KIND_FOOD:
            icon = item.GetFood().GetIconId();
            break;
        case RucksackItem::KIND_ARTICLE:
            Article article = item.GetArticle();
            if (article.GetId() != ITEM_ARTICLE_ALEXANDRITE) {
                icon = article.GetIconId();
            } else {
                i32 map = location.map;
                icon = ICON_ARTICLE_ALEXANDRITE;
                if (map <= MAP_MOTHERS_HILL_SUMMIT)
                    icon = ICON_ALEXANDRITE_OUTSIDE;
            }
            break;
        }
    } else {
        icon = ICON_WRAPPED_GIFT;
    }
    Vec2 position(location.x, location.y);
    return data.item_landing_graphic.Reset(GetObjectIconArchive(), static_cast<u16>(icon),
        this, position, on_land);
}

void RefreshWorldFireplaceSprite(GameSceneWorld & world)
{
    world.fireplace_animation_pending = 0;
    world.fireplace_sprite = nullptr;
    u32 animation = 0;
    switch (static_cast<i32>(world.GetCurrentMapId())) {
    case MAP_FARMHOUSE:
        if (world.save->farm.farm_house.GetUpgradeLevel() != FARMHOUSE_UPGRADE_SECOND_EXTENSION)
            return;
        animation = world.save->farm.farm_house.IsFireplaceLighted() ? 1 : 0;
        break;
    case MAP_MOUNTAIN_COTTAGE:
        animation = world.save->mountain_cottage_fireplace_lit;
        break;
    case MAP_TOWN_COTTAGE:
        animation = world.save->town_cottage_fireplace_lit;
        break;
    case MAP_POULTRY_FARM_HOUSE_1F:
    case MAP_BASIL_HOUSE_2F:
        animation = GetCalendarEffectiveSeason(world.save->clock.calendar) == SEASON_WINTER;
        break;
    default:
        return;
    }
    world.fireplace_sprite = new GameSceneIndexedSprite(world.GetFireplaceSpriteArchive(), animation,
        &world, 2, WORLD_PALETTE_DYNAMIC, false);
}

void RefreshWorldBeachHouseSprite(GameSceneWorld & world)
{
    if (world.GetCurrentMapId() == MAP_BEACH_HOUSE) {
        u32 hour = world.save->clock.calendar.time.clock_hour;
        if (hour <= 3) {
            world.beach_house_sprite = new GameSceneIndexedSprite(&world.data.beach_house_sprite_archive, 3,
                &world, 5, WORLD_PALETTE_DYNAMIC, false);
        } else if (hour <= 8) {
            world.beach_house_sprite = new GameSceneIndexedSprite(&world.data.beach_house_sprite_archive, 0,
                &world, 5, WORLD_PALETTE_DYNAMIC, false);
        } else if (hour <= 15) {
            world.beach_house_sprite = new GameSceneIndexedSprite(&world.data.beach_house_sprite_archive, 1,
                &world, 5, WORLD_PALETTE_DYNAMIC, false);
        } else if (hour <= 18) {
            world.beach_house_sprite = new GameSceneIndexedSprite(&world.data.beach_house_sprite_archive, 2,
                &world, 5, WORLD_PALETTE_DYNAMIC, false);
        } else {
            world.beach_house_sprite = new GameSceneIndexedSprite(&world.data.beach_house_sprite_archive, 3,
                &world, 5, WORLD_PALETTE_DYNAMIC, false);
        }
    } else {
        world.beach_house_sprite = nullptr;
    }
}

static inline IndexedResourceGroupResult ReadWorldVaseResourceGroup(
    IndexedResourceProvider * resource, u32 icon_id)
{
    IndexedResourceHandle handle(resource, icon_id, 0x100);
    return handle.GetGroupData();
}

void RefreshWorldVase(GameSceneWorld & world)
{
    if (world.GetCurrentMapId() == MAP_FARMHOUSE) {
        u32 article_id = world.save->farm.farm_house.GetVaseArticleId();
        if (article_id != ITEM_ARTICLE_NONE) {
            Article article(article_id);
            u16 icon_id = article.GetIconId();
            GameSceneGroupSprite * sprite = world.vase_sprite.Get();
            if (sprite != nullptr) {
                sprite->group = ReadWorldVaseResourceGroup(world.GetObjectIconArchive(), icon_id);
                sprite->upload_pending = 1;
            } else {
                world.vase_sprite = new GameSceneGroupSprite(world.GetObjectIconArchive(), icon_id,
                    &world, 2, WORLD_PALETTE_DYNAMIC);
            }
        }
    } else {
        world.vase_sprite = nullptr;
    }
}

void GameSceneWorld::LightFireplaceAtLocation(i32 map)
{
    switch (map) {
    case MAP_FARMHOUSE:
        if (!save->farm.farm_house.IsFireplaceLighted())
            save->farm.farm_house.LightFireplace();
        break;
    case MAP_MOUNTAIN_COTTAGE:
        save->mountain_cottage_fireplace_lit = true;
        break;
    case MAP_TOWN_COTTAGE:
        save->town_cottage_fireplace_lit = true;
        break;
    default:
        return;
    }
    if (GetCurrentMapId() == map) {
        fireplace_animation_pending = 1;
        fireplace_sprite = new GameSceneIndexedSprite(GetFireplaceSpriteArchive(), 2, this,
            2, WORLD_PALETTE_DYNAMIC, false);
    }
}

void GameSceneWorld::SetVaseArticleId(i32 article)
{
    save->farm.farm_house.SetVaseArticleId(article);
    RefreshWorldVase(*this);
}

EC void RefreshWorldHillSeasonalSprites(GameSceneWorld & world)
{
    world.hill_seasonal_sprites[0] = nullptr;
    world.hill_seasonal_sprites[1] = nullptr;
    if (world.GetCurrentMapId() == MAP_MOTHERS_HILL_MIDDLE) {
        u32 season = GetCalendarEffectiveSeason(world.save->clock.calendar);
        if (season != SEASON_WINTER) {
            world.hill_seasonal_sprites[0] = new GameSceneIndexedSprite(world.data.GetMapSpriteArchive(), 0,
                &world, 3, WORLD_PALETTE_HILL_SEASONAL, false);
            world.hill_seasonal_sprites[1] = new GameSceneIndexedSprite(world.data.GetMapSpriteArchive(), 0,
                &world, 3, WORLD_PALETTE_HILL_SEASONAL, false);
        } else {
            world.hill_seasonal_sprites[0] = new GameSceneIndexedSprite(world.data.GetMapSpriteArchive(), 1,
                &world, 3, WORLD_PALETTE_HILL_SEASONAL, false);
            world.hill_seasonal_sprites[1] = new GameSceneIndexedSprite(world.data.GetMapSpriteArchive(), 1,
                &world, 3, WORLD_PALETTE_HILL_SEASONAL, false);
        }
    }
}

EC void RefreshWorldWinterAndFireplaceSprites(GameSceneWorld & world)
{
    world.winter_and_fireplace_sprites[0] = nullptr;
    world.winter_and_fireplace_sprites[1] = nullptr;
    switch (static_cast<i32>(world.GetCurrentMapId())) {
    case MAP_SOUTH_SIDE_TOWN:
        if (world.save->town_cottage_fireplace_lit) {
            world.winter_and_fireplace_sprites[1] = new GameSceneIndexedSprite(world.data.GetMapSpriteArchive(), 2,
                &world, 2, WORLD_PALETTE_WINTER_AND_FIREPLACE, false);
        }
        if (GetCalendarEffectiveSeason(world.save->clock.calendar) == SEASON_WINTER) {
            world.winter_and_fireplace_sprites[0] = new GameSceneIndexedSprite(world.data.GetMapSpriteArchive(), 2,
                &world, 2, WORLD_PALETTE_WINTER_AND_FIREPLACE, false);
        }
        break;
    case MAP_FOREST:
        if (GetCalendarEffectiveSeason(world.save->clock.calendar) == SEASON_WINTER) {
            world.winter_and_fireplace_sprites[0] = new GameSceneIndexedSprite(world.data.GetMapSpriteArchive(), 2,
                &world, 2, WORLD_PALETTE_WINTER_AND_FIREPLACE, false);
        }
        break;
    case MAP_MOTHERS_HILL_MIDDLE:
        if (world.save->mountain_cottage_fireplace_lit) {
            world.winter_and_fireplace_sprites[0] = new GameSceneIndexedSprite(world.data.GetMapSpriteArchive(), 2,
                &world, 2, WORLD_PALETTE_WINTER_AND_FIREPLACE, false);
        }
        break;
    case MAP_FARM:
        if (world.save->farm.farm_house.IsFireplaceLighted()) {
            world.winter_and_fireplace_sprites[0] = new GameSceneIndexedSprite(world.data.GetMapSpriteArchive(), 2,
                &world, 2, WORLD_PALETTE_WINTER_AND_FIREPLACE, false);
        }
        break;
    }
}

void GameSceneWorld::ShipProduct(Product const & product)
{
    ShippingBin & shipping = save->farm.shipping_bin;
    i32 product_id = product.GetId();
    u32 previous = shipping.IsDisplayEnabled(product_id)
        ? shipping.GetAmountShipped(product_id) : 0;
    shipping.Ship(product);
    u32 count = shipping.GetAmountShipped(product_id);
    if (previous < count) {
        switch (count) {
        case ACHIEVEMENT_MILESTONE_10000: {
            GameSceneScriptRequest request;
            QueueScript(
                request.Assign(EventScript_0837_AchievementEvent_Shipping_10000Items, product_id),
                SCRIPT_PRIORITY_NORMAL);
            break;
        }
        case ACHIEVEMENT_MILESTONE_100000: {
            GameSceneScriptRequest request;
            QueueScript(
                request.Assign(EventScript_0838_AchievementEvent_Shipping_100000Items, product_id),
                SCRIPT_PRIORITY_NORMAL);
            break;
        }
        case ACHIEVEMENT_MILESTONE_1000000: {
            GameSceneScriptRequest request;
            QueueScript(
                request.Assign(EventScript_0839_AchievementEvent_Shipping_1000000Items, product_id),
                SCRIPT_PRIORITY_NORMAL);
            break;
        }
        case ACHIEVEMENT_MILESTONE_10000000: {
            GameSceneScriptRequest request;
            QueueScript(
                request.Assign(EventScript_0840_AchievementEvent_Shipping_10000000Items, product_id),
                SCRIPT_PRIORITY_NORMAL);
            break;
        }
        case ACHIEVEMENT_MILESTONE_100000000: {
            GameSceneScriptRequest request;
            QueueScript(
                request.Assign(EventScript_0841_AchievementEvent_Shipping_100000000Items, product_id),
                SCRIPT_PRIORITY_NORMAL);
            break;
        }
        case ACHIEVEMENT_MILESTONE_1000000000: {
            GameSceneScriptRequest request;
            QueueScript(
                request.Assign(EventScript_0842_AchievementEvent_Shipping_1000000000Items, product_id),
                SCRIPT_PRIORITY_NORMAL);
            break;
        }
        }
    }
    if (save->event_state.achievement_shipped_every_item_kind_state == 0
        && shipping.HasShippedOneOfEachProduct()) {
        GameSceneScriptRequest request;
        QueueScript(
            request.Assign(EventScript_0843_AchievementEvent_Shipping_EveryItemKind, 0),
            SCRIPT_PRIORITY_NORMAL);
    }
}

AEntity * GameSceneWorld::GetInteractionTarget(u32 id)
{
    GameObject * world = this;
    return world->GetEntity(id);
}

AEntity * GameSceneWorld::ForwardEntityLookup(u32 id)
{
    GameObject const * world = this;
    return world->GetEntity(id);
}

void SetWorldWeatherEffect(GameSceneWorld & world, GameSceneWeatherEffect::Kind kind)
{
    IndexedResourceProvider * archive = nullptr;
    switch (kind) {
    case GameSceneWeatherEffect::RAIN:
        archive = &world.data.rain_archive;
        break;
    case GameSceneWeatherEffect::SNOW:
        archive = &world.data.snow_archive;
        break;
    default:
        break;
    }
    if (archive != nullptr) {
        u32 particle_count = 32;
        u32 map = world.data.map.value->map;
        if (map == MAP_FARM) {
            GameSceneWorldData const & data = world.data;
            u32 entities = 0;
            AEntity * const * first = data.entities;
            AEntity * const * last = first + ARRAY_COUNT(data.entities);
            for (; first != last; ++first) {
                AEntity const * entity = *first;
                if (entity != nullptr && entity->GetMap() == map)
                    ++entities;
            }

            // Keep at least ten particles as the farm fills with entities.
            if (entities + 10 > 10) {
                if (entities <= 21)
                    particle_count = 32 - entities;
                else
                    particle_count = 10;
            }
        }
        world.weather_effect = new GameSceneWeatherEffect(&world, archive, kind, particle_count);
    }
}
