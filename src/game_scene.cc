#include "decimal_text.hh"
#include "config.h"
#include "utility/container_algorithms.hh"
#include "obj_tile_collection.hh"
#include "game_scene.hh"
#include FOMT_TEXT_INCLUDE(game_scene.cc)
#include "obj_palette_collection.hh"
#include "scene_menu_transitions.hh"
#include "game_state.hh"
#include "constants/animals.h"
#include "constants/characters.h"
#include "constants/display.h"
#include "constants/entities.h"
#include "constants/festivals.h"
#include "constants/food.h"
#include "constants/global.h"
#include "constants/maps.h"
#include "constants/mines.h"
#include <memory>
#include <new>
#include <stdlib.h>
#include <string.h>
#include "hardware_manager.hh"
#include "hardware_dma.hh"
#include "hardware_dma_queue_storage.hh"
#include "hardware_context.hh"
#include "entity_actor.hh"
#include "npc_entity.hh"
#include "harvest_sprite_actor.hh"
#include "world_prop_entities.hh"
#include "gbaio.h"

#include "game_scene_return.hh"
#include "game_scene_state.hh"
#include "animal_memorial.hh"
#include "game_scene_actions.hh"
#include "game_scene_controller.hh"
#include "scene_reference_page.hh"
#include "scene_diary_transition.hh"
#include "town_map.hh"
#include "farming_tutorial_transition.hh"

template <u32 Capacity>
inline void GameSceneScriptQueue<Capacity>::Push(GameSceneScriptRequest const & request)
{
    if (count < Capacity) {
        new (End()) GameSceneScriptRequest(request);
        ++count;
    }
}

static inline void ApplySceneBgmSettings(GameSceneBgmSettings const & settings, HardwareMusicPlayerSlot * player)
{
    player->InitializeImmediately();
    player->SetTempo(settings.tempo);
    player->SetVolume(settings.volume, 0xFFFF);
    player->SetPitch(settings.pitch, 0xFFFF);
    player->SetPan(settings.pan, 0xFFFF);
    player->SetModulationDepth(settings.modulation_depth, 0xFFFF);
    player->SetLfoSpeed(settings.lfo_speed, 0xFFFF);
}

void UpdateGameSceneHardwareFrame(GameSceneState * state, HardwareSpriteBufferState * buffer)
{
    HardwareDisplayCommand display(&state->display);
    HardwareSpriteBufferCommand sprite(buffer);
    HardwareDmaQueueCommand dma(&state->dma_queue);
    HardwareLinkedList commands;

    commands.Append(&state->links);
    commands.Append(&display);
    commands.Append(&dma);
    commands.Append(&sprite);

    HardwareManagerOwner * manager = &state->manager;
    GetHardwareManagerFrameCommands(manager)->Append(&commands);
    WaitForHardwareVBlank(manager);
    GetHardwareManagerFrameCommands(manager)->Remove(&commands);

    // The temporary list and commands unlink in reverse construction order.
}

GameScene::GameScene(GameStateSaveImage * image, GameSceneResumeRequest const & request)
{
    GameSceneState * core = new GameSceneState(this, image, request);
    u16 status = core->display.registers.status;
    status |= DISPSTAT_VBLANK_INTR;
    core->display.registers.status = status;
    REG_DISPSTAT = status;
    state = core;
    GameSceneScriptController * controller =
        gCurrentGameSceneScriptController;
    controller->script_engine.SetScene(this);
}

#if defined(REGION_US)
GameScene::GameScene(GameStateSaveImage * image)
{
    GameSceneState * core = new GameSceneState(this, image,
        GameSceneResumeRequest(GameSceneResumeRequest::DEFAULT_SCENE_ENTRY));
    u16 status = core->display.registers.status;
    status |= DISPSTAT_VBLANK_INTR;
    core->display.registers.status = status;
    REG_DISPSTAT = status;
    state = core;
    GameSceneScriptController * controller =
        gCurrentGameSceneScriptController;
    controller->script_engine.SetScene(this);
}
#endif

GameScene::~GameScene()
{
    GameSceneScriptController * controller =
        gCurrentGameSceneScriptController;
    controller->script_engine.ClearScene();
    delete state;
}

SceneTransitionOwner GameScene::Run()
{
    return RunGameSceneState(state);
}

void GameScene::SetEntityPosition(u32 id, i32 x, i32 y, u32 facing)
{
    GameSceneState * current = state;
    u32 map = current->game_object->GetCurrentMapId();
    ::RelocateEntityToMap(current, id, map, x, y, facing);
}

i32 GameScene::GetEntityX(u32 id)
{
    AEntity * entity = state->game_object->GetEntity(id);
    i32 value = 0;
    if (entity != nullptr)
        value = entity->GetQ16X();
    return value >> 16;
}

i32 GameScene::GetEntityY(u32 id)
{
    AEntity * entity = state->game_object->GetEntity(id);
    i32 value = 0;
    if (entity != nullptr)
        value = entity->GetQ16Y();
    return value >> 16;
}

void GameScene::SetEntityFacing(u32 id, u32 facing)
{
    AActorEntity * entity = static_cast<AActorEntity *>(state->game_object->GetEntity(id));
    if (entity != nullptr && entity->facing != facing)
        entity->SetAnimFacing(facing);
}

u32 GameScene::GetEntityFacing(u32 id)
{
    AActorEntity * entity = static_cast<AActorEntity *>(state->game_object->GetEntity(id));
    return entity != nullptr ? entity->facing : 0;
}

u32 GameScene::GetEntityMapId(u32 id)
{
    AEntity * entity = state->game_object->GetEntity(id);
    u32 map = MAP_NONE;
    if (entity != nullptr)
        map = entity->GetMap();
    return map;
}

void GameScene::SetEntitySpritePriority(u32 id, u32 priority)
{
    AActorEntity * entity = static_cast<AActorEntity *>(state->game_object->GetEntity(id));
    if (entity != nullptr)
        entity->SetObjPriority(priority);
}

void GameScene::MoveEntityXTo(u32 id, u32 target, i32 speed_q16)
{
    AActorEntity * entity = static_cast<AActorEntity *>(state->game_object->GetEntity(id));
    if (entity != nullptr)
        StartActorXMotion(*entity, target, speed_q16);
}

void GameScene::MoveEntityYTo(u32 id, u32 target, i32 speed_q16)
{
    AActorEntity * entity = static_cast<AActorEntity *>(state->game_object->GetEntity(id));
    if (entity != nullptr)
        StartActorYMotion(*entity, target, speed_q16);
}

void GameScene::WaitForEntityMovement(u32 id)
{
    GameSceneState * current = state;
    AActorEntity * entity = static_cast<AActorEntity *>(current->game_object->GetEntity(id));
    current->waiting_entity = entity;
    if (entity != nullptr)
        current->script_state = SCENE_PHASE_WAIT_FOR_ENTITY;
}

void GameScene::SetEntityAnimation(u32 id, u32 animation)
{
    AActorEntity * entity = static_cast<AActorEntity *>(state->game_object->GetEntity(id));
    if (entity != nullptr && entity->anim_id != animation)
        entity->SetAnim(animation);
}

void GameScene::IgnoreScriptArgument(i32)
{
}

void GameScene::MoveEntityOffMap(u32 id)
{
    AActorEntity * entity = static_cast<AActorEntity *>(state->game_object->GetEntity(id));
    if (entity != nullptr)
        entity->PutOutOfTown();
}

void GameScene::ShowHarvestSpriteEffectAtOffset(u32 id, i32 delta_x, i32 delta_y)
{
    AActorEntity * entity = static_cast<AActorEntity *>(state->game_object->GetEntity(id));
    if (entity != nullptr) {
        // This native callback uses the extended +0x30 selector, not the
        // actor's +0x20 facing. It does not write the actor's coordinates.
        HarvestSpriteActor * callback = static_cast<HarvestSpriteActor *>(entity);
        i32 x = entity->GetQ16X() >> 16;
        i32 y = entity->GetQ16Y() >> 16;
        x += delta_x;
        y += delta_y;
        ShowHarvestSpriteEffect(callback, callback->entry_index, x, y);
    }
}

void GameScene::ShowEntityEmote(u32 id, u32 effect, u32 persistent)
{
    AActorEntity * entity = static_cast<AActorEntity *>(state->game_object->GetEntity(id));
    if (entity != nullptr)
        StartActorSpriteEffect(*entity, effect, persistent != 0);
}

void GameScene::HideEntityEmote(u32 id)
{
    AActorEntity * entity = static_cast<AActorEntity *>(state->game_object->GetEntity(id));
    if (entity != nullptr)
        StopActorSpriteEffect(*entity);
}

void GameScene::SetEntityAuxRenderProfile(u32 id, u32 profile)
{
    AActorEntity * entity = static_cast<AActorEntity *>(state->game_object->GetEntity(id));
    if (entity != nullptr)
        SetActorAuxRenderProfile(*entity, profile);
}

void GameScene::ChangeMap(u32 map, i32 x, i32 y)
{
    GameSceneState * current = state;
    current->game_object->ChangeMap(Location(map, x, y), true);
    RefreshSceneNpcSchedules(current);
}

void GameScene::PanCameraTo(i32 x, i32 y, u32 speed)
{
    state->game_object->PanCameraTo(x, y, speed);
}

void GameScene::WaitForCameraMovement()
{
    GameSceneState * current = state;
    if (!current->game_object->IsCameraMovementComplete())
        current->script_state = SCENE_PHASE_WAIT_FOR_CAMERA;
}

void GameScene::PlayBGM(i32 mode, u32 sequence, GameSceneBgmSettings const & settings)
{
    GameSceneState * current = state;
    StartSceneSong(&current->bgm_player, mode, static_cast<u16>(sequence));
    ApplySceneBgmSettings(settings, &current->bgm_player);
}

void GameScene::StopBGM()
{
    state->bgm_player.Stop();
}

void GameScene::PlaySoundSequence(i32 mode, u32 sequence)
{
    HardwareMusicPlayerSlot * player = state->song_players.FindAvailable();
    StartSceneSong(player, mode, static_cast<u16>(sequence));
}

void GameScene::StopAllSoundSequences()
{
    StopAllHardwareMusicPlayers();
}

static inline void InstallGameTalkWindow(GameSceneTalkWindowOwner & owner, UiStateOwner * next)
{
    GameSceneTalkWindowOwner * slot = &owner;
    UiStateOwner * value = next;
    *slot = value;
}

template<u32 Portrait> static inline void CreateGameTalkWindow(GameSceneTalkWindowOwner & owner)
{
    // Install the window before the temporary resource pools go out of scope.
    InstallGameTalkWindow(owner,
        new UiStateOwner(0, 31, 0, Portrait, ObjTileCollection(), ObjPaletteCollection()));
}

