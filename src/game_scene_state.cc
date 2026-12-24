#include "constants/entities.h"
#include "constants/festivals.h"
#include "constants/maps.h"
#include "constants/reference_guide.h"
#include "constants/television.h"
#include "constants/tutorial.h"
#include "mfomt_scripts.h"
#include "game_scene_state.hh"
#include "main_menu_data.hh"
#include "hardware_input.hh"
#include "scene_diary_transition.hh"
#include FOMT_TEXT_INCLUDE(game_scene_state_1.cc)
#include "obj_palette_collection.hh"
#include "game_world_interface.hh"
#include "game_scene_controller.hh"
#include "game_scene_return.hh"
#include "hardware_dma_queue.hh"
#include "world_prop_entities.hh"
#include "town_map_transition.hh"
#include "new.hh"
#include "status_screen_transitions_construction.hh"
#include "farming_tutorial_transition.hh"
#include "scene_menu_transitions.hh"
#include "screen_flash.hh"
#include "thumb_register_scope.h"
#include "game_scene_actions.hh"
#include "npc_entity.hh"

EC void RefreshSceneNpcSchedules(GameSceneState * state)
{
    for (u32 id = ENTITY_LILLIA; id <= ENTITY_CHILD; ++id) {
        ANpcEntity * entity = static_cast<ANpcEntity *>(state->game_object->GetEntity(id));
        if (entity != nullptr)
            entity->UpdateSchedule(3);
    }
}

EC void SuspendSceneWorldForScript(GameSceneState * state)
{
    state->game_object->SuspendUpdates();
    state->script_state = SCENE_PHASE_RUN_SCRIPT;
}

EC void HideSceneDialogueHeartIndicator(GameSceneState * state)
{
    UiStateOwner * window = state->talk_window.Get();
    if (window != nullptr)
        window->HideHeartIndicator();
}

EC void ClearSceneDialoguePortrait(GameSceneState * state)
{
    UiStateOwner * window = state->talk_window.Get();
    if (window != nullptr)
        HideUiWindowPortrait(window);
}

EC void ClearSceneDialogueNameplate(GameSceneState * state)
{
    UiStateOwner * window = state->talk_window.Get();
    if (window != nullptr)
        HideUiWindowNameplate(window);
}

void RelocateEntityToMap(GameSceneState * current, i32 entity_id, u32 map,
    i32 x, i32 y, u32 facing)
{
    i32 target_x = x;
    u32 target_map = map;
    MoveSceneEntity(current, entity_id, target_map, target_x, y, facing);

    // Missing actors do not suppress the original player-map side effects.
    if (entity_id == ENTITY_PLAYER) {
        if (target_map == MAP_CHURCH && CAN_RECORD_CHURCH_VISIT(current))
            current->save->npcs.RecordChurchVisit();
        RecordMineFloor(current, target_map);
    }
}

// Keep the descriptor address distinct from the destination iterator during DMA insertion.
static inline DmaTransferDescriptor * SceneFillDescriptor(DmaTransferDescriptor & fill)
{
    return &fill;
}

// Reload the staged register value as a halfword before updating the display shadow.
static inline u16 * SceneHalfword(u16 & value)
{
    return &value;
}

static inline void CommitSceneDisplay(GameSceneState * state, HardwareDisplayState * display)
{
    HardwareDisplayCommand command(display);
    HardwareManagerOwner * manager = &state->manager;
    GetHardwareManagerFrameCommands(manager)->Append(&command);
    WaitForHardwareVBlank(manager);
}

static inline void UpdateSceneDialogue(UiStateOwner * window, HardwareInputState * input,
    HardwareSpriteBufferState * sprites, HardwareDisplayState * display, HardwareLinkedList * commands,
    HardwareInterruptList * interrupts, HardwareMusicPlayerSlot * music)
{
    window->Update(input, sprites, display, commands, interrupts, music);
}

static inline void ShiftPendingRequests(GameSceneScriptRequest * first, GameSceneScriptRequest * last,
    GameSceneScriptRequest * destination)
{
    for (i32 count = last - first; count > 0; --count)
        *destination++ = *first++;
}

template<u32 Capacity>
static inline void EraseSceneRequest(GameSceneScriptQueue<Capacity> & queue, GameSceneScriptRequest * position)
{
    if (queue.count != 0) {
        GameSceneScriptRequest * last = queue.End();
        GameSceneScriptRequest * next = position + 1;
        if (next != last)
            ShiftPendingRequests(next, last, position);
        --queue.count;
    }
}

template<u32 Capacity>
static inline GameSceneScriptRequest TakeFirstRequest(GameSceneScriptQueue<Capacity> & queue)
{
    GameSceneScriptRequest * first = queue.Data();
    GameSceneScriptRequest request = *first;
    // The first queue shares its base with the enclosing queue list.
    if (Capacity == 2)
        EraseSceneRequest(queue, first);
    else {
        GameSceneScriptQueue<Capacity> & source = queue;
        EraseSceneRequest(source, first);
    }
    return request;
}

template<u32 Capacity>
static inline bool QueueEmpty(GameSceneScriptQueue<Capacity> const & queue)
{
    return queue.count == 0;
}

static inline bool RequestsEmpty(GameSceneScriptQueues const & queues)
{
    return QueueEmpty(queues.high_priority) && QueueEmpty(queues.normal_priority)
        && QueueEmpty(queues.low_priority);
}

template<u32 selection>
static inline void ShowPauseMenu(GameSceneState * state)
{
    state->pause_menu_selector = new MainMenuWidget(0, 31, 0, 1, selection);
    state->pause_menu_selector->Open();
}

static inline void InitializeSceneClock(GameSceneState * state, bool immediate)
{
    GameStateSaveImage * save = state->save;
    if (save->display_options.show_clock && !save->scripted_npc_control) {
        if (immediate)
            state->time_window->OpenImmediate();
        else
            state->time_window->Open();
    }
    RefreshSceneClock(state);
    MapClockStatusHudWidget * weather = state->time_window.Get();
    u32 const today_weather = state->save->clock.weather_today;
    SetMapClockStatusHudWeather(&weather->content, today_weather);
}

