#include "decimal_text.hh"
#include "obj_tile_collection.hh"
#include "game_scene.hh"
#include FOMT_TEXT_INCLUDE(game_scene.cc)
#include "obj_palette_collection.hh"
#include "scene_menu_transitions.hh"
#include "game_state.hh"
#include "constants/characters.h"
#include "constants/display.h"
#include "constants/entities.h"
#include "constants/festivals.h"
#include "hardware_manager.hh"
#include "hardware_context.hh"
#include "entity_actor.hh"
#include "player_actor.hh"
#include "harvest_sprite_actor.hh"
#include "gbaio.h"

#include "game_scene_return.hh"
#include "game_scene_state.hh"
#include "game_scene_actions.hh"
#include "game_scene_controller.hh"
#include "scene_reference_page.hh"
#include "scene_clock_transition.hh"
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

void GameScene::FadeScreen(u32 style, i32 speed, bool fade_out, bool call_scene_hook)
{
    GameSceneState * current = state;
    u32 mode, mosaic;
    switch (style) {
    case SCREEN_FADE_STYLE_BLACK: mode = 2; mosaic = 0; break;
    case SCREEN_FADE_STYLE_WHITE: mode = 1; mosaic = 0; break;
    case SCREEN_FADE_STYLE_BLACK_MOSAIC: mode = 2; mosaic = 1; break;
    case SCREEN_FADE_STYLE_WHITE_MOSAIC: mode = 1; mosaic = 1; break;
    case SCREEN_FADE_STYLE_MOSAIC: mode = 0; mosaic = 1; break;
    default: return;
    }
    i16 step;
    switch (speed) {
    case SCREEN_FADE_SPEED_FAST: step = 0x1112; break;
    case SCREEN_FADE_SPEED_NORMAL: step = 0x0889; break;
    case SCREEN_FADE_SPEED_SLOW: step = 0x0444; break;
    default: return;
    }
    // Start the original direction-specific controller and wait state.
    if (fade_out != 0) {
        EndHardwareBlend(current->screen_blend.Get(), step, mode, mosaic);
        current->script_state = 0x12;
        current->world_display_hidden = 0;
        current->fade_uses_black = mode == 2;
    } else {
        // The third callable uses this same path but suppresses the hook.
        if (call_scene_hook != 0)
            current->game_object->RefreshMapTimeOfDayPalette();
        BeginHardwareBlend(current->screen_blend.Get(), step, mode, mosaic);
        current->script_state = 0x13;
        current->world_display_hidden = fade_out;
        current->fade_uses_black = mode == 2;
        // Keep native halfword writes: these are the DISPCNT and BLDCNT
        // shadows, not an unrelated scene flag word or a 32-bit update.
        WriteHardwareDisplayHalfword(current->display.registers.control.dispcnt,
            ReadHardwareDisplayHalfword(current->display.registers.control.dispcnt)
                | DISPCNT_BG1_ON | DISPCNT_BG2_ON | DISPCNT_BG3_ON);
        if (mode == 1)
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

void GameScene::QueueScript(GameSceneScriptRequest const & request, i32 queue_kind)
{
    GameSceneScriptController * controller =
        gCurrentGameSceneScriptController;
    GameSceneScriptQueue<2> & first = controller->queues.queue_0;
    switch (queue_kind) {
    case 0: first.Push(request); break;
    case 1: controller->queues.queue_1.Push(request); break;
    case 2: controller->queues.queue_2.Push(request); break;
    }
}

void GameScene::WaitFrames(i32 frames)
{
    GameSceneState * current = state;
    // Retain only the low halfword. Zero is not an immediate completion.
    current->wait_frames = frames;
    current->script_state = 0x15;
}

void GameScene::OpenSupermarketShop()
{
    GameSceneState * current = state;
    GameSceneResumeRequest request(GameSceneResumeRequest::AFTER_SUPERMARKET_SHOP);
    SceneTransitionOwner continuation(new ReturnToGameScene(current->GetSave(), request));
    current->pending_transition = new SupermarketTransition(continuation, current->save);
    current->script_state = 0x18;
}

void GameScene::OpenSupermarketPurchase(i32 item)
{
    GameSceneState * current = state;
    GameSceneResumeRequest request(GameSceneResumeRequest::AFTER_SUPERMARKET_PURCHASE);
    SceneTransitionOwner continuation(new ReturnToGameScene(current->GetSave(), request));
    current->pending_transition = new SupermarketPurchaseTransition(continuation, current->save, item);
    current->script_state = 0x18;
}

void GameScene::OpenWonShop()
{
    GameSceneState * current = state;
    GameSceneResumeRequest request(GameSceneResumeRequest::AFTER_WON_SHOP);
    SceneTransitionOwner continuation(new ReturnToGameScene(current->GetSave(), request));
    current->pending_transition = new WonShopTransition(continuation, current->save);
    current->script_state = 0x18;
}

void GameScene::OpenCarpenterShop()
{
    GameSceneState * current = state;
    GameSceneResumeRequest request(GameSceneResumeRequest::AFTER_CARPENTER_SHOP);
    SceneTransitionOwner continuation(new ReturnToGameScene(current->GetSave(), request));
    current->pending_transition = new CarpenterShopTransition(continuation, current->save);
    current->script_state = 0x18;
}

void GameScene::OpenBlacksmithShop()
{
    GameSceneState * current = state;
    GameSceneResumeRequest request(GameSceneResumeRequest::AFTER_BLACKSMITH_SHOP);
    SceneTransitionOwner continuation(new ReturnToGameScene(current->GetSave(), request));
    current->pending_transition = new BlacksmithShopTransition(continuation, current->save);
    current->script_state = 0x18;
}

void GameScene::OpenClinicShop()
{
    GameSceneState * current = state;
    GameSceneResumeRequest request(GameSceneResumeRequest::AFTER_CLINIC_SHOP);
    SceneTransitionOwner continuation(new ReturnToGameScene(current->GetSave(), request));
    current->pending_transition = new ClinicShopTransition(continuation, current->save);
    current->script_state = 0x18;
}

void GameScene::OpenBeachCafeShop()
{
    GameSceneState * current = state;
    GameSceneResumeRequest request(GameSceneResumeRequest::AFTER_BEACH_CAFE_SHOP);
    SceneTransitionOwner continuation(new ReturnToGameScene(current->GetSave(), request));
    current->pending_transition = new BeachCafeShopTransition(continuation, current->save);
    current->script_state = 0x18;
}

void GameScene::OpenYodelRanchShop()
{
    GameSceneState * current = state;
    GameSceneResumeRequest request(GameSceneResumeRequest::AFTER_YODEL_RANCH_SHOP);
    SceneTransitionOwner continuation(new ReturnToGameScene(current->GetSave(), request));
    current->pending_transition = new YodelRanchShopTransition(continuation, current->save, 0);
    current->script_state = 0x18;
}

void GameScene::OpenWineryShop()
{
    GameSceneState * current = state;
    GameSceneResumeRequest request(GameSceneResumeRequest::AFTER_WINERY_SHOP);
    SceneTransitionOwner continuation(new ReturnToGameScene(current->GetSave(), request));
    current->pending_transition = new WineryShopTransition(continuation, current->save);
    current->script_state = 0x18;
}

void GameScene::OpenInnShop()
{
    GameSceneState * current = state;
    GameSceneResumeRequest request(GameSceneResumeRequest::AFTER_INN_SHOP);
    SceneTransitionOwner continuation(new ReturnToGameScene(current->GetSave(), request));
    current->pending_transition = new InnShopTransition(continuation, current->save);
    current->script_state = 0x18;
}

void GameScene::OpenPoultryFarmShop()
{
    GameSceneState * current = state;
    GameSceneResumeRequest request(GameSceneResumeRequest::AFTER_POULTRY_FARM_SHOP);
    SceneTransitionOwner continuation(new ReturnToGameScene(current->GetSave(), request));
    current->pending_transition = new PoultryFarmShopTransition(continuation, current->save, 0);
    current->script_state = 0x18;
}

void GameScene::OpenVanShop()
{
    GameSceneState * current = state;
    GameSceneResumeRequest request(GameSceneResumeRequest::AFTER_SPECIAL_MERCHANT_SHOP);
    SceneTransitionOwner continuation(new ReturnToGameScene(current->GetSave(), request));
    current->pending_transition = new SpecialMerchantShopTransition(continuation, current->save);
    current->script_state = 0x18;
}

void GameScene::OpenGiftWrappingMenu()
{
    GameSceneState * current = state;
    GameSceneResumeRequest request(GameSceneResumeRequest::AFTER_GIFT_WRAPPING);
    SceneTransitionOwner continuation(new ReturnToGameScene(current->GetSave(), request));
    current->pending_transition = new GiftWrappingTransition(continuation, current->save);
    current->script_state = 0x18;
}

void GameScene::ShowReferencePage(i32 page_id)
{
    GameSceneState * current = state;
    GameSceneResumeRequest request(GameSceneResumeRequest::AFTER_REFERENCE_PAGE);
    SceneTransitionOwner continuation(new ReturnToGameScene(current->GetSave(), request));
    current->pending_transition = new ReferencePageTransition(continuation, current->save, page_id);
    current->script_state = 0x18;
}

void GameScene::OpenBookList()
{
    GameSceneState * current = state;
    GameSceneResumeRequest request(GameSceneResumeRequest::AFTER_REFERENCE_PAGE);
    SceneTransitionOwner continuation(new ReturnToGameScene(current->GetSave(), request));
    current->pending_transition = new ReferencePageTransition(
        continuation, current->save, ReferencePageScene::BOOK_LIST);
    current->script_state = 0x18;
}

void GameScene::OpenLetterList()
{
    GameSceneState * current = state;
    GameSceneResumeRequest request(GameSceneResumeRequest::AFTER_REFERENCE_PAGE);
    SceneTransitionOwner continuation(new ReturnToGameScene(current->GetSave(), request));
    current->pending_transition = new ReferencePageTransition(
        continuation, current->save, ReferencePageScene::LETTER_LIST);
    current->script_state = 0x18;
}

void GameScene::OpenCalendar()
{
    GameSceneState * current = state;
    GameSceneResumeRequest request(GameSceneResumeRequest::AFTER_CALENDAR);
    SceneTransitionOwner continuation(new ReturnToGameScene(current->GetSave(), request));
    current->pending_transition = new CalendarTransition(continuation, current->save);
    current->script_state = 0x18;
}

void GameScene::OpenToolChest()
{
    GameSceneState * current = state;
    GameSceneResumeRequest request(GameSceneResumeRequest::AFTER_TOOL_CHEST);
    SceneTransitionOwner continuation(new ReturnToGameScene(current->GetSave(), request));
    current->pending_transition = new ToolChestTransition(continuation, current->save);
    current->script_state = 0x18;
}

void GameScene::OpenRefrigerator()
{
    GameSceneState * current = state;
    GameSceneResumeRequest request(GameSceneResumeRequest::AFTER_REFRIGERATOR);
    SceneTransitionOwner continuation(new ReturnToGameScene(current->GetSave(), request));
    current->pending_transition = new RefrigeratorTransition(continuation, current->save);
    current->script_state = 0x18;
}

void GameScene::OpenShelf()
{
    GameSceneState * current = state;
    GameSceneResumeRequest request(GameSceneResumeRequest::AFTER_SHELF);
    SceneTransitionOwner continuation(new ReturnToGameScene(current->GetSave(), request));
    current->pending_transition = new ShelfTransition(continuation, current->save);
    current->script_state = 0x18;
}

void GameScene::OpenClock()
{
    GameSceneState * current = state;
    GameSceneResumeRequest request(GameSceneResumeRequest::AFTER_CLOCK);
    SceneTransitionOwner continuation(new ReturnToGameScene(current->GetSave(), request));
    current->pending_transition = new ClockTransition(current->save, continuation);
    current->script_state = 0x18;
}

void GameScene::OpenCookingMenu()
{
    GameSceneState * current = state;
    GameSceneResumeRequest request(GameSceneResumeRequest::AFTER_COOKING_MENU);
    SceneTransitionOwner continuation(new ReturnToGameScene(current->GetSave(), request));
    current->pending_transition = new CookingTransition(continuation, current->save, false);
    current->script_state = 0x18;
}

void GameScene::OpenRecipeList()
{
    GameSceneState * current = state;
    GameSceneResumeRequest request(GameSceneResumeRequest::AFTER_RECIPE_LIST);
    SceneTransitionOwner continuation(new ReturnToGameScene(current->GetSave(), request));
    current->pending_transition = new CookingTransition(continuation, current->save, true);
    current->script_state = 0x18;
}

void GameScene::RunGameCubeLink()
{
    GameSceneState * current = state;
    GameSceneResumeRequest request(GameSceneResumeRequest::AFTER_GAMECUBE_LINK);
    SceneTransitionOwner continuation(new ReturnToGameScene(current->GetSave(), request));
    current->pending_transition = new GameCubeLinkTransition(continuation, current->save);
    current->script_state = 0x18;
}

void GameScene::RunHarvestSpriteAnimalCareMinigame(i32 sprite_id)
{
    GameSceneState * current = state;
    GameSceneResumeRequest request(GameSceneResumeRequest::AFTER_HARVEST_SPRITE_ANIMALCARE_MINIGAME);
    SceneTransitionOwner next(new ReturnToGameScene(current->GetSave(), request));
    current->pending_transition = new HarvestSpriteAnimalCareTransition(next, current->save, sprite_id);
    current->script_state = 0x18;
}

void GameScene::RunHarvestSpriteHarvestingMinigame(i32 sprite_id)
{
    GameSceneState * current = state;
    GameSceneResumeRequest request(GameSceneResumeRequest::AFTER_HARVEST_SPRITE_HARVESTING_MINIGAME);
    SceneTransitionOwner next(new ReturnToGameScene(current->GetSave(), request));
    current->pending_transition = new HarvestSpriteHarvestingTransition(next, current->save, sprite_id);
    current->script_state = 0x18;
}

void GameScene::RunHarvestSpriteWateringMinigame(i32 sprite_id)
{
    GameSceneState * current = state;
    GameSceneResumeRequest request(GameSceneResumeRequest::AFTER_HARVEST_SPRITE_WATERING_MINIGAME);
    SceneTransitionOwner next(new ReturnToGameScene(current->GetSave(), request));
    current->pending_transition = new HarvestSpriteWateringTransition(next, current->save, sprite_id);
    current->script_state = 0x18;
}

void GameScene::StartFarmInheritanceFlashback()
{
    GameSceneState * current = state;
    GameSceneResumeRequest request(GameSceneResumeRequest::AFTER_FARM_INHERITANCE_FLASHBACK);
    SceneTransitionOwner next(new ReturnToGameScene(current->GetSave(), request));
    current->pending_transition = new IntroStoryTransition(next, current->save);
    current->script_state = 0x18;
}

void GameScene::OpenRucksackMenu()
{
    GameSceneState * current = state;
    GameSceneResumeRequest request(GameSceneResumeRequest::AFTER_RUCKSACK_MENU);
    SceneTransitionOwner next(new ReturnToGameScene(current->GetSave(), request));
    current->pending_transition = new RucksackMenuTransition(next, current->save);
    current->script_state = 0x18;
}

void GameScene::OpenTownMap(u8 allow_teleport)
{
    GameSceneState * current = state;
    current->pending_transition = new TownMapTransition(allow_teleport ? 2 : 0, current->GetSave());
    current->script_state = 0x18;
}

void GameScene::SelectFestivalAnimal(i32 kind)
{
    GameSceneState * current = state;
    GameSceneResumeRequest request(GameSceneResumeRequest::AFTER_FESTIVAL_ANIMAL_SELECTION);
    SceneTransitionOwner next(new ReturnToGameScene(current->GetSave(), request));
    current->pending_transition = new FestivalAnimalSelectionTransition(next, current->save, kind);
    current->script_state = 0x18;
}

void GameScene::RunStaffCredits()
{
    GameSceneState * current = state;
    GameSceneResumeRequest request(GameSceneResumeRequest::AFTER_STAFF_CREDITS);
    SceneTransitionOwner next(new ReturnToGameScene(current->GetSave(), request));
    current->pending_transition = new StaffCreditsTransition(next);
    current->script_state = 0x18;
}

void GameScene::OpenFarmingTutorial(i32 kind)
{
    GameSceneState * current = state;
    GameSceneResumeRequest request(GameSceneResumeRequest::AFTER_FARMING_TUTORIAL);
    SceneTransitionOwner next(new ReturnToGameScene(current->GetSave(), request));
    current->pending_transition = new FarmingTutorialTransition(next, kind);
    current->script_state = 0x18;
}

void GameScene::OpenNameEntry(i32 kind, i32 target_index)
{
    GameSceneState * current = state;
    GameSceneResumeRequest request(GameSceneResumeRequest::AFTER_NAME_ENTRY);
    SceneTransitionOwner next(new ReturnToGameScene(current->GetSave(), request));
    current->pending_transition = new SavedNameEntryTransition(next, current->save, kind, target_index);
    current->script_state = 0x18;
}

void GameScene::PrepareClockMenuTransition()
{
    state->game_object->PrepareClockMenuTransition();
}

void GameScene::RestoreAfterClockMenu()
{
    state->game_object->RestoreAfterClockMenu();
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
        current->script_state = 0x19;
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
    current->script_state = 0x19;
    return true;
}

bool GameScene::GivePlayerBasket()
{
    GameSceneState * current = state;
    static_cast<PlayerActor *>(current->game_object->GetEntity(ENTITY_PLAYER))->GiveBasket();
    current->script_state = 0x19;
    return true;
}

void GameScene::ThrowPlayerHeldItem()
{
    GameSceneState * current = state;
    static_cast<PlayerActor *>(current->game_object->GetEntity(ENTITY_PLAYER))->ThrowHeldItem();
    current->script_state = 0x19;
}

void GameScene::UsePlayerHeldItem()
{
    GameSceneState * current = state;
    static_cast<PlayerActor *>(current->game_object->GetEntity(ENTITY_PLAYER))->UseHeldItem();
    current->script_state = 0x19;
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
    current->script_state = 0x18;
}

void GameScene::RunHorseRace(i32 mode)
{
    GameSceneState * current = state;
    GameSceneResumeRequest request(GameSceneResumeRequest::AFTER_HORSE_RACE);
    SceneTransitionOwner continuation(new ReturnToGameScene(current->GetSave(), request));
    current->pending_transition = new HorseRaceTransition(continuation, current->save,
        mode != FESTIVAL_HORSE_RACE_MODE_BETTING);
    current->script_state = 0x18;
}

void GameScene::OpenHorseRaceMedalExchange()
{
    GameSceneState * current = state;
    GameSceneResumeRequest request(GameSceneResumeRequest::AFTER_HORSE_RACE_MEDAL_EXCHANGE);
    SceneTransitionOwner continuation(new ReturnToGameScene(current->GetSave(), request));
    current->pending_transition = new HorseRaceMedalExchangeTransition(continuation, current->save);
    current->script_state = 0x18;
}

void GameScene::RunFrisbeeGame(bool contest)
{
    GameSceneState * current = state;
    GameSceneResumeRequest request(GameSceneResumeRequest::AFTER_FRISBEE_GAME);
    SceneTransitionOwner continuation(new ReturnToGameScene(current->GetSave(), request));
    current->pending_transition = new FrisbeeTransition(continuation, current->save, contest);
    current->script_state = 0x18;
}

void GameScene::ShowFrisbeeScoreboard()
{
    GameSceneState * current = state;
    GameSceneResumeRequest request(GameSceneResumeRequest::AFTER_FRISBEE_SCOREBOARD);
    SceneTransitionOwner continuation(new ReturnToGameScene(current->GetSave(), request));
    current->pending_transition = new FrisbeeScoreboardTransition(continuation, current->save);
    current->script_state = 0x18;
}

EC GameSceneSongPlayerPool & GetSceneSongPlayerPool(GameScene & scene)
{
    return scene.state->song_players;
}