void GameScene::OpenTalkWindow()
{
    GameSceneState * current = state;
    current->time_window = nullptr;
    current->pause_menu_selector = nullptr;
    if (current->talk_window.Get() == nullptr) {
        if (current->world_display_hidden == 0)
            CreateGameTalkWindow<1>(current->talk_window);
        else
            CreateGameTalkWindow<0>(current->talk_window);
    }
    if (current->talk_window->GetState() != UI_WINDOW_READY) {
        OpenUiWindow(current->talk_window.Get());
        current->script_state = SCENE_PHASE_WAIT_FOR_TALK_OPEN;
    }
}

static inline void CreatePlainTalkWindow(GameSceneState * current)
{
    current->talk_window = new UiStateOwner(0, 31, 0, 0, ObjTileCollection(), ObjPaletteCollection());
}

void GameScene::OpenTalkWindowWithoutPortrait()
{
    GameSceneState * current = state;
    current->time_window = nullptr;
    current->pause_menu_selector = nullptr;
    CreatePlainTalkWindow(current);
}

void GameScene::ClearTalkWindowAndHud()
{
    GameSceneState * current = state;
    current->time_window = nullptr;
    current->pause_menu_selector = nullptr;
    current->talk_window = nullptr;
    current->display.registers.control.dispcnt &= ~DISPCNT_BG0_ON;
}

void GameScene::CloseTalkWindow()
{
    GameSceneState * current = state;
    if (UiStateOwner * window = current->talk_window.Get()) {
        CloseUiWindow(window);
        ClearSceneDialogueNameplate(current);
        ClearSceneDialoguePortrait(current);
        HideSceneDialogueHeartIndicator(current);
        current->script_state = SCENE_PHASE_WAIT_FOR_TALK_CLOSE;
    }
}

void GameScene::ShowTalkMessage(char const * text, u32 rate)
{
    GameSceneState * current = state;
    if (UiStateOwner * window = current->talk_window.Get()) {
        SetUiWindowTextAtSpeedWithVariables(window,
            text, static_cast<u16>(rate), current->text_variables.Get());
        current->script_state = SCENE_PHASE_WAIT_FOR_MESSAGE;
    }
}

void GameScene::TalkTelevisionMessage(char const * text)
{
    GameSceneState * current = state;
    if (UiStateOwner * window = current->talk_window.Get()) {
        SetUiWindowTextAtSpeedWithVariables(window,
            text, 0x40, current->text_variables.Get());
        // Television uses a separate completion state, not slow dialogue.
        current->script_state = SCENE_PHASE_WAIT_FOR_TELEVISION;
    }
}

void GameScene::TalkSetNameplateCharacter(u32 id)
{
    GameSceneState * current = state;
    UiStateOwner * window = current->talk_window.Get();
    if (window != nullptr && current->save->display_options.show_nameplate) {
        char const * name = current->save->npcs.GetCharacterName(id);
        SetUiWindowNameplate(window, name);
    }
}

void GameScene::TalkSetNameplateText(char const * text)
{
    GameSceneState * current = state;
    UiStateOwner * window = current->talk_window.Get();
    if (window != nullptr && current->save->display_options.show_nameplate)
        SetUiWindowNameplate(window, text);
}

void GameScene::TalkClearNameplate()
{
    UiStateOwner * window = state->talk_window.Get();
    if (window != nullptr)
        HideUiWindowNameplate(window);
}

void GameScene::TalkSetPortrait(u32 id)
{
    GameSceneState * current = state;
    UiStateOwner * window = current->talk_window.Get();
    if (window != nullptr && current->save->display_options.show_portrait)
        window->ShowPortrait(id);
}

void GameScene::TalkClearPortrait()
{
    UiStateOwner * window = state->talk_window.Get();
    if (window != nullptr)
        HideUiWindowPortrait(window);
}

void GameScene::TalkShowHeartIndicator(u32 id)
{
    GameSceneState * current = state;
    if (current->talk_window.Get() != nullptr &&
        current->save->display_options.show_portrait &&
        id != ENTITY_HARVEST_GODDESS) {
        MarriageCandidate * candidate = current->save->npcs.GetMarriageCandidate(id);
        if (candidate != nullptr) {
            u32 love = candidate->GetLove();
            LoveHeartColor heart;
            if (love >= LOVE_HEART_RED_MIN) heart = LOVE_HEART_RED;
            else if (love >= LOVE_HEART_ORANGE_MIN) heart = LOVE_HEART_ORANGE;
            else if (love >= LOVE_HEART_YELLOW_MIN) heart = LOVE_HEART_YELLOW;
            else if (love >= LOVE_HEART_GREEN_MIN) heart = LOVE_HEART_GREEN;
            else if (love >= LOVE_HEART_BLUE_MIN) heart = LOVE_HEART_BLUE;
            else if (love >= LOVE_HEART_PURPLE_MIN) heart = LOVE_HEART_PURPLE;
            else heart = LOVE_HEART_BLACK;
            current->talk_window->ShowHeartIndicator(heart);
        }
    }
}

void GameScene::TalkHideHeartIndicator()
{
    UiStateOwner * window = state->talk_window.Get();
    if (window != nullptr)
        window->HideHeartIndicator();
}

void GameScene::ShowTalkPromptChoices(char const * prompt, char const * first, char const * second,
    char const * third, char const * fourth)
{
    GameSceneState * current = state;
    // A missing optional row terminates the list, even if later rows exist.
    if (current->talk_window.Get() != nullptr && first != nullptr && second != nullptr) {
        if (third == nullptr) {
            ScriptTextVariableStore * variables = current->text_variables.Get();
            SetUiWindowPromptChoices(current->talk_window.Get(),
                prompt, first, second,
                0, 0, variables);
        } else if (fourth == nullptr) {
            ScriptTextVariableStore * variables = current->text_variables.Get();
            SetUiWindowPromptChoices(current->talk_window.Get(),
                prompt, first, second,
                third, 0, variables);
        } else {
            ScriptTextVariableStore * variables = current->text_variables.Get();
            SetUiWindowPromptChoices(current->talk_window.Get(),
                prompt, first, second,
                third, fourth, variables);
        }
        current->script_state = SCENE_PHASE_WAIT_FOR_CHOICE;
    }
}

void GameScene::ShowTalkChoices(char const * first, char const * second, char const * third,
    char const * fourth, char const * fifth, char const * sixth)
{
    GameSceneState * current = state;
    // A missing optional row terminates the list, even if later rows exist.
    if (current->talk_window.Get() != nullptr && first != nullptr && second != nullptr) {
        if (third == nullptr) {
            ScriptTextVariableStore * variables = current->text_variables.Get();
            SetUiWindowChoices(current->talk_window.Get(), first,
                second, 0, 0, 0, 0, variables);
        } else if (fourth == nullptr) {
            ScriptTextVariableStore * variables = current->text_variables.Get();
            SetUiWindowChoices(current->talk_window.Get(), first,
                second, third, 0, 0, 0, variables);
        } else if (fifth == nullptr) {
            ScriptTextVariableStore * variables = current->text_variables.Get();
            SetUiWindowChoices(current->talk_window.Get(), first,
                second, third, fourth,
                0, 0, variables);
        } else if (sixth == nullptr) {
            ScriptTextVariableStore * variables = current->text_variables.Get();
            SetUiWindowChoices(current->talk_window.Get(), first,
                second, third, fourth,
                fifth, 0, variables);
        } else {
            ScriptTextVariableStore * variables = current->text_variables.Get();
            SetUiWindowChoices(current->talk_window.Get(), first,
                second, third, fourth,
                fifth, sixth, variables);
        }
        current->script_state = SCENE_PHASE_WAIT_FOR_CHOICE;
    }
}

void GameScene::FadeScreen(u32 style, i32 speed, bool fade_out, bool call_scene_hook)
{
    GameSceneState * current = state;
    u32 mode, mosaic;
    switch (style) {
    case SCREEN_FADE_STYLE_BLACK: mode = BLEND_MODE_DARKEN; mosaic = 0; break;
    case SCREEN_FADE_STYLE_WHITE: mode = BLEND_MODE_LIGHTEN; mosaic = 0; break;
    case SCREEN_FADE_STYLE_BLACK_MOSAIC: mode = BLEND_MODE_DARKEN; mosaic = 1; break;
    case SCREEN_FADE_STYLE_WHITE_MOSAIC: mode = BLEND_MODE_LIGHTEN; mosaic = 1; break;
    case SCREEN_FADE_STYLE_MOSAIC: mode = BLEND_MODE_NONE; mosaic = 1; break;
    default: return;
    }
    i16 step;
    switch (speed) {
    case SCREEN_FADE_SPEED_FAST: step = BLEND_STEP_FAST; break;
    case SCREEN_FADE_SPEED_NORMAL: step = BLEND_STEP_NORMAL; break;
    case SCREEN_FADE_SPEED_SLOW: step = BLEND_STEP_SLOW; break;
    default: return;
    }
    // Start the original direction-specific controller and wait state.
    if (fade_out != 0) {
        EndHardwareBlend(current->screen_blend.Get(), step, mode, mosaic);
        current->script_state = SCENE_PHASE_WAIT_FOR_FADE_OUT;
        current->world_display_hidden = 0;
        current->fade_uses_black = mode == BLEND_MODE_DARKEN;
    } else {
        // The third callable uses this same path but suppresses the hook.
        if (call_scene_hook != 0)
            current->game_object->RefreshMapTimeOfDayPalette();
        BeginHardwareBlend(current->screen_blend.Get(), step, mode, mosaic);
        current->script_state = SCENE_PHASE_WAIT_FOR_FADE_IN;
        current->world_display_hidden = fade_out;
        current->fade_uses_black = mode == BLEND_MODE_DARKEN;
        // Keep native halfword writes: these are the DISPCNT and BLDCNT
        // shadows, not an unrelated scene flag word or a 32-bit update.
        WriteHardwareDisplayHalfword(current->display.registers.control.dispcnt,
            ReadHardwareDisplayHalfword(current->display.registers.control.dispcnt)
                | DISPCNT_BG1_ON | DISPCNT_BG2_ON | DISPCNT_BG3_ON);
        if (mode == BLEND_MODE_LIGHTEN)
            WriteHardwareDisplayHalfword(current->display.registers.blend.control,
                ReadHardwareDisplayHalfword(current->display.registers.blend.control) | BLDCNT_EFFECT_LIGHTEN);
        else
            WriteHardwareDisplayHalfword(current->display.registers.blend.control,
                ReadHardwareDisplayHalfword(current->display.registers.blend.control) | BLDCNT_EFFECT_DARKEN);
    }
}

