#include "obj_tile_collection.hh"
#include "game_scene.hh"
#include FOMT_TEXT_INCLUDE(game_scene.cc)
#include "obj_palette_collection.hh"
#include "game_state.hh"
#include "constants/characters.h"
#include "constants/entities.h"
#include "hardware_manager.hh"
#include "hardware_context.hh"
#include "entity_actor.hh"
#include "harvest_sprite_actor.hh"
#include "gbaio.h"

#include "game_scene_state.hh"
#include "game_scene_controller.hh"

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
    status |= 8;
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
    GameSceneState * core = new GameSceneState(this, image, GameSceneResumeRequest(2));
    u16 status = core->display.registers.status;
    status |= 8;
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
    u32 map = current->game_object->vfunc_14();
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
        current->script_state = 0x16;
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
        SetEntityUiResource(callback, callback->entry_index, x, y);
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
        current->script_state = 0x17;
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
    if (current->talk_window->GetState() != 3) {
        OpenUiWindow(current->talk_window.Get());
        current->script_state = 0x0E;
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
        current->script_state = 0x0F;
    }
}

void GameScene::ShowTalkMessage(char const * text, u32 rate)
{
    GameSceneState * current = state;
    if (UiStateOwner * window = current->talk_window.Get()) {
        SetUiWindowTextAtSpeedWithVariables(window,
            text, static_cast<u16>(rate), current->text_variables.Get());
        current->script_state = 0x10;
    }
}

void GameScene::TalkTelevisionMessage(char const * text)
{
    GameSceneState * current = state;
    if (UiStateOwner * window = current->talk_window.Get()) {
        SetUiWindowTextAtSpeedWithVariables(window,
            text, 0x40, current->text_variables.Get());
        // Television uses a separate completion state, not slow dialogue.
        current->script_state = 0x11;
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
        Bachelor * boy = current->save->npcs.GetBachelor(id);
        if (boy != nullptr) {
            u32 love = boy->GetLove();
            u32 heart;
            if (love >= LOVE_HEART_RED_MIN) heart = 6;
            else if (love >= LOVE_HEART_ORANGE_MIN) heart = 5;
            else if (love >= LOVE_HEART_YELLOW_MIN) heart = 4;
            else if (love >= LOVE_HEART_GREEN_MIN) heart = 3;
            else if (love >= LOVE_HEART_BLUE_MIN) heart = 2;
            else if (love >= LOVE_HEART_PURPLE_MIN) heart = 1;
            else heart = 0;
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
        current->script_state = 0x14;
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
        current->script_state = 0x14;
    }
}
