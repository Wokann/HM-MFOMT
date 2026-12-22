#include "new.hh"
#include "prelude.h"
#include "thumb_register_scope.h"
#include "game_world.hh"
#include "time_of_day.hh"
#include "calendar.hh"
#include <new>
#include <iterator>
#include "game_state.hh"
#include "field_item_data.hh"
#include "constants/animations.h"
#include "constants/calendar.h"
#include "constants/entities.h"
#include "constants/field.h"
#include "constants/maps.h"
#include "constants/songs.h"
#include "constants/weather.h"
#include "mfomt_scripts.h"
#include "game_scene_script_queue.hh"
#include "game_scene.hh"
#include "game_scene_controller.hh"
#include "game_scene_state.hh"
#include "world_sprite_effects.hh"
#include "entity_auxiliary_sprites.hh"
#include "farm_terrain.hh"
#include "fishing_area.hh"
#include "npc_collection.hh"
#include "map_data.hh"
#include "world_runtime.hh"
#include "scene_sprite.hh"
#include "player_actor.hh"

enum LargeObstacleQuadrant {
    OBSTACLE_TOP_LEFT,
    OBSTACLE_TOP_RIGHT,
    OBSTACLE_BOTTOM_LEFT,
    OBSTACLE_BOTTOM_RIGHT,
};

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
    i32 minimum = 0;
    i32 remaining;
    if (hammer) {
        switch (record.kind) {
        case FIELD_ITEM_LARGE_STONE: minimum = 2; break;
        case FIELD_ITEM_HUGE_STONE: minimum = 7; break;
        default: goto failure;
        }
    } else {
        switch (record.kind) {
        case FIELD_ITEM_BRANCHES: break;
        case FIELD_ITEM_STUMP: minimum = 1; break;
        default: goto failure;
        }
    }

    // A valid target is accepted even if this hit does not remove it.
    result.rejected = false;
    remaining = power - minimum;
    if (remaining <= 0)
        goto failure;
    if (record.kind != FIELD_ITEM_BRANCHES)
        items.DecreaseResourceValue(index, remaining);
    if (record.kind != FIELD_ITEM_BRANCHES && items.GetResourceValue(index) != 0)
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

extern "C" GameSceneWorld * ConstructGameSceneWorld(GameSceneWorld *, GameStateSaveImage *, GameScene *,
    GameSceneWorldMapOwner *, bool) asm("__14GameSceneWorldP18GameStateSaveImageP9GameSceneG22GameSceneWorldMapOwnerb");