void GameScene::TextVariableSetNumber(u32 slot, i32 value)
{
    GameSceneState * current = state;
    // Preserve the native temporary and regional formatter, without a new clamp.
    char text[52];
    FormatMenuDecimal(value, text, 0);
    current->text_variables->Set(slot, text);
}

void GameScene::TextVariableSetString(u32 slot, char const * text)
{
    state->text_variables->Set(slot, text);
}

void GameScene::TextVariableSetNumberFieldWidth(u32 slot, i32 value, u32 width)
{
    GameSceneState * current = state;
    // Preserve the native temporary and regional formatter, without a new clamp.
    char text[52];
    FormatMenuDecimal(value, text, width);
    current->text_variables->Set(slot, text);
}

void GameScene::JumpToScript(i32 script_id, i32 context_value)
{
    GameSceneState * current = state;
    GameSceneScriptController * controller =
        gCurrentGameSceneScriptController;
    controller->script_engine.LoadById(script_id, context_value);
    SuspendSceneWorldForScript(current);
}

void GameScene::QueueScript(GameSceneScriptRequest const & request, i32 priority)
{
    GameSceneScriptController * controller =
        gCurrentGameSceneScriptController;
    GameSceneScriptQueues & queues = controller->queues;
    switch (priority) {
    case SCRIPT_PRIORITY_HIGH: queues.high_priority.Push(request); break;
    case SCRIPT_PRIORITY_NORMAL: queues.normal_priority.Push(request); break;
    case SCRIPT_PRIORITY_LOW: queues.low_priority.Push(request); break;
    }
}

void GameScene::WaitFrames(i32 frames)
{
    GameSceneState * current = state;
    // Retain only the low halfword. Zero is not an immediate completion.
    current->wait_frames = frames;
    current->script_state = SCENE_PHASE_WAIT_FOR_FRAMES;
}

void GameScene::OpenSupermarketShop()
{
    GameSceneState * current = state;
    GameSceneResumeRequest request(GameSceneResumeRequest::AFTER_SUPERMARKET_SHOP);
    SceneTransitionOwner continuation(new ReturnToGameScene(current->GetSave(), request));
    current->pending_transition = new SupermarketTransition(continuation, current->save);
    current->script_state = SCENE_PHASE_TRANSITION;
}

void GameScene::OpenSupermarketPurchase(i32 item)
{
    GameSceneState * current = state;
    GameSceneResumeRequest request(GameSceneResumeRequest::AFTER_SUPERMARKET_PURCHASE);
    SceneTransitionOwner continuation(new ReturnToGameScene(current->GetSave(), request));
    current->pending_transition = new SupermarketPurchaseTransition(continuation, current->save, item);
    current->script_state = SCENE_PHASE_TRANSITION;
}

void GameScene::OpenWonShop()
{
    GameSceneState * current = state;
    GameSceneResumeRequest request(GameSceneResumeRequest::AFTER_WON_SHOP);
    SceneTransitionOwner continuation(new ReturnToGameScene(current->GetSave(), request));
    current->pending_transition = new WonShopTransition(continuation, current->save);
    current->script_state = SCENE_PHASE_TRANSITION;
}

void GameScene::OpenCarpenterShop()
{
    GameSceneState * current = state;
    GameSceneResumeRequest request(GameSceneResumeRequest::AFTER_CARPENTER_SHOP);
    SceneTransitionOwner continuation(new ReturnToGameScene(current->GetSave(), request));
    current->pending_transition = new CarpenterShopTransition(continuation, current->save);
    current->script_state = SCENE_PHASE_TRANSITION;
}

void GameScene::OpenBlacksmithShop()
{
    GameSceneState * current = state;
    GameSceneResumeRequest request(GameSceneResumeRequest::AFTER_BLACKSMITH_SHOP);
    SceneTransitionOwner continuation(new ReturnToGameScene(current->GetSave(), request));
    current->pending_transition = new BlacksmithShopTransition(continuation, current->save);
    current->script_state = SCENE_PHASE_TRANSITION;
}

void GameScene::OpenClinicShop()
{
    GameSceneState * current = state;
    GameSceneResumeRequest request(GameSceneResumeRequest::AFTER_CLINIC_SHOP);
    SceneTransitionOwner continuation(new ReturnToGameScene(current->GetSave(), request));
    current->pending_transition = new ClinicShopTransition(continuation, current->save);
    current->script_state = SCENE_PHASE_TRANSITION;
}

void GameScene::OpenBeachCafeShop()
{
    GameSceneState * current = state;
    GameSceneResumeRequest request(GameSceneResumeRequest::AFTER_BEACH_CAFE_SHOP);
    SceneTransitionOwner continuation(new ReturnToGameScene(current->GetSave(), request));
    current->pending_transition = new BeachCafeShopTransition(continuation, current->save);
    current->script_state = SCENE_PHASE_TRANSITION;
}

void GameScene::OpenYodelRanchShop()
{
    GameSceneState * current = state;
    GameSceneResumeRequest request(GameSceneResumeRequest::AFTER_YODEL_RANCH_SHOP);
    SceneTransitionOwner continuation(new ReturnToGameScene(current->GetSave(), request));
    current->pending_transition = new YodelRanchShopTransition(continuation, current->save, LIVESTOCK_ENTER_SHOP);
    current->script_state = SCENE_PHASE_TRANSITION;
}

void GameScene::OpenWineryShop()
{
    GameSceneState * current = state;
    GameSceneResumeRequest request(GameSceneResumeRequest::AFTER_WINERY_SHOP);
    SceneTransitionOwner continuation(new ReturnToGameScene(current->GetSave(), request));
    current->pending_transition = new WineryShopTransition(continuation, current->save);
    current->script_state = SCENE_PHASE_TRANSITION;
}

void GameScene::OpenInnShop()
{
    GameSceneState * current = state;
    GameSceneResumeRequest request(GameSceneResumeRequest::AFTER_INN_SHOP);
    SceneTransitionOwner continuation(new ReturnToGameScene(current->GetSave(), request));
    current->pending_transition = new InnShopTransition(continuation, current->save);
    current->script_state = SCENE_PHASE_TRANSITION;
}

void GameScene::OpenPoultryFarmShop()
{
    GameSceneState * current = state;
    GameSceneResumeRequest request(GameSceneResumeRequest::AFTER_POULTRY_FARM_SHOP);
    SceneTransitionOwner continuation(new ReturnToGameScene(current->GetSave(), request));
    current->pending_transition = new PoultryFarmShopTransition(continuation, current->save, POULTRY_ENTER_SHOP);
    current->script_state = SCENE_PHASE_TRANSITION;
}

void GameScene::OpenVanShop()
{
    GameSceneState * current = state;
    GameSceneResumeRequest request(GameSceneResumeRequest::AFTER_SPECIAL_MERCHANT_SHOP);
    SceneTransitionOwner continuation(new ReturnToGameScene(current->GetSave(), request));
    current->pending_transition = new SpecialMerchantShopTransition(continuation, current->save);
    current->script_state = SCENE_PHASE_TRANSITION;
}

void GameScene::OpenGiftWrappingMenu()
{
    GameSceneState * current = state;
    GameSceneResumeRequest request(GameSceneResumeRequest::AFTER_GIFT_WRAPPING);
    SceneTransitionOwner continuation(new ReturnToGameScene(current->GetSave(), request));
    current->pending_transition = new GiftWrappingTransition(continuation, current->save);
    current->script_state = SCENE_PHASE_TRANSITION;
}

void GameScene::ShowReferencePage(i32 page_id)
{
    GameSceneState * current = state;
    GameSceneResumeRequest request(GameSceneResumeRequest::AFTER_REFERENCE_PAGE);
    SceneTransitionOwner continuation(new ReturnToGameScene(current->GetSave(), request));
    current->pending_transition = new ReferencePageTransition(continuation, current->save, page_id);
    current->script_state = SCENE_PHASE_TRANSITION;
}

void GameScene::OpenBookList()
{
    GameSceneState * current = state;
    GameSceneResumeRequest request(GameSceneResumeRequest::AFTER_REFERENCE_PAGE);
    SceneTransitionOwner continuation(new ReturnToGameScene(current->GetSave(), request));
    current->pending_transition = new ReferencePageTransition(
        continuation, current->save, ReferencePageScene::BOOK_LIST);
    current->script_state = SCENE_PHASE_TRANSITION;
}

void GameScene::OpenLetterList()
{
    GameSceneState * current = state;
    GameSceneResumeRequest request(GameSceneResumeRequest::AFTER_REFERENCE_PAGE);
    SceneTransitionOwner continuation(new ReturnToGameScene(current->GetSave(), request));
    current->pending_transition = new ReferencePageTransition(
        continuation, current->save, ReferencePageScene::LETTER_LIST);
    current->script_state = SCENE_PHASE_TRANSITION;
}

void GameScene::OpenCalendar()
{
    GameSceneState * current = state;
    GameSceneResumeRequest request(GameSceneResumeRequest::AFTER_CALENDAR);
    SceneTransitionOwner continuation(new ReturnToGameScene(current->GetSave(), request));
    current->pending_transition = new CalendarTransition(continuation, current->save);
    current->script_state = SCENE_PHASE_TRANSITION;
}

void GameScene::OpenToolChest()
{
    GameSceneState * current = state;
    GameSceneResumeRequest request(GameSceneResumeRequest::AFTER_TOOL_CHEST);
    SceneTransitionOwner continuation(new ReturnToGameScene(current->GetSave(), request));
    current->pending_transition = new ToolChestTransition(continuation, current->save);
    current->script_state = SCENE_PHASE_TRANSITION;
}

void GameScene::OpenRefrigerator()
{
    GameSceneState * current = state;
    GameSceneResumeRequest request(GameSceneResumeRequest::AFTER_REFRIGERATOR);
    SceneTransitionOwner continuation(new ReturnToGameScene(current->GetSave(), request));
    current->pending_transition = new RefrigeratorTransition(continuation, current->save);
    current->script_state = SCENE_PHASE_TRANSITION;
}

void GameScene::OpenShelf()
{
    GameSceneState * current = state;
    GameSceneResumeRequest request(GameSceneResumeRequest::AFTER_SHELF);
    SceneTransitionOwner continuation(new ReturnToGameScene(current->GetSave(), request));
    current->pending_transition = new ShelfTransition(continuation, current->save);
    current->script_state = SCENE_PHASE_TRANSITION;
}

void GameScene::OpenDiary()
{
    GameSceneState * current = state;
    GameSceneResumeRequest request(GameSceneResumeRequest::AFTER_CLOCK);
    SceneTransitionOwner continuation(new ReturnToGameScene(current->GetSave(), request));
    current->pending_transition = new DiaryTransition(current->save, continuation);
    current->script_state = SCENE_PHASE_TRANSITION;
}