static inline void OfferHelpTopics(UiStateOwner * window, char const * first, char const * second,
    char const * third, char const * fourth)
{
    char const * empty = nullptr;
    SetUiWindowChoices(window, first, second, third, fourth, empty, empty, nullptr);
}

static inline void ClearSceneLayers(GameSceneState * state)
{
    state->display.registers.control.dispcnt &=
        ~(DISPCNT_BG0_ON | DISPCNT_BG1_ON | DISPCNT_BG2_ON | DISPCNT_BG3_ON);
    state->display.registers.blend.control &= ~BLDCNT_EFFECT_MASK;
    state->display.registers.mosaic = 0;
}

static inline void HideSceneWorld(GameSceneState * state)
{
    state->world_display_hidden = true;
    state->fade_uses_black = false;
    ClearSceneLayers(state);
}

static inline bool IsScreenFading(HardwareBlendController * blend)
{
    return blend->GetStep() != 0;
}

static inline HardwareLinkedList * SceneCommands(GameSceneState * state)
{
    return &state->links;
}

SceneTransitionOwner RunGameSceneState(GameSceneState * state)
{
    HardwareInputState input(30, 4);
    HardwareSpriteBufferState sprites(0, 32);

    HardwareDisplayState * display = &state->display;
    u16 & control = display->registers.control.dispcnt;
    // Materialize zero before the first halfword write for the frame command.
    u16 zero = 0;
    control = control | static_cast<u16>(DISPCNT_FORCED_BLANK + zero);
    CommitSceneDisplay(state, display);

    {
        HardwareDisplayRegisterValue value;
        u16 * target = &value.value;
        u16 * staged = SceneHalfword(value.value);
        *target = GameSceneState::VISIBLE_DISPLAY_FLAGS;
        state->display.registers.control.dispcnt = *staged;
        *target = BLDCNT_TGT1_ALL;
        u16 & blend = state->display.registers.blend.control;
        blend = *staged;
    }

    state->song_players.Add<true>(state->music_player_1);
    state->song_players.Add<true>(state->music_player_2);
    state->song_players.Add<true>(state->music_player_3);
    state->song_players.Add<true>(state->music_player_4);

    state->screen_blend = new HardwareBlendController(&state->display);
    state->text_variables = new GameSceneTextVariables(state->save);

    if (state->resume_request.kind == GameSceneResumeRequest::AFTER_TOWN_MAP
        && state->resume_request.town_map_selection.has_selection) {
        state->game_object = CreateGameWorld(state->save, state->scene, false);
        i32 map = state->resume_request.town_map_selection.map;
        i32 x = state->resume_request.town_map_selection.x;
        i32 y = state->resume_request.town_map_selection.y;
        ChangeSceneMap(state, map, x, y);
        RelocateEntityInSceneMap(state, ENTITY_PLAYER, x, y, 0);
    } else {
        state->game_object = CreateGameWorld(state->save, state->scene, true);
    }
    state->script_state = SCENE_PHASE_FIELD;

    typedef GameSceneResumeRequest Request;
    switch (state->resume_request.kind) {
    case Request::NEW_GAME:
        StartSceneEventScript(state,
            EventScript_0918_TutorialEvent_MFoMTOpening_FarmOfferAndBadEndingChoice, 0);
        {
            GameScenePreservedPlayerLocation & home = gCurrentGameSceneScriptController->preserved_player_location;
            GameTime morning(6, 0);
            i32 location = MAP_FARMHOUSE;
            home.active = true;
            home.map = location;
            memcpy(&home.time.encoded, &morning, sizeof(morning));
        }
        break;
    case Request::RESUME_FIELD:
        state->game_object->ResumeUpdates();
        state->time_window = new MapClockStatusHudWidget(0, 31, 0, 1);
        InitializeSceneClock(state, false);
        state->screen_blend->Begin(BLEND_STEP_NORMAL, BLEND_MODE_LIGHTEN, 1);
        break;
    case Request::RESUME_FARM_STATUS_MENU:
        state->script_state = SCENE_PHASE_PAUSE_MENU;
        ShowPauseMenu<PAUSE_MENU_FARM_STATUS>(state);
        state->screen_blend->Begin(BLEND_STEP_NORMAL, BLEND_MODE_LIGHTEN, 1);
        break;
    case Request::RESUME_RECORDS_MENU:
        state->script_state = SCENE_PHASE_PAUSE_MENU;
        ShowPauseMenu<PAUSE_MENU_RECORDS>(state);
        state->screen_blend->Begin(BLEND_STEP_NORMAL, BLEND_MODE_LIGHTEN, 1);
        break;
    case Request::RESUME_RUCKSACK_MENU:
        state->script_state = SCENE_PHASE_PAUSE_MENU;
        ShowPauseMenu<PAUSE_MENU_RUCKSACK>(state);
        state->screen_blend->Begin(BLEND_STEP_NORMAL, BLEND_MODE_LIGHTEN, 1);
        break;
    case Request::RESUME_DIARY_MENU:
        state->script_state = SCENE_PHASE_PAUSE_MENU;
        state->game_object->ResumeUpdates();
        ShowPauseMenu<PAUSE_MENU_DIARY>(state);
        state->screen_blend->Begin(BLEND_STEP_NORMAL, BLEND_MODE_LIGHTEN, 1);
        break;
    case Request::RESUME_TOWN_MAP_MENU:
        state->script_state = SCENE_PHASE_PAUSE_MENU;
        ShowPauseMenu<PAUSE_MENU_TOWN_MAP>(state);
        state->screen_blend->Begin(BLEND_STEP_NORMAL, BLEND_MODE_LIGHTEN, 1);
        break;
    case Request::RESUME_FARM_MAP_MENU:
        state->script_state = SCENE_PHASE_PAUSE_MENU;
        ShowPauseMenu<PAUSE_MENU_FARM_MAP>(state);
        state->screen_blend->Begin(BLEND_STEP_NORMAL, BLEND_MODE_LIGHTEN, 1);
        break;
    case Request::RESUME_HELP_MENU:
        state->script_state = SCENE_PHASE_HELP_MENU;
        state->talk_window = new UiStateOwner(0, 31, 0, 1, ObjTileCollection(), ObjPaletteCollection());
        OpenUiWindowImmediately(state->talk_window.Get());
        OfferHelpTopics(state->talk_window.Get(), gText_HelpMenu_Crops, gText_HelpMenu_Animals,
            gText_HelpMenu_UsefulTips, gText_HelpMenu_Exit);
        state->screen_blend->Begin(BLEND_STEP_NORMAL, BLEND_MODE_LIGHTEN, 1);
        break;
    case Request::AFTER_FARM_INHERITANCE_FLASHBACK:
        {
            GameScenePreservedPlayerLocation & home = gCurrentGameSceneScriptController->preserved_player_location;
            GameTime morning(6, 0);
            i32 location = MAP_FARMHOUSE;
            home.active = true;
            home.map = location;
            memcpy(&home.time.encoded, &morning, sizeof(morning));
        }
    case Request::AFTER_SUPERMARKET_SHOP:
    case Request::AFTER_SUPERMARKET_PURCHASE:
    case Request::AFTER_WON_SHOP:
    case Request::AFTER_CARPENTER_SHOP:
    case Request::AFTER_BLACKSMITH_SHOP:
    case Request::AFTER_CLINIC_SHOP:
    case Request::AFTER_BEACH_CAFE_SHOP:
    case Request::AFTER_YODEL_RANCH_SHOP:
    case Request::AFTER_WINERY_SHOP:
    case Request::AFTER_INN_SHOP:
    case Request::AFTER_POULTRY_FARM_SHOP:
    case Request::AFTER_UNUSED_SHOP:
    case Request::AFTER_SPECIAL_MERCHANT_SHOP:
    case Request::AFTER_GIFT_WRAPPING:
    case Request::AFTER_REFERENCE_PAGE:
    case Request::AFTER_CALENDAR:
    case Request::AFTER_TOOL_CHEST:
    case Request::AFTER_REFRIGERATOR:
    case Request::AFTER_SHELF:
    case Request::AFTER_CLOCK:
    case Request::AFTER_COOKING_MENU:
    case Request::AFTER_RECIPE_LIST:
    case Request::AFTER_HORSE_RACE_MEDAL_EXCHANGE:
    case Request::AFTER_FRISBEE_SCOREBOARD:
    case Request::AFTER_TOWN_MAP:
    case Request::AFTER_RUCKSACK_MENU:
    case Request::AFTER_NAME_ENTRY:
    case Request::AFTER_STAFF_CREDITS:
    case Request::AFTER_FARMING_TUTORIAL:
        HideSceneWorld(state);
        SuspendSceneWorldForScript(state);
        break;
    case Request::AFTER_GAMECUBE_LINK:
        HideSceneWorld(state);
        gCurrentGameSceneScriptController->script_engine.Push(state->resume_request.gamecube_link_result);
        SuspendSceneWorldForScript(state);
        break;
    case Request::AFTER_HORSE_RACE: {
        HideSceneWorld(state);
        HorseRaceSaveData const & race = state->save->horse_race;
        i32 result;
        if (race.race_cancelled)
            result = FESTIVAL_HORSE_RACE_INTERFACE_CANCELLED;
        else if (race.round_index == HORSE_RACE_ROUND_COUNT)
            result = race.player_horse_won ? FESTIVAL_HORSE_RACE_INTERFACE_PLAYER_WON
                                           : FESTIVAL_HORSE_RACE_INTERFACE_PLAYER_LOST;
        else
            result = FESTIVAL_HORSE_RACE_INTERFACE_CLOSED_WITHOUT_RESULT;
        gCurrentGameSceneScriptController->script_engine.Push(result);
        SuspendSceneWorldForScript(state);
        break;
    }
    case Request::AFTER_FESTIVAL_ANIMAL_SELECTION:
        HideSceneWorld(state);
        gCurrentGameSceneScriptController->script_engine.Push(state->resume_request.festival_animal_index);
        SuspendSceneWorldForScript(state);
        break;
    case Request::AFTER_FRISBEE_GAME:
        HideSceneWorld(state);
        {
            ScriptEngine & engine = gCurrentGameSceneScriptController->script_engine;
            u8 const * selected = &state->save->animal_festival_opponents.entries[0].animal_index;
            i32 result = *selected == FRISBEE_PLAYER_DOG;
            engine.Push(result);
        }
        SuspendSceneWorldForScript(state);
        break;
    case Request::AFTER_HARVEST_SPRITE_ANIMAL_CARE_MINIGAME:
    case Request::AFTER_HARVEST_SPRITE_HARVESTING_MINIGAME:
    case Request::AFTER_HARVEST_SPRITE_WATERING_MINIGAME:
    case Request::AFTER_CHICKEN_FESTIVAL_CONTEST:
        HideSceneWorld(state);
        gCurrentGameSceneScriptController->script_engine.Push(state->resume_request.harvest_sprite_minigame_succeeded);
        SuspendSceneWorldForScript(state);
        break;
    default:
        break;
    }

    for (;;) {
        UpdateHardwareKeyRepeat(&input);
        GameCalendar previous = state->save->clock.calendar;
        rand();
        u32 busy = 0;
        switch (state->script_state) {
        case SCENE_PHASE_FIELD:
            busy = IsScreenFading(state->screen_blend.Get());
            break;
        case SCENE_PHASE_PAUSE_MENU:
        case SCENE_PHASE_RUN_SCRIPT:
        case SCENE_PHASE_OPEN_FARM_STATUS:
        case SCENE_PHASE_OPEN_TOWN_MAP:
        case SCENE_PHASE_OPEN_FARM_MAP:
        case SCENE_PHASE_HELP_MENU:
        case SCENE_PHASE_WAIT_FOR_HUD_CLOSE:
        case SCENE_PHASE_CLOSE_PAUSE_MENU:
        case SCENE_PHASE_WAIT_FOR_MENU_FADE:
        case SCENE_PHASE_CLOSE_HELP_MENU:
        case SCENE_PHASE_WAIT_FOR_HELP_FADE:
        case SCENE_PHASE_WAIT_FOR_HELP_WINDOW:
        case SCENE_PHASE_OPEN_HELP_WINDOW:
        case SCENE_PHASE_WAIT_FOR_TALK_OPEN:
        case SCENE_PHASE_WAIT_FOR_TALK_CLOSE:
        case SCENE_PHASE_WAIT_FOR_MESSAGE:
        case SCENE_PHASE_WAIT_FOR_TELEVISION:
        case SCENE_PHASE_WAIT_FOR_CHOICE:
        case SCENE_PHASE_TRANSITION:
            busy = true;
            break;
        case SCENE_PHASE_WAIT_FOR_FADE_OUT:
        case SCENE_PHASE_WAIT_FOR_FADE_IN:
        case SCENE_PHASE_WAIT_FOR_FRAMES:
        case SCENE_PHASE_WAIT_FOR_ENTITY:
        case SCENE_PHASE_WAIT_FOR_CAMERA:
        case SCENE_PHASE_WAIT_FOR_PLAYER_ACTION:
        case SCENE_PHASE_SCREEN_FLASH:
        case SCENE_PHASE_WAIT_FOR_STAR_SPARKLE:
        case SCENE_PHASE_WAIT_FOR_SUNRISE:
        case SCENE_PHASE_WAIT_FOR_BGM_INACTIVE:
            busy = false;
            break;
        }
        switch (state->script_state) {
        case SCENE_PHASE_FIELD:
        case SCENE_PHASE_OPEN_FARM_STATUS:
        case SCENE_PHASE_OPEN_TOWN_MAP:
        case SCENE_PHASE_OPEN_FARM_MAP:
        case SCENE_PHASE_WAIT_FOR_HUD_CLOSE: {
            MapClockStatusHudWidget * clock = state->time_window.Get();
            clock->Draw(&sprites, &state->display, SceneCommands(state),
                GetHardwareManagerFrameCommands(&state->manager));
            break;
        }
        case SCENE_PHASE_PAUSE_MENU:
        case SCENE_PHASE_CLOSE_PAUSE_MENU:
        case SCENE_PHASE_WAIT_FOR_MENU_FADE:
        case SCENE_PHASE_OPEN_HELP_WINDOW: {
            MainMenuWidget * menu = state->pause_menu_selector.Get();
            menu->Update(&input,
                &sprites, &state->display, SceneCommands(state), GetHardwareManagerFrameCommands(&state->manager),
                &state->music_player_3);
            break;
        }
        case SCENE_PHASE_HELP_MENU:
        case SCENE_PHASE_CLOSE_HELP_MENU:
        case SCENE_PHASE_WAIT_FOR_HELP_FADE:
        case SCENE_PHASE_WAIT_FOR_HELP_WINDOW: {
            UiStateOwner * window = state->talk_window.Get();
            UpdateSceneDialogue(window, &input, &sprites, &state->display, SceneCommands(state),
                GetHardwareManagerFrameCommands(&state->manager), &state->music_player_3);
            break;
        }
        case SCENE_PHASE_RUN_SCRIPT:
            if (UiStateOwner * window = state->talk_window.Get())
                UpdateSceneDialogue(window, &input, &sprites, &state->display, SceneCommands(state),
                    GetHardwareManagerFrameCommands(&state->manager), &state->music_player_3);
            // Fall through to draw the clock alongside the dialogue.
        case SCENE_PHASE_WAIT_FOR_FRAMES:
        case SCENE_PHASE_WAIT_FOR_ENTITY:
        case SCENE_PHASE_WAIT_FOR_CAMERA:
        case SCENE_PHASE_TRANSITION:
        case SCENE_PHASE_WAIT_FOR_PLAYER_ACTION:
        case SCENE_PHASE_SCREEN_FLASH:
        case SCENE_PHASE_WAIT_FOR_STAR_SPARKLE:
        case SCENE_PHASE_WAIT_FOR_SUNRISE:
        case SCENE_PHASE_WAIT_FOR_BGM_INACTIVE:
            if (!state->world_display_hidden)
                if (MapClockStatusHudWidget * clock = state->time_window.Get())
                    clock->Draw(&sprites, &state->display, SceneCommands(state),
                    GetHardwareManagerFrameCommands(&state->manager));
            break;
        case SCENE_PHASE_WAIT_FOR_TALK_OPEN:
        case SCENE_PHASE_WAIT_FOR_TALK_CLOSE:
        case SCENE_PHASE_WAIT_FOR_MESSAGE:
        case SCENE_PHASE_WAIT_FOR_CHOICE:
            if (UiStateOwner * window = state->talk_window.Get())
                UpdateSceneDialogue(window, &input, &sprites, &state->display, SceneCommands(state),
                    GetHardwareManagerFrameCommands(&state->manager), &state->music_player_3);
            break;
        case SCENE_PHASE_WAIT_FOR_TELEVISION:
            if (UiStateOwner * window = state->talk_window.Get()) {
                HardwareKeySnapshot keys;
                keys.value = input.repeated;
                // Filter the repeat snapshot without changing the live input.
                HardwareKeySnapshot::Buttons & buttons = keys.buttons;
                buttons.b = 0;
                buttons.up = 0;
                buttons.down = 0;
                buttons.left = 0;
                buttons.right = 0;
                HardwareInputState filtered(keys.value);
                UpdateSceneDialogue(window, &filtered, &sprites, &state->display, SceneCommands(state),
                    GetHardwareManagerFrameCommands(&state->manager), &state->music_player_3);
            }
            break;
        case SCENE_PHASE_WAIT_FOR_FADE_OUT:
            if (IsScreenFading(state->screen_blend.Get()) && !state->world_display_hidden)
                if (MapClockStatusHudWidget * clock = state->time_window.Get())
                    clock->Draw(&sprites, &state->display, SceneCommands(state),
                        GetHardwareManagerFrameCommands(&state->manager));
            break;
        case SCENE_PHASE_WAIT_FOR_FADE_IN:
            if (!state->world_display_hidden)
                if (MapClockStatusHudWidget * clock = state->time_window.Get())
                    clock->Draw(&sprites, &state->display, SceneCommands(state),
                        GetHardwareManagerFrameCommands(&state->manager));
            break;
        }

        switch (state->script_state) {
        case SCENE_PHASE_FIELD: {
            u32 pressed = input.pressed;
            HardwareKeySnapshot held;
            held.value = input.held;
            if (pressed & (START_BUTTON | SELECT_BUTTON)) {
                u32 phase = state->time_window->GetPhase();
                DogBallEntity * ball = static_cast<DogBallEntity *>(state->game_object->GetEntity(ENTITY_BALL));
                GameSceneScriptQueues & queues = gCurrentGameSceneScriptController->queues;
                PlayerActor * player = static_cast<PlayerActor *>(state->game_object->GetEntity(ENTITY_PLAYER));
                if ((phase == UiTextWindow::VISIBLE || phase == UiTextWindow::HIDDEN) && RequestsEmpty(queues)
                    && (!ball || !ball->IsInFlight()) && player->CanOpenMenu()) {
                    u8 const & shoulders = held.bytes[1];
                    if (shoulders & (L_BUTTON >> 8)) {
                        if (pressed & START_BUTTON) {
                            state->script_state = SCENE_PHASE_OPEN_TOWN_MAP;
                            state->screen_blend->End(BLEND_STEP_NORMAL, BLEND_MODE_LIGHTEN, 1);
                        } else if (pressed & SELECT_BUTTON) {
                            state->script_state = SCENE_PHASE_OPEN_FARM_MAP;
                            state->screen_blend->End(BLEND_STEP_NORMAL, BLEND_MODE_LIGHTEN, 1);
                        }
                    } else if (!state->save->scripted_npc_control && (pressed & START_BUTTON)) {
                        state->time_window->Close();
                        state->script_state = SCENE_PHASE_WAIT_FOR_HUD_CLOSE;
                    } else if (pressed & SELECT_BUTTON) {
                        state->script_state = SCENE_PHASE_OPEN_FARM_STATUS;
                        state->screen_blend->End(BLEND_STEP_NORMAL, BLEND_MODE_LIGHTEN, 1);
                    }
                }
            }
            break;
        }
        case SCENE_PHASE_OPEN_FARM_STATUS:
            if (!IsScreenFading(state->screen_blend.Get())) {
                PREPARE_GAME_RETURN(next, state->save, Request::RESUME_FIELD);
                state->pending_transition = new FarmStatusScreenTransition(next, state->save, 1);
                return state->pending_transition;
            }
            break;
        case SCENE_PHASE_OPEN_TOWN_MAP: {
            if (!IsScreenFading(state->screen_blend.Get())) {
                state->pending_transition = new TownMapTransition(TOWN_MAP_FROM_FIELD, state->save);
                return state->pending_transition;
            }
            break;
        }
        case SCENE_PHASE_OPEN_FARM_MAP:
            if (!IsScreenFading(state->screen_blend.Get())) {
                PREPARE_GAME_RETURN(next, state->save, Request::RESUME_FIELD);
                state->pending_transition = new FarmMapScreenTransition(state->save, next);
                return state->pending_transition;
            }
            break;
        case SCENE_PHASE_OPEN_HELP_WINDOW:
            if (state->pause_menu_selector->GetPhase() == UiTextWindow::HIDDEN) {
                state->pause_menu_selector = nullptr;
                state->talk_window = new UiStateOwner(0, 31, 0, 1, ObjTileCollection(), ObjPaletteCollection());
                OpenUiWindow(state->talk_window.Get());
                state->script_state = SCENE_PHASE_WAIT_FOR_HELP_WINDOW;
            }
            break;
        case SCENE_PHASE_WAIT_FOR_HELP_WINDOW:
            if (state->talk_window->GetState() == UI_WINDOW_READY) {
                OfferHelpTopics(state->talk_window.Get(), gText_HelpMenu_Crops, gText_HelpMenu_Animals,
                    gText_HelpMenu_UsefulTips, gText_HelpMenu_Exit);
                state->script_state = SCENE_PHASE_HELP_MENU;
            }
            break;
        case SCENE_PHASE_HELP_MENU:
            if (!IsScreenFading(state->screen_blend.Get())) {
                if (state->talk_window->GetState() == UI_WINDOW_CHOICES) {
                    u32 pressed = input.pressed;
                    if (pressed & B_BUTTON) {
                        CloseUiWindow(state->talk_window.Get());
                        state->script_state = SCENE_PHASE_CLOSE_HELP_MENU;
                    }
                } else {
                    switch (static_cast<i32>(state->talk_window->GetChoiceResult())) {
                    case HELP_MENU_CROPS: {
                        state->screen_blend->End(BLEND_STEP_NORMAL, BLEND_MODE_LIGHTEN, 1);
                        state->script_state = SCENE_PHASE_WAIT_FOR_HELP_FADE;
                        PREPARE_GAME_RETURN(next, state->save, Request::RESUME_HELP_MENU);
                        state->pending_transition = new FarmingTutorialTransition(next, FARMING_TUTORIAL_CROPS);
                        break;
                    }
                    case HELP_MENU_ANIMALS: {
                        state->screen_blend->End(BLEND_STEP_NORMAL, BLEND_MODE_LIGHTEN, 1);
                        state->script_state = SCENE_PHASE_WAIT_FOR_HELP_FADE;
                        PREPARE_GAME_RETURN(next, state->save, Request::RESUME_HELP_MENU);
                        state->pending_transition = new FarmingTutorialTransition(next, FARMING_TUTORIAL_ANIMALS);
                        break;
                    }
                    case HELP_MENU_USEFUL_TIPS: {
                        state->screen_blend->End(BLEND_STEP_NORMAL, BLEND_MODE_LIGHTEN, 1);
                        state->script_state = SCENE_PHASE_WAIT_FOR_HELP_FADE;
                        PREPARE_GAME_RETURN(next, state->save, Request::RESUME_HELP_MENU);
                        state->pending_transition = new ReferencePageTransition(next, state->save, REFERENCE_PAGE_USEFUL_CONTROLS);
                        break;
                    }
                    case HELP_MENU_EXIT:
                        CloseUiWindow(state->talk_window.Get());
                        state->script_state = SCENE_PHASE_CLOSE_HELP_MENU;
                        break;
                    }
                }
            }
            break;
        case SCENE_PHASE_CLOSE_HELP_MENU:
            if (state->talk_window->GetState() == UI_WINDOW_HIDDEN) {
                state->talk_window = nullptr;
                ShowPauseMenu<PAUSE_MENU_HELP>(state);
                state->script_state = SCENE_PHASE_PAUSE_MENU;
            }
            break;
        case SCENE_PHASE_WAIT_FOR_HELP_FADE:
            if (!IsScreenFading(state->screen_blend.Get()))
                return state->pending_transition;
            break;
        case SCENE_PHASE_WAIT_FOR_HUD_CLOSE:
            if (state->time_window->GetPhase() == UiTextWindow::HIDDEN) {
                state->time_window = nullptr;
                ShowPauseMenu<PAUSE_MENU_DIARY>(state);
                state->script_state = SCENE_PHASE_PAUSE_MENU;
            }
            break;
        case SCENE_PHASE_PAUSE_MENU:
            if (state->pause_menu_selector->GetPhase() == UiTextWindow::VISIBLE) {
                u32 pressed = input.pressed;
                // Start and B are tested independently on the same pressed snapshot.
                if (pressed & A_BUTTON) {
                    u32 help = 0;
                    switch (state->pause_menu_selector->GetSelection()) {
                    case PAUSE_MENU_DIARY: {
                        PREPARE_GAME_RETURN(next, state->save, Request::RESUME_DIARY_MENU);
                        state->pending_transition = new DiaryTransition(state->save, next);
                        break;
                    }
                    case PAUSE_MENU_TOWN_MAP: {
                        void * map = ::operator new(sizeof(TownMapTransition));
                        GameStateSaveImage * game = state->save;
                        state->pending_transition = new (InPlace, map) TownMapTransition(TOWN_MAP_FROM_MENU, game);
                        break;
                    }
                    case PAUSE_MENU_FARM_MAP: {
                        PREPARE_GAME_RETURN(next, state->save, Request::RESUME_FARM_MAP_MENU);
                        state->pending_transition = new FarmMapScreenTransition(state->save, next);
                        break;
                    }
                    case PAUSE_MENU_FARM_STATUS: {
                        PREPARE_GAME_RETURN(next, state->save, Request::RESUME_FARM_STATUS_MENU);
                        state->pending_transition = new FarmStatusScreenTransition(next, state->save, 0);
                        break;
                    }
                    case PAUSE_MENU_RECORDS: {
                        PREPARE_GAME_RETURN(next, state->save, Request::RESUME_RECORDS_MENU);
                        state->pending_transition = new RecordsScreenTransition(next, state->save);
                        break;
                    }
                    case PAUSE_MENU_RUCKSACK: {
                        PREPARE_GAME_RETURN(next, state->save, Request::RESUME_RUCKSACK_MENU);
                        state->pending_transition = new RucksackMenuTransition(next, state->save);
                        break;
                    }
                    case PAUSE_MENU_HELP:
                        help = true;
                        state->pause_menu_selector->Close();
                        state->script_state = SCENE_PHASE_OPEN_HELP_WINDOW;
                        break;
                    }
                    if (!help) {
                        state->pause_menu_selector->DisableInput();
                        state->screen_blend->End(BLEND_STEP_NORMAL, BLEND_MODE_LIGHTEN, 1);
                        state->script_state = SCENE_PHASE_WAIT_FOR_MENU_FADE;
                    }
                } else if (((pressed << 28) >> 31) + ((pressed << 30) >> 31)) {
                    state->pause_menu_selector->Close();
                    state->script_state = SCENE_PHASE_CLOSE_PAUSE_MENU;
                }
            }
            break;
        case SCENE_PHASE_CLOSE_PAUSE_MENU:
            if (state->pause_menu_selector->GetPhase() == UiTextWindow::HIDDEN) {
                state->pause_menu_selector = nullptr;
                state->time_window = new MapClockStatusHudWidget(0, 31, 0, 1);
                InitializeSceneClock(state, false);
                state->script_state = SCENE_PHASE_FIELD;
            }
            break;
        case SCENE_PHASE_WAIT_FOR_MENU_FADE:
            if (!IsScreenFading(state->screen_blend.Get()))
                return state->pending_transition;
            break;
        case SCENE_PHASE_RUN_SCRIPT: {
            AScriptEngine * engine = &gCurrentGameSceneScriptController->script_engine;
            if (!engine->RunUntilYield()) {
                GameSceneScriptQueues & queues = gCurrentGameSceneScriptController->queues;
                if (!RequestsEmpty(queues)) {
                    GameSceneScriptRequest request;
                    if (!QueueEmpty(queues.high_priority))
                        request = TakeFirstRequest(queues.high_priority);
                    else if (!QueueEmpty(queues.normal_priority))
                        request = TakeFirstRequest(queues.normal_priority);
                    else if (!QueueEmpty(queues.low_priority))
                        request = TakeFirstRequest(queues.low_priority);
                    else
                        request.Assign(0, 0);
                    gCurrentGameSceneScriptController->script_engine.LoadById(
                        request.script_id, request.context_value);
                } else {
                    if (state->talk_window.Get())
                        state->talk_window = nullptr;
                    FixedStr<899> ** slot = &state->memorial_text;
                    FixedStr<899> * cleared = nullptr;
                    if (cleared != *slot)
                        delete *slot;
                    *slot = cleared;
                    state->game_object->ResumeUpdates();
                    if (!state->time_window.Get())
                        state->time_window = new MapClockStatusHudWidget(0, 31, 0, 1);
                    InitializeSceneClock(state, true);
                    state->script_state = SCENE_PHASE_FIELD;
                }
            }
            break;
        }
        case SCENE_PHASE_WAIT_FOR_TALK_OPEN:
            if (state->talk_window->GetState() == UI_WINDOW_READY)
                state->script_state = SCENE_PHASE_RUN_SCRIPT;
            break;
        case SCENE_PHASE_WAIT_FOR_TALK_CLOSE:
            if (state->talk_window->GetState() == UI_WINDOW_HIDDEN) {
                state->talk_window = nullptr;
                state->script_state = SCENE_PHASE_RUN_SCRIPT;
            }
            break;
        case SCENE_PHASE_WAIT_FOR_MESSAGE:
            if (state->talk_window->GetState() == UI_WINDOW_READY)
                state->script_state = SCENE_PHASE_RUN_SCRIPT;
            break;
        case SCENE_PHASE_WAIT_FOR_TELEVISION: {
            u32 keys = input.repeated;
            switch (state->talk_window->GetState()) {
            case UI_WINDOW_HIDDEN:
            case UI_WINDOW_OPENING:
            case UI_WINDOW_CLOSING:
            case UI_WINDOW_READY:
            case UI_WINDOW_CHOICES:
                state->script_state = SCENE_PHASE_RUN_SCRIPT;
                gCurrentGameSceneScriptController->script_engine.Push(TELEVISION_INPUT_ADVANCE_TEXT);
                break;
            case UI_WINDOW_PRINTING:
            case UI_WINDOW_WAITING:
                if (keys & B_BUTTON) {
                    state->script_state = SCENE_PHASE_RUN_SCRIPT;
                    gCurrentGameSceneScriptController->script_engine.Push(TELEVISION_INPUT_TURN_OFF);
                } else if (keys & DPAD_UP) {
                    state->script_state = SCENE_PHASE_RUN_SCRIPT;
                    gCurrentGameSceneScriptController->script_engine.Push(TELEVISION_INPUT_UP);
                } else if (keys & DPAD_DOWN) {
                    state->script_state = SCENE_PHASE_RUN_SCRIPT;
                    gCurrentGameSceneScriptController->script_engine.Push(TELEVISION_INPUT_DOWN);
                } else if (keys & DPAD_LEFT) {
                    state->script_state = SCENE_PHASE_RUN_SCRIPT;
                    gCurrentGameSceneScriptController->script_engine.Push(TELEVISION_INPUT_LEFT);
                } else if (keys & DPAD_RIGHT) {
                    state->script_state = SCENE_PHASE_RUN_SCRIPT;
                    gCurrentGameSceneScriptController->script_engine.Push(TELEVISION_INPUT_RIGHT);
                }
                break;
            }
            break;
        }
        case SCENE_PHASE_WAIT_FOR_FADE_OUT:
            if (!IsScreenFading(state->screen_blend.Get())) {
                state->world_display_hidden = true;
                ClearSceneLayers(state);
                state->script_state = SCENE_PHASE_RUN_SCRIPT;
            }
            break;
        case SCENE_PHASE_WAIT_FOR_FADE_IN:
            if (!IsScreenFading(state->screen_blend.Get()))
                state->script_state = SCENE_PHASE_RUN_SCRIPT;
            break;
        case SCENE_PHASE_WAIT_FOR_FRAMES:
            if (--state->wait_frames == 0)
                state->script_state = SCENE_PHASE_RUN_SCRIPT;
            break;
        case SCENE_PHASE_WAIT_FOR_ENTITY:
            if (IsActorAxisMotionComplete(*state->waiting_entity)) {
                state->waiting_entity = nullptr;
                state->script_state = SCENE_PHASE_RUN_SCRIPT;
            }
            break;
        case SCENE_PHASE_WAIT_FOR_CHOICE:
            if (state->talk_window->GetState() != UI_WINDOW_CHOICES) {
                gCurrentGameSceneScriptController->script_engine.Push(state->talk_window->GetChoiceResult());
                state->script_state = SCENE_PHASE_RUN_SCRIPT;
            }
            break;
        case SCENE_PHASE_WAIT_FOR_CAMERA:
            if (state->game_object->IsCameraMovementComplete())
                state->script_state = SCENE_PHASE_RUN_SCRIPT;
            break;
        case SCENE_PHASE_WAIT_FOR_PLAYER_ACTION:
            if (!static_cast<PlayerActor *>(state->game_object->GetEntity(ENTITY_PLAYER))->IsActionActive())
                state->script_state = SCENE_PHASE_RUN_SCRIPT;
            break;
        case SCENE_PHASE_SCREEN_FLASH:
            if (state->screen_flash_frame == ARRAY_COUNT(gScreenFlashBlendStrengths)) {
                state->screen_flash_active = 0;
                state->display.registers.control.dispcnt &= ~DISPCNT_BG0_ON;
                HardwareDisplayRegisterValue value;
                u16 * target = &value.value;
                *target = BLDCNT_TGT1_ALL;
                u16 * staged = SceneHalfword(value.value);
                u16 & control = state->display.registers.blend.control;
                control = *staged;
                *target = 0;
                u16 & alpha = state->display.registers.blend.alpha;
                alpha = *staged;
                state->script_state = SCENE_PHASE_RUN_SCRIPT;
            } else {
                {
                    u16 color = state->screen_flash_color;
                    HardwareDmaQueue * dma = &state->dma_queue;
                    DmaTransferDescriptor fill;
                    fill.SetFill(color, &BG_PLTT_BANKS[0][1], sizeof(u16));
                    DmaTransferDescriptor const * source = SceneFillDescriptor(fill);
                    dma->PushBack(*source);
                }
                state->screen_flash_strength = gScreenFlashBlendStrengths[state->screen_flash_frame];
                HardwareDisplayRegisterValue value;
                value.value = 0x1000 + state->screen_flash_strength;
                u16 & alpha = state->display.registers.blend.alpha;
                alpha = *SceneHalfword(value.value);
                ++state->screen_flash_frame;
            }
            break;
        case SCENE_PHASE_TRANSITION:
            return state->pending_transition;
        case SCENE_PHASE_WAIT_FOR_STAR_SPARKLE:
            if (!HasEntityStarSparkleEffect(state->game_object->GetEntity(ENTITY_EVENT_EFFECT_HOST)))
                state->script_state = SCENE_PHASE_RUN_SCRIPT;
            break;
        case SCENE_PHASE_WAIT_FOR_SUNRISE:
            if (IsEntityNewYearSunriseEffectComplete(state->game_object->GetEntity(ENTITY_EVENT_EFFECT_HOST)))
                state->script_state = SCENE_PHASE_RUN_SCRIPT;
            break;
        case SCENE_PHASE_WAIT_FOR_BGM_INACTIVE:
            if (!state->bgm_player.IsUnpaused())
                state->script_state = SCENE_PHASE_RUN_SCRIPT;
            break;
        }

        if (!busy) {
            GameObjectUpdateContext update;
            GameObjectUpdateContext * context = &update;
            update.input = &input;
            state->game_object->Update(*context);
        }
        if (state->world_display_hidden) {
            u32 black = state->fade_uses_black;
            u32 color = 0xffff;
            if (black)
                color = 0;
            {
                HardwareDmaQueue * dma = &state->dma_queue;
                DmaTransferDescriptor fill;
                fill.SetFill(color, BG_PLTT_BANKS[0], sizeof(u16));
                DmaTransferDescriptor const * source = SceneFillDescriptor(fill);
                dma->PushBack(*source);
            }
        } else {
            GameObjectDrawContext draw;
            HardwareLinkedList * links = &state->links;
            draw.queue = &state->dma_queue;
            draw.display = &state->display;
            draw.sprites = &sprites;
            draw.commands = links;
            state->game_object->Draw(draw);
        }

        MapClockStatusHudWidget * clock = state->time_window.Get();
        if (clock) {
            GameStateSaveImage * save = state->save;
            GameCalendar const * today;
            // Keep the calendar pointer live through the final colon update.
            THUMB_REGISTER_SCOPE(2, today = &save->clock.calendar);

            u32 old_minute = previous.time.clock_minute;
            u32 minute = today->time.clock_minute;
            // Match the register priority of the saved minute.
            THUMB_REGISTER_SCOPE(2, old_minute = static_cast<u8>(old_minute));
            minute = static_cast<u8>(minute);
            if (old_minute != minute) {
                if (static_cast<u8>(minute % 10) == 0) {
                    u32 digits = today->time.clock_minute / 10u * 10;
                    SetMapClockStatusHudMinuteDigits(&clock->content, digits);
                    if (previous.time.clock_hour != today->time.clock_hour) {
                        MapClockStatusHudWidget * hours = state->time_window.Get();
                        u32 displayed_hour = today->time.clock_hour;
                        SetMapClockStatusHudHour(&hours->content, displayed_hour);
                        u32 old_day;
                        // Read the saved day before advancing the weekday calculation.
                        do {
                            old_day = previous.date.GetDay() + 1;
                        } while (0);
                        u32 day = save->clock.calendar.date.GetDay() + 1;
                        if (old_day != day) {
                            clock = state->time_window.Get();
                            u32 year = save->clock.calendar.year.GetCycleYear();
                            u32 season = save->clock.calendar.date.GetSeason();
                            year += 6;
                            GameWeekday weekday(year * 120 + season * 30 + day - 1);
                            u8 day_of_week = weekday.value;
                            SetMapClockStatusHudDayAndWeekday(&clock->content, day, day_of_week);
                            if (previous.date.GetSeason() != save->clock.calendar.date.GetSeason())
                                SetMapClockStatusHudSeason(&state->time_window->content,
                                    save->clock.calendar.date.GetSeason());
                        }
                    }
                }
                MapClockStatusHudWidget * indicator = state->time_window.Get();
                u8 colon = today->time.clock_minute & 1;
                SetMapClockStatusHudColonVisible(&indicator->content, colon);
            }
            MapClockStatusHudWidget * weather = state->time_window.Get();
            u32 const today_weather = state->save->clock.weather_today;
            SetMapClockStatusHudWeather(&weather->content, today_weather);
            ToolStack const & held = state->save->farmer.held_tool;
            if (held.IsEmpty()) {
                ClearMapClockStatusHudToolIcon(&state->time_window->content);
            } else {
                Tool tool = state->save->farmer.GetUpgradedTool(held.GetTool());
                u32 icon = tool.GetIconId();
                SetMapClockStatusHudToolIcon(&state->time_window->content, icon);
            }
        }
        if (!state->screen_flash_active)
            state->screen_blend->Update();
        if (state->script_state == SCENE_PHASE_FIELD) {
            GameSceneScriptQueues & queues = gCurrentGameSceneScriptController->queues;
            if (!RequestsEmpty(queues) && !IsScreenFading(state->screen_blend.Get())) {
                PlayerActor * player = static_cast<PlayerActor *>(state->game_object->GetEntity(ENTITY_PLAYER));
                if (!player || !player->IsClockPausedByAction()) {
                    GameSceneScriptRequest request;
                    if (!QueueEmpty(queues.high_priority))
                        request = TakeFirstRequest(queues.high_priority);
                    else if (!QueueEmpty(queues.normal_priority))
                        request = TakeFirstRequest(queues.normal_priority);
                    else if (!QueueEmpty(queues.low_priority))
                        request = TakeFirstRequest(queues.low_priority);
                    else
                        request.Assign(0, 0);
                    StartSceneEventScript(state, request.script_id, request.context_value);
                }
            }
        }
        UpdateGameSceneHardwareFrame(state, &sprites);
    }
}

GameSceneState::~GameSceneState()
{
    delete memorial_text;
}

char const gText_LoadErrorFallbackNone[] =
#if defined(LANGUAGE_JP)
    "\x82\xC8\x82\xB5"; // "なし"
#else
    "N/A ";
#endif

char const gCppRuntimeError_LoadError[] =
    "Error";

#include FOMT_TEXT_INCLUDE(game_scene_state_2.cc)
