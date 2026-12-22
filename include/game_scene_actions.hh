#ifndef GAME_SCENE_ACTIONS_HH
#define GAME_SCENE_ACTIONS_HH

#include "constants/entities.h"
#include "constants/maps.h"
#include "prelude.h"

struct GameSceneState;

#include "game_scene_state.hh"
#include "game_state.hh"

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

#endif // GAME_SCENE_ACTIONS_HH