void GameScene::OpenCookingMenu()
{
    GameSceneState * current = state;
    GameSceneResumeRequest request(GameSceneResumeRequest::AFTER_COOKING_MENU);
    SceneTransitionOwner continuation(new ReturnToGameScene(current->GetSave(), request));
    current->pending_transition = new CookingTransition(continuation, current->save, false);
    current->script_state = SCENE_PHASE_TRANSITION;
}

void GameScene::OpenRecipeList()
{
    GameSceneState * current = state;
    GameSceneResumeRequest request(GameSceneResumeRequest::AFTER_RECIPE_LIST);
    SceneTransitionOwner continuation(new ReturnToGameScene(current->GetSave(), request));
    current->pending_transition = new CookingTransition(continuation, current->save, true);
    current->script_state = SCENE_PHASE_TRANSITION;
}

void GameScene::RunGameCubeLink()
{
    GameSceneState * current = state;
    GameSceneResumeRequest request(GameSceneResumeRequest::AFTER_GAMECUBE_LINK);
    SceneTransitionOwner continuation(new ReturnToGameScene(current->GetSave(), request));
    current->pending_transition = new GameCubeLinkTransition(continuation, current->save);
    current->script_state = SCENE_PHASE_TRANSITION;
}

void GameScene::RunHarvestSpriteAnimalCareMinigame(i32 sprite_id)
{
    GameSceneState * current = state;
    GameSceneResumeRequest request(GameSceneResumeRequest::AFTER_HARVEST_SPRITE_ANIMAL_CARE_MINIGAME);
    SceneTransitionOwner next(new ReturnToGameScene(current->GetSave(), request));
    current->pending_transition = new HarvestSpriteAnimalCareTransition(next, current->save, sprite_id);
    current->script_state = SCENE_PHASE_TRANSITION;
}

void GameScene::RunHarvestSpriteHarvestingMinigame(i32 sprite_id)
{
    GameSceneState * current = state;
    GameSceneResumeRequest request(GameSceneResumeRequest::AFTER_HARVEST_SPRITE_HARVESTING_MINIGAME);
    SceneTransitionOwner next(new ReturnToGameScene(current->GetSave(), request));
    current->pending_transition = new HarvestSpriteHarvestingTransition(next, current->save, sprite_id);
    current->script_state = SCENE_PHASE_TRANSITION;
}

void GameScene::RunHarvestSpriteWateringMinigame(i32 sprite_id)
{
    GameSceneState * current = state;
    GameSceneResumeRequest request(GameSceneResumeRequest::AFTER_HARVEST_SPRITE_WATERING_MINIGAME);
    SceneTransitionOwner next(new ReturnToGameScene(current->GetSave(), request));
    current->pending_transition = new HarvestSpriteWateringTransition(next, current->save, sprite_id);
    current->script_state = SCENE_PHASE_TRANSITION;
}

void GameScene::StartFarmInheritanceFlashback()
{
    GameSceneState * current = state;
    GameSceneResumeRequest request(GameSceneResumeRequest::AFTER_FARM_INHERITANCE_FLASHBACK);
    SceneTransitionOwner next(new ReturnToGameScene(current->GetSave(), request));
    current->pending_transition = new IntroStoryTransition(next, current->save);
    current->script_state = SCENE_PHASE_TRANSITION;
}

void GameScene::OpenRucksackMenu()
{
    GameSceneState * current = state;
    GameSceneResumeRequest request(GameSceneResumeRequest::AFTER_RUCKSACK_MENU);
    SceneTransitionOwner next(new ReturnToGameScene(current->GetSave(), request));
    current->pending_transition = new RucksackMenuTransition(next, current->save);
    current->script_state = SCENE_PHASE_TRANSITION;
}

void GameScene::OpenTownMap(u8 allow_teleport)
{
    GameSceneState * current = state;
    current->pending_transition = new TownMapTransition(
        allow_teleport ? TOWN_MAP_TELEPORT : TOWN_MAP_FROM_FIELD, current->GetSave());
    current->script_state = SCENE_PHASE_TRANSITION;
}

void GameScene::SelectFestivalAnimal(i32 kind)
{
    GameSceneState * current = state;
    GameSceneResumeRequest request(GameSceneResumeRequest::AFTER_FESTIVAL_ANIMAL_SELECTION);
    SceneTransitionOwner next(new ReturnToGameScene(current->GetSave(), request));
    current->pending_transition = new FestivalAnimalSelectionTransition(next, current->save, kind);
    current->script_state = SCENE_PHASE_TRANSITION;
}

void GameScene::RunStaffCredits()
{
    GameSceneState * current = state;
    GameSceneResumeRequest request(GameSceneResumeRequest::AFTER_STAFF_CREDITS);
    SceneTransitionOwner next(new ReturnToGameScene(current->GetSave(), request));
    current->pending_transition = new StaffCreditsTransition(next);
    current->script_state = SCENE_PHASE_TRANSITION;
}

void GameScene::OpenFarmingTutorial(i32 kind)
{
    GameSceneState * current = state;
    GameSceneResumeRequest request(GameSceneResumeRequest::AFTER_FARMING_TUTORIAL);
    SceneTransitionOwner next(new ReturnToGameScene(current->GetSave(), request));
    current->pending_transition = new FarmingTutorialTransition(next, kind);
    current->script_state = SCENE_PHASE_TRANSITION;
}

void GameScene::OpenNameEntry(i32 kind, i32 target_index)
{
    GameSceneState * current = state;
    GameSceneResumeRequest request(GameSceneResumeRequest::AFTER_NAME_ENTRY);
    SceneTransitionOwner next(new ReturnToGameScene(current->GetSave(), request));
    current->pending_transition = new SavedNameEntryTransition(next, current->save, kind, target_index);
    current->script_state = SCENE_PHASE_TRANSITION;
}

void GameScene::PrepareToolChestMenuTransition()
{
    state->game_object->PrepareToolChestMenuTransition();
}

void GameScene::RestoreAfterToolChestMenu()
{
    state->game_object->RestoreAfterToolChestMenu();
}

void GameScene::PrepareCookingMenuTransition()
{
    state->game_object->PrepareCookingMenuTransition();
}

void GameScene::RestoreAfterCookingMenu()
{
    state->game_object->RestoreAfterCookingMenu();
}

void GameScene::PrepareRecipeMenuTransition()
{
    state->game_object->PrepareRecipeMenuTransition();
}

void GameScene::RestoreAfterRecipeMenu()
{
    state->game_object->RestoreAfterRecipeMenu();
}

void GameScene::RefreshBarnFeedTrough(i32 trough)
{
    state->game_object->RefreshBarnFeedTrough(trough);
}

void GameScene::RefreshChickenFeedTrough(i32 trough)
{
    state->game_object->RefreshChickenFeedTrough(trough);
}

void GameScene::StartShipmentBoxDepositAnimation()
{
    state->game_object->StartShipmentBoxDepositAnimation();
}

bool GameScene::IsPlayerRidingHorse()
{
    return static_cast<PlayerActor *>(state->game_object->GetEntity(ENTITY_PLAYER))->IsRidingHorse();
}

bool GameScene::TryShipPlayerHeldItem()
{
    GameSceneState * current = state;
    bool result;
    if (static_cast<PlayerActor *>(current->game_object->GetEntity(ENTITY_PLAYER))->TryShipHeldItem()) {
        current->script_state = SCENE_PHASE_WAIT_FOR_PLAYER_ACTION;
        result = true;
    } else {
        result = false;
    }
    return result;
}

bool GameScene::SetPlayerHeldItem(RucksackItem const & item, bool wrapped)
{
    GameSceneState * current = state;
    static_cast<PlayerActor *>(current->game_object->GetEntity(ENTITY_PLAYER))->SetHeldItem(item, wrapped);
    current->script_state = SCENE_PHASE_WAIT_FOR_PLAYER_ACTION;
    return true;
}

bool GameScene::GivePlayerBasket()
{
    GameSceneState * current = state;
    static_cast<PlayerActor *>(current->game_object->GetEntity(ENTITY_PLAYER))->GiveBasket();
    current->script_state = SCENE_PHASE_WAIT_FOR_PLAYER_ACTION;
    return true;
}

void GameScene::ThrowPlayerHeldItem()
{
    GameSceneState * current = state;
    static_cast<PlayerActor *>(current->game_object->GetEntity(ENTITY_PLAYER))->ThrowHeldItem();
    current->script_state = SCENE_PHASE_WAIT_FOR_PLAYER_ACTION;
}

void GameScene::UsePlayerHeldItem()
{
    GameSceneState * current = state;
    static_cast<PlayerActor *>(current->game_object->GetEntity(ENTITY_PLAYER))->UseHeldItem();
    current->script_state = SCENE_PHASE_WAIT_FOR_PLAYER_ACTION;
}

void GameScene::ClearPlayerHeldItem()
{
    static_cast<PlayerActor *>(state->game_object->GetEntity(ENTITY_PLAYER))->ClearHeldItem();
}

i32 GameScene::RemoveRecordPlayerAlbum()
{
    return state->game_object->RemoveRecordPlayerAlbum();
}

i32 GameScene::SwapRecordPlayerAlbum(i32 article)
{
    return state->game_object->SwapRecordPlayerAlbum(article);
}

void GameScene::SetEntityEventScript(u32 entity_id, i32 script_id)
{
    AActorEntity * entity = static_cast<AActorEntity *>(state->game_object->GetEntity(entity_id));
    if (entity != nullptr)
        entity->SetEventScript(script_id);
}

void GameScene::ClearEntityEventScript(u32 entity_id)
{
    AActorEntity * entity = static_cast<AActorEntity *>(state->game_object->GetEntity(entity_id));
    if (entity != nullptr)
        entity->SetEventScript(0);
}

void GameScene::SetTelevisionProgram(i32 program)
{
    state->game_object->SetTelevisionProgram(program);
}

void GameScene::EndTelevisionProgram()
{
    state->game_object->EndTelevisionProgram();
}

void GameScene::EnableScriptedNpcControl()
{
    state->save->scripted_npc_control = 1;
}

void GameScene::DisableScriptedNpcControl()
{
    state->save->scripted_npc_control = 0;
}

void GameScene::SetGameTime(GameTime const & time)
{
    GameSceneState * current = state;
    current->game_object->AdvanceClockTo(time);
    if (current->time_window.Get() != nullptr)
        RefreshSceneClock(current);
    RefreshSceneNpcSchedules(current);
}

