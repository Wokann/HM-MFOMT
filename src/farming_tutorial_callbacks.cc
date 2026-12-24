#pragma implementation "farming_tutorial.hh"
#include "constants/display.h"
#include "constants/entities.h"
#include "mfomt_callables.h"
#include "constants/maps.h"
#include "farming_tutorial.hh"
#include "game_scene_state.hh"
#include "new.hh"
#include "farming_tutorial_player.hh"

template<u32 mode>
static inline void MakeTutorialWindow(GameSceneTalkWindowOwner & window)
{
    void * storage = ::operator new(sizeof(UiStateOwner));
    ObjTileCollection tiles;
    ObjPaletteCollection palettes;
    // Materialize the palette argument separately from its constructor call.
    ObjPaletteCollection * colors = &palettes;
    UiStateOwner * created = new (InPlace, storage) UiStateOwner(0, 31, 0, mode, tiles, *colors);
    // Keep the owner and its new window live across deletion of the old window.
    GameSceneTalkWindowOwner * slot = &window;
    UiStateOwner * replacement = created;
    *slot = replacement;
}

static inline char const * TutorialString(AScriptEngine const & script, u32 index)
{
    // The tutorial accepts the upper bound and has its own error string.
    if (index <= script.string_count)
        return script.string_pool + script.string_offset_table[index];
    return gText_Fallback_Error;
}

static inline i32 OfferTutorialPrompt(FarmingTutorialScene * scene, char const * prompt,
    char const * first, char const * second, char const * third = nullptr, char const * fourth = nullptr)
{
    UiStateOwner * const window = scene->talk_window.Get();
    if (!window || !first || !second)
        return 0;
    if (!third)
        SetUiWindowPromptChoices(window, prompt, first, second, nullptr, nullptr, nullptr);
    else if (!fourth)
        SetUiWindowPromptChoices(window, prompt, first, second, third, nullptr, nullptr);
    else
        SetUiWindowPromptChoices(window, prompt, first, second, third, fourth, nullptr);
    return 1;
}

static inline i32 OfferTutorialChoices(FarmingTutorialScene * scene,
    char const * first, char const * second, char const * third = nullptr, char const * fourth = nullptr,
    char const * fifth = nullptr, char const * sixth = nullptr)
{
    UiStateOwner * const window = scene->talk_window.Get();
    if (!window || !first || !second)
        return 0;
    if (!third)
        SetUiWindowChoices(window, first, second, nullptr, nullptr, nullptr, nullptr, nullptr);
    else if (!fourth)
        SetUiWindowChoices(window, first, second, third, nullptr, nullptr, nullptr, nullptr);
    else if (!fifth)
        SetUiWindowChoices(window, first, second, third, fourth, nullptr, nullptr, nullptr);
    else if (!sixth)
        SetUiWindowChoices(window, first, second, third, fourth, fifth, nullptr, nullptr);
    else
        SetUiWindowChoices(window, first, second, third, fourth, fifth, sixth, nullptr);
    return 1;
}

