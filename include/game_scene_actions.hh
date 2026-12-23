#ifndef GAME_SCENE_ACTIONS_HH
#define GAME_SCENE_ACTIONS_HH

#include "constants/entities.h"
#include "constants/festivals.h"
#include "constants/maps.h"
#include "constants/vars.h"
#include "prelude.h"

struct GameSceneState;

#include "game_scene_state.hh"
#include "game_state.hh"
#include <memory>

static inline void MoveSceneEntity(GameSceneState * current, i32 entity_id,
    u32 map, i32 x, i32 y, u32 facing)
{
    if (entity_id <= ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_3) {
        AActorEntity * entity = static_cast<AActorEntity *>(
            current->game_object->GetEntity(entity_id));
        if (entity != nullptr) {
            entity->SetLocation(ActorLocation(Location(map, x, y), facing));
            entity->SuspendNormalUpdates();
        }
    } else {
        AEntity * entity = current->game_object->GetEntity(entity_id);
        if (entity != nullptr) {
            entity->SetLocation(Location(map, x, y));
            entity->SuspendNormalUpdates();
        }
    }
}

// Expand the checks at each call site so the scene-state path can reuse the event offset.
#define CAN_RECORD_CHURCH_VISIT(scene) \
    (!(scene)->save->event_state.IsActiveRomanceEvent(VAR_RICK_MARRIAGE_STATE) \
     && !(scene)->save->event_state.IsActiveRomanceEvent(VAR_KAI_MARRIAGE_STATE) \
     && !(scene)->save->event_state.IsActiveRomanceEvent(VAR_CLIFF_MARRIAGE_STATE) \
     && !(scene)->save->event_state.IsActiveRomanceEvent(VAR_GRAY_MARRIAGE_STATE) \
     && !(scene)->save->event_state.IsActiveRomanceEvent(VAR_DOCTOR_MARRIAGE_STATE) \
     && !(scene)->save->event_state.IsActiveRomanceEvent(VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE) \
     && !(scene)->save->event_state.IsActiveRomanceEvent(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE) \
     && !(scene)->save->event_state.IsActiveRomanceEvent(VAR_GOURMET_WEDDING_AND_NICKNAME_EVENT_STATE) \
     && (scene)->save->event_state.music_festival_phase != FESTIVAL_PHASE_INITIAL \
     && !(scene)->save->event_state.IsActiveRomanceEvent(VAR_CLIFF_BLACK_HEART_EVENT_STATE) \
     && !(scene)->save->event_state.IsActiveRomanceEvent(VAR_CLIFF_PURPLE_HEART_EVENT_STATE) \
     && !(scene)->save->event_state.IsActiveRomanceEvent(VAR_CLIFF_BLUE_HEART_EVENT_STATE) \
     && !(scene)->save->event_state.IsActiveRomanceEvent(VAR_CLIFF_YELLOW_HEART_EVENT_STATE) \
     && !(scene)->save->event_state.IsActiveRomanceEvent(VAR_CLIFF_PROPOSAL_EVENT_STATE))

static inline void RecordMineFloor(GameSceneState * current, u32 map)
{
    i32 floor = 0;
    if (map >= MAP_SPRING_MINE_FLOOR_1 && map <= MAP_SPRING_MINE_FLOOR_255)
        floor = map - MAP_SPRING_MINE_FLOOR_0;
    else if (map >= MAP_LAKE_MINE_FLOOR_1 && map <= MAP_LAKE_MINE_FLOOR_255)
        floor = map - MAP_LAKE_MINE_FLOOR_0;

    if (floor > 0)
        UpdateDeepestMineFloor(current->save->farmer, floor);
}

static inline void ApplyEntityLocation(GameSceneState * current, i32 entity_id,
    u32 map, i32 x, i32 y, u32 facing)
{
    MoveSceneEntity(current, entity_id, map, x, y, facing);

    // Missing actors do not suppress the original player-map side effects.
    if (entity_id == ENTITY_PLAYER) {
        if (map == MAP_CHURCH && CAN_RECORD_CHURCH_VISIT(current))
            current->save->npcs.RecordChurchVisit();
        RecordMineFloor(current, map);
    }
}

static inline void RefreshSceneClock(GameSceneState * state)
{
    MapClockStatusHudWidget * clock = state->time_window.Get();
    u32 colon_visible = 0;
    if (state->game_object->IsTimePaused() || (state->save->clock.calendar.time.clock_minute & 1))
        colon_visible = 1;
    // Narrow the visibility flag only when passing it to the HUD.
    u8 const show_colon = colon_visible;
    GameCalendar const & calendar = state->save->clock.calendar;
    UpdateMapClockStatusHudCalendar(&clock->content, calendar, show_colon);
}

EXTERN_C

// Load the controller's event script, then suspend ordinary world updates.
void StartSceneEventScript(GameSceneState * state, i32 script_id, i32 context_value);

// Location stores a ten-bit map and signed sixteen-bit coordinates. The world
// changes the map with audio enabled, then notifies the existing NPC callbacks.
void ChangeSceneMap(GameSceneState * state, u32 map, i32 x, i32 y);

// Resolve the current map through the world, then use the common entity path.
void RelocateEntityInSceneMap(GameSceneState * state, i32 entity_id,
    i32 x, i32 y, u32 facing);

EXTERN_C_END

#endif // GAME_SCENE_ACTIONS_HH