void GameScene::RunChickenFestivalContest()
{
    GameSceneState * current = state;
    GameSceneResumeRequest request(GameSceneResumeRequest::AFTER_CHICKEN_FESTIVAL_CONTEST);
    SceneTransitionOwner continuation(new ReturnToGameScene(current->GetSave(), request));
    current->pending_transition = new ChickenFestivalContestTransition(continuation, current->save);
    current->script_state = SCENE_PHASE_TRANSITION;
}

void GameScene::RunHorseRace(i32 mode)
{
    GameSceneState * current = state;
    GameSceneResumeRequest request(GameSceneResumeRequest::AFTER_HORSE_RACE);
    SceneTransitionOwner continuation(new ReturnToGameScene(current->GetSave(), request));
    current->pending_transition = new HorseRaceTransition(continuation, current->save,
        mode != FESTIVAL_HORSE_RACE_MODE_BETTING);
    current->script_state = SCENE_PHASE_TRANSITION;
}

void GameScene::OpenHorseRaceMedalExchange()
{
    GameSceneState * current = state;
    GameSceneResumeRequest request(GameSceneResumeRequest::AFTER_HORSE_RACE_MEDAL_EXCHANGE);
    SceneTransitionOwner continuation(new ReturnToGameScene(current->GetSave(), request));
    current->pending_transition = new HorseRaceMedalExchangeTransition(continuation, current->save);
    current->script_state = SCENE_PHASE_TRANSITION;
}

void GameScene::RunFrisbeeGame(bool contest)
{
    GameSceneState * current = state;
    GameSceneResumeRequest request(GameSceneResumeRequest::AFTER_FRISBEE_GAME);
    SceneTransitionOwner continuation(new ReturnToGameScene(current->GetSave(), request));
    current->pending_transition = new FrisbeeTransition(continuation, current->save, contest);
    current->script_state = SCENE_PHASE_TRANSITION;
}

void GameScene::ShowFrisbeeScoreboard()
{
    GameSceneState * current = state;
    GameSceneResumeRequest request(GameSceneResumeRequest::AFTER_FRISBEE_SCOREBOARD);
    SceneTransitionOwner continuation(new ReturnToGameScene(current->GetSave(), request));
    current->pending_transition = new FrisbeeScoreboardTransition(continuation, current->save);
    current->script_state = SCENE_PHASE_TRANSITION;
}

EC GameSceneSongPlayerPool & GetSceneSongPlayerPool(GameScene & scene)
{
    return scene.state->song_players;
}

void GameScene::LightFireplaceAtLocation(i32 map)
{
    static_cast<GameSceneWorld *>(state->game_object.value)->LightFireplaceAtLocation(map);
}

void GameScene::SetVaseArticleId(i32 article)
{
    static_cast<GameSceneWorld *>(state->game_object.value)->SetVaseArticleId(article);
}

void GameScene::BeginEggIncubation(i32 incubator)
{
    GameSceneState * current = state;
    // Storage checks capacity, but the native refresh still receives the
    // original full-width index even when that storage operation rejects it.
    current->save->farm.coop.BeginIncubation(incubator);
    current->game_object->RefreshChickenCoopIncubator(incubator);
}

static inline void GrowFlashDmaQueue(HardwareDmaQueue * queue, DmaTransferDescriptor * position,
    u32 count, DmaTransferDescriptor const * value)
{
    u32 old_size = queue->Size();
    u32 capacity = old_size + std::max(old_size, count);
    DmaTransferDescriptor * replacement = AllocateArrayStorage<DmaTransferDescriptor>(capacity);
    DmaTransferDescriptor * finish = replacement;
    // Reload the queue start after allocation before copying the old entries.
    finish = uninitialized_copy_ptrs(queue->first, position, finish);

    if (count == 1) {
        std::construct(finish, *value);
        ++finish;
    } else {
        finish = uninitialized_fill_n_ptrs(finish, count, *value);
    }
    {
        DmaTransferDescriptor * last = queue->last;
        for (DmaTransferDescriptor * it = queue->first; it != last; ++it)
            it->~DmaTransferDescriptor();
    }
    if (queue->first != nullptr)
        free(queue->first);
    SetArrayStorage(*queue, replacement, finish, replacement + capacity);
}

static inline void QueueFlashDmaFill(HardwareDmaQueue * queue, DmaTransferDescriptor * transfer,
    u32 value, u32 base_address, i32 count, u32 tile = 0)
{
    HardwareDmaQueue * current = queue;
    transfer->SetFill(value, reinterpret_cast<void *>(tile * TILE_SIZE_4BPP + base_address), count);
    DmaTransferDescriptor const * source = transfer;
    if (queue->last != queue->allocation.end) {
        std::construct(queue->last, *source);
        ++queue->last;
    } else {
        GrowFlashDmaQueue(current, queue->last, 1, source);
    }
}

void GameScene::FlashScreenColor(u32 color)
{
    GameSceneState * current = state;
    HardwareDisplayRegisters * registers;
    u16 flags;
    u16 weight;

    // Keep the tile and map parameters together to preserve the DMA spill order.
    u32 video_memory = BG_VRAM;
    u16 tile_index = 488;
    u32 tile_pixels;
    u16 map_entry;
    u32 character_block = 3;
    u32 palette_bank = 0;
    u32 screen_block = 31;

    current->screen_flash_active = 1;
    current->screen_flash_color = color;
    registers = &current->display.registers;
    flags = registers->control.dispcnt;
    registers->control.dispcnt = flags | DISPCNT_BG0_ON;

    {
        HardwareDisplayRegisterValue shadow;
        DmaTransferDescriptor palette;
        shadow.value = BGCNT_CHARBASE(3) | BGCNT_SCREENBASE(31);
        current->display.registers.background_control[0] = shadow.value;
        // The two offset writes each pass through the halfword scratch slot.
        registers->background_scroll[0][0] = shadow.value = 0;
        current->display.registers.background_scroll[0][1] = shadow.value = 0;
        QueueFlashDmaFill(&current->dma_queue, &palette, current->screen_flash_color,
            BG_PLTT + sizeof(u16), sizeof(u16));
    }

    {
        DmaTransferDescriptor transfer;
        // Every pixel uses palette entry 1.
        tile_pixels = 0x11111111u;
        QueueFlashDmaFill(&current->dma_queue, &transfer, tile_pixels,
            video_memory, TILE_SIZE_4BPP, (character_block << 9) + tile_index);

        map_entry = ((palette_bank << 12) & 0xF000) | tile_index;
        QueueFlashDmaFill(&current->dma_queue, &transfer, map_entry | (map_entry << 16),
            (screen_block << 11) + video_memory, 32 * 20 * sizeof(u16));

        // Reuse the DMA temporary's storage after its last queue copy.
        {
            u16 * blend = new (static_cast<void *>(&transfer)) u16;
            *blend = BLDCNT_TGT1_BG0 | (1 << 6)
                | ((BLDCNT_TGT1_ALL & ~BLDCNT_TGT1_BG0) << 8);
            u16 & control = current->display.registers.blend.control;
            control = *blend;

            // Share the initial zero so Thumb loads it after writing BLDCNT.
            u32 zero = 0;
            weight = zero;
            u32 const strength = 16;
            current->screen_flash_strength = strength;
            weight |= strength | (strength << 8);
            *blend = weight;
            current->display.registers.blend.alpha = weight;
            current->screen_flash_frame = zero;
        }
        current->script_state = SCENE_PHASE_SCREEN_FLASH;
    }
}

void GameScene::RebuildMapEntitiesForNewDay()
{
    GameSceneState * current = state;
    current->game_object = nullptr;
    current->save->DayUpdate();
    current->game_object = CreateGameWorld(current->save, current->scene, false);
    current->game_object->RecoverWorldEntitiesForNewDay();
    PlayerActor * player = static_cast<PlayerActor *>(current->game_object->GetEntity(ENTITY_PLAYER));
    GameScenePreservedPlayerLocation & preserved =
        gCurrentGameSceneScriptController->preserved_player_location;
    if (preserved.active != 0) {
        u32 hour = preserved.time.GetHour();
        i32 elapsed = (hour <= 5 ? 6 : 30) - hour;
        player->ChangeStaminaAndFatigue(7 * elapsed, -2 * elapsed);
    }
}

void GameScene::RefreshAllNpcSchedules()
{
    // Re-read the current world for each slot: a refresh can change it.
    GameSceneState * current = state;
    for (u32 id = ENTITY_LILLIA; id <= ENTITY_CHILD; ++id) {
        ANpcEntity * npc = static_cast<ANpcEntity *>(
            current->game_object->GetEntity(id));
        if (npc != nullptr)
            npc->UpdateSchedule(3);
    }
}

void GameScene::ChangePlayerStaminaAndFatigue(i32 stamina_delta, i32 fatigue_delta)
{
    static_cast<PlayerActor *>(state->game_object->GetEntity(
        ENTITY_PLAYER))->ChangeStaminaAndFatigue(stamina_delta, fatigue_delta);
}

void GameScene::CreateFarmHorse(i32 skip_creation, i32 age_stage, i32 map, i32 x, i32 y)
{
    GameSceneState * current = state;
    // The same native guard is also the only reachable facing value (zero).
    if (skip_creation == FALSE) {
        Farm & farm = current->save->farm;
        farm.SetHorse(Horse(ActorLocation(Location(map, x, y), skip_creation),
            static_cast<u32>(age_stage) * Horse::ADULT_AGE_DAYS));
        current->game_object->RebuildEntity(ENTITY_FARM_HORSE);
        AActorEntity * horse = static_cast<AActorEntity *>(current->game_object->GetEntity(ENTITY_FARM_HORSE));
        if (horse != nullptr && !horse->IsNormalUpdateSuspended())
            horse->SuspendNormalUpdates();
    }
}

void GameScene::RemoveFarmHorse(i32 skip_removal, i32 unused_value)
{
    GameSceneState * current = state;
    // The VM consumes unused_value, but the native operation never reads it.
    if (skip_removal == FALSE) {
        current->game_object->RemoveEntity(ENTITY_FARM_HORSE);
        current->save->farm.RemoveHorse();
    }
}

i32 GameScene::GetInteractingAnimalIndex()
{
    return static_cast<PlayerActor *>(state->game_object->GetEntity(
        ENTITY_PLAYER))->GetInteractingAnimalIndex();
}

bool GameScene::IsPlayerHoldingTool()
{
    return static_cast<PlayerActor *>(state->game_object->GetEntity(
        ENTITY_PLAYER))->IsHoldingTool();
}