// Only the AScriptEngine entry invokes this callback. Inline it into the adjusting thunk.
#pragma interface
inline int FarmingTutorialScene::OnCall(int id)
{
    i32 position;
    switch (id) {
    case ScriptCall::OpenTalkWindow: {
        if (!talk_window.Get()) {
            if (!world_hidden)
                MakeTutorialWindow<1>(talk_window);
            else
                MakeTutorialWindow<0>(talk_window);
        }
        if (talk_window->GetState() != UI_WINDOW_READY) {
            OpenUiWindow(talk_window.Get());
            script_state = TUTORIAL_WAIT_WINDOW_OPEN;
        }
        return SCRIPT_YIELD;
    }
    case ScriptCall::CloseTalkWindow: {
        if (UiStateOwner * window = talk_window.Get()) {
            CloseUiWindow(window);
            script_state = TUTORIAL_WAIT_WINDOW_CLOSE;
        }
        return SCRIPT_YIELD;
    }
    case ScriptCall::ShowSlowTalkMessage: {
        u32 index = stack.Top();
        stack.Pop();
        char const * text = TutorialString(*this, index);
        if (UiStateOwner * window = talk_window.Get()) {
            SetUiWindowTextAtSpeed(window, text, 0x40);
            script_state = TUTORIAL_WAIT_MESSAGE;
        }
        return SCRIPT_YIELD;
    }
    case ScriptCall::ShowInstantTalkMessage: {
        u32 index = stack.Top();
        stack.Pop();
        char const * text = TutorialString(*this, index);
        if (UiStateOwner * window = talk_window.Get()) {
            SetUiWindowTextAtSpeed(window, text, 0);
            script_state = TUTORIAL_WAIT_MESSAGE;
        }
        return SCRIPT_YIELD;
    }
    case ScriptCall::ShowTalkMessage: {
        u32 index = stack.Top();
        stack.Pop();
        char const * text = TutorialString(*this, index);
        if (UiStateOwner * window = talk_window.Get()) {
            SetUiWindowTextAtSpeed(window, text, 0x100);
            script_state = TUTORIAL_WAIT_MESSAGE;
        }
        return SCRIPT_YIELD;
    }
    case ScriptCall::ShowTalkPromptWith2Choices: {
        u32 second = stack.Top();
        stack.Pop();
        u32 first = stack.Top();
        stack.Pop();
        u32 prompt = stack.Top();
        stack.Pop();
        if (OfferTutorialPrompt(this,
            TutorialString(*this, prompt),
            TutorialString(*this, first),
            TutorialString(*this, second)))
            script_state = TUTORIAL_WAIT_CHOICE;
        return SCRIPT_YIELD;
    }
    case ScriptCall::ShowTalkPromptWith3Choices: {
        u32 third = stack.Top();
        stack.Pop();
        u32 second = stack.Top();
        stack.Pop();
        u32 first = stack.Top();
        stack.Pop();
        u32 prompt = stack.Top();
        stack.Pop();
        if (OfferTutorialPrompt(this,
            TutorialString(*this, prompt),
            TutorialString(*this, first),
            TutorialString(*this, second),
            TutorialString(*this, third)))
            script_state = TUTORIAL_WAIT_CHOICE;
        return SCRIPT_YIELD;
    }
    case ScriptCall::ShowTalkPromptWith4Choices: {
        u32 fourth = stack.Top();
        stack.Pop();
        u32 third = stack.Top();
        stack.Pop();
        u32 second = stack.Top();
        stack.Pop();
        u32 first = stack.Top();
        stack.Pop();
        u32 prompt = stack.Top();
        stack.Pop();
        if (OfferTutorialPrompt(this,
            TutorialString(*this, prompt),
            TutorialString(*this, first),
            TutorialString(*this, second),
            TutorialString(*this, third),
            TutorialString(*this, fourth)))
            script_state = TUTORIAL_WAIT_CHOICE;
        return SCRIPT_YIELD;
    }
    case ScriptCall::Show2TalkChoices: {
        u32 second = stack.Top();
        stack.Pop();
        u32 first = stack.Top();
        stack.Pop();
        if (OfferTutorialChoices(this,
            TutorialString(*this, first),
            TutorialString(*this, second)))
            script_state = TUTORIAL_WAIT_CHOICE;
        return SCRIPT_YIELD;
    }
    case ScriptCall::Show3TalkChoices: {
        u32 third = stack.Top();
        stack.Pop();
        u32 second = stack.Top();
        stack.Pop();
        u32 first = stack.Top();
        stack.Pop();
        if (OfferTutorialChoices(this,
            TutorialString(*this, first),
            TutorialString(*this, second),
            TutorialString(*this, third)))
            script_state = TUTORIAL_WAIT_CHOICE;
        return SCRIPT_YIELD;
    }
    case ScriptCall::Show4TalkChoices: {
        u32 fourth = stack.Top();
        stack.Pop();
        u32 third = stack.Top();
        stack.Pop();
        u32 second = stack.Top();
        stack.Pop();
        u32 first = stack.Top();
        stack.Pop();
        if (OfferTutorialChoices(this,
            TutorialString(*this, first),
            TutorialString(*this, second),
            TutorialString(*this, third),
            TutorialString(*this, fourth)))
            script_state = TUTORIAL_WAIT_CHOICE;
        return SCRIPT_YIELD;
    }
    case ScriptCall::Show5TalkChoices: {
        u32 fifth = stack.Top();
        stack.Pop();
        u32 fourth = stack.Top();
        stack.Pop();
        u32 third = stack.Top();
        stack.Pop();
        u32 second = stack.Top();
        stack.Pop();
        u32 first = stack.Top();
        stack.Pop();
        if (OfferTutorialChoices(this,
            TutorialString(*this, first),
            TutorialString(*this, second),
            TutorialString(*this, third),
            TutorialString(*this, fourth),
            TutorialString(*this, fifth)))
            script_state = TUTORIAL_WAIT_CHOICE;
        return SCRIPT_YIELD;
    }
    case ScriptCall::Show6TalkChoices: {
        u32 sixth = stack.Top();
        stack.Pop();
        u32 fifth = stack.Top();
        stack.Pop();
        u32 fourth = stack.Top();
        stack.Pop();
        u32 third = stack.Top();
        stack.Pop();
        u32 second = stack.Top();
        stack.Pop();
        u32 first = stack.Top();
        stack.Pop();
        if (OfferTutorialChoices(this,
            TutorialString(*this, first),
            TutorialString(*this, second),
            TutorialString(*this, third),
            TutorialString(*this, fourth),
            TutorialString(*this, fifth),
            TutorialString(*this, sixth)))
            script_state = TUTORIAL_WAIT_CHOICE;
        return SCRIPT_YIELD;
    }
    case ScriptCall::WaitFrames: {
        wait_frames = stack.Top();
        stack.Pop();
        script_state = TUTORIAL_WAIT_FRAMES;
        return SCRIPT_YIELD;
    }
    case ScriptCall::FadeOutScreen: {
        i32 speed = stack.Top();
        stack.Pop();
        u32 effect = stack.Top();
        stack.Pop();
        u32 mode;
        u32 mosaic;
        // Invalid parameters yield without starting a fade. Keep the common exit local.
        switch (effect) {
        case SCREEN_FADE_STYLE_BLACK:
            mode = BLEND_MODE_DARKEN;
            mosaic = 0;
            break;
        case SCREEN_FADE_STYLE_WHITE:
            mode = BLEND_MODE_LIGHTEN;
            mosaic = 0;
            break;
        case SCREEN_FADE_STYLE_BLACK_MOSAIC:
            mode = BLEND_MODE_DARKEN;
            mosaic = 1;
            break;
        case SCREEN_FADE_STYLE_WHITE_MOSAIC:
            mode = BLEND_MODE_LIGHTEN;
            mosaic = 1;
            break;
        case SCREEN_FADE_STYLE_MOSAIC:
            mode = BLEND_MODE_NONE;
            mosaic = 1;
            break;
        default:
            goto finish_fade_out;
        }
        i32 step;
        switch (speed) {
        case SCREEN_FADE_SPEED_FAST:
            step = BLEND_STEP_FAST;
            break;
        case SCREEN_FADE_SPEED_NORMAL:
            step = BLEND_STEP_NORMAL;
            break;
        case SCREEN_FADE_SPEED_SLOW:
            step = BLEND_STEP_SLOW;
            break;
        default:
            goto finish_fade_out;
        }
        screen_blend->End(step, mode, mosaic);
        script_state = TUTORIAL_WAIT_FADE_OUT;
        world_hidden = 0;
        fade_to_black = mode == BLEND_MODE_DARKEN;
    finish_fade_out:
        return SCRIPT_YIELD;
    }
    case ScriptCall::FadeInScreen: {
        i32 speed = stack.Top();
        stack.Pop();
        u32 effect = stack.Top();
        stack.Pop();
        u32 mode;
        u32 mosaic;
        // Invalid parameters yield without starting a fade. Keep the common exit local.
        switch (effect) {
        case SCREEN_FADE_STYLE_BLACK:
            mode = BLEND_MODE_DARKEN;
            mosaic = 0;
            break;
        case SCREEN_FADE_STYLE_WHITE:
            mode = BLEND_MODE_LIGHTEN;
            mosaic = 0;
            break;
        case SCREEN_FADE_STYLE_BLACK_MOSAIC:
            mode = BLEND_MODE_DARKEN;
            mosaic = 1;
            break;
        case SCREEN_FADE_STYLE_WHITE_MOSAIC:
            mode = BLEND_MODE_LIGHTEN;
            mosaic = 1;
            break;
        case SCREEN_FADE_STYLE_MOSAIC:
            mode = BLEND_MODE_NONE;
            mosaic = 1;
            break;
        default:
            goto finish_fade_in;
        }
        i32 step;
        switch (speed) {
        case SCREEN_FADE_SPEED_FAST:
            step = BLEND_STEP_FAST;
            break;
        case SCREEN_FADE_SPEED_NORMAL:
            step = BLEND_STEP_NORMAL;
            break;
        case SCREEN_FADE_SPEED_SLOW:
            step = BLEND_STEP_SLOW;
            break;
        default:
            goto finish_fade_in;
        }
        screen_blend->Begin(step, mode, mosaic);
        script_state = TUTORIAL_WAIT_FADE_IN;
        world_hidden = 0;
        fade_to_black = mode == BLEND_MODE_DARKEN;
        {
            HardwareCoreState * const * hardware = &state;
            u16 * control = &GetHardwareDisplayState(hardware)->registers.control.dispcnt;
            *control = GetHardwareDisplayState(hardware)->registers.control.dispcnt
                | DISPCNT_BG1_ON | DISPCNT_BG2_ON | DISPCNT_BG3_ON;
            if (mode == BLEND_MODE_LIGHTEN) {
                u16 * blend = &GetHardwareDisplayState(hardware)->registers.blend.control;
                *blend = GetHardwareDisplayState(hardware)->registers.blend.control
                    | BLDCNT_EFFECT_LIGHTEN;
            } else {
                u16 * blend = &GetHardwareDisplayState(hardware)->registers.blend.control;
                *blend = GetHardwareDisplayState(hardware)->registers.blend.control
                    | BLDCNT_EFFECT_DARKEN;
            }
        }
    finish_fade_in:
        return SCRIPT_YIELD;
    }
    case ScriptCall::ChangeMap: {
        u32 y = stack.Top();
        stack.Pop();
        u32 x = stack.Top();
        stack.Pop();
        u32 map = stack.Top();
        stack.Pop();
        game_object->ChangeMap(Location(map, x, y));
        break;
    }
    case ScriptCall::PanCameraTo: {
        i32 speed = stack.Top();
        stack.Pop();
        u32 y = stack.Top();
        stack.Pop();
        u32 x = stack.Top();
        stack.Pop();
        game_object->PanCameraTo(x, y, speed);
        break;
    }
    case ScriptCall::WaitForCameraMovement: {
        if (!game_object->IsCameraMovementComplete())
            script_state = TUTORIAL_WAIT_CAMERA_MOVEMENT;
        return SCRIPT_YIELD;
    }
    case ScriptCall::PlayBGM: {
        u32 song = stack.Top();
        stack.Pop();
        u32 mode = stack.Top();
        stack.Pop();
        StartSceneSong(&music_player_0, mode, song);
        break;
    }
    case ScriptCall::StopBGM: {
        music_player_0.Stop();
        break;
    }
    case ScriptCall::PlaySoundSequence: {
        u32 song = stack.Top();
        stack.Pop();
        u32 mode = stack.Top();
        stack.Pop();
        HardwareMusicPlayerSlot * player = song_players.FindAvailable();
        StartSceneSong(player, mode, song);
        break;
    }
    case ScriptCall::StopAllSoundSequences: {
        StopAllHardwareMusicPlayers();
        break;
    }
    case ScriptCall::SetEntityPosition: {
        u32 facing = stack.Top();
        stack.Pop();
        u32 y = stack.Top();
        stack.Pop();
        u32 x = stack.Top();
        stack.Pop();
        u32 entity_id = stack.Top();
        stack.Pop();
        AActorEntity * actor = static_cast<AActorEntity *>(game_object->GetEntity(entity_id));
        if (actor) {
            ActorLocation target;
            Location location(game_object->GetCurrentMapId(), x, y);
            // Copy the six-byte location before writing the facing byte.
            ActorLocation * destination = &target;
            static_cast<Location &>(*destination) = location;
            destination->facing = facing;
            actor->SetLocation(target);
            actor->SuspendNormalUpdates();
        }
        break;
    }
    case ScriptCall::SetTutorialActorRenderProfile: {
        u32 offset_kind = stack.Top();
        stack.Pop();
        u32 profile = stack.Top();
        stack.Pop();
        u32 entity_id = stack.Top();
        stack.Pop();
        AActorEntity * actor = static_cast<AActorEntity *>(game_object->GetEntity(entity_id));
        if (actor) {
            SetActorAuxRenderProfile(*actor, profile);
            SetActorEffectOffsetKind(*actor, offset_kind);
        }
        break;
    }
    case ScriptCall::GetEntityX: {
        u32 entity_id = stack.Top();
        stack.Pop();
        AActorEntity * actor = static_cast<AActorEntity *>(game_object->GetEntity(entity_id));
        position = 0;
        if (actor)
            position = actor->GetQ16X();
    }
    push_coordinate:
        // Both axes share the conversion. Keep the shifted value live for the stack write.
        do {
            i32 coordinate = position >> 16;
            stack.Push(coordinate);
        } while (0);
        break;
    case ScriptCall::GetEntityY: {
        u32 entity_id = stack.Top();
        stack.Pop();
        AActorEntity * actor = static_cast<AActorEntity *>(game_object->GetEntity(entity_id));
        position = 0;
        if (actor)
            position = actor->GetQ16Y();
        // Use the same Q16 conversion and push as the X query.
        goto push_coordinate;
    }
    case ScriptCall::SetEntityFacing: {
        u32 facing = stack.Top();
        stack.Pop();
        u32 entity_id = stack.Top();
        stack.Pop();
        AActorEntity * actor = static_cast<AActorEntity *>(game_object->GetEntity(entity_id));
        if (actor && actor->GetFacing() != facing)
            actor->SetAnimFacing(facing);
        break;
    }
    case ScriptCall::GetEntityFacing: {
        u32 entity_id = stack.Top();
        stack.Pop();
        AActorEntity * actor = static_cast<AActorEntity *>(game_object->GetEntity(entity_id));
        stack.Push(actor ? actor->GetFacing() : 0);
        break;
    }
    case ScriptCall::MoveEntityXTo: {
        i32 speed = stack.Top();
        stack.Pop();
        u32 target = stack.Top();
        stack.Pop();
        u32 entity_id = stack.Top();
        stack.Pop();
        AActorEntity * actor = static_cast<AActorEntity *>(game_object->GetEntity(entity_id));
        if (actor)
            StartActorXMotion(*actor, target, speed << 16);
        break;
    }
    case ScriptCall::MoveEntityYTo: {
        i32 speed = stack.Top();
        stack.Pop();
        u32 target = stack.Top();
        stack.Pop();
        u32 entity_id = stack.Top();
        stack.Pop();
        AActorEntity * actor = static_cast<AActorEntity *>(game_object->GetEntity(entity_id));
        if (actor)
            StartActorYMotion(*actor, target, speed << 16);
        break;
    }
    case ScriptCall::MoveEntityXToQ16: {
        i32 speed = stack.Top();
        stack.Pop();
        u32 target = stack.Top();
        stack.Pop();
        u32 entity_id = stack.Top();
        stack.Pop();
        AActorEntity * actor = static_cast<AActorEntity *>(game_object->GetEntity(entity_id));
        if (actor)
            StartActorXMotion(*actor, target, speed);
        break;
    }
    case ScriptCall::MoveEntityYToQ16: {
        i32 speed = stack.Top();
        stack.Pop();
        u32 target = stack.Top();
        stack.Pop();
        u32 entity_id = stack.Top();
        stack.Pop();
        AActorEntity * actor = static_cast<AActorEntity *>(game_object->GetEntity(entity_id));
        if (actor)
            StartActorYMotion(*actor, target, speed);
        break;
    }
    case ScriptCall::WaitForEntityMovement: {
        u32 entity_id = stack.Top();
        stack.Pop();
        AActorEntity * actor = static_cast<AActorEntity *>(game_object->GetEntity(entity_id));
        waiting_entity = actor;
        if (actor)
            script_state = TUTORIAL_WAIT_ENTITY_MOVEMENT;
        return SCRIPT_YIELD;
    }
    case ScriptCall::SetEntityAnimation: {
        u32 animation = stack.Top();
        stack.Pop();
        u32 entity_id = stack.Top();
        stack.Pop();
        AActorEntity * actor = static_cast<AActorEntity *>(game_object->GetEntity(entity_id));
        if (actor && actor->GetAnim() != animation)
            actor->SetAnim(animation);
        break;
    }
    case ScriptCall::IgnoreScriptArgument: {
        stack.Pop();
        break;
    }
    case ScriptCall::MoveEntityOffMap: {
        u32 entity_id = stack.Top();
        stack.Pop();
        AActorEntity * actor = static_cast<AActorEntity *>(game_object->GetEntity(entity_id));
        if (actor)
            actor->SetMap(MAP_NONE);
        break;
    }
    case ScriptCall::ShowEntityEmote: {
        u32 persistent = stack.Top();
        stack.Pop();
        u32 effect = stack.Top();
        stack.Pop();
        u32 entity_id = stack.Top();
        stack.Pop();
        AActorEntity * actor = static_cast<AActorEntity *>(game_object->GetEntity(entity_id));
        if (actor)
            StartActorSpriteEffect(*actor, effect, persistent != 0);
        break;
    }
    case ScriptCall::HideEntityEmote: {
        u32 entity_id = stack.Top();
        stack.Pop();
        AActorEntity * actor = static_cast<AActorEntity *>(game_object->GetEntity(entity_id));
        if (actor)
            StopActorSpriteEffect(*actor);
        break;
    }
    case ScriptCall::JumpToScript: {
        u32 script_id = stack.Top();
        stack.Pop();
        Load(gEventScriptTable[script_id]);
        break;
    }
    case ScriptCall::StartShipmentBoxDepositAnimation: {
        game_object->StartShipmentBoxDepositAnimation();
        break;
    }
    case ScriptCall::FillBarnFeedTrough: {
        u32 trough = stack.Top();
        stack.Pop();
        game_object->RefreshBarnFeedTrough(trough);
        break;
    }
    case ScriptCall::FillChickenFeedTrough: {
        u32 trough = stack.Top();
        stack.Pop();
        game_object->RefreshChickenFeedTrough(trough);
        break;
    }
    case ScriptCall::BeginEggIncubation: {
        u32 slot = stack.Top();
        stack.Pop();
        game_object->RefreshChickenCoopIncubator(slot);
        break;
    }
    case ScriptCall::SetTutorialFieldPlot: {
        u32 stage = stack.Top();
        stack.Pop();
        u32 type = stack.Top();
        stack.Pop();
        u32 soil = stack.Top();
        stack.Pop();
        u32 y = stack.Top();
        stack.Pop();
        u32 x = stack.Top();
        stack.Pop();
        game_object->SetPlot(x, y, FieldPlot(soil, type, stage));
        break;
    }
    case ScriptCall::SpawnTutorialFieldEffect: {
        u32 kind = stack.Top();
        stack.Pop();
        u32 y = stack.Top();
        stack.Pop();
        u32 x = stack.Top();
        stack.Pop();
        game_object->SpawnEffect(x, y, kind);
        break;
    }
    case ScriptCall::PlaceTutorialEgg: {
        u32 index = stack.Top();
        stack.Pop();
        u32 y = stack.Top();
        stack.Pop();
        u32 x = stack.Top();
        stack.Pop();
        AEntity * entity = game_object->GetEntity(index + ENTITY_TUTORIAL_EGG_SLOT_1);
        if (entity)
            entity->SetLocation(game_object->GetCurrentMapId(), x, y);
        break;
    }
    case ScriptCall::HideTutorialEgg: {
        u32 index = stack.Top();
        stack.Pop();
        AEntity * entity = game_object->GetEntity(index + ENTITY_TUTORIAL_EGG_SLOT_1);
        if (entity)
            entity->SetLocation(MAP_NONE, 0, 0);
        break;
    }
    case ScriptCall::ShowPlayerHoldingTool: {
        u32 tool = stack.Top();
        stack.Pop();
        FarmingTutorialPlayer * player = static_cast<FarmingTutorialPlayer *>(
            game_object->GetEntity(ENTITY_TUTORIAL_PLAYER));
        player->ShowHoldingTool(tool);
        script_state = TUTORIAL_WAIT_PLAYER_ACTION;
        return SCRIPT_YIELD;
    }
    case ScriptCall::SetPlayerHeldFood: {
        u32 food = stack.Top();
        stack.Pop();
        FarmingTutorialPlayer * player = static_cast<FarmingTutorialPlayer *>(
            game_object->GetEntity(ENTITY_TUTORIAL_PLAYER));
        player->BeginHoldingGraphic(Food(food).GetIconId(), false);
        script_state = TUTORIAL_WAIT_PLAYER_ACTION;
        return SCRIPT_YIELD;
    }
    case ScriptCall::BeginHoldingActorGraphic: {
        u32 graphic = stack.Top();
        stack.Pop();
        FarmingTutorialPlayer * player = static_cast<FarmingTutorialPlayer *>(
            game_object->GetEntity(ENTITY_TUTORIAL_PLAYER));
        player->BeginHoldingGraphic(graphic, true);
        script_state = TUTORIAL_WAIT_PLAYER_ACTION;
        return SCRIPT_YIELD;
    }
    case ScriptCall::SetPlayerHeldArticle: {
        u32 article = stack.Top();
        stack.Pop();
        FarmingTutorialPlayer * player = static_cast<FarmingTutorialPlayer *>(
            game_object->GetEntity(ENTITY_TUTORIAL_PLAYER));
        player->BeginHoldingGraphic(Article(article).GetIconId(), false);
        script_state = TUTORIAL_WAIT_PLAYER_ACTION;
        return SCRIPT_YIELD;
    }
    case ScriptCall::UsePlayerHeldItem: {
        FarmingTutorialPlayer * player = static_cast<FarmingTutorialPlayer *>(
            game_object->GetEntity(ENTITY_TUTORIAL_PLAYER));
        player->UseHeldItem();
        script_state = TUTORIAL_WAIT_PLAYER_ACTION;
        return SCRIPT_YIELD;
    }
    case ScriptCall::ThrowPlayerHeldItem: {
        FarmingTutorialPlayer * player = static_cast<FarmingTutorialPlayer *>(
            game_object->GetEntity(ENTITY_TUTORIAL_PLAYER));
        player->ThrowHeldItem();
        script_state = TUTORIAL_WAIT_PLAYER_ACTION;
        return SCRIPT_YIELD;
    }
    }
    return SCRIPT_CONTINUE;
}