// The constructor receives the map owner indirectly and releases it on return.
// Construct members in place so the weather slot is available before the winter sprites.
GameSceneWorld * ConstructGameSceneWorld(GameSceneWorld * world, GameStateSaveImage * save,
    GameScene * scene, GameSceneWorldMapOwner * map, bool update_audio)
{
    // The base and derived constructors install their vtables in the same word.
    void const ** table = reinterpret_cast<void const **>(world);
    *table = __vt_10GameObject;
    *table = __vt_14GameSceneWorld;
    new (InPlace, &world->data) GameSceneWorldData(*map);
    world->save = save;
    world->updates_suspended = 0;

    new (InPlace, &world->calendar) WorldCalendarSource(world->save->clock.calendar);
    // Take the destination before the call so agbcp keeps it through both time lookups.
    i32 * period = &world->time_of_day_period;
    *period = GetWorldTimeOfDayPeriod(*world, world->calendar.Value().time.clock_hour);
    world->time_palette_blend = GetTimeOfDayTransitionValue(world->calendar.Value().time.clock_hour,
        world->calendar.Value().time.clock_minute, GetCalendarEffectiveSeason(world->save->clock.calendar),
        static_cast<TimeOfDayPeriod>(*period));

    world->farm_tile_attributes = new FieldRenderTileAttributes[128 * 88];
    world->scene = scene;

    typedef SmartPtr<GameSceneIndexedSprite> SpriteOwner;
    new (InPlace, &world->television_sprite) SpriteOwner;
    new (InPlace, &world->fireplace_sprite) SpriteOwner;
    new (InPlace, &world->beach_house_sprite) SpriteOwner;
    new (InPlace, &world->vase_sprite) SmartPtr<GameSceneGroupSprite>;

    // The array constructors count down while advancing through the slots.
    {
        SpriteOwner * sprite = world->hill_seasonal_sprites;
        i32 last = ARRAY_COUNT(world->hill_seasonal_sprites) - 1;
        do {
            new (InPlace, sprite) SpriteOwner;
            ++sprite;
        } while (--last != -1);
    }

    SmartPtr<GameSceneWeatherEffect> * weather_slot;
    {
        SpriteOwner * seasonal = world->winter_and_fireplace_sprites;
        i32 last = ARRAY_COUNT(world->winter_and_fireplace_sprites) - 1;
        // Keep this address live until all entity slots have been refreshed.
        weather_slot = &world->weather_effect;
        do {
            new (InPlace, seasonal) SpriteOwner;
            ++seasonal;
        } while (--last != -1);
    }
    new (InPlace, &world->weather_effect) SmartPtr<GameSceneWeatherEffect>;

    {
        FarmMoleState * mole = world->farm_moles;
        i32 last = ARRAY_COUNT(world->farm_moles) - 1;
        do {
            new (InPlace, mole) FarmMoleState;
            ++mole;
        } while (--last != -1);
    }
    new (InPlace, &world->event_icon_sprites) GameSceneWorldEventIconSprites;
    world->dog_ball_removal_pending = 0;

    world->data.map->SetLocation(world->save->farmer.GetLocation(), world->time_of_day_period,
        world->time_palette_blend, 30 - world->time_palette_blend);
    if (world->data.map->map != MAP_FARM)
        InitializeFarmTerrain(world->farm_tile_attributes, world->save->farm,
            GetCalendarEffectiveSeason(world->save->clock.calendar) == SEASON_WINTER);
    if (update_audio && (!world->save->event_state.HasRegisteredEvents()
        || !world->scene->IsBackgroundMusicActive()))
        UpdateWorldBackgroundAudio(*world);

    world->data.entity_auxiliary_sprites = new EntityAuxiliarySprites(world);
    world->data.sprite_effects = nullptr;
    world->data.sprite_effects = new WorldSpriteEffects(world, world->data.map->map_data_id);
    for (u32 index = 0; index < ARRAY_COUNT(world->data.entities); ++index)
        world->GameSceneWorld::vfunc_38(index);

    // Bring the saved slot back into a low register for SmartPtr assignment.
    SmartPtr<GameSceneWeatherEffect> * effect_owner = weather_slot;
    *effect_owner = nullptr;
    if (GetMapData(world->data.map->map_data_id)->environment == MAP_ENVIRONMENT_OUTDOOR_RULES) {
        MapId map_id = static_cast<MapId>(world->data.map->map);
        u32 const & saved_weather = world->save->clock.weather_today;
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
            SetWorldWeatherEffect(*world, GameSceneWeatherEffect::RAIN);
            break;
        case WEATHER_SNOW:
            SetWorldWeatherEffect(*world, GameSceneWeatherEffect::SNOW);
            break;
        }
    }

    RefreshWorldFireplaceSprite(*world);
    RefreshWorldVase(*world);
    RefreshWorldBeachHouseSprite(*world);
    RefreshWorldHillSeasonalSprites(*world);
    RefreshWorldWinterAndFireplaceSprites(*world);

    GameSceneScriptController const * controller = gCurrentGameSceneScriptController;
    u32 index = 0;
    IndexedResourceArchive * icon_archive = &world->data.object_icon_archive;
    GameSceneEventIconRecord const * icons = controller->event_icon_records;
    u32 icon_count;
    do {
        u8 const state = icons->state;
        if (state == 1 && icons->location.map == world->data.map->map) {
            SmartPtr<GameSceneGroupSprite> * slot = &world->event_icon_sprites[index];
            // Two scopes keep the group destination and icon owner in their original slots.
            THUMB_REGISTER_SCOPE(2,
                GameSceneGroupSprite * icon = new GameSceneGroupSprite(icon_archive,
                    icons->icon_id, world, 2, 0x1B);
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
        world->GameSceneWorld::SuspendUpdates();
        world->GameSceneWorld::ResumeUpdates();
    }

    map->~GameSceneWorldMapOwner();
    return world;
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
                    request.Assign(EventScript_0580_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices, 0), 0);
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
    sprite = new GameSceneIndexedSprite(resource, index, world, 2, 3, false);
}

enum FarmMoleSlotState {
    MOLE_INACTIVE,
    MOLE_ACTIVE,
    MOLE_PENDING,
};

enum FarmMolePhase {
    MOLE_EMERGING,
    MOLE_WAITING,
    MOLE_FINISHING,
};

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
                data.item_landing_graphic.Reset(GetObjectIconArchive(), 0x1B4, this, position);
            } else {
                GameSceneScriptRequest request;
                QueueScript(
                    request.Assign(EventScript_0580_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices, 0), 0);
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
                        request.Assign(EventScript_1049_SystemEvent_ReturnHomeAndAdvanceToNextDay, 0), 2);
                }
            } else {
                UpdateWorldTimeOfDayPalettes(*this, hour, minute, 0);
                if (hour == 20 && minute == 0) {
                    scene->PlaySoundSequence(0, AUDIO_SFX_BELL);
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
                sprite->SetAnimation(ANIMATION_ID_2215);
                entry.remaining_frames = 120;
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