static inline void RemoveDeadLivestock(GameSceneState * state, i32 life_state)
{
    u32 coop_capacity = state->save->farm.coop.GetCapacity();
    for (u32 slot = 0; slot < coop_capacity; ++slot) {
        Chicken * chicken = state->save->farm.coop.GetChicken(slot);
        if (chicken != nullptr && chicken->GetLifeState() == life_state) {
            state->game_object->RemoveEntity(ENTITY_ANIMAL_CHICKEN_SLOT_1 + slot);
            state->save->farm.coop.RemoveAndRecordLifespan(slot);
        }
    }

    HeldItem * held = &state->save->farmer.held_item;
    if (!IsHeldItemEmpty(held) && held->GetKind() == HELD_ITEM_KIND_CHICKEN) {
        if (state->save->farm.coop.GetChicken(GetHeldChickenSlot(held)) == nullptr)
            ClearHeldItem(&state->save->farmer.held_item);
    }

    u32 barn_capacity = state->save->farm.barn.GetCapacity();
    for (u32 slot = 0; slot < barn_capacity; ++slot) {
        BarnAnimal * animal = state->save->farm.barn.GetBarnAnimal(slot);
        if (animal != nullptr && animal->GetLifeState() == life_state) {
            state->game_object->RemoveEntity(ENTITY_BARN_ANIMAL_SLOT_1 + slot);
            state->save->farm.barn.RemoveAndRecordLifespan(slot);
        }
    }
}

static inline void CopyMemorialControls(
    char (&line_break)[sizeof(gText_AnimalMemorial_LineBreak)],
    char (&pause)[sizeof(gText_AnimalMemorial_Continue)],
    char (&page_break)[sizeof(gText_AnimalMemorial_PageBreak)])
{
    memcpy(line_break, gText_AnimalMemorial_LineBreak, sizeof(line_break));
    memcpy(pause, gText_AnimalMemorial_Continue, sizeof(pause));
    memcpy(page_break, gText_AnimalMemorial_PageBreak, sizeof(page_break));
}

static inline void ShowMemorialText(
    UiStateOwner * window, FixedStr<899> const & message, ScriptTextVariableStore * variables)
{
    SetUiWindowTextAtSpeedWithVariables(window, message, 0x100, variables);
}

static inline void ResetMemorialOwner(FixedStr<899> * & owner, FixedStr<899> * next)
{
    if (next != owner)
        delete owner;
    owner = next;
}

extern "C" void ShowLivestockNeglectDeathSummary(GameScene * scene)
{
    GameSceneState * state = scene->state;
    ResetMemorialOwner(state->memorial_text, nullptr);

    FixedStr<899> message;
    char line_break[sizeof(gText_AnimalMemorial_LineBreak)];
    char pause[sizeof(gText_AnimalMemorial_Continue)];
    char page_break[sizeof(gText_AnimalMemorial_PageBreak)];
    CopyMemorialControls(line_break, pause, page_break);

    FixedStr<899> & prefix = message += gText_AnimalMemorial_Header;
    // Bind the farm name before continuing the prefix to preserve the copy operands.
    char const * const & farm_name = state->save->farm.GetName();
    FixedStr<899> & text = prefix;
    text.operator+=(farm_name)
        .operator+=(gText_AnimalMemorial_FarmSuffix)
        .operator+=(gText_AnimalMemorial_LineBreak)
        .operator+=(gText_AnimalMemorial_PassedAway)
#if defined(REGION_US) && !defined(UNIFY_REGIONS)
        .operator+=(gText_AnimalMemorial_Continue)
#endif
        .operator+=(gText_AnimalMemorial_LineBreak)
        .operator+=(gText_AnimalMemorial_NamesIntro)
        .operator+=(gText_AnimalMemorial_Continue)
        .operator+=(gText_AnimalMemorial_LineBreak)
        .operator+=(gText_AnimalMemorial_PageBreak);
    AppendAnimalMemorialNames(state, LIVESTOCK_LIFE_STATE_DIED_FROM_NEGLECT, message);

    message
        .operator+=(gText_AnimalMemorial_PageBreak)
        .operator+=(gText_AnimalMemorial_PrayerIntro)
        .operator+=(gText_AnimalMemorial_LineBreak)
        .operator+=(gText_AnimalMemorial_PrayerEnding)
        .operator+=(gText_AnimalMemorial_Continue);

    FixedStr<899> * next = new FixedStr<899>(message);
    ResetMemorialOwner(state->memorial_text, next);

    if (UiStateOwner * window = state->talk_window.Get()) {
        ShowMemorialText(window, *next, state->text_variables.Get());
        state->script_state = SCENE_PHASE_WAIT_FOR_MESSAGE;
    }
}

void RemoveLivestockDeadFromNeglect(GameScene * scene)
{
    RemoveDeadLivestock(scene->state, LIVESTOCK_LIFE_STATE_DIED_FROM_NEGLECT);
}

extern "C" void ShowNaturalLivestockDeathSummary(GameScene * scene)
{
    GameSceneState * state = scene->state;
    ResetMemorialOwner(state->memorial_text, nullptr);

    FixedStr<899> message;
    char line_break[sizeof(gText_AnimalMemorial_LineBreak)];
    char pause[sizeof(gText_AnimalMemorial_Continue)];
    char page_break[sizeof(gText_AnimalMemorial_PageBreak)];
    CopyMemorialControls(line_break, pause, page_break);

#if defined(UNIFY_REGIONS) || defined(REGION_JP)
    FixedStr<899> & prefix = message += gText_AnimalMemorial_Header;
#elif defined(REGION_US)
    FixedStr<899> & prefix = message += gText_AnimalMemorial_Header_2;
#endif
    // Bind the farm name before continuing the prefix to preserve the copy operands.
    char const * const & farm_name = state->save->farm.GetName();
    FixedStr<899> & text = prefix;
    text.operator+=(farm_name)
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
        .operator+=(gText_AnimalMemorial_FarmSuffix)
#elif defined(REGION_US)
        .operator+=(gText_AnimalMemorial_FarmSuffix_2)
#endif
        .operator+=(gText_AnimalMemorial_LineBreak)
#if defined(BUGFIX) || defined(REGION_JP)
        .operator+=(gText_AnimalMemorial_PassedNaturalLife)
#elif defined(REGION_US)
        .operator+=(gText_AnimalMemorial_PassedAway)
#endif
        .operator+=(gText_AnimalMemorial_LineBreak)
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
        .operator+=(gText_AnimalMemorial_NamesIntro)
#elif defined(REGION_US)
        .operator+=(gText_AnimalMemorial_NamesIntro_2)
#endif
        .operator+=(gText_AnimalMemorial_Continue)
        .operator+=(gText_AnimalMemorial_LineBreak)
        .operator+=(gText_AnimalMemorial_PageBreak);
    AppendAnimalMemorialNames(state, LIVESTOCK_LIFE_STATE_DIED_NATURALLY, message);

    message
        .operator+=(gText_AnimalMemorial_PageBreak)
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
        .operator+=(gText_AnimalMemorial_PrayerIntro)
        .operator+=(gText_AnimalMemorial_LineBreak)
        .operator+=(gText_AnimalMemorial_PrayerEnding)
#elif defined(REGION_US)
        .operator+=(gText_AnimalMemorial_HappyLife)
        .operator+=(gText_AnimalMemorial_LineBreak)
        .operator+=(gText_AnimalMemorial_NaturalDeathBlessing)
#endif
        .operator+=(gText_AnimalMemorial_Continue);

    FixedStr<899> * next = new FixedStr<899>(message);
    ResetMemorialOwner(state->memorial_text, next);

    if (UiStateOwner * window = state->talk_window.Get()) {
        ShowMemorialText(window, *next, state->text_variables.Get());
        state->script_state = SCENE_PHASE_WAIT_FOR_MESSAGE;
    }
}

void RemoveNaturallyDeadLivestock(GameScene * scene)
{
    RemoveDeadLivestock(scene->state, LIVESTOCK_LIFE_STATE_DIED_NATURALLY);
}

void GameScene::BeginHoldingActorGraphic(i32 animation_id)
{
    // The native player action consumes only the low 16 animation-ID bits.
    u16 animation = animation_id;
    GameSceneState * current = state;
    static_cast<PlayerActor *>(current->game_object->GetEntity(
        ENTITY_PLAYER))->BeginHoldingActorGraphic(animation);
    current->script_state = SCENE_PHASE_WAIT_FOR_PLAYER_ACTION;
}

void GameScene::ObtainPowerBerry()
{
    GameSceneState * current = state;
    static_cast<PlayerActor *>(current->game_object->GetEntity(
        ENTITY_PLAYER))->ObtainPowerBerry();
    current->script_state = SCENE_PHASE_WAIT_FOR_PLAYER_ACTION;
}

void GameScene::ObtainMysticBerry()
{
    GameSceneState * current = state;
    static_cast<PlayerActor *>(current->game_object->GetEntity(
        ENTITY_PLAYER))->ObtainMysticBerry();
    current->script_state = SCENE_PHASE_WAIT_FOR_PLAYER_ACTION;
}

bool GameScene::IsHarvestSpriteDailyWorkComplete(i32 sprite_id)
{
    GameSceneState * current = state;
    // These seven character IDs are also their runtime entity IDs.
    if (static_cast<u32>(sprite_id) - ENTITY_STAID <= ENTITY_TIMID - ENTITY_STAID) {
        AEntity * entity = current->game_object->GetEntity(sprite_id);
        if (entity != nullptr)
            return HasNoAvailableHarvestSpriteWorkTarget(static_cast<HarvestSpriteActor *>(entity));
    }
    return false;
}

i32 GameScene::GetPresentedItemKind()
{
    return static_cast<PlayerActor *>(state->game_object->GetEntity(
        ENTITY_PLAYER))->GetPresentedItemKind();
}

i32 GameScene::GetPresentedItemId()
{
    return static_cast<PlayerActor *>(state->game_object->GetEntity(
        ENTITY_PLAYER))->GetPresentedItemId();
}

i32 GameScene::IsPresentedItemGiftWrapped()
{
    return static_cast<PlayerActor *>(state->game_object->GetEntity(
        ENTITY_PLAYER))->IsPresentedItemGiftWrapped();
}

struct OccupiedMineTiles {
    OccupiedMineTiles() : count(0) {}

    MineFloorPosition * End()
    {
        return slots + count;
    }

    ~OccupiedMineTiles()
    {
        std::destroy(slots, End());
    }

    void Append(i32 column, i32 row)
    {
        MineFloorPosition position;
        position.Set(column, row);
        if (count < ARRAY_COUNT(slots)) {
            new (End()) MineFloorPosition(position);
            ++count;
        }
    }

    u32 count;
    MineFloorPosition slots[MINE_EXCLUDED_POSITION_COUNT];
};

static inline bool IsEntityOnMineFloor(AEntity const * entity, i32 mine_kind, u32 floor)
{
    i32 map = entity->GetMap();
    if (mine_kind == MINE_SPRING && map >= MAP_SPRING_MINE_FLOOR_0
        && map <= MAP_SPRING_MINE_FLOOR_255) {
        if (floor == map - MAP_SPRING_MINE_FLOOR_0)
            return true;
    } else if (mine_kind == MINE_LAKE && map >= MAP_LAKE_MINE_FLOOR_0
        && map <= MAP_LAKE_MINE_FLOOR_255) {
        if (floor == map - MAP_LAKE_MINE_FLOOR_0)
            return true;
    }
    return false;
}

extern "C" void GenerateMineFloorLayout(GameScene * scene, i32 mine_kind, i32 depth)
{
    u32 floor = static_cast<u32>(depth);
    GameSceneState * state = scene->state;
    OccupiedMineTiles positions;

    AEntity * basket = state->game_object->GetEntity(ENTITY_BASKET);
    if (basket != nullptr && IsEntityOnMineFloor(basket, mine_kind, floor)) {
        Box box = basket->GetBox();
        positions.Append(box.x1 / 8, box.y1 / 8);
        positions.Append(box.x2 / 8, box.y1 / 8);
        positions.Append(box.x1 / 8, box.y2 / 8);
        positions.Append(box.x2 / 8, box.y2 / 8);
    }

    AEntity * dog = state->game_object->GetEntity(ENTITY_FARM_DOG);
    if (dog != nullptr && IsEntityOnMineFloor(dog, mine_kind, floor)) {
        Box box = dog->GetBox();
        positions.Append(box.x1 / 8, box.y1 / 8);
        positions.Append(box.x2 / 8, box.y1 / 8);
        positions.Append(box.x1 / 8, box.y2 / 8);
        positions.Append(box.x2 / 8, box.y2 / 8);
    }

    AEntity * ball = state->game_object->GetEntity(ENTITY_BALL);
    if (ball != nullptr && IsEntityOnMineFloor(ball, mine_kind, floor)) {
        Box box = ball->GetBox();
        positions.Append(box.x1 / 8, box.y1 / 8);
        positions.Append(box.x2 / 8, box.y1 / 8);
        positions.Append(box.x1 / 8, box.y2 / 8);
        positions.Append(box.x2 / 8, box.y2 / 8);
    }

    MineFloorPosition const * input = positions.count == 0 ? nullptr : positions.slots;
    state->save->mine_floor.GenerateLayout(mine_kind, floor, input, positions.count);
}

static inline i32 MineCellToPixels(u8 cell, i32 origin)
{
    return cell * (8 << MINE_TILES_PER_CELL_SHIFT) + origin * 8;
}

static inline MineFloorPosition GenerateMineLanding(GameSceneState * state, i32 mine_kind, u32 floor)
{
    OccupiedMineTiles occupied;

    AEntity * basket = state->game_object->GetEntity(ENTITY_BASKET);
    if (basket != nullptr && IsEntityOnMineFloor(basket, mine_kind, floor)) {
        Box box = basket->GetBox();
        occupied.Append(box.x1 / 8, box.y1 / 8);
        occupied.Append(box.x2 / 8, box.y1 / 8);
        occupied.Append(box.x1 / 8, box.y2 / 8);
        occupied.Append(box.x2 / 8, box.y2 / 8);
    }

    AEntity * dog = state->game_object->GetEntity(ENTITY_FARM_DOG);
    if (dog != nullptr && IsEntityOnMineFloor(dog, mine_kind, floor)) {
        Box box = dog->GetBox();
        occupied.Append(box.x1 / 8, box.y1 / 8);
        occupied.Append(box.x2 / 8, box.y1 / 8);
        occupied.Append(box.x1 / 8, box.y2 / 8);
        occupied.Append(box.x2 / 8, box.y2 / 8);
    }

    AEntity * ball = state->game_object->GetEntity(ENTITY_BALL);
    if (ball != nullptr && IsEntityOnMineFloor(ball, mine_kind, floor)) {
        Box box = ball->GetBox();
        occupied.Append(box.x1 / 8, box.y1 / 8);
        occupied.Append(box.x2 / 8, box.y1 / 8);
        occupied.Append(box.x1 / 8, box.y2 / 8);
        occupied.Append(box.x2 / 8, box.y2 / 8);
    }

    MineFloorPosition const * input = nullptr;
    u32 count = occupied.count;
    if (count != 0)
        input = occupied.slots;

    return state->save->mine_floor.GenerateLayout(mine_kind, floor, input, count);
}

extern "C" void DescendMineFloor(GameScene * scene)
{
    GameSceneState * state = scene->state;
    u32 map = state->game_object->GetCurrentMapId();
    MineFloorPosition entrance;
    entrance.Set(0, 0);
    u32 next_map;

    if (map - MAP_SPRING_MINE_FLOOR_0 <= MAP_SPRING_MINE_FLOOR_255 - MAP_SPRING_MINE_FLOOR_0) {
        next_map = map + 1;
        u32 floor = next_map - MAP_SPRING_MINE_FLOOR_0;
        entrance = GenerateMineLanding(state, MINE_SPRING, floor);
    } else if (map - MAP_LAKE_MINE_FLOOR_0 <= MAP_LAKE_MINE_FLOOR_255 - MAP_LAKE_MINE_FLOOR_0) {
        next_map = map + 1;
        u32 floor = next_map - MAP_LAKE_MINE_FLOOR_0;
        entrance = GenerateMineLanding(state, MINE_LAKE, floor);
    } else {
        return;
    }

    i32 x;
    i32 y;
    // The original dispatch keeps a jump table even though all layouts use the same grid.
    switch (state->save->mine_floor.GetLayoutKind()) {
    case MINE_LAYOUT_TOP_FLOOR:
        x = MineCellToPixels(entrance.column, MINE_FIRST_TILE_COLUMN);
        y = MineCellToPixels(entrance.row, MINE_FIRST_TILE_ROW);
        break;
    case MINE_LAYOUT_LARGE:
        x = MineCellToPixels(entrance.column, MINE_FIRST_TILE_COLUMN);
        y = MineCellToPixels(entrance.row, MINE_FIRST_TILE_ROW);
        break;
    case MINE_LAYOUT_MEDIUM:
        x = MineCellToPixels(entrance.column, MINE_FIRST_TILE_COLUMN);
        y = MineCellToPixels(entrance.row, MINE_FIRST_TILE_ROW);
        break;
    case MINE_LAYOUT_SMALL:
        x = MineCellToPixels(entrance.column, MINE_FIRST_TILE_COLUMN);
        y = MineCellToPixels(entrance.row, MINE_FIRST_TILE_ROW);
        break;
    case MINE_LAYOUT_LAKE_B9:
        x = MineCellToPixels(entrance.column, MINE_FIRST_TILE_COLUMN);
        y = MineCellToPixels(entrance.row, MINE_FIRST_TILE_ROW);
        break;
    default:
        return;
    }

    x += 8;
    y += 8;
    state->game_object->ChangeMap(Location(next_map, x, y), true);
    RefreshSceneNpcSchedules(state);
    u8 facing = FACING_DOWN;
    RelocateEntityToMap(state, ENTITY_PLAYER, state->game_object->GetCurrentMapId(), x, y, facing);
}

void GameScene::StartWorldBackgroundMusic()
{
    GameSceneState * current = state;
    HardwareMusicPlayerSlot & player = current->bgm_player;
    u16 sequence = static_cast<GameSceneWorld *>(current->game_object.value)->GetDefaultAudioSequence();
    player.StartIfChangedOrPaused(sequence);
}

bool GameScene::FadeOutBackgroundMusic()
{
    HardwareMusicPlayerSlot & player = state->bgm_player;
    bool requested;
    if (static_cast<u8>(player.IsUnpaused()) != 0) {
        player.FadeOut(5);
        requested = true;
    } else {
        requested = false;
    }
    return requested;
}

FishingCatchResult const * GameScene::GetCaughtFish()
{
    return static_cast<PlayerActor *>(state->game_object->GetEntity(
        ENTITY_PLAYER))->GetCaughtFish();
}

bool GameScene::IsBackgroundMusicActive()
{
    return state->bgm_player.IsUnpaused();
}

void GameScene::CreatePlayerChildEntity()
{
    GameSceneState * current = state;
    GameStateSaveImage * save = current->save;
    save->npcs.CreateChild(save->clock.calendar.date);
    // Refresh may replace the world; resolve the child from the current slot.
    current->game_object->RebuildEntity(ENTITY_CHILD);
    AActorEntity * child = static_cast<AActorEntity *>(current->game_object->GetEntity(ENTITY_CHILD));
    if (child != nullptr && !child->IsNormalUpdateSuspended())
        child->SuspendNormalUpdates();
}

void GameScene::SetContestAnimal(i32 animal_kind, i32 animal_index)
{
    GameSceneState * current = state;
    switch (animal_kind) {
    case ANIMAL_KIND_HORSE:
        current->game_object->RemoveEntity(ENTITY_FARM_HORSE);
        break;
    case ANIMAL_KIND_DOG:
        current->game_object->RemoveEntity(ENTITY_FARM_DOG);
        break;
    case ANIMAL_KIND_COW:
    case ANIMAL_KIND_SHEEP:
        current->save->farm.barn.SetContestAnimalIndex(animal_index);
        current->game_object->RemoveEntity(ENTITY_BARN_ANIMAL_SLOT_1 + static_cast<u32>(animal_index));
        break;
    case ANIMAL_KIND_CHICKEN:
        current->save->farm.coop.SetContestAnimalIndex(animal_index);
        current->game_object->RemoveEntity(ENTITY_ANIMAL_CHICKEN_SLOT_1 + static_cast<u32>(animal_index));
        break;
    }
}

static inline AEntity * SuspendRefreshedContestAnimal(AEntity * entity)
{
    if (entity != nullptr && !entity->IsNormalUpdateSuspended())
        entity->SuspendNormalUpdates();
    return entity;
}

static inline AEntity * RefreshMissingContestAnimal(GameSceneWorldOwner & world, u32 id)
{
    if (world->GetEntity(id) != nullptr)
        return nullptr;
    // Refresh can replace the world instance. Re-read the owner afterwards.
    world->RebuildEntity(id);
    return SuspendRefreshedContestAnimal(world->GetEntity(id));
}

static inline void PlaceReturnedFarmAnimal(AEntity * animal, i32 x, i32 y)
{
    if (animal != nullptr)
        animal->SetLocation(MAP_FARM, x, y);
}

void GameScene::ClearContestAnimal(i32 animal_kind)
{
    GameSceneState * current = state;
    switch (animal_kind) {
    case ANIMAL_KIND_HORSE: {
        AEntity * horse = RefreshMissingContestAnimal(current->game_object, ENTITY_FARM_HORSE);
        PlaceReturnedFarmAnimal(horse, 752, 132);
        break;
    }
    case ANIMAL_KIND_COW:
    case ANIMAL_KIND_SHEEP: {
        i32 slot = current->GetSave()->farm.barn.GetContestAnimalIndex();
        if (slot == ANIMAL_SLOT_NOT_SELECTED)
            break;
        current->GetSave()->farm.barn.ClearContestAnimalIndex();
        u32 entity_id = ENTITY_BARN_ANIMAL_SLOT_1 + slot;
        current->game_object->RebuildEntity(entity_id);
        AEntity * animal = SuspendRefreshedContestAnimal(current->game_object->GetEntity(entity_id));
        Vec2 position = current->GetSave()->farm.barn.GetStallPosition(slot);
        if (animal != nullptr)
            animal->SetLocation(MAP_BARN, position.x, position.y);
        break;
    }
    case ANIMAL_KIND_CHICKEN: {
        i32 slot = current->GetSave()->farm.coop.GetContestAnimalIndex();
        if (slot == ANIMAL_SLOT_NOT_SELECTED)
            break;
        current->GetSave()->farm.coop.ClearContestAnimalIndex();
        u32 entity_id = ENTITY_ANIMAL_CHICKEN_SLOT_1 + slot;
        current->game_object->RebuildEntity(entity_id);
        AEntity * chicken = SuspendRefreshedContestAnimal(current->game_object->GetEntity(entity_id));
        Vec2 position = current->GetSave()->farm.coop.GetStallPosition(slot);
        if (chicken != nullptr)
            chicken->SetLocation(MAP_CHICKEN_COOP, position.x, position.y);
        break;
    }
    case ANIMAL_KIND_DOG: {
        AEntity * dog = RefreshMissingContestAnimal(current->game_object, ENTITY_FARM_DOG);
        PlaceReturnedFarmAnimal(dog, 382, 82);
        break;
    }
    }
}

i32 GameScene::GetContestAnimalIndex(i32 animal_kind)
{
    GameSceneState * current = state;
    i32 result;
    switch (animal_kind) {
    case ANIMAL_KIND_HORSE:
        if (current->save->event_state.spring_horse_race_player_entry_selected
            || current->save->event_state.fall_horse_race_player_entry_selected)
            result = ANIMAL_SLOT_1;
        else
            result = ANIMAL_SLOT_NOT_SELECTED;
        break;
    default:
        result = ANIMAL_SLOT_NOT_SELECTED;
        break;
    case ANIMAL_KIND_DOG:
        if (current->save->event_state.frisbee_tournament_player_dog_entry_selected)
            result = ANIMAL_SLOT_1;
        else
            result = ANIMAL_SLOT_NOT_SELECTED;
        break;
    case ANIMAL_KIND_COW:
    case ANIMAL_KIND_SHEEP:
        result = current->save->farm.barn.GetContestAnimalIndex();
        break;
    case ANIMAL_KIND_CHICKEN:
        result = current->save->farm.coop.GetContestAnimalIndex();
        break;
    }
    return result;
}

void GameScene::OpenDoor(i32 door_index)
{
    state->game_object->OpenDoor(door_index);
}

void GameScene::CloseDoor(i32 door_index)
{
    state->game_object->CloseDoor(door_index);
}

void GameScene::RedrawRucksackShelfAfterPurchase()
{
    state->game_object->RedrawRucksackShelfAfterPurchase();
}

void GameScene::RedrawBlueFeatherShelfAfterPurchase()
{
    state->game_object->RedrawBlueFeatherShelfAfterPurchase();
}

void GameScene::RefreshFarmhouseStocking()
{
    state->game_object->RefreshFarmhouseStocking();
}

void GameScene::CreateNewYearSunriseEffect()
{
    CreateEntityNewYearSunriseEffect(state->game_object->GetEntity(ENTITY_EVENT_EFFECT_HOST));
}

void GameScene::PlayNewYearSunriseEffect()
{
    GameSceneState * current = state;
    PlayEntityNewYearSunriseEffect(current->game_object->GetEntity(ENTITY_EVENT_EFFECT_HOST));
    // The callback may change scene.state; the native write uses this state.
    current->script_state = SCENE_PHASE_WAIT_FOR_SUNRISE;
}

void GameScene::DestroyNewYearSunriseEffect()
{
    DestroyEntityNewYearSunriseEffect(state->game_object->GetEntity(ENTITY_EVENT_EFFECT_HOST));
}

void GameScene::PlayStarSparkleEffect()
{
    GameSceneState * current = state;
    PlayEntityStarSparkleEffect(current->game_object->GetEntity(ENTITY_EVENT_EFFECT_HOST));
    current->script_state = SCENE_PHASE_WAIT_FOR_STAR_SPARKLE;
}

void GameScene::EnterHotSpringBathingState()
{
    static_cast<PlayerActor *>(state->game_object->GetEntity(ENTITY_PLAYER))
        ->EnterHotSpringBathingState();
}

void GameScene::ExitHotSpringBathingState()
{
    static_cast<PlayerActor *>(state->game_object->GetEntity(ENTITY_PLAYER))
        ->ExitHotSpringBathingState();
}

void GameScene::RefreshEntity(i32 entity_id)
{
    // Refresh may replace the world; re-read its current slot afterwards.
    GameSceneWorldOwner & world = state->game_object;
    world->RebuildEntity(entity_id);
    AActorEntity * actor = static_cast<AActorEntity *>(world->GetEntity(entity_id));
    if (actor != nullptr && !actor->IsNormalUpdateSuspended())
        actor->SuspendNormalUpdates();
}

void GameScene::RemoveEntity(i32 entity_id)
{
    state->game_object->RemoveEntity(entity_id);
}

void GameScene::PreservePlayerLocationForNextDay()
{
    GameSceneState * current = state;
    AActorEntity * player = static_cast<AActorEntity *>(current->game_object->GetEntity(ENTITY_PLAYER));
    // Lookup can replace the global controller; resolve it after the call.
    GameScenePreservedPlayerLocation & saved =
        gCurrentGameSceneScriptController->preserved_player_location;
    u32 map = player->GetMap();
    GameStateSaveImage * save = current->save;
    saved.active = 1;
    saved.map = map;
    // The native operation copies all 16 encoded clock bits, not the slot's
    // remaining padding. Preserve unknown bits instead of rebuilding the time.
    memcpy(&saved.time, &save->clock.calendar.time, sizeof(GameTime));
}

void GameScene::ClearPreservedPlayerLocation()
{
    GameScenePreservedPlayerLocation & saved =
        gCurrentGameSceneScriptController->preserved_player_location;
    saved.active = 0;
    saved.map = MAP_NONE;
}

i32 GameScene::GetPreservedPlayerMapId()
{
    // This native query returns the stored map even when active is zero.
    GameScenePreservedPlayerLocation const & saved =
        gCurrentGameSceneScriptController->preserved_player_location;
    return saved.map;
}

static inline Food ChooseRandomMeal(GameSceneState const & current)
{
    // Rice ball and bread are always candidates in addition to learned food.
    u32 choices = current.save->cooking_recipes.CountLearnedFoodRecipes() + RANDOM_MEAL_FIRST_RECIPE;
    u32 selection = rand() % choices;
    switch (selection) {
    case RANDOM_MEAL_RICE_BALL:
        return Food(ITEM_FOOD_RICE_BALL);
    case RANDOM_MEAL_BREAD:
        return Food(ITEM_FOOD_BREAD);
    default:
        selection -= RANDOM_MEAL_FIRST_RECIPE;
        return current.save->cooking_recipes.GetLearnedFoodRecipe(selection).ToFood();
    }
}

void GameScene::EatRandomMeal()
{
    GameSceneState * current = state;
    // Native order obtains the player/vtable before selecting the meal.
    static_cast<PlayerActor *>(current->game_object->GetEntity(ENTITY_PLAYER))
        ->EatFood(ChooseRandomMeal(*current));
    current->script_state = SCENE_PHASE_WAIT_FOR_PLAYER_ACTION;
}

void GameScene::PreparePlayerForScriptedAnimation()
{
    static_cast<PlayerActor *>(state->game_object->GetEntity(ENTITY_PLAYER))
        ->PrepareForScriptedAnimation();
}

void GameScene::RestorePlayerAfterScriptedAnimation()
{
    GameSceneState * current = state;
    static_cast<PlayerActor *>(current->game_object->GetEntity(ENTITY_PLAYER))
        ->RestoreAfterScriptedAnimation();
    current->script_state = SCENE_PHASE_WAIT_FOR_PLAYER_ACTION;
}

void GameScene::CreateEventIcon(i32 slot, i32 x, i32 y, i32 priority, i32 icon_id)
{
    // Preserve native narrowing before obtaining the world dispatch target.
    u16 id = icon_id;
    static_cast<GameSceneWorld *>(state->game_object.value)
        ->CreateEventIcon(slot, x, y, priority, id);
}

void GameScene::RemoveEventIcon(i32 slot)
{
    static_cast<GameSceneWorld *>(state->game_object.value)->RemoveEventIcon(slot);
}

void GameScene::SetPlayerActorUpdateSuspended(i32 suspended)
{
    // Native entry keeps the low byte; do not replace it with bool normalization.
    u8 value = suspended;
    static_cast<PlayerActor *>(state->game_object->GetEntity(ENTITY_PLAYER))
        ->SetUpdateSuspended(value);
}

void GameScene::ShowPlayerHoldingTool(i32 tool_id)
{
    GameSceneState * current = state;
    static_cast<PlayerActor *>(current->game_object->GetEntity(ENTITY_PLAYER))
        ->ShowHoldingTool(tool_id);
    current->script_state = SCENE_PHASE_WAIT_FOR_PLAYER_ACTION;
}

void GameScene::CureAllSickLivestock()
{
    GameSceneState * current = state;
    u32 id = ENTITY_ANIMAL_CHICKEN_SLOT_1;
    // Callbacks can replace the world between animals.
    for (; id <= ENTITY_BARN_ANIMAL_SLOT_16; ++id) {
        AnimalActor * actor = static_cast<AnimalActor *>(
            current->game_object->GetEntity(id));
        if (actor != nullptr && actor->IsSick())
            actor->CureSickness();
    }
}

void GameScene::RelocateEntityToMap(i32 entity_id, u32 map,
    i32 x, i32 y, u32 facing)
{
    i32 target_x = x;
    GameSceneState * current = state;
    u32 target_map = map;
    ApplyEntityLocation(current, entity_id, target_map, target_x, y, facing);
}
