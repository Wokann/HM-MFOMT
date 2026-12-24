#include "constants/animals.h"
#include "constants/articles.h"
#include "constants/blacksmith.h"
#include "constants/calendar.h"
#include "constants/characters.h"
#include "constants/entities.h"
#include "mfomt_callables.h"
#include "constants/events.h"
#include "constants/family.h"
#include "constants/festivals.h"
#include "constants/food.h"
#include "constants/global.h"
#include "constants/inventory.h"
#include "constants/maps.h"
#include "constants/television.h"
#include "constants/tools.h"
#include "constants/vars.h"
#include "script_engine.hh"
#include "utility/algorithm.hh"
#include "child.hh"
#include "game_scene_controller.hh"
#include "game_scene.hh"
#include "game_scene_state.hh"
#include "world_runtime.hh"
#include "game_state_types.hh"
#include <string.h>
#include "thomas_stocking.hh"
#include "cooking_festival.hh"
#include "spouse_gift.hh"
#include "scene_text_variables.hh"
#include <stdlib.h>
#include "horse_race.hh"
#include "held_item.hh"
#include "gbaio.h"
#include "fishing.hh"
#include "wedding_date.hh"
#include "farm.hh"

ScriptEngine::ScriptEngine(GameStateSaveImage * image)
{
    save = image;
    scene = nullptr;
    event_context = 0;
}

ScriptEngine::ScriptEngine(GameStateSaveImage * image, GameScene * current_scene)
{
    save = image;
    scene = current_scene;
    event_context = 0;
}

void ScriptEngine::LoadById(int id, int context_value)
{
    Load(gEventScriptTable[id]);
    event_context = context_value;
}

void ScriptEngine::SetScene(GameScene * current_scene)
{
    scene = current_scene;
}

void ScriptEngine::ClearScene()
{
    scene = nullptr;
}

void ScriptEngine::Push(i32 value)
{
    stack.Push(value);
}

extern "C" bool HasScriptTool(ScriptEngine * engine, u32 item_id);
extern "C" bool CanStoreScriptTool(ScriptEngine * engine, u32 tool_id);
extern "C" bool HasScriptFood(ScriptEngine * engine, u32 item_id);
extern "C" bool CanStoreScriptFood(ScriptEngine * engine, u32 item_id);
extern "C" bool HasScriptArticle(ScriptEngine * engine, u32 item_id);
extern "C" bool CanStoreScriptArticle(ScriptEngine * engine, u32 item_id);
extern "C" Animal * GetScriptAnimal(ScriptEngine * engine, i32 kind, i32 index);
extern "C" void ShowLivestockNeglectDeathSummary(GameScene *);
extern "C" void ShowNaturalLivestockDeathSummary(GameScene *);
extern "C" void GenerateMineFloorLayout(GameScene *, i32, i32);
extern "C" void DescendMineFloor(GameScene *);

static inline char const * ScriptCallText(ScriptEngine const & engine, u32 id)
{
    if (id <= engine.string_count)
        return engine.string_pool + engine.string_offset_table[id];
    return gText_ScriptEngineUi_Error;
}

int ScriptEngine::OnCall(int id)
{
    ScriptEngine * const engine = this;
    switch (id) {
    case ScriptCall::DiscardArgument0:
        engine->stack.Pop();
        break;
    case ScriptCall::DiscardArgument1:
        engine->stack.Pop();
        break;
    case ScriptCall::SetEntityPosition: {
        u32 facing = engine->stack.Top();
        engine->stack.Pop();
        i32 y = engine->stack.Top();
        engine->stack.Pop();
        i32 x = engine->stack.Top();
        engine->stack.Pop();
        u32 entity_id = engine->stack.Top();
        engine->stack.Pop();
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            scene->SetEntityPosition(entity_id, x, y, facing);
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::GetEntityX: {
        u32 entity_id = engine->stack.Top();
        engine->stack.Pop();
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            engine->stack.Push(scene->GetEntityX(entity_id));
        else
            engine->stack.Push(0);
        break;
    }
    case ScriptCall::GetEntityY: {
        u32 entity_id = engine->stack.Top();
        engine->stack.Pop();
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            engine->stack.Push(scene->GetEntityY(entity_id));
        else
            engine->stack.Push(0);
        break;
    }
    case ScriptCall::SetEntityFacing: {
        u32 facing = engine->stack.Top();
        engine->stack.Pop();
        u32 entity_id = engine->stack.Top();
        engine->stack.Pop();
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            scene->SetEntityFacing(entity_id, facing);
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::ShowHarvestSpriteEffectAtOffset: {
        i32 delta_y = engine->stack.Top();
        engine->stack.Pop();
        i32 delta_x = engine->stack.Top();
        engine->stack.Pop();
        u32 entity_id = engine->stack.Top();
        engine->stack.Pop();
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            scene->ShowHarvestSpriteEffectAtOffset(entity_id, delta_x, delta_y);
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::SetEntitySpritePriority: {
        u32 priority = engine->stack.Top();
        engine->stack.Pop();
        u32 entity_id = engine->stack.Top();
        engine->stack.Pop();
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            scene->SetEntitySpritePriority(entity_id, priority);
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::GetEntityFacing: {
        u32 entity_id = engine->stack.Top();
        engine->stack.Pop();
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            engine->stack.Push(scene->GetEntityFacing(entity_id));
        else
            engine->stack.Push(0);
        break;
    }
    case ScriptCall::MoveEntityXTo: {
        u32 speed = engine->stack.Top();
        engine->stack.Pop();
        u32 x = engine->stack.Top();
        engine->stack.Pop();
        u32 entity_id = engine->stack.Top();
        engine->stack.Pop();
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            scene->MoveEntityXTo(entity_id, x, static_cast<i32>(speed << 16));
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::MoveEntityXToQ16: {
        i32 speed_q16 = engine->stack.Top();
        engine->stack.Pop();
        u32 x = engine->stack.Top();
        engine->stack.Pop();
        u32 entity_id = engine->stack.Top();
        engine->stack.Pop();
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            scene->MoveEntityXTo(entity_id, x, speed_q16);
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::MoveEntityYTo: {
        u32 speed = engine->stack.Top();
        engine->stack.Pop();
        u32 y = engine->stack.Top();
        engine->stack.Pop();
        u32 entity_id = engine->stack.Top();
        engine->stack.Pop();
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            scene->MoveEntityYTo(entity_id, y, static_cast<i32>(speed << 16));
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::MoveEntityYToQ16: {
        i32 speed_q16 = engine->stack.Top();
        engine->stack.Pop();
        u32 y = engine->stack.Top();
        engine->stack.Pop();
        u32 entity_id = engine->stack.Top();
        engine->stack.Pop();
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            scene->MoveEntityYTo(entity_id, y, speed_q16);
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::WaitForEntityMovement: {
        u32 entity_id = engine->stack.Top();
        engine->stack.Pop();
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            scene->WaitForEntityMovement(entity_id);
        return SCRIPT_YIELD;
    }
    case ScriptCall::SetEntityAnimation: {
        u32 animation_id = engine->stack.Top();
        engine->stack.Pop();
        u32 entity_id = engine->stack.Top();
        engine->stack.Pop();
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            scene->SetEntityAnimation(entity_id, animation_id);
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::IgnoreScriptArgument: {
        i32 unused_value = engine->stack.Top();
        engine->stack.Pop();
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            scene->IgnoreScriptArgument(unused_value);
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::MoveEntityOffMap: {
        u32 entity_id = engine->stack.Top();
        engine->stack.Pop();
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            scene->MoveEntityOffMap(entity_id);
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::ShowEntityEmote: {
        u32 persistent = engine->stack.Top();
        engine->stack.Pop();
        u32 effect_id = engine->stack.Top();
        engine->stack.Pop();
        u32 entity_id = engine->stack.Top();
        engine->stack.Pop();
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            scene->ShowEntityEmote(entity_id, effect_id, persistent);
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::HideEntityEmote: {
        u32 entity_id = engine->stack.Top();
        engine->stack.Pop();
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            scene->HideEntityEmote(entity_id);
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::SetEntityAuxRenderProfile: {
        u32 render_profile = engine->stack.Top();
        engine->stack.Pop();
        u32 entity_id = engine->stack.Top();
        engine->stack.Pop();
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            scene->SetEntityAuxRenderProfile(entity_id, render_profile);
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::ChangeMap: {
        i32 y = engine->stack.Top();
        engine->stack.Pop();
        i32 x = engine->stack.Top();
        engine->stack.Pop();
        u32 map = engine->stack.Top();
        engine->stack.Pop();
        if (engine->scene != nullptr)
            engine->scene->ChangeMap(map, x, y);
        engine->save->map_patch_flags.ClearAll();
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::PanCameraTo: {
        u32 speed = engine->stack.Top();
        engine->stack.Pop();
        i32 y = engine->stack.Top();
        engine->stack.Pop();
        i32 x = engine->stack.Top();
        engine->stack.Pop();
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            scene->PanCameraTo(x, y, speed);
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::WaitForCameraMovement: {
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            scene->WaitForCameraMovement();
        return SCRIPT_YIELD;
    }
    case ScriptCall::PlayBGM: {
        i32 song_id = engine->stack.Top();
        engine->stack.Pop();
        i32 start_mode = engine->stack.Top();
        engine->stack.Pop();
        GameScene * const scene = engine->scene;
        if (scene != nullptr) {
            GameSceneBgmSettings settings;
            scene->PlayBGM(start_mode, song_id, settings);
        }
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::StopBGM: {
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            scene->StopBGM();
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::PlaySoundSequence: {
        u32 sequence_id = engine->stack.Top();
        engine->stack.Pop();
        i32 start_mode = engine->stack.Top();
        engine->stack.Pop();
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            scene->PlaySoundSequence(start_mode, sequence_id);
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::StopAllSoundSequences: {
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            scene->StopAllSoundSequences();
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::ClearTalkWindowAndHud: {
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            scene->ClearTalkWindowAndHud();
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::OpenTalkWindow: {
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            scene->OpenTalkWindow();
        return SCRIPT_YIELD;
    }
    case ScriptCall::OpenTalkWindowWithoutPortrait: {
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            scene->OpenTalkWindowWithoutPortrait();
        return SCRIPT_YIELD;
    }
    case ScriptCall::CloseTalkWindow: {
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            scene->CloseTalkWindow();
        return SCRIPT_YIELD;
    }
    case ScriptCall::ShowSlowTalkMessage: {
        i32 message = engine->stack.Top();
        engine->stack.Pop();
        if (engine->scene != nullptr)
            engine->scene->ShowTalkMessage(ScriptCallText(*engine, message), static_cast<u32>(64));
        return SCRIPT_YIELD;
    }
    case ScriptCall::ShowInstantTalkMessage: {
        i32 message = engine->stack.Top();
        engine->stack.Pop();
        if (engine->scene != nullptr)
            engine->scene->ShowTalkMessage(ScriptCallText(*engine, message), static_cast<u32>(0));
        return SCRIPT_YIELD;
    }
    case ScriptCall::ShowTalkMessage: {
        i32 message = engine->stack.Top();
        engine->stack.Pop();
        if (engine->scene != nullptr)
            engine->scene->ShowTalkMessage(ScriptCallText(*engine, message), static_cast<u32>(256));
        return SCRIPT_YIELD;
    }
    case ScriptCall::SetTalkNameplateCharacter: {
        u32 character_id = engine->stack.Top();
        engine->stack.Pop();
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            scene->TalkSetNameplateCharacter(character_id);
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::SetTalkNameplateText: {
        i32 text = engine->stack.Top();
        engine->stack.Pop();
        if (engine->scene != nullptr)
            engine->scene->TalkSetNameplateText(ScriptCallText(*engine, text));
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::ClearTalkNameplate: {
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            scene->TalkClearNameplate();
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::ShowTalkPromptWith2Choices: {
        i32 option_2 = engine->stack.Top();
        engine->stack.Pop();
        i32 option_1 = engine->stack.Top();
        engine->stack.Pop();
        i32 prompt = engine->stack.Top();
        engine->stack.Pop();
        if (engine->scene != nullptr)
            engine->scene->ShowTalkPromptChoices(ScriptCallText(*engine, prompt), ScriptCallText(*engine, option_1), ScriptCallText(*engine, option_2), nullptr, nullptr);
        return SCRIPT_YIELD;
    }
    case ScriptCall::ShowTalkPromptWith3Choices: {
        i32 option_3 = engine->stack.Top();
        engine->stack.Pop();
        i32 option_2 = engine->stack.Top();
        engine->stack.Pop();
        i32 option_1 = engine->stack.Top();
        engine->stack.Pop();
        i32 prompt = engine->stack.Top();
        engine->stack.Pop();
        if (engine->scene != nullptr)
            engine->scene->ShowTalkPromptChoices(ScriptCallText(*engine, prompt), ScriptCallText(*engine, option_1), ScriptCallText(*engine, option_2), ScriptCallText(*engine, option_3), nullptr);
        return SCRIPT_YIELD;
    }
    case ScriptCall::ShowTalkPromptWith4Choices: {
        i32 option_4 = engine->stack.Top();
        engine->stack.Pop();
        i32 option_3 = engine->stack.Top();
        engine->stack.Pop();
        i32 option_2 = engine->stack.Top();
        engine->stack.Pop();
        i32 option_1 = engine->stack.Top();
        engine->stack.Pop();
        i32 prompt = engine->stack.Top();
        engine->stack.Pop();
        if (engine->scene != nullptr)
            engine->scene->ShowTalkPromptChoices(ScriptCallText(*engine, prompt), ScriptCallText(*engine, option_1), ScriptCallText(*engine, option_2), ScriptCallText(*engine, option_3), ScriptCallText(*engine, option_4));
        return SCRIPT_YIELD;
    }
    case ScriptCall::Show2TalkChoices: {
        i32 choice_2 = engine->stack.Top();
        engine->stack.Pop();
        i32 choice_1 = engine->stack.Top();
        engine->stack.Pop();
        if (engine->scene != nullptr)
            engine->scene->ShowTalkChoices(ScriptCallText(*engine, choice_1), ScriptCallText(*engine, choice_2), nullptr, nullptr, nullptr, nullptr);
        return SCRIPT_YIELD;
    }
    case ScriptCall::Show3TalkChoices: {
        i32 choice_3 = engine->stack.Top();
        engine->stack.Pop();
        i32 choice_2 = engine->stack.Top();
        engine->stack.Pop();
        i32 choice_1 = engine->stack.Top();
        engine->stack.Pop();
        if (engine->scene != nullptr)
            engine->scene->ShowTalkChoices(ScriptCallText(*engine, choice_1), ScriptCallText(*engine, choice_2), ScriptCallText(*engine, choice_3), nullptr, nullptr, nullptr);
        return SCRIPT_YIELD;
    }
    case ScriptCall::Show4TalkChoices: {
        i32 choice_4 = engine->stack.Top();
        engine->stack.Pop();
        i32 choice_3 = engine->stack.Top();
        engine->stack.Pop();
        i32 choice_2 = engine->stack.Top();
        engine->stack.Pop();
        i32 choice_1 = engine->stack.Top();
        engine->stack.Pop();
        if (engine->scene != nullptr)
            engine->scene->ShowTalkChoices(ScriptCallText(*engine, choice_1), ScriptCallText(*engine, choice_2), ScriptCallText(*engine, choice_3), ScriptCallText(*engine, choice_4), nullptr, nullptr);
        return SCRIPT_YIELD;
    }
    case ScriptCall::Show5TalkChoices: {
        i32 choice_5 = engine->stack.Top();
        engine->stack.Pop();
        i32 choice_4 = engine->stack.Top();
        engine->stack.Pop();
        i32 choice_3 = engine->stack.Top();
        engine->stack.Pop();
        i32 choice_2 = engine->stack.Top();
        engine->stack.Pop();
        i32 choice_1 = engine->stack.Top();
        engine->stack.Pop();
        if (engine->scene != nullptr)
            engine->scene->ShowTalkChoices(ScriptCallText(*engine, choice_1), ScriptCallText(*engine, choice_2), ScriptCallText(*engine, choice_3), ScriptCallText(*engine, choice_4), ScriptCallText(*engine, choice_5), nullptr);
        return SCRIPT_YIELD;
    }
    case ScriptCall::Show6TalkChoices: {
        i32 choice_6 = engine->stack.Top();
        engine->stack.Pop();
        i32 choice_5 = engine->stack.Top();
        engine->stack.Pop();
        i32 choice_4 = engine->stack.Top();
        engine->stack.Pop();
        i32 choice_3 = engine->stack.Top();
        engine->stack.Pop();
        i32 choice_2 = engine->stack.Top();
        engine->stack.Pop();
        i32 choice_1 = engine->stack.Top();
        engine->stack.Pop();
        if (engine->scene != nullptr)
            engine->scene->ShowTalkChoices(ScriptCallText(*engine, choice_1), ScriptCallText(*engine, choice_2), ScriptCallText(*engine, choice_3), ScriptCallText(*engine, choice_4), ScriptCallText(*engine, choice_5), ScriptCallText(*engine, choice_6));
        return SCRIPT_YIELD;
    }
    case ScriptCall::SetTalkPortrait: {
        u32 portrait_id = engine->stack.Top();
        engine->stack.Pop();
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            scene->TalkSetPortrait(portrait_id);
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::ClearTalkPortrait: {
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            scene->TalkClearPortrait();
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::ShowTalkHeartIndicator: {
        u32 character_id = engine->stack.Top();
        engine->stack.Pop();
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            scene->TalkShowHeartIndicator(character_id);
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::HideTalkHeartIndicator: {
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            scene->TalkHideHeartIndicator();
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::FadeOutScreen: {
        i32 fade_speed = engine->stack.Top();
        engine->stack.Pop();
        u32 fade_style = engine->stack.Top();
        engine->stack.Pop();
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            scene->FadeScreen(fade_style, fade_speed, true, true);
        return SCRIPT_YIELD;
    }
    case ScriptCall::FadeInScreen: {
        i32 fade_speed = engine->stack.Top();
        engine->stack.Pop();
        u32 fade_style = engine->stack.Top();
        engine->stack.Pop();
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            scene->FadeScreen(fade_style, fade_speed, false, true);
        return SCRIPT_YIELD;
    }
    case ScriptCall::FadeInScreenWithoutSceneHook: {
        i32 fade_speed = engine->stack.Top();
        engine->stack.Pop();
        u32 fade_style = engine->stack.Top();
        engine->stack.Pop();
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            scene->FadeScreen(fade_style, fade_speed, false, false);
        return SCRIPT_YIELD;
    }
    case ScriptCall::WaitFrames: {
        i32 frame_count = engine->stack.Top();
        engine->stack.Pop();
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            scene->WaitFrames(frame_count);
        return SCRIPT_YIELD;
    }
    case ScriptCall::JumpToScript: {
        i32 script_id = engine->stack.Top();
        engine->stack.Pop();
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            scene->JumpToScript(script_id, 0);
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::SetTextVariableToNumber: {
        i32 value = engine->stack.Top();
        engine->stack.Pop();
        u32 variable_index = engine->stack.Top();
        engine->stack.Pop();
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            scene->TextVariableSetNumber(variable_index, value);
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::SetTextVariableToFixedWidthNumber: {
        u32 field_width = engine->stack.Top();
        engine->stack.Pop();
        i32 value = engine->stack.Top();
        engine->stack.Pop();
        u32 variable_index = engine->stack.Top();
        engine->stack.Pop();
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            scene->TextVariableSetNumberFieldWidth(variable_index, value, field_width);
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::SetTextVariableToString: {
        i32 text = engine->stack.Top();
        engine->stack.Pop();
        u32 variable_index = engine->stack.Top();
        engine->stack.Pop();
        if (engine->scene != nullptr)
            engine->scene->TextVariableSetString(variable_index, ScriptCallText(*engine, text));
        break;
    }
    case ScriptCall::RandomU15:
        engine->stack.Push(rand() & 0x7fff);
        return SCRIPT_CONTINUE;
    case ScriptCall::RandomIntInclusive: {
        i32 maximum = engine->stack.Top();
        engine->stack.Pop();
        i32 minimum = engine->stack.Top();
        engine->stack.Pop();
        if (minimum <= maximum)
            engine->stack.Push(rand() % (maximum - minimum + 1) + minimum);
        else
            engine->stack.Push(0);
        break;
    }
    case ScriptCall::VarGet: {
        u32 variable_id = engine->stack.Top();
        engine->stack.Pop();
        engine->stack.Push(engine->VarGet(variable_id));
        break;
    }
    case ScriptCall::VarSet: {
        i32 value = engine->stack.Top();
        engine->stack.Pop();
        u32 variable_id = engine->stack.Top();
        engine->stack.Pop();
        engine->VarSet(variable_id, value);
        break;
    }
    case ScriptCall::GetOppositeFacing: {
        i32 facing = engine->stack.Top();
        engine->stack.Pop();
        switch (facing) {
        case FACING_DOWN:
            engine->stack.Push(FACING_UP);
            break;
        case FACING_UP:
            engine->stack.Push(FACING_DOWN);
            break;
        case FACING_LEFT:
            engine->stack.Push(FACING_RIGHT);
            break;
        case FACING_RIGHT:
            engine->stack.Push(FACING_LEFT);
            break;
        default:
            engine->stack.Push(FACING_UP);
            break;
        }
        break;
    }
    case ScriptCall::GetEntityMapId: {
        u32 entity_id = engine->stack.Top();
        engine->stack.Pop();
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            engine->stack.Push(scene->GetEntityMapId(entity_id));
        else
            engine->stack.Push(0);
        break;
    }
    case ScriptCall::IsPlayerHoldingNothing: {
        GameStateSaveImage * const save = engine->save;
        engine->stack.Push(IsHeldItemEmpty(&save->farmer.held_item));
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::CanDiscardPlayerHeldArticle: {
        HeldItem const & item = engine->save->farmer.held_item;
        if (!IsHeldItemEmpty(&item)) {
            u32 kind = item.GetKind();
            if (kind == HELD_ITEM_KIND_ARTICLE && item.GetArticle().CanBeDiscarded()) {
                engine->stack.Push(kind);
                break;
            }
        }
        engine->stack.Push(0);
        break;
    }
    case ScriptCall::GetPlayerHeldItemKind: {
        HeldItem const & item = engine->save->farmer.held_item;
        if (!IsHeldItemEmpty(&item))
            engine->stack.Push(item.GetKind());
        else
            engine->stack.Push(HELD_ITEM_KIND_NONE);
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::IsPlayerHeldItemWrapped: {
        HeldItem const & item = engine->save->farmer.held_item;
        if (!IsHeldItemEmpty(&item))
            engine->stack.Push(IsHeldItemWrapped(&item));
        else
            engine->stack.Push(false);
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::GetPlayerHeldFoodId: {
        HeldItem const & item = engine->save->farmer.held_item;
        if (!IsHeldItemEmpty(&item) && item.GetKind() == HELD_ITEM_KIND_FOOD)
            engine->stack.Push(GetHeldFood(&item).GetId());
        else
            engine->stack.Push(ITEM_FOOD_NOT_PRESENT);
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::GetPlayerHeldArticleId: {
        HeldItem const & item = engine->save->farmer.held_item;
        if (!IsHeldItemEmpty(&item) && item.GetKind() == HELD_ITEM_KIND_ARTICLE)
            engine->stack.Push(item.GetArticle().GetId());
        else
            engine->stack.Push(ITEM_ARTICLE_NOT_PRESENT);
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::GetPlayerHeldChickenSlot: {
        HeldItem const & item = engine->save->farmer.held_item;
        if (!IsHeldItemEmpty(&item) && item.GetKind() == HELD_ITEM_KIND_CHICKEN)
            engine->stack.Push(GetHeldChickenSlot(&item));
        else
            engine->stack.Push(ANIMAL_CHICKEN_SLOT_NONE);
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::UsePlayerHeldItem: {
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            scene->UsePlayerHeldItem();
        return SCRIPT_YIELD;
    }
    case ScriptCall::ClearPlayerHeldItem: {
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            scene->ClearPlayerHeldItem();
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::SetPlayerHeldFood: {
        u32 item = engine->stack.Top();
        engine->stack.Pop();
        if (engine->scene != nullptr)
            engine->scene->SetPlayerHeldItem(RucksackItem(Food(item)), false);
        return SCRIPT_YIELD;
    }
    case ScriptCall::SetPlayerHeldArticle: {
        u32 item = engine->stack.Top();
        engine->stack.Pop();
        if (engine->scene != nullptr)
            engine->scene->SetPlayerHeldItem(RucksackItem(Article(item)), false);
        return SCRIPT_YIELD;
    }
    case ScriptCall::SetPlayerHeldWrappedFood: {
        u32 item = engine->stack.Top();
        engine->stack.Pop();
        if (engine->scene != nullptr)
            engine->scene->SetPlayerHeldItem(RucksackItem(Food(item)), true);
        return SCRIPT_YIELD;
    }
    case ScriptCall::SetPlayerHeldWrappedArticle: {
        u32 item = engine->stack.Top();
        engine->stack.Pop();
        if (engine->scene != nullptr)
            engine->scene->SetPlayerHeldItem(RucksackItem(Article(item)), true);
        return SCRIPT_YIELD;
    }
    case ScriptCall::TryShipPlayerHeldItem: {
        i32 shipped = 0;
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            shipped = static_cast<u8>(scene->TryShipPlayerHeldItem());
        engine->stack.Push(shipped);
        if (shipped == 0)
            break;
        return SCRIPT_YIELD;
    }
    case ScriptCall::ThrowPlayerHeldItem: {
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            scene->ThrowPlayerHeldItem();
        return SCRIPT_YIELD;
    }
    case ScriptCall::GetPlayerHeldToolId: {
        ToolStack const & held_tool = engine->save->farmer.held_tool;
        i32 tool_id = -1;
        if (!held_tool.IsEmpty())
            tool_id = held_tool.GetTool().GetId();
        engine->stack.Push(tool_id);
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::GetPlayerHeldToolStackCount: {
        ToolStack const & held_tool = engine->save->farmer.held_tool;
        i32 amount = ITEM_TOOL_STACK_NOT_PRESENT;
        if (!held_tool.IsEmpty())
            amount = held_tool.GetAmount();
        engine->stack.Push(amount);
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::SetPlayerHeldTool: {
        u32 amount = engine->stack.Top();
        engine->stack.Pop();
        u32 id = engine->stack.Top();
        engine->stack.Pop();
        engine->save->farmer.held_tool = ToolStack(Tool(id), amount);
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::CycleBackwardToNonCursedTool: {
        Farmer & farmer = engine->save->farmer;
        for (u32 slot = 0; slot < 10; ++slot) {
            CycleFarmerToolBackward(farmer);
            ToolStack const & tool = engine->save->farmer.held_tool;
            if (tool.IsEmpty())
                break;
            if (tool.GetTool().GetId() == ITEM_TOOL_SICKLE_CURSED)
                continue;
            if (tool.GetTool().GetId() == ITEM_TOOL_HOE_CURSED)
                continue;
            if (tool.GetTool().GetId() == ITEM_TOOL_AXE_CURSED)
                continue;
            if (tool.GetTool().GetId() == ITEM_TOOL_HAMMER_CURSED)
                continue;
            if (tool.GetTool().GetId() == ITEM_TOOL_WATERING_CAN_CURSED)
                continue;
            if (tool.GetTool().GetId() == ITEM_TOOL_FISHING_ROD_CURSED)
                continue;
            break;
        }
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::ClearPlayerHeldTool:
        engine->save->farmer.held_tool = ToolStack();
        break;
    case ScriptCall::FindFoodInRucksack: {
        u32 food_id = engine->stack.Top();
        engine->stack.Pop();
        GameStateSaveImage * const save = engine->save;
        engine->stack.Push(save->farmer.rucksack.GetFirstSlotWithFood(food_id));
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::FindArticleInRucksack: {
        u32 article_id = engine->stack.Top();
        engine->stack.Pop();
        GameStateSaveImage * const save = engine->save;
        engine->stack.Push(save->farmer.rucksack.GetFirstSlotWithArticle(article_id));
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::ClearRucksackItemSlot: {
        u32 slot = engine->stack.Top();
        engine->stack.Pop();
        RucksackItem & item = engine->save->farmer.rucksack.GetItemAt(slot);
        item = RucksackItem();
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::GetFirstFreeRucksackToolSlot: {
        GameStateSaveImage * const save = engine->save;
        engine->stack.Push(save->farmer.rucksack.GetFirstFreeToolSlot());
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::GetFirstFreeRucksackItemSlot: {
        GameStateSaveImage * const save = engine->save;
        engine->stack.Push(save->farmer.rucksack.GetFirstFreeItemSlot());
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::AddArticleToRucksack: {
        u32 requested_count = engine->stack.Top();
        engine->stack.Pop();
        u32 article_id = engine->stack.Top();
        engine->stack.Pop();
        GameStateSaveImage * const save = engine->save;
        engine->stack.Push(save->farmer.rucksack.AddAmountOfArticle(article_id, requested_count));
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::AddFoodToRucksack: {
        u32 requested_count = engine->stack.Top();
        engine->stack.Pop();
        u32 food_id = engine->stack.Top();
        engine->stack.Pop();
        GameStateSaveImage * const save = engine->save;
        engine->stack.Push(save->farmer.rucksack.AddAmountOfFood(food_id, requested_count));
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::AddToolToRucksack: {
        u32 requested_count = engine->stack.Top();
        engine->stack.Pop();
        u32 tool_id = engine->stack.Top();
        engine->stack.Pop();
        GameStateSaveImage * const save = engine->save;
        engine->stack.Push(save->farmer.rucksack.AddAmountOfTool(tool_id, requested_count));
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::HasLocalLinkMilestone: {
        i32 id = engine->stack.Top();
        engine->stack.Pop();
        GameStateSaveImage const * save = engine->save;
        i32 byte_index = id / 8;
        i32 bit_index = id % 8;
        i32 bits = save->link_record.local_milestones[byte_index];
        engine->stack.Push((bits >> bit_index) & 1);
        break;
    }
    case ScriptCall::HasReceivedLinkMilestone: {
        i32 id = engine->stack.Top();
        engine->stack.Pop();
        GameStateSaveImage const * save = engine->save;
        i32 byte_index = id / 8;
        i32 bit_index = id % 8;
        i32 bits = save->link_record.received_milestones[byte_index];
        engine->stack.Push((bits >> bit_index) & 1);
        break;
    }
    case ScriptCall::SetLocalLinkMilestone: {
        i32 id = engine->stack.Top();
        engine->stack.Pop();
        GameStateSaveImage * save = engine->save;
        i32 byte_index = id / 8;
        i32 bit_index = id % 8;
        save->link_record.local_milestones[byte_index] |= 1u << bit_index;
        break;
    }
    case ScriptCall::ClearLocalLinkMilestone: {
        i32 id = engine->stack.Top();
        engine->stack.Pop();
        GameStateSaveImage * save = engine->save;
        i32 byte_index = id / 8;
        i32 bit_index = id % 8;
        save->link_record.local_milestones[byte_index] &= ~(1u << bit_index);
        break;
    }
    case ScriptCall::IsCharacterBirthdayToday: {
        u32 character_id = engine->stack.Top();
        engine->stack.Pop();
        GameStateSaveImage const & save = *engine->save;
        GameDate current_date = save.clock.calendar.date;
        GameDate birthday = save.npcs.GetCharacterBirthday(character_id, save.farmer.GetBirthday());
        engine->stack.Push(current_date == birthday);
        break;
    }
    case ScriptCall::GetNpcFriendship: {
        u32 character_id = engine->stack.Top();
        engine->stack.Pop();
        Npc * character = engine->save->npcs.GetNpc(character_id);
        i32 result = 0;
        if (character != nullptr)
            result = character->GetFriendship();
        engine->stack.Push(result);
        break;
    }
    case ScriptCall::AddNpcFriendship: {
        i32 amount = engine->stack.Top();
        engine->stack.Pop();
        u32 character_id = engine->stack.Top();
        engine->stack.Pop();
        Npc * character = engine->save->npcs.GetNpc(character_id);
        if (character != nullptr)
            character->AddFriendship(amount);
        break;
    }
    case ScriptCall::SetNpcFriendship: {
        i32 amount = engine->stack.Top();
        engine->stack.Pop();
        u32 character_id = engine->stack.Top();
        engine->stack.Pop();
        Npc * character = engine->save->npcs.GetNpc(character_id);
        if (character != nullptr)
            character->SetFriendship(amount);
        break;
    }
    case ScriptCall::GetDaysSinceLastNpcContact: {
        u32 character_id = engine->stack.Top();
        engine->stack.Pop();
        Npc * character = engine->save->npcs.GetNpc(character_id);
        i32 result = 0;
        if (character != nullptr)
            result = character->GetDaysSinceLastContact();
        engine->stack.Push(result);
        break;
    }
    case ScriptCall::MarkNpcSpokenTo: {
        u32 character_id = engine->stack.Top();
        engine->stack.Pop();
        Npc * character = engine->save->npcs.GetNpc(character_id);
        if (character != nullptr)
            character->SetSpokenTo();
        break;
    }
    case ScriptCall::WasNpcSpokenToToday: {
        u32 character_id = engine->stack.Top();
        engine->stack.Pop();
        Npc * character = engine->save->npcs.GetNpc(character_id);
        i32 result = 0;
        if (character != nullptr)
            result = character->HasBeenSpokenToToday();
        engine->stack.Push(result);
        break;
    }
    case ScriptCall::WasNpcSpokenToJustNow: {
        u32 character_id = engine->stack.Top();
        engine->stack.Pop();
        Npc * character = engine->save->npcs.GetNpc(character_id);
        i32 result = 0;
        if (character != nullptr)
            result = character->HasBeenSpokenToJustNow();
        engine->stack.Push(result);
        break;
    }
    case ScriptCall::HasMetNpc: {
        u32 character_id = engine->stack.Top();
        engine->stack.Pop();
        Npc * character = engine->save->npcs.GetNpc(character_id);
        i32 result = 0;
        if (character != nullptr)
            result = character->HasBeenMet();
        engine->stack.Push(result);
        break;
    }
    case ScriptCall::MarkNpcGifted: {
        u32 character_id = engine->stack.Top();
        engine->stack.Pop();
        Npc * character = engine->save->npcs.GetNpc(character_id);
        if (character != nullptr)
            character->SetGifted();
        break;
    }
    case ScriptCall::WasNpcGiftedToday: {
        u32 character_id = engine->stack.Top();
        engine->stack.Pop();
        Npc * character = engine->save->npcs.GetNpc(character_id);
        i32 result = 0;
        if (character != nullptr)
            result = character->HasBeenGiftedToday();
        engine->stack.Push(result);
        break;
    }
    case ScriptCall::GetMarriageCandidateLove: {
        u32 character_id = engine->stack.Top();
        engine->stack.Pop();
        MarriageCandidate * character = engine->save->npcs.GetMarriageCandidate(character_id);
        i32 result = 0;
        if (character != nullptr)
            result = character->GetLove();
        engine->stack.Push(result);
        break;
    }
    case ScriptCall::AddMarriageCandidateLove: {
        i32 amount = engine->stack.Top();
        engine->stack.Pop();
        u32 character_id = engine->stack.Top();
        engine->stack.Pop();
        MarriageCandidate * character = engine->save->npcs.GetMarriageCandidate(character_id);
        if (character != nullptr)
            character->AddLove(amount);
        break;
    }
    case ScriptCall::SetMarriageCandidateLove: {
        i32 amount = engine->stack.Top();
        engine->stack.Pop();
        u32 character_id = engine->stack.Top();
        engine->stack.Pop();
        MarriageCandidate * character = engine->save->npcs.GetMarriageCandidate(character_id);
        if (character != nullptr)
            character->SetLove(amount);
        break;
    }
    case ScriptCall::SetEntityEventScript: {
        i32 script_id = engine->stack.Top();
        engine->stack.Pop();
        u32 entity_id = engine->stack.Top();
        engine->stack.Pop();
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            scene->SetEntityEventScript(entity_id, script_id);
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::ClearEntityEventScript: {
        u32 entity_id = engine->stack.Top();
        engine->stack.Pop();
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            scene->ClearEntityEventScript(entity_id);
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::OpenSupermarketShop: {
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            scene->OpenSupermarketShop();
        return SCRIPT_YIELD;
    }
    case ScriptCall::OpenSupermarketPurchase: {
        i32 item_id = engine->stack.Top();
        engine->stack.Pop();
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            scene->OpenSupermarketPurchase(item_id);
        return SCRIPT_YIELD;
    }
    case ScriptCall::OpenVanShop: {
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            scene->OpenVanShop();
        return SCRIPT_YIELD;
    }
    case ScriptCall::OpenGiftWrappingMenu: {
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            scene->OpenGiftWrappingMenu();
        return SCRIPT_YIELD;
    }
    case ScriptCall::OpenWonShop: {
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            scene->OpenWonShop();
        return SCRIPT_YIELD;
    }
    case ScriptCall::OpenCarpenterShop: {
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            scene->OpenCarpenterShop();
        return SCRIPT_YIELD;
    }
    case ScriptCall::OpenBlacksmithShop: {
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            scene->OpenBlacksmithShop();
        return SCRIPT_YIELD;
    }
    case ScriptCall::OpenClinicShop: {
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            scene->OpenClinicShop();
        return SCRIPT_YIELD;
    }
    case ScriptCall::OpenBeachCafeShop: {
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            scene->OpenBeachCafeShop();
        return SCRIPT_YIELD;
    }
    case ScriptCall::OpenYodelRanchShop: {
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            scene->OpenYodelRanchShop();
        return SCRIPT_YIELD;
    }
    case ScriptCall::OpenWineryShop: {
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            scene->OpenWineryShop();
        return SCRIPT_YIELD;
    }
    case ScriptCall::OpenInnShop: {
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            scene->OpenInnShop();
        return SCRIPT_YIELD;
    }
    case ScriptCall::OpenPoultryFarmShop: {
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            scene->OpenPoultryFarmShop();
        return SCRIPT_YIELD;
    }
    case ScriptCall::ShowReferencePage: {
        i32 page_id = engine->stack.Top();
        engine->stack.Pop();
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            scene->ShowReferencePage(page_id);
        return SCRIPT_YIELD;
    }
    case ScriptCall::OpenBookList: {
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            scene->OpenBookList();
        return SCRIPT_YIELD;
    }
    case ScriptCall::OpenLetterList: {
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            scene->OpenLetterList();
        return SCRIPT_YIELD;
    }
    case ScriptCall::OpenCalendar: {
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            scene->OpenCalendar();
        return SCRIPT_YIELD;
    }
    case ScriptCall::OpenToolChest: {
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            scene->OpenToolChest();
        return SCRIPT_YIELD;
    }
    case ScriptCall::OpenRefrigerator: {
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            scene->OpenRefrigerator();
        return SCRIPT_YIELD;
    }
    case ScriptCall::OpenShelf: {
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            scene->OpenShelf();
        return SCRIPT_YIELD;
    }
    case ScriptCall::OpenDiary: {
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            scene->OpenDiary();
        return SCRIPT_YIELD;
    }
    case ScriptCall::PrepareToolChestMenuTransition: {
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            scene->PrepareToolChestMenuTransition();
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::RestoreAfterToolChestMenu: {
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            scene->RestoreAfterToolChestMenu();
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::PrepareCookingMenuTransition: {
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            scene->PrepareCookingMenuTransition();
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::RestoreAfterCookingMenu: {
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            scene->RestoreAfterCookingMenu();
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::PrepareRecipeMenuTransition: {
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            scene->PrepareRecipeMenuTransition();
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::RestoreAfterRecipeMenu: {
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            scene->RestoreAfterRecipeMenu();
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::IsChickenFeedTroughFilled: {
        u32 trough_index = engine->stack.Top();
        engine->stack.Pop();
        GameStateSaveImage * const save = engine->save;
        engine->stack.Push(save->farm.coop.HasBushelForStall(trough_index));
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::FillChickenFeedTrough: {
        i32 trough_index = engine->stack.Top();
        engine->stack.Pop();
        engine->save->farm.coop.SetBushelForStall(trough_index);
        if (engine->scene != nullptr)
            engine->scene->RefreshChickenFeedTrough(trough_index);
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::IsBarnFeedTroughFilled: {
        i32 trough_index = engine->stack.Top();
        engine->stack.Pop();
        if (trough_index >= BARN_PREGNANCY_FEED_TROUGH_NORTH)
            engine->stack.Push(engine->save->farm.barn.HasBushelForPregnancyStall(trough_index - BARN_PREGNANCY_FEED_TROUGH_NORTH));
        else
            engine->stack.Push(engine->save->farm.barn.HasBushelForStall(trough_index));
        break;
    }
    case ScriptCall::FillBarnFeedTrough: {
        i32 trough_index = engine->stack.Top();
        engine->stack.Pop();
        if (trough_index >= BARN_PREGNANCY_FEED_TROUGH_NORTH)
            engine->save->farm.barn.SetBushelForPregnancyStall(trough_index - BARN_PREGNANCY_FEED_TROUGH_NORTH);
        else
            engine->save->farm.barn.SetBushelForStall(trough_index);
        GameScene * scene = engine->scene;
        if (scene != nullptr)
            scene->RefreshBarnFeedTrough(trough_index);
        break;
    }
    case ScriptCall::StartShipmentBoxDepositAnimation: {
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            scene->StartShipmentBoxDepositAnimation();
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::SetTelevisionProgram: {
        i32 program_id = engine->stack.Top();
        engine->stack.Pop();
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            scene->SetTelevisionProgram(program_id);
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::EndTelevisionProgram: {
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            scene->EndTelevisionProgram();
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::IsAlbumInRecordPlayer:
        engine->stack.Push(engine->save->farm.farm_house.GetRecordPlayer()->HasAlbum());
        break;
    case ScriptCall::SwapRecordPlayerAlbum: {
        i32 article = engine->stack.Top();
        engine->stack.Pop();
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            article = scene->SwapRecordPlayerAlbum(article);
        engine->stack.Push(article);
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::RedrawRucksackShelfAfterPurchase: {
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            scene->RedrawRucksackShelfAfterPurchase();
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::RedrawBlueFeatherShelfAfterPurchase: {
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            scene->RedrawBlueFeatherShelfAfterPurchase();
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::RemoveRecordPlayerAlbum: {
        i32 result = 0;
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            result = scene->RemoveRecordPlayerAlbum();
        engine->stack.Push(result);
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::OpenCookingMenu: {
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            scene->OpenCookingMenu();
        return SCRIPT_YIELD;
    }
    case ScriptCall::OpenRecipeList: {
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            scene->OpenRecipeList();
        return SCRIPT_YIELD;
    }
    case ScriptCall::RunGameCubeLink: {
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            scene->RunGameCubeLink();
        return SCRIPT_YIELD;
    }
    case ScriptCall::StartFarmInheritanceFlashback: {
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            scene->StartFarmInheritanceFlashback();
        return SCRIPT_YIELD;
    }
    case ScriptCall::OpenRucksackMenu: {
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            scene->OpenRucksackMenu();
        return SCRIPT_YIELD;
    }
    case ScriptCall::OpenTownMap: {
        i32 allow_teleport = engine->stack.Top();
        engine->stack.Pop();
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            scene->OpenTownMap(allow_teleport != 0);
        return SCRIPT_YIELD;
    }
    case ScriptCall::SelectFestivalAnimal: {
        i32 festival_kind = engine->stack.Top();
        engine->stack.Pop();
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            scene->SelectFestivalAnimal(festival_kind);
        return SCRIPT_YIELD;
    }
    case ScriptCall::RunStaffCredits: {
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            scene->RunStaffCredits();
        return SCRIPT_YIELD;
    }
    case ScriptCall::OpenFarmingTutorial: {
        i32 tutorial_kind = engine->stack.Top();
        engine->stack.Pop();
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            scene->OpenFarmingTutorial(tutorial_kind);
        return SCRIPT_YIELD;
    }
    case ScriptCall::GetHarvestSpriteCurrentTask: {
        u32 character_id = engine->stack.Top();
        engine->stack.Pop();
        HarvestSprite * character = engine->save->npcs.GetHarvestSpriteByCharacterId(character_id);
        HarvestSpriteTask task = HARVEST_SPRITE_TASK_NONE;
        if (character != nullptr)
            task = character->GetCurrentTask();
        engine->stack.Push(task);
        break;
    }
    case ScriptCall::GetHarvestSpriteWorkDaysLeft: {
        u32 character_id = engine->stack.Top();
        engine->stack.Pop();
        HarvestSprite * character = engine->save->npcs.GetHarvestSpriteByCharacterId(character_id);
        i32 result = 0;
        if (character != nullptr)
            result = character->GetWorkDaysLeft();
        engine->stack.Push(result);
        break;
    }
    case ScriptCall::GetHarvestSpriteTaskExperience: {
        HarvestSpriteTask task = static_cast<HarvestSpriteTask>(engine->stack.Top());
        engine->stack.Pop();
        u32 character_id = engine->stack.Top();
        engine->stack.Pop();
        HarvestSprite * character = engine->save->npcs.GetHarvestSpriteByCharacterId(character_id);
        i32 result = 0;
        if (character != nullptr)
            result = character->GetTaskExperience(task);
        engine->stack.Push(result);
        break;
    }
    case ScriptCall::HasHarvestSpritePlayedMinigameToday: {
        u32 character_id = engine->stack.Top();
        engine->stack.Pop();
        HarvestSprite * character = engine->save->npcs.GetHarvestSpriteByCharacterId(character_id);
        i32 result = 0;
        if (character != nullptr)
            result = character->HasPlayedMinigameToday();
        engine->stack.Push(result);
        break;
    }
    case ScriptCall::HasHarvestSpriteMinigameExperience: {
        HarvestSpriteTask task = static_cast<HarvestSpriteTask>(engine->stack.Top());
        engine->stack.Pop();
        u32 character_id = engine->stack.Top();
        engine->stack.Pop();
        HarvestSprite * character = engine->save->npcs.GetHarvestSpriteByCharacterId(character_id);
        engine->stack.Push(character != nullptr && character->GetMinigameExperience(task) != 0);
        break;
    }
    case ScriptCall::StartHarvestSpriteTask: {
        i32 days = engine->stack.Top();
        engine->stack.Pop();
        HarvestSpriteTask task = static_cast<HarvestSpriteTask>(engine->stack.Top());
        engine->stack.Pop();
        u32 character_id = engine->stack.Top();
        engine->stack.Pop();
        HarvestSprite * character = engine->save->npcs.GetHarvestSpriteByCharacterId(character_id);
        if (character != nullptr)
            character->StartTask(task, days);
        break;
    }
    case ScriptCall::EndHarvestSpriteTaskAfterToday: {
        u32 character_id = engine->stack.Top();
        engine->stack.Pop();
        HarvestSprite * character = engine->save->npcs.GetHarvestSpriteByCharacterId(character_id);
        if (character != nullptr)
            character->EndTaskAfterToday();
        break;
    }
    case ScriptCall::IsHarvestSpriteDailyWorkComplete: {
        i32 sprite_id = engine->stack.Top();
        engine->stack.Pop();
        i32 result = 0;
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            result = scene->IsHarvestSpriteDailyWorkComplete(sprite_id);
        engine->stack.Push(result);
        break;
    }
    case ScriptCall::RunHarvestSpriteAnimalCareMinigame: {
        i32 sprite_id = engine->stack.Top();
        engine->stack.Pop();
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            scene->RunHarvestSpriteAnimalCareMinigame(sprite_id);
        return SCRIPT_YIELD;
    }
    case ScriptCall::RunHarvestSpriteWateringMinigame: {
        i32 sprite_id = engine->stack.Top();
        engine->stack.Pop();
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            scene->RunHarvestSpriteWateringMinigame(sprite_id);
        return SCRIPT_YIELD;
    }
    case ScriptCall::RunHarvestSpriteHarvestingMinigame: {
        i32 sprite_id = engine->stack.Top();
        engine->stack.Pop();
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            scene->RunHarvestSpriteHarvestingMinigame(sprite_id);
        return SCRIPT_YIELD;
    }
    case ScriptCall::RunChickenFestivalContest: {
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            scene->RunChickenFestivalContest();
        return SCRIPT_YIELD;
    }
    case ScriptCall::RunHorseRace: {
        i32 race_mode = engine->stack.Top();
        engine->stack.Pop();
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            scene->RunHorseRace(race_mode);
        return SCRIPT_YIELD;
    }
    case ScriptCall::PrepareHorseRaceEntries: {
        i32 entry_mode = engine->stack.Top();
        engine->stack.Pop();
        GameStateSaveImage * const save = engine->save;
        PrepareHorseRaceEntries(&save->horse_race, entry_mode != FESTIVAL_HORSE_RACE_ENTRIES_NPC_ONLY,
            Min<u32 const &>(200, save->clock.calendar.GetYear()));
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::OpenHorseRaceMedalExchange: {
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            scene->OpenHorseRaceMedalExchange();
        return SCRIPT_YIELD;
    }
    case ScriptCall::RunFrisbeeGame: {
        i32 game_mode = engine->stack.Top();
        engine->stack.Pop();
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            scene->RunFrisbeeGame(game_mode != FESTIVAL_FRISBEE_MODE_PRACTICE);
        return SCRIPT_YIELD;
    }
    case ScriptCall::ShowFrisbeeScoreboard: {
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            scene->ShowFrisbeeScoreboard();
        return SCRIPT_YIELD;
    }
    case ScriptCall::PrepareAnimalFestivalOpponents: {
        GameStateSaveImage * const save = engine->save;
        save->animal_festival_opponents.Generate(save->dog.frisbee_gauge_limit);
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::GetTVShoppingSelection: {
        GameStateSaveImage * const save = engine->save;
        engine->stack.Push(GetTVShoppingSelection(&save->tv_shopping));
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::GetPendingTVShoppingItem: {
        GameStateSaveImage * const save = engine->save;
        engine->stack.Push(GetTVShoppingPendingItem(&save->tv_shopping));
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::IsTVShoppingDeliveryReady: {
        GameStateSaveImage * const save = engine->save;
        engine->stack.Push(IsTVShoppingDeliveryReady(&save->tv_shopping));
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::SetTVShoppingSelection: {
        u32 item_id = engine->stack.Top();
        engine->stack.Pop();
        GameStateSaveImage * const save = engine->save;
        SetTVShoppingSelection(&save->tv_shopping, item_id);
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::ConfirmTVShoppingOrder: {
        GameStateSaveImage * const save = engine->save;
        ConfirmTVShoppingOrder(&save->tv_shopping);
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::CompleteTVShoppingDelivery: {
        switch (GetTVShoppingPendingItem(&engine->save->tv_shopping)) {
        case TV_SHOPPING_ITEM_CLOCK: engine->save->farm.farm_house.AddClock(); break;
        case TV_SHOPPING_ITEM_MIRROR: engine->save->farm.farm_house.AddMirror(); break;
        case TV_SHOPPING_ITEM_REFRIGERATOR: engine->save->farm.farm_house.AddFridge(); break;
        case TV_SHOPPING_ITEM_SHELF: engine->save->farm.farm_house.AddShelf(); break;
        case TV_SHOPPING_ITEM_KITCHEN: engine->save->farm.farm_house.AddKitchen(); break;
        case TV_SHOPPING_ITEM_CARPET: engine->save->farm.farm_house.AddCarpet(); break;
        case TV_SHOPPING_ITEM_LARGE_BED: engine->save->farm.farm_house.AddLargeBed(); break;
        case TV_SHOPPING_ITEM_KNIFE: engine->save->farm.farm_house.AddKitchenKnife(); break;
        case TV_SHOPPING_ITEM_FRYING_PAN: engine->save->farm.farm_house.AddKitchenFryingPan(); break;
        case TV_SHOPPING_ITEM_POT: engine->save->farm.farm_house.AddKitchenPot(); break;
        case TV_SHOPPING_ITEM_MIXER: engine->save->farm.farm_house.AddKitchenMixer(); break;
        case TV_SHOPPING_ITEM_WHISK: engine->save->farm.farm_house.AddKitchenWhisk(); break;
        case TV_SHOPPING_ITEM_ROLLING_PIN: engine->save->farm.farm_house.AddKitchenRollingPin(); break;
        case TV_SHOPPING_ITEM_OVEN: engine->save->farm.farm_house.AddKitchenOven(); break;
        case TV_SHOPPING_ITEM_SEASONING_SET: engine->save->farm.farm_house.AddKitchenSeasoningSet(); break;
        case TV_SHOPPING_ITEM_POWER_BERRY: break;
        }
        CompleteTVShoppingDelivery(&engine->save->tv_shopping);
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::HasReachedHundredMillionG: {
        MoneyAccount const & account = engine->save->money_account;
        // The original script reads the balance milestone for this check.
        engine->stack.Push(account.balance_exceeded_eight_digits);
        break;
    }
    case ScriptCall::HasRequiredVillagerFriendship: {
        GameStateSaveImage * const save = engine->save;
        engine->stack.Push(save->npcs.HasRequiredVillagerFriendship());
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::HasShippedOneOfEachCrop: {
        GameStateSaveImage * const save = engine->save;
        engine->stack.Push(save->farm.shipping_bin.HasShippedOneOfEachCrop());
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::HasShippedOneOfEachProduct: {
        GameStateSaveImage * const save = engine->save;
        engine->stack.Push(save->farm.shipping_bin.HasShippedOneOfEachProduct());
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::AllAnimalsHaveHighAffection: {
        GameStateSaveImage * const save = engine->save;
        engine->stack.Push(save->AllAnimalsHaveHighAffection());
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::HasShippedOneOfEachMineral: {
        GameStateSaveImage * const save = engine->save;
        engine->stack.Push(save->farm.shipping_bin.HasShippedOneOfEachMineral());
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::HasCaughtEveryFishSpecies: {
        GameStateSaveImage * const save = engine->save;
        engine->stack.Push(save->fishing_records.HasCaughtEveryFishSpecies());
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::GetTotalFishCaught: {
        GameStateSaveImage * const save = engine->save;
        engine->stack.Push(save->fishing_records.GetTotalFishCaught());
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::HasObtainedMythicTool: {
        GameStateSaveImage * const save = engine->save;
        engine->stack.Push(save->HasObtainedMythicTool());
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::GetMoney:
        engine->stack.Push(engine->save->money_account.GetBalance());
        break;
    case ScriptCall::AddMoney: {
        u32 amount = engine->stack.Top();
        engine->stack.Pop();
        GameStateSaveImage * const save = engine->save;
        AddMoneyToAccount(&save->money_account, amount);
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::SubtractMoney: {
        u32 amount = engine->stack.Top();
        engine->stack.Pop();
        GameStateSaveImage * const save = engine->save;
        SubtractMoneyFromAccount(&save->money_account, amount);
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::SelectMoonViewingPartnerAlias:
    case ScriptCall::SelectMoonViewingPartner: {
        u32 partner = WORLD_ENTITY_SLOT_COUNT;
        if (engine->save->npcs.GetSpouseCharacterId() == 0) {
            u16 love[MOON_VIEWING_CANDIDATE_COUNT];
            if (engine->save->npcs.kai.GetRivalEventCount() <= RIVAL_ROMANCE_EVENT_4)
                love[MOON_VIEWING_CANDIDATE_KAI] = engine->save->npcs.kai.GetLove();
            else
                love[MOON_VIEWING_CANDIDATE_KAI] = 0;
            if (engine->save->npcs.gray.GetRivalEventCount() <= RIVAL_ROMANCE_EVENT_4)
                love[MOON_VIEWING_CANDIDATE_GRAY] = engine->save->npcs.gray.GetLove();
            else
                love[MOON_VIEWING_CANDIDATE_GRAY] = 0;
            if (engine->save->npcs.rick.GetRivalEventCount() <= RIVAL_ROMANCE_EVENT_4)
                love[MOON_VIEWING_CANDIDATE_RICK] = engine->save->npcs.rick.GetLove();
            else
                love[MOON_VIEWING_CANDIDATE_RICK] = 0;
            if (engine->save->npcs.doctor.GetRivalEventCount() <= RIVAL_ROMANCE_EVENT_4)
                love[MOON_VIEWING_CANDIDATE_DOCTOR] = engine->save->npcs.doctor.GetLove();
            else
                love[MOON_VIEWING_CANDIDATE_DOCTOR] = 0;
            if (engine->save->npcs.cliff.GetRivalEventCount() <= RIVAL_ROMANCE_EVENT_4)
                love[MOON_VIEWING_CANDIDATE_CLIFF] = engine->save->npcs.cliff.GetLove();
            else
                love[MOON_VIEWING_CANDIDATE_CLIFF] = 0;
            i32 best = MOON_VIEWING_CANDIDATE_NONE;
            u32 highest_love = LOVE_HEART_GREEN_MIN;
            i32 candidate = 0;
            for (; candidate < MOON_VIEWING_CANDIDATE_COUNT; ++candidate) {
                if (love[candidate] > highest_love) {
                    best = candidate;
                    highest_love = love[candidate];
                } else if (love[candidate] == highest_love
                    && (best == MOON_VIEWING_CANDIDATE_NONE || ((rand() >> 8) & 1) == 0)) {
                    best = candidate;
                }
            }
            switch (best) {
            case MOON_VIEWING_CANDIDATE_KAI: partner = ENTITY_KAI; break;
            case MOON_VIEWING_CANDIDATE_GRAY: partner = ENTITY_GRAY; break;
            case MOON_VIEWING_CANDIDATE_RICK: partner = ENTITY_RICK; break;
            case MOON_VIEWING_CANDIDATE_DOCTOR: partner = ENTITY_DOCTOR; break;
            case MOON_VIEWING_CANDIDATE_CLIFF: partner = ENTITY_CLIFF; break;
            }
        } else {
            switch (engine->save->npcs.GetSpouseCharacterId()) {
            case ENTITY_KAI: partner = ENTITY_KAI; break;
            case ENTITY_GRAY: partner = ENTITY_GRAY; break;
            case ENTITY_RICK: partner = ENTITY_RICK; break;
            case ENTITY_DOCTOR: partner = ENTITY_DOCTOR; break;
            case ENTITY_CLIFF: partner = ENTITY_CLIFF; break;
            }
        }
        if (partner == WORLD_ENTITY_SLOT_COUNT)
            partner = ENTITY_RICK;
        switch (partner) {
        case ENTITY_RICK:
        default: engine->stack.Push(FESTIVAL_MOON_VIEWING_PARTNER_RICK); break;
        case ENTITY_CLIFF: engine->stack.Push(FESTIVAL_MOON_VIEWING_PARTNER_CLIFF); break;
        case ENTITY_KAI: engine->stack.Push(FESTIVAL_MOON_VIEWING_PARTNER_KAI); break;
        case ENTITY_GRAY: engine->stack.Push(FESTIVAL_MOON_VIEWING_PARTNER_GRAY); break;
        case ENTITY_DOCTOR: engine->stack.Push(FESTIVAL_MOON_VIEWING_PARTNER_DOCTOR); break;
        }
        break;
    }
    case ScriptCall::GetCookingFestivalDishRating: {
        GameStateSaveImage const * save = engine->save;
        HeldItem const & held = save->farmer.held_item;
        u32 rating = FESTIVAL_COOKING_DISH_RATING_INELIGIBLE;
        if (IsHeldItemEmpty(&held))
            goto no_cooking_entry;
        switch (held.GetKind()) {
        default:
        no_cooking_entry:
            gCurrentGameSceneScriptController->cooking_festival_player_food_id = ITEM_FOOD_NONE;
            break;
        case HELD_ITEM_KIND_FOOD: {
            Food const & food = GetHeldFood(&held);
            u32 & entered_dish = gCurrentGameSceneScriptController->cooking_festival_player_food_id;
            entered_dish = food.GetId();
            u32 category = save->event_state.cooking_festival_dish_category;
            bool eligible = false;
            switch (category) {
            case FESTIVAL_COOKING_DISH_CATEGORY_JUICE:
                switch (food.GetId()) {
                case ITEM_FOOD_GRAPE_JUICE:
                case ITEM_FOOD_FRUIT_JUICE:
                case ITEM_FOOD_VEGETABLE_JUICE:
                case ITEM_FOOD_MIXED_JUICE:
                case ITEM_FOOD_FRUIT_LATTE:
                case ITEM_FOOD_VEGETABLE_LATTE:
                case ITEM_FOOD_MIXED_LATTE:
                case ITEM_FOOD_STRAWBERRY_MILK:
                case ITEM_FOOD_TOMATO_JUICE:
                case ITEM_FOOD_PINEAPPLE_JUICE:
                case ITEM_FOOD_HOT_MILK:
                case ITEM_FOOD_RELAXATION_TEA:
                case ITEM_FOOD_FAILED_DRINK:
                    eligible = true;
                    break;
                }
                break;
            case FESTIVAL_COOKING_DISH_CATEGORY_DESSERT:
                switch (food.GetId()) {
                case ITEM_FOOD_PUMPKIN_PUDDING:
                case ITEM_FOOD_SWEET_POTATOES:
                case ITEM_FOOD_BAKED_SWEET_POTATO:
                case ITEM_FOOD_CHEESE_CAKE:
                case ITEM_FOOD_APPLE_PIE:
                case ITEM_FOOD_BAKED_APPLE:
                case ITEM_FOOD_COOKIES:
                case ITEM_FOOD_CHOCOLATE_COOKIES:
                case ITEM_FOOD_ICE_CREAM:
                case ITEM_FOOD_CAKE:
                case ITEM_FOOD_CHOCOLATE_CAKE:
                case ITEM_FOOD_PUDDING:
                case ITEM_FOOD_MOON_DUMPLINGS:
                case ITEM_FOOD_RICE_CAKE:
                case ITEM_FOOD_ROASTED_RICE_CAKE:
                case ITEM_FOOD_FAILED_DESSERT:
                case ITEM_FOOD_PANCAKES:
                case ITEM_FOOD_CANDIED_POTATO:
                    eligible = true;
                    break;
                }
                break;
            case FESTIVAL_COOKING_DISH_CATEGORY_BREAD:
                switch (food.GetId()) {
                case ITEM_FOOD_BREAD:
                case ITEM_FOOD_SANDWICH:
                case ITEM_FOOD_JAM_BUN:
                case ITEM_FOOD_DINNER_ROLL:
                case ITEM_FOOD_RAISIN_BREAD:
                case ITEM_FOOD_CURRY_BREAD:
                case ITEM_FOOD_TOAST:
                case ITEM_FOOD_FRENCH_TOAST:
                case ITEM_FOOD_FAILED_BREAD:
                    eligible = true;
                    break;
                }
                break;
            case FESTIVAL_COOKING_DISH_CATEGORY_NOODLES:
                switch (food.GetId()) {
                case ITEM_FOOD_NOODLES:
                case ITEM_FOOD_CURRY_NOODLES:
                case ITEM_FOOD_TEMPURA_NOODLES:
                case ITEM_FOOD_FRIED_NOODLES:
                case ITEM_FOOD_FAILED_NOODLES:
                    eligible = true;
                    break;
                }
                break;
            case FESTIVAL_COOKING_DISH_CATEGORY_RICE:
                switch (food.GetId()) {
                case ITEM_FOOD_RICE_BALL:
                case ITEM_FOOD_CURRY_RICE:
                case ITEM_FOOD_FRIED_RICE:
                case ITEM_FOOD_OMELET_RICE:
                case ITEM_FOOD_MUSHROOM_RICE:
                case ITEM_FOOD_BAMBOO_RICE:
                case ITEM_FOOD_TRUFFLE_RICE:
                case ITEM_FOOD_SUSHI:
                case ITEM_FOOD_CHIRASHI_SUSHI:
                case ITEM_FOOD_TOASTED_RICE_BALL:
                case ITEM_FOOD_TEMPURA_RICE:
                case ITEM_FOOD_EGG_BOWL:
                case ITEM_FOOD_RICE_GRUEL:
                    eligible = true;
                    break;
                }
                break;
            }
            if (eligible) {
                i32 stamina = food.GetStaminaGain();
                i32 score = stamina - food.GetFatigueGain();
                if (score > gCookingFestivalDishCategoryRatingThresholds[category][0])
                    rating = FESTIVAL_COOKING_DISH_RATING_EXCELLENT;
                else if (score > gCookingFestivalDishCategoryRatingThresholds[category][1])
                    rating = FESTIVAL_COOKING_DISH_RATING_GREAT;
                else if (score > gCookingFestivalDishCategoryRatingThresholds[category][2])
                    rating = FESTIVAL_COOKING_DISH_RATING_GOOD;
                else if (score > gCookingFestivalDishCategoryRatingThresholds[category][3])
                    rating = FESTIVAL_COOKING_DISH_RATING_FAIR;
                else
                    rating = FESTIVAL_COOKING_DISH_RATING_POOR;
            } else {
                rating = FESTIVAL_COOKING_DISH_RATING_INELIGIBLE;
            }
        }
        }
        engine->stack.Push(rating);
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::SelectThomasStockingGift: {
        u32 roll = (rand() >> 4) & 0xFF;
        for (u32 i = 0; i < ARRAY_COUNT(gThomasStockingGiftSelectionWeights); ++i) {
            if (roll <= gThomasStockingGiftSelectionWeights[i]) {
                engine->stack.Push(i + THOMAS_STOCKING_GIFT_MYSTRILE);
                break;
            }
            roll -= gThomasStockingGiftSelectionWeights[i];
        }
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::GetRandomSpouseGiftArticleId: {
        u32 roll = (rand() >> 4) & 0xFF;
        u32 i = 0;
        SpouseGiftArticleWeightEntry const * gift = gSpouseGiftArticleSelectionEntries;
        for (; i < ARRAY_COUNT(gSpouseGiftArticleSelectionEntries); ++gift, ++i) {
            if (roll <= gift->weight) {
                engine->stack.Push(gift->article_id);
                break;
            }
            roll -= gift->weight;
        }
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::UnlockNextVanAlbum: {
        GameStateSaveImage * const save = engine->save;
        engine->stack.Push(save->npcs.van.UnlockNextAlbum());
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::AreAllVanAlbumsAvailable: {
        bool all_available = true;
        Van const & van = engine->save->npcs.van;
        for (u32 album = 0; album < 10; ++album) {
            if (!van.IsAlbumAvailable(album)) {
                all_available = false;
                break;
            }
        }
        engine->stack.Push(all_available);
        break;
    }
    case ScriptCall::OpenNameEntry: {
        i32 target_index = engine->stack.Top();
        engine->stack.Pop();
        i32 kind = engine->stack.Top();
        engine->stack.Pop();
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            scene->OpenNameEntry(kind, target_index);
        return SCRIPT_YIELD;
    }
    case ScriptCall::HasGoldenLumberOnFarm: {
        GameStateSaveImage * const save = engine->save;
        engine->stack.Push(save->farm.HasGoldenLumber());
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::SetPlayerNicknameForSpouse: {
        u32 id = engine->stack.Top();
        engine->stack.Pop();
        char const * nickname = ScriptCallText(*engine, id);
        if (strlen(nickname) > 1
            && ((static_cast<u8>(nickname[0]) << 8) + static_cast<u8>(nickname[1])) == GameSceneTextVariables::PLAYER_NAME)
            engine->save->farmer.SetNickname(engine->save->farmer.GetName());
        else
            engine->save->farmer.SetNickname(nickname);
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::EnableScriptedNpcControl: {
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            scene->EnableScriptedNpcControl();
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::DisableScriptedNpcControl: {
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            scene->DisableScriptedNpcControl();
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::LightFireplaceOnMap: {
        i32 map_id = engine->stack.Top();
        engine->stack.Pop();
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            scene->LightFireplaceAtLocation(map_id);
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::IsFireplaceLitOnMap: {
        i32 map_id = engine->stack.Top();
        engine->stack.Pop();
        switch (map_id) {
        default:
            engine->stack.Push(false);
            break;
        case MAP_FARMHOUSE:
            engine->stack.Push(engine->save->farm.farm_house.IsFireplaceLighted());
            return SCRIPT_CONTINUE;
        case MAP_MOUNTAIN_COTTAGE:
            engine->stack.Push(engine->save->mountain_cottage_fireplace_lit);
            break;
        case MAP_TOWN_COTTAGE:
            engine->stack.Push(engine->save->town_cottage_fireplace_lit);
            break;
        }
        break;
    }
    case ScriptCall::SetVaseArticleId: {
        i32 article_id = engine->stack.Top();
        engine->stack.Pop();
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            scene->SetVaseArticleId(article_id);
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::GetVaseArticleId: {
        if (engine->save->farm.farm_house.GetVaseArticleId() == ITEM_ARTICLE_NONE) {
            engine->stack.Push(ITEM_ARTICLE_NOT_PRESENT);
            return SCRIPT_CONTINUE;
        }
        engine->stack.Push(engine->save->farm.farm_house.GetVaseArticleId());
        break;
    }
    case ScriptCall::BeginEggIncubation: {
        i32 incubator_index = engine->stack.Top();
        engine->stack.Pop();
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            scene->BeginEggIncubation(incubator_index);
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::IsIncubatorOccupied: {
        u32 incubator_index = engine->stack.Top();
        engine->stack.Pop();
        GameStateSaveImage * const save = engine->save;
        engine->stack.Push(save->farm.coop.IsIncubatorOccupied(incubator_index));
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::GetBlacksmithOrderId: {
        GameStateSaveImage * const save = engine->save;
        engine->stack.Push(save->npcs.saibara.GetOrder());
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::IsBlacksmithOrderReady: {
        GameStateSaveImage * const save = engine->save;
        engine->stack.Push(save->npcs.saibara.IsOrderComplete());
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::CollectBlacksmithOrder: {
        u32 order = engine->save->npcs.saibara.GetOrder();
        u32 tool = ITEM_TOOL_NONE;
        u32 article = ITEM_ARTICLE_NONE;
        switch (order) {
        case BLACKSMITH_ORDER_SICKLE_COPPER:
        case BLACKSMITH_ORDER_SICKLE_SILVER:
        case BLACKSMITH_ORDER_SICKLE_GOLD:
        case BLACKSMITH_ORDER_SICKLE_MYSTRILE:
        case BLACKSMITH_ORDER_SICKLE_MYTHIC:
            if (HasScriptTool(engine, ITEM_TOOL_SICKLE_IRON)) {
                switch (order) {
                case BLACKSMITH_ORDER_SICKLE_COPPER:
                default: tool = ITEM_TOOL_SICKLE_COPPER; break;
                case BLACKSMITH_ORDER_SICKLE_SILVER: tool = ITEM_TOOL_SICKLE_SILVER; break;
                case BLACKSMITH_ORDER_SICKLE_GOLD: tool = ITEM_TOOL_SICKLE_GOLD; break;
                case BLACKSMITH_ORDER_SICKLE_MYSTRILE: tool = ITEM_TOOL_SICKLE_MYSTRILE; break;
                case BLACKSMITH_ORDER_SICKLE_MYTHIC: tool = ITEM_TOOL_SICKLE_MYTHIC; break;
                }
            } else {
                ApplyPendingToolUpgrade(GetMutableFarmerToolLevel(engine->save->farmer, Farmer::TOOL_SLOT_SICKLE));
                tool = ITEM_TOOL_SICKLE_IRON;
            }
            break;
        case BLACKSMITH_ORDER_HOE_COPPER:
        case BLACKSMITH_ORDER_HOE_SILVER:
        case BLACKSMITH_ORDER_HOE_GOLD:
        case BLACKSMITH_ORDER_HOE_MYSTRILE:
        case BLACKSMITH_ORDER_HOE_MYTHIC:
            if (HasScriptTool(engine, ITEM_TOOL_HOE_IRON)) {
                switch (order) {
                case BLACKSMITH_ORDER_HOE_COPPER:
                default: tool = ITEM_TOOL_HOE_COPPER; break;
                case BLACKSMITH_ORDER_HOE_SILVER: tool = ITEM_TOOL_HOE_SILVER; break;
                case BLACKSMITH_ORDER_HOE_GOLD: tool = ITEM_TOOL_HOE_GOLD; break;
                case BLACKSMITH_ORDER_HOE_MYSTRILE: tool = ITEM_TOOL_HOE_MYSTRILE; break;
                case BLACKSMITH_ORDER_HOE_MYTHIC: tool = ITEM_TOOL_HOE_MYTHIC; break;
                }
            } else {
                ApplyPendingToolUpgrade(GetMutableFarmerToolLevel(engine->save->farmer, Farmer::TOOL_SLOT_HOE));
                tool = ITEM_TOOL_HOE_IRON;
            }
            break;
        case BLACKSMITH_ORDER_AXE_COPPER:
        case BLACKSMITH_ORDER_AXE_SILVER:
        case BLACKSMITH_ORDER_AXE_GOLD:
        case BLACKSMITH_ORDER_AXE_MYSTRILE:
        case BLACKSMITH_ORDER_AXE_MYTHIC:
            if (HasScriptTool(engine, ITEM_TOOL_AXE_IRON)) {
                switch (order) {
                case BLACKSMITH_ORDER_AXE_COPPER:
                default: tool = ITEM_TOOL_AXE_COPPER; break;
                case BLACKSMITH_ORDER_AXE_SILVER: tool = ITEM_TOOL_AXE_SILVER; break;
                case BLACKSMITH_ORDER_AXE_GOLD: tool = ITEM_TOOL_AXE_GOLD; break;
                case BLACKSMITH_ORDER_AXE_MYSTRILE: tool = ITEM_TOOL_AXE_MYSTRILE; break;
                case BLACKSMITH_ORDER_AXE_MYTHIC: tool = ITEM_TOOL_AXE_MYTHIC; break;
                }
            } else {
                ApplyPendingToolUpgrade(GetMutableFarmerToolLevel(engine->save->farmer, Farmer::TOOL_SLOT_AXE));
                tool = ITEM_TOOL_AXE_IRON;
            }
            break;
        case BLACKSMITH_ORDER_HAMMER_COPPER:
        case BLACKSMITH_ORDER_HAMMER_SILVER:
        case BLACKSMITH_ORDER_HAMMER_GOLD:
        case BLACKSMITH_ORDER_HAMMER_MYSTRILE:
        case BLACKSMITH_ORDER_HAMMER_MYTHIC:
            if (HasScriptTool(engine, ITEM_TOOL_HAMMER_IRON)) {
                switch (order) {
                case BLACKSMITH_ORDER_HAMMER_COPPER:
                default: tool = ITEM_TOOL_HAMMER_COPPER; break;
                case BLACKSMITH_ORDER_HAMMER_SILVER: tool = ITEM_TOOL_HAMMER_SILVER; break;
                case BLACKSMITH_ORDER_HAMMER_GOLD: tool = ITEM_TOOL_HAMMER_GOLD; break;
                case BLACKSMITH_ORDER_HAMMER_MYSTRILE: tool = ITEM_TOOL_HAMMER_MYSTRILE; break;
                case BLACKSMITH_ORDER_HAMMER_MYTHIC: tool = ITEM_TOOL_HAMMER_MYTHIC; break;
                }
            } else {
                ApplyPendingToolUpgrade(GetMutableFarmerToolLevel(engine->save->farmer, Farmer::TOOL_SLOT_HAMMER));
                tool = ITEM_TOOL_HAMMER_IRON;
            }
            break;
        case BLACKSMITH_ORDER_WATERING_CAN_COPPER:
        case BLACKSMITH_ORDER_WATERING_CAN_SILVER:
        case BLACKSMITH_ORDER_WATERING_CAN_GOLD:
        case BLACKSMITH_ORDER_WATERING_CAN_MYSTRILE:
        case BLACKSMITH_ORDER_WATERING_CAN_MYTHIC:
            if (HasScriptTool(engine, ITEM_TOOL_WATERING_CAN_IRON)) {
                switch (order) {
                case BLACKSMITH_ORDER_WATERING_CAN_COPPER:
                default: tool = ITEM_TOOL_WATERING_CAN_COPPER; break;
                case BLACKSMITH_ORDER_WATERING_CAN_SILVER: tool = ITEM_TOOL_WATERING_CAN_SILVER; break;
                case BLACKSMITH_ORDER_WATERING_CAN_GOLD: tool = ITEM_TOOL_WATERING_CAN_GOLD; break;
                case BLACKSMITH_ORDER_WATERING_CAN_MYSTRILE: tool = ITEM_TOOL_WATERING_CAN_MYSTRILE; break;
                case BLACKSMITH_ORDER_WATERING_CAN_MYTHIC: tool = ITEM_TOOL_WATERING_CAN_MYTHIC; break;
                }
            } else {
                ApplyPendingToolUpgrade(GetMutableFarmerToolLevel(engine->save->farmer, Farmer::TOOL_SLOT_WATERING_CAN));
                tool = ITEM_TOOL_WATERING_CAN_IRON;
            }
            break;
        case BLACKSMITH_ORDER_FISHING_ROD_COPPER:
        case BLACKSMITH_ORDER_FISHING_ROD_SILVER:
        case BLACKSMITH_ORDER_FISHING_ROD_GOLD:
        case BLACKSMITH_ORDER_FISHING_ROD_MYSTRILE:
        case BLACKSMITH_ORDER_FISHING_ROD_MYTHIC:
            if (HasScriptTool(engine, ITEM_TOOL_FISHING_ROD_IRON)) {
                switch (order) {
                case BLACKSMITH_ORDER_FISHING_ROD_COPPER:
                default: tool = ITEM_TOOL_FISHING_ROD_COPPER; break;
                case BLACKSMITH_ORDER_FISHING_ROD_SILVER: tool = ITEM_TOOL_FISHING_ROD_SILVER; break;
                case BLACKSMITH_ORDER_FISHING_ROD_GOLD: tool = ITEM_TOOL_FISHING_ROD_GOLD; break;
                case BLACKSMITH_ORDER_FISHING_ROD_MYSTRILE: tool = ITEM_TOOL_FISHING_ROD_MYSTRILE; break;
                case BLACKSMITH_ORDER_FISHING_ROD_MYTHIC: tool = ITEM_TOOL_FISHING_ROD_MYTHIC; break;
                }
            } else {
                ApplyPendingToolUpgrade(GetMutableFarmerToolLevel(engine->save->farmer, Farmer::TOOL_SLOT_FISHING_ROD));
                tool = ITEM_TOOL_FISHING_ROD_IRON;
            }
            break;
        case BLACKSMITH_ORDER_BRACELET: article = ITEM_ARTICLE_BRACELET; break;
        case BLACKSMITH_ORDER_NECKLACE: article = ITEM_ARTICLE_NECKLACE; break;
        case BLACKSMITH_ORDER_EARRINGS: article = ITEM_ARTICLE_EARRINGS; break;
        case BLACKSMITH_ORDER_BROOCH: article = ITEM_ARTICLE_BROOCH; break;
        case BLACKSMITH_ORDER_MAYONNAISE_MAKER:
        case BLACKSMITH_ORDER_CHEESE_MAKER:
        case BLACKSMITH_ORDER_YARN_MAKER:
            break;
        }
        u32 result = BLACKSMITH_COLLECTION_NOT_PLACED;
        bool complete = false;
        if (tool != ITEM_TOOL_NONE) {
            ToolStack & held = engine->save->farmer.held_tool;
            if (held.IsEmpty()) {
                held = ToolStack(Tool(tool), 1);
                result = BLACKSMITH_COLLECTION_HELD;
                complete = true;
            } else if (held.GetTool().GetId() == tool && held.GetAmount() < 99) {
                held.AddAmount(1);
                result = BLACKSMITH_COLLECTION_HELD;
                complete = true;
            } else if (engine->save->farmer.rucksack.AddAmountOfTool(tool, 1) == 0) {
                result = BLACKSMITH_COLLECTION_RUCKSACK;
                complete = true;
            } else if (engine->save->farm.farm_house.tool_chest.AddAmountOf(tool, 1) == 0) {
                result = BLACKSMITH_COLLECTION_STORAGE;
                complete = true;
            }
            if (complete) {
                switch (order) {
                case BLACKSMITH_ORDER_SICKLE_MYTHIC:
                case BLACKSMITH_ORDER_HOE_MYTHIC:
                case BLACKSMITH_ORDER_AXE_MYTHIC:
                case BLACKSMITH_ORDER_HAMMER_MYTHIC:
                case BLACKSMITH_ORDER_WATERING_CAN_MYTHIC:
                case BLACKSMITH_ORDER_FISHING_ROD_MYTHIC:
                    engine->save->MarkMythicToolObtained();
                    break;
                }
            }
        } else if (article != ITEM_ARTICLE_NONE) {
            HeldItem & held = engine->save->farmer.held_item;
            if (IsHeldItemEmpty(&held)) {
                SetHeldArticle(&held, Article(article));
                result = BLACKSMITH_COLLECTION_HELD;
                complete = true;
            } else if (engine->save->farmer.rucksack.AddAmountOfArticle(article, 1) == 0) {
                result = BLACKSMITH_COLLECTION_RUCKSACK;
                complete = true;
            } else {
                Shelf * shelf = engine->save->farm.farm_house.GetShelf();
                if (shelf != nullptr && shelf->AddAmountOf(article, 1) == 0) {
                    result = BLACKSMITH_COLLECTION_STORAGE;
                    complete = true;
                }
            }
        } else {
            complete = true;
        }
        if (complete)
            engine->save->npcs.saibara.CollectOrder();
        engine->stack.Push(result);
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::SetGameTime: {
        i32 minute = engine->stack.Top();
        engine->stack.Pop();
        i32 hour = engine->stack.Top();
        engine->stack.Pop();
        GameScene * const scene = engine->scene;
        if (scene != nullptr) {
            GameTime time(hour, minute);
            scene->SetGameTime(time);
        }
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::IsLetterWaiting: {
        u32 letter_id = engine->stack.Top();
        engine->stack.Pop();
        GameStateSaveImage * const save = engine->save;
        engine->stack.Push(save->farm.farm_house.mailbox.IsLetterWaiting(letter_id));
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::IsLetterRead: {
        u32 letter_id = engine->stack.Top();
        engine->stack.Pop();
        GameStateSaveImage * const save = engine->save;
        engine->stack.Push(save->farm.farm_house.mailbox.IsLetterRead(letter_id));
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::DeliverLetter: {
        u32 letter_id = engine->stack.Top();
        engine->stack.Pop();
        GameStateSaveImage * const save = engine->save;
        save->farm.farm_house.mailbox.DeliverLetter(letter_id);
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::MarkLetterRead: {
        u32 letter_id = engine->stack.Top();
        engine->stack.Pop();
        GameStateSaveImage * const save = engine->save;
        save->farm.farm_house.mailbox.MarkLetterRead(letter_id);
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::GetWaitingLetterCount: {
        GameStateSaveImage * const save = engine->save;
        engine->stack.Push(save->farm.farm_house.mailbox.GetWaitingLetterCount());
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::GetReadLetterCount: {
        GameStateSaveImage * const save = engine->save;
        engine->stack.Push(save->farm.farm_house.mailbox.GetReadLetterCount());
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::PlacePlayerAtFarmhouseBed: {
        if (engine->scene != nullptr) {
            u32 level = engine->save->farm.farm_house.GetUpgradeLevel();
            GameScene * scene = engine->scene;
            i32 x = gFarmHouseBedXPositions[level];
            scene->ChangeMap(MAP_FARMHOUSE, x, 112);
            engine->scene->SetEntityPosition(ENTITY_PLAYER, x, 112, FACING_LEFT);
        }
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::FlashScreenColor: {
        u32 blue = engine->stack.Top();
        engine->stack.Pop();
        u32 green = engine->stack.Top();
        engine->stack.Pop();
        u32 red = engine->stack.Top();
        engine->stack.Pop();
        if (engine->scene != nullptr)
            engine->scene->FlashScreenColor(RGB(red, green, blue));
        return SCRIPT_YIELD;
    }
    case ScriptCall::IsPlayerHoldingTool: {
        engine->stack.Push(engine->scene->IsPlayerHoldingTool());
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::GenerateMineFloorLayout: {
        i32 floor = engine->stack.Top();
        engine->stack.Pop();
        i32 mine = engine->stack.Top();
        engine->stack.Pop();
        if (engine->scene != nullptr)
            GenerateMineFloorLayout(engine->scene, mine, floor);
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::RebuildMapEntitiesForNewDay: {
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            scene->RebuildMapEntitiesForNewDay();
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::CanStoreTool: {
        u32 tool_id = engine->stack.Top();
        engine->stack.Pop();
        engine->stack.Push(CanStoreScriptTool(engine, tool_id));
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::CanStoreFood: {
        u32 food_id = engine->stack.Top();
        engine->stack.Pop();
        engine->stack.Push(CanStoreScriptFood(engine, food_id));
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::CanStoreArticle: {
        u32 article_id = engine->stack.Top();
        engine->stack.Pop();
        engine->stack.Push(CanStoreScriptArticle(engine, article_id));
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::PlayerOwnsTool: {
        u32 tool_id = engine->stack.Top();
        engine->stack.Pop();
        engine->stack.Push(HasScriptTool(engine, tool_id));
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::PlayerOwnsFood: {
        u32 food_id = engine->stack.Top();
        engine->stack.Pop();
        engine->stack.Push(HasScriptFood(engine, food_id));
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::PlayerOwnsArticle: {
        u32 article_id = engine->stack.Top();
        engine->stack.Pop();
        engine->stack.Push(HasScriptArticle(engine, article_id));
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::EnableShootingStarShippingBonus:
        engine->save->shooting_star_shipping_bonus = true;
        break;
    case ScriptCall::GetProductShipmentCount: {
        i32 product_id = engine->stack.Top();
        engine->stack.Pop();
        if (engine->save->farm.shipping_bin.IsDisplayEnabled(product_id))
            engine->stack.Push(engine->save->farm.shipping_bin.GetAmountShipped(product_id));
        else
            engine->stack.Push(0);
        break;
    }
    case ScriptCall::GetCowCount: {
        GameStateSaveImage * const save = engine->save;
        engine->stack.Push(save->farm.barn.CountCows());
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::GetSheepCount: {
        GameStateSaveImage * const save = engine->save;
        engine->stack.Push(save->farm.barn.CountSheeps());
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::GetChickenCount: {
        GameStateSaveImage * const save = engine->save;
        engine->stack.Push(save->farm.coop.CountChickens());
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::GivePlayerBasket:
        engine->save->farmer.MarkShippingBasketOwned();
        if (engine->scene != nullptr)
            engine->scene->GivePlayerBasket();
        return SCRIPT_YIELD;
    case ScriptCall::PlayerOwnsBasket: {
        GameStateSaveImage * const save = engine->save;
        engine->stack.Push(save->farmer.HasShippingBasket());
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::UpgradeRucksack: {
        GameStateSaveImage * const save = engine->save;
        save->farmer.rucksack.Upgrade();
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::GetRucksackUpgradeLevel: {
        GameStateSaveImage * const save = engine->save;
        engine->stack.Push(save->farmer.rucksack.GetUpgradeLevel());
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::ChangePlayerStaminaAndFatigue: {
        i32 fatigue_delta = engine->stack.Top();
        engine->stack.Pop();
        i32 stamina_delta = engine->stack.Top();
        engine->stack.Pop();
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            scene->ChangePlayerStaminaAndFatigue(stamina_delta, fatigue_delta);
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::RefreshAllNpcSchedules: {
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            scene->RefreshAllNpcSchedules();
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::DoesAnimalExist: {
        i32 animal_index = engine->stack.Top();
        engine->stack.Pop();
        i32 animal_kind = engine->stack.Top();
        engine->stack.Pop();
        engine->stack.Push(GetScriptAnimal(engine, animal_kind, animal_index) != nullptr);
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::CreateFarmHorse: {
        i32 y = engine->stack.Top();
        engine->stack.Pop();
        i32 x = engine->stack.Top();
        engine->stack.Pop();
        i32 map_id = engine->stack.Top();
        engine->stack.Pop();
        i32 age_stage = engine->stack.Top();
        engine->stack.Pop();
        i32 skip_creation = engine->stack.Top();
        engine->stack.Pop();
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            scene->CreateFarmHorse(skip_creation, age_stage, map_id, x, y);
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::RemoveFarmHorse: {
        i32 unused_value = engine->stack.Top();
        engine->stack.Pop();
        i32 skip_removal = engine->stack.Top();
        engine->stack.Pop();
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            scene->RemoveFarmHorse(skip_removal, unused_value);
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::SetTextVariableToAnimalName: {
        i32 index = engine->stack.Top();
        engine->stack.Pop();
        i32 kind = engine->stack.Top();
        engine->stack.Pop();
        u32 text_slot = engine->stack.Top();
        engine->stack.Pop();
        Animal * animal = GetScriptAnimal(engine, kind, index);
        if (animal != nullptr && engine->scene != nullptr)
            engine->scene->TextVariableSetString(text_slot, animal->GetName());
        break;
    }
    case ScriptCall::GetInteractingAnimalIndex: {
        i32 slot = 0;
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            slot = scene->GetInteractingAnimalIndex();
        engine->stack.Push(slot);
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::WasAnimalSpokenToToday: {
        i32 animal_index = engine->stack.Top();
        engine->stack.Pop();
        i32 animal_kind = engine->stack.Top();
        engine->stack.Pop();
        Animal * animal = GetScriptAnimal(engine, animal_kind, animal_index);
        if (animal != nullptr)
            engine->stack.Push(animal->HasBeenTalkedTo());
        else
            engine->stack.Push(0);
        break;
    }
    case ScriptCall::MarkAnimalSpokenTo: {
        i32 animal_index = engine->stack.Top();
        engine->stack.Pop();
        i32 animal_kind = engine->stack.Top();
        engine->stack.Pop();
        Animal * animal = GetScriptAnimal(engine, animal_kind, animal_index);
        if (animal != nullptr)
            animal->SetTalkedTo();
        break;
    }
    case ScriptCall::GetAnimalAge: {
        i32 animal_index = engine->stack.Top();
        engine->stack.Pop();
        i32 animal_kind = engine->stack.Top();
        engine->stack.Pop();
        Animal * animal = GetScriptAnimal(engine, animal_kind, animal_index);
        if (animal != nullptr)
            engine->stack.Push(animal->GetAge());
        else
            engine->stack.Push(0);
        break;
    }
    case ScriptCall::AddAnimalAffection: {
        i32 amount = engine->stack.Top();
        engine->stack.Pop();
        i32 animal_index = engine->stack.Top();
        engine->stack.Pop();
        i32 animal_kind = engine->stack.Top();
        engine->stack.Pop();
        Animal * animal = GetScriptAnimal(engine, animal_kind, animal_index);
        if (animal != nullptr)
            animal->AddAffection(amount);
        break;
    }
    case ScriptCall::IsAnimalUnhappy: {
        i32 animal_index = engine->stack.Top();
        engine->stack.Pop();
        i32 animal_kind = engine->stack.Top();
        engine->stack.Pop();
        Livestock * animal = static_cast<Livestock *>(GetScriptAnimal(engine, animal_kind, animal_index));
        if (animal != nullptr)
            engine->stack.Push(animal->IsUnhappy());
        else
            engine->stack.Push(0);
        break;
    }
    case ScriptCall::IsAnimalSick: {
        i32 animal_index = engine->stack.Top();
        engine->stack.Pop();
        i32 animal_kind = engine->stack.Top();
        engine->stack.Pop();
        Livestock * animal = static_cast<Livestock *>(GetScriptAnimal(engine, animal_kind, animal_index));
        if (animal != nullptr)
            engine->stack.Push(animal->IsSick());
        else
            engine->stack.Push(0);
        break;
    }
    case ScriptCall::IsAnimalPregnant: {
        i32 animal_index = engine->stack.Top();
        engine->stack.Pop();
        i32 animal_kind = engine->stack.Top();
        engine->stack.Pop();
        BarnAnimal * animal = static_cast<BarnAnimal *>(GetScriptAnimal(engine, animal_kind, animal_index));
        if (animal != nullptr)
            engine->stack.Push(animal->IsPregnant());
        else
            engine->stack.Push(0);
        break;
    }
    case ScriptCall::GetAnimalHealthyPregnancyDays: {
        i32 animal_index = engine->stack.Top();
        engine->stack.Pop();
        i32 animal_kind = engine->stack.Top();
        engine->stack.Pop();
        BarnAnimal * animal = static_cast<BarnAnimal *>(GetScriptAnimal(engine, animal_kind, animal_index));
        if (animal != nullptr)
            engine->stack.Push(animal->GetDaysPregnantHealthy());
        else
            engine->stack.Push(0);
        break;
    }
    case ScriptCall::GetAnimalAffection: {
        i32 animal_index = engine->stack.Top();
        engine->stack.Pop();
        i32 animal_kind = engine->stack.Top();
        engine->stack.Pop();
        Animal * animal = GetScriptAnimal(engine, animal_kind, animal_index);
        i32 result = 0;
        if (animal != nullptr)
            result = animal->GetAffection();
        engine->stack.Push(result);
        break;
    }
    case ScriptCall::GetAnimalGrowthStage: {
        u32 slot = engine->stack.Top();
        engine->stack.Pop();
        u32 kind = engine->stack.Top();
        engine->stack.Pop();
        u32 stage = 0;
        switch (kind) {
        case ANIMAL_KIND_HORSE: {
            Horse const * horse = engine->save->farm.GetHorse();
            if (horse != nullptr)
                stage = horse->GetGrowthStage();
            break;
        }
        case ANIMAL_KIND_DOG:
            stage = engine->save->dog.GetGrowthStage();
            break;
        case ANIMAL_KIND_COW: {
            Cow const * cow = engine->save->farm.barn.GetCow(slot);
            if (cow != nullptr)
                stage = cow->GetGrowthStage();
            break;
        }
        case ANIMAL_KIND_SHEEP: {
            Sheep const * sheep = engine->save->farm.barn.GetSheep(slot);
            if (sheep != nullptr)
                stage = sheep->GetGrowthStage();
            break;
        }
        case ANIMAL_KIND_CHICKEN: {
            Chicken const * chicken = engine->save->farm.coop.GetChicken(slot);
            if (chicken != nullptr)
                stage = chicken->GetGrowthStage();
            break;
        }
        }
        engine->stack.Push(stage);
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::IsSheepSheared: {
        i32 animal_index = engine->stack.Top();
        engine->stack.Pop();
        Sheep * animal = static_cast<Sheep *>(GetScriptAnimal(engine, ANIMAL_KIND_SHEEP, animal_index));
        if (animal != nullptr)
            engine->stack.Push(animal->IsSheared());
        else
            engine->stack.Push(0);
        break;
    }
    case ScriptCall::SetContestAnimal: {
        i32 animal_index = engine->stack.Top();
        engine->stack.Pop();
        i32 animal_kind = engine->stack.Top();
        engine->stack.Pop();
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            scene->SetContestAnimal(animal_kind, animal_index);
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::ClearContestAnimal: {
        i32 animal_kind = engine->stack.Top();
        engine->stack.Pop();
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            scene->ClearContestAnimal(animal_kind);
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::GetContestAnimalIndex: {
        i32 animal_kind = engine->stack.Top();
        engine->stack.Pop();
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            engine->stack.Push(scene->GetContestAnimalIndex(animal_kind));
        else
            engine->stack.Push(0);
        break;
    }
    case ScriptCall::CountLivestockByLifeState: {
        u32 state = engine->stack.Top();
        engine->stack.Pop();
        u32 kind = engine->stack.Top();
        engine->stack.Pop();
        u32 count = 0;
        switch (kind) {
        case ANIMAL_KIND_COW:
            for (u32 slot = 0; slot < engine->save->farm.barn.GetCapacity(); ++slot) {
                Cow const * cow = engine->save->farm.barn.GetCow(slot);
                if (cow != nullptr && cow->GetLifeState() == state)
                    ++count;
            }
            break;
        case ANIMAL_KIND_SHEEP:
            for (u32 slot = 0; slot < engine->save->farm.barn.GetCapacity(); ++slot) {
                Sheep const * sheep = engine->save->farm.barn.GetSheep(slot);
                if (sheep != nullptr && sheep->GetLifeState() == state)
                    ++count;
            }
            break;
        case ANIMAL_KIND_CHICKEN:
            for (u32 slot = 0; slot < engine->save->farm.coop.GetCapacity(); ++slot) {
                Chicken const * chicken = engine->save->farm.coop.GetChicken(slot);
                if (chicken != nullptr && chicken->GetLifeState() == state)
                    ++count;
            }
            break;
        case ANIMAL_KIND_HORSE:
        case ANIMAL_KIND_DOG:
            break;
        }
        engine->stack.Push(count);
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::ShowLivestockNeglectDeathSummary:
        if (engine->scene != nullptr)
            ShowLivestockNeglectDeathSummary(engine->scene);
        return SCRIPT_YIELD;
    case ScriptCall::RemoveLivestockDeadFromNeglect:
        if (engine->scene != nullptr)
            RemoveLivestockDeadFromNeglect(engine->scene);
        return SCRIPT_CONTINUE;
    case ScriptCall::ShowNaturalLivestockDeathSummary:
        if (engine->scene != nullptr)
            ShowNaturalLivestockDeathSummary(engine->scene);
        return SCRIPT_YIELD;
    case ScriptCall::RemoveNaturallyDeadLivestock:
        if (engine->scene != nullptr)
            RemoveNaturallyDeadLivestock(engine->scene);
        return SCRIPT_CONTINUE;
    case ScriptCall::ObtainPowerBerry: {
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            scene->ObtainPowerBerry();
        return SCRIPT_YIELD;
    }
    case ScriptCall::ObtainMysticBerry: {
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            scene->ObtainMysticBerry();
        return SCRIPT_YIELD;
    }
    case ScriptCall::IsPlayerRidingHorse: {
        i32 result = 0;
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            result = scene->IsPlayerRidingHorse();
        engine->stack.Push(result);
        break;
    }
    case ScriptCall::GetPresentedItemKind: {
        i32 result = 0;
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            result = scene->GetPresentedItemKind();
        engine->stack.Push(result);
        break;
    }
    case ScriptCall::GetPresentedItemId: {
        i32 result = 0;
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            result = scene->GetPresentedItemId();
        engine->stack.Push(result);
        break;
    }
    case ScriptCall::IsPresentedItemGiftWrapped: {
        i32 result = 0;
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            result = scene->IsPresentedItemGiftWrapped();
        engine->stack.Push(result);
        break;
    }
    case ScriptCall::GetIncubatorCapacity: {
        GameStateSaveImage * const save = engine->save;
        engine->stack.Push(save->farm.coop.GetIncubatorCapacity());
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::IsEggReadyToHatch: {
        u32 incubator_index = engine->stack.Top();
        engine->stack.Pop();
        engine->stack.Push(engine->save->farm.coop.ShouldHatch(incubator_index));
        break;
    }
    case ScriptCall::TryHatchEgg: {
        u32 incubator_index = engine->stack.Top();
        engine->stack.Pop();
        i32 slot = engine->save->farm.coop.AttemptHatch(incubator_index);
        engine->stack.Push(slot);
        if (engine->scene != nullptr)
            engine->scene->RefreshEntity(ENTITY_ANIMAL_CHICKEN_SLOT_1 + slot);
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::GetPregnancyStallCapacity: {
        GameStateSaveImage * const save = engine->save;
        engine->stack.Push(save->farm.barn.GetPregnancyStallCapacity());
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::IsBarnAnimalReadyToGiveBirth: {
        u32 pregnancy_stall_index = engine->stack.Top();
        engine->stack.Pop();
        GameStateSaveImage * const save = engine->save;
        engine->stack.Push(save->farm.barn.IsReadyToGiveBirth(pregnancy_stall_index));
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::TryDeliverBarnAnimal: {
        u32 stall_index = engine->stack.Top();
        engine->stack.Pop();
        i32 slot = engine->save->farm.barn.AttemptBirth(stall_index);
        engine->stack.Push(slot);
        if (engine->scene != nullptr)
            engine->scene->RefreshEntity(ENTITY_BARN_ANIMAL_SLOT_1 + slot);
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::IsCowAtBarnSlot: {
        u32 barn_slot = engine->stack.Top();
        engine->stack.Pop();
        if (engine->save->farm.barn.GetCow(barn_slot) != nullptr) {
            engine->stack.Push(TRUE);
            return SCRIPT_CONTINUE;
        }
        if (engine->save->farm.barn.GetSheep(barn_slot) != nullptr)
            engine->stack.Push(FALSE);
        else
            engine->stack.Push(0);
        break;
    }
    case ScriptCall::CreatePlayerChildEntity: {
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            scene->CreatePlayerChildEntity();
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::DescendMineFloor:
        if (engine->scene != nullptr)
            DescendMineFloor(engine->scene);
        return SCRIPT_CONTINUE;
    case ScriptCall::SetTextVariableToCaughtFishName: {
        u32 text_slot = engine->stack.Top();
        engine->stack.Pop();
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            scene->TextVariableSetString(text_slot, scene->GetCaughtFish()->name);
        break;
    }
    case ScriptCall::GetCaughtFishSizeInCentimeters: {
        i32 result = 0;
        if (GameScene * scene = engine->scene)
            result = scene->GetCaughtFish()->size;
        engine->stack.Push(result);
        break;
    }
    case ScriptCall::IsCaughtFishAtMaximumSize: {
        i32 result = 0;
        if (GameScene * scene = engine->scene)
            result = scene->GetCaughtFish()->new_size_record;
        engine->stack.Push(result);
        break;
    }
    case ScriptCall::IsKingFishCatch: {
        i32 result = 0;
        if (GameScene * scene = engine->scene)
            result = scene->GetCaughtFish()->king_fish;
        engine->stack.Push(result);
        break;
    }
    case ScriptCall::ShowTelevisionMessage: {
        i32 message = engine->stack.Top();
        engine->stack.Pop();
        if (engine->scene != nullptr)
            engine->scene->TalkTelevisionMessage(ScriptCallText(*engine, message));
        return SCRIPT_YIELD;
    }
    case ScriptCall::BuildMountainCottage: {
        GameStateSaveImage * const save = engine->save;
        save->MarkMountainCottageOwned();
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::BuildSeasideCottage: {
        GameStateSaveImage * const save = engine->save;
        save->MarkSeasideCottageOwned();
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::OpenDoor: {
        i32 door_index = engine->stack.Top();
        engine->stack.Pop();
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            scene->OpenDoor(door_index);
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::CloseDoor: {
        i32 door_index = engine->stack.Top();
        engine->stack.Pop();
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            scene->CloseDoor(door_index);
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::IsToolCursed: {
        u32 tool_id = engine->stack.Top();
        engine->stack.Pop();
        GameStateSaveImage * const save = engine->save;
        engine->stack.Push(save->cursed_tools.IsCursed(tool_id));
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::AdvanceCursedToolEquippedDays: {
        u32 tool_id = engine->stack.Top();
        engine->stack.Pop();
        GameStateSaveImage * const save = engine->save;
        engine->stack.Push(save->cursed_tools.AdvanceEquippedDays(tool_id));
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::TryRemoveCursedToolAtChurch: {
        u32 tool_id = engine->stack.Top();
        engine->stack.Pop();
        GameStateSaveImage * const save = engine->save;
        engine->stack.Push(save->cursed_tools.AttemptChurchRemoval(tool_id));
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::CreateNewYearSunriseEffect: {
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            scene->CreateNewYearSunriseEffect();
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::PlayNewYearSunriseEffect: {
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            scene->PlayNewYearSunriseEffect();
        return SCRIPT_YIELD;
    }
    case ScriptCall::DestroyNewYearSunriseEffect: {
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            scene->DestroyNewYearSunriseEffect();
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::PlayStarSparkleEffect: {
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            scene->PlayStarSparkleEffect();
        return SCRIPT_YIELD;
    }
    case ScriptCall::EnterHotSpringBathingState: {
        if (engine->scene != nullptr)
            engine->scene->EnterHotSpringBathingState();
        return SCRIPT_END;
    }
    case ScriptCall::ExitHotSpringBathingState: {
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            scene->ExitHotSpringBathingState();
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::PreservePlayerLocationForNextDay: {
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            scene->PreservePlayerLocationForNextDay();
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::ClearPreservedPlayerLocation: {
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            scene->ClearPreservedPlayerLocation();
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::GetPreservedPlayerMapId: {
        i32 result = MAP_FARMHOUSE;
        if (GameScene * scene = engine->scene)
            result = scene->GetPreservedPlayerMapId();
        engine->stack.Push(result);
        break;
    }
    case ScriptCall::EatRandomMeal: {
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            scene->EatRandomMeal();
        return SCRIPT_YIELD;
    }
    case ScriptCall::PreparePlayerForScriptedAnimation: {
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            scene->PreparePlayerForScriptedAnimation();
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::RestorePlayerAfterScriptedAnimation: {
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            scene->RestorePlayerAfterScriptedAnimation();
        return SCRIPT_YIELD;
    }
    case ScriptCall::CreateEventIcon: {
        i32 icon_id = engine->stack.Top();
        engine->stack.Pop();
        i32 priority = engine->stack.Top();
        engine->stack.Pop();
        i32 y = engine->stack.Top();
        engine->stack.Pop();
        i32 x = engine->stack.Top();
        engine->stack.Pop();
        i32 slot = engine->stack.Top();
        engine->stack.Pop();
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            scene->CreateEventIcon(slot, x, y, priority, static_cast<u16>(icon_id));
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::RemoveEventIcon: {
        i32 slot = engine->stack.Top();
        engine->stack.Pop();
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            scene->RemoveEventIcon(slot);
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::GetToolIconId: {
        u32 id = engine->stack.Top();
        engine->stack.Pop();
        engine->stack.Push(Tool(id).GetIconId());
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::GetFoodIconId: {
        u32 id = engine->stack.Top();
        engine->stack.Pop();
        engine->stack.Push(Food(id).GetIconId());
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::GetArticleIconId: {
        u32 id = engine->stack.Top();
        engine->stack.Pop();
        engine->stack.Push(Article(id).GetIconId());
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::SetPlayerActorUpdateSuspended: {
        i32 suspended = engine->stack.Top();
        engine->stack.Pop();
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            scene->SetPlayerActorUpdateSuspended(suspended != 0 ? TRUE : FALSE);
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::GetPlayerOutfitColor:
        engine->stack.Push(GetFarmerOutfitColor(engine->save->farmer));
        break;
    case ScriptCall::SetPlayerOutfitColor: {
        u32 color = engine->stack.Top();
        engine->stack.Pop();
        SetFarmerOutfitColor(engine->save->farmer, color);
        break;
    }
    case ScriptCall::RemoveAllOwnedArticles: {
        u32 article_id = engine->stack.Top();
        engine->stack.Pop();
        HeldItem & held = engine->save->farmer.held_item;
        if (!IsHeldItemEmpty(&held) && held.GetKind() == HELD_ITEM_KIND_ARTICLE
            && held.GetArticle().GetId() == article_id)
            ClearHeldItem(&held);

        Rucksack & rucksack = engine->save->farmer.rucksack;
        for (u32 slot = 0; slot < rucksack.GetSize(); ++slot) {
            RucksackItem & item = rucksack.GetItemAt(slot);
            if (!item.IsEmpty() && item.GetKind() == RucksackItem::KIND_ARTICLE
                && item.GetArticle().GetId() == article_id)
                item = RucksackItem();
        }

        if (engine->save->farm.farm_house.GetShelf() != nullptr) {
            Shelf & shelf = *engine->save->farm.farm_house.GetShelf();
            for (u32 slot = 0; slot < Shelf::CAPACITY; ++slot) {
                ArticleStack & item = *shelf.GetArticleStackAt(slot);
                if (!item.IsEmpty() && item.GetArticle().GetId() == article_id)
                    item = ArticleStack();
            }
        }
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::AddAffectionToAllFarmAnimals: {
        i32 amount = engine->stack.Top();
        engine->stack.Pop();
        engine->save->dog.AddAffection(amount);
        if (engine->save->farm.GetHorse() != nullptr)
            engine->save->farm.GetHorse()->AddAffection(amount);

        Coop & coop = engine->save->farm.coop;
        for (u32 slot = 0; slot < coop.GetCapacity(); ++slot) {
            Chicken * chicken = coop.GetChicken(slot);
            if (chicken != nullptr)
                chicken->AddAffection(amount);
        }
        Barn & barn = engine->save->farm.barn;
        for (u32 slot = 0; slot < barn.GetCapacity(); ++slot) {
            BarnAnimal * animal = barn.GetBarnAnimal(slot);
            if (animal != nullptr)
                animal->AddAffection(amount);
        }
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::CureAllSickLivestock: {
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            scene->CureAllSickLivestock();
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::RelocateEntityToMap: {
        i32 y = engine->stack.Top();
        engine->stack.Pop();
        i32 x = engine->stack.Top();
        engine->stack.Pop();
        u32 map_id = engine->stack.Top();
        engine->stack.Pop();
        i32 entity_id = engine->stack.Top();
        engine->stack.Pop();
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            scene->RelocateEntityToMap(entity_id, map_id, x, y, static_cast<u32>(0));
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::ShowPlayerHoldingTool: {
        i32 tool_id = engine->stack.Top();
        engine->stack.Pop();
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            scene->ShowPlayerHoldingTool(tool_id);
        return SCRIPT_YIELD;
    }
    case ScriptCall::FadeOutBGM: {
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            scene->FadeOutBackgroundMusic();
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::GetKnownRecipeCount: {
        GameStateSaveImage * const save = engine->save;
        engine->stack.Push(save->cooking_recipes.CountLearnedRecipes());
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::BeginHoldingActorGraphic: {
        i32 animation_id = engine->stack.Top();
        engine->stack.Pop();
        GameScene * const scene = engine->scene;
        if (scene != nullptr)
            scene->BeginHoldingActorGraphic(static_cast<u16>(animation_id));
        return SCRIPT_YIELD;
    }
    case ScriptCall::GetEventContextValue:
        engine->stack.Push(engine->event_context);
        return SCRIPT_CONTINUE;
    case ScriptCall::SetTextVariableToProductName: {
        u32 product_id = engine->stack.Top();
        engine->stack.Pop();
        u32 text_slot = engine->stack.Top();
        engine->stack.Pop();
        if (engine->scene != nullptr)
            engine->scene->TextVariableSetString(text_slot, Product(product_id).GetName());
        break;
    }
    case ScriptCall::IsMayonnaiseMakerInstalled:
        engine->stack.Push(engine->save->farm.coop.HasMayonnaiseMaker());
        return SCRIPT_CONTINUE;
    case ScriptCall::IsCheeseMakerInstalled:
        engine->stack.Push(engine->save->farm.barn.HasCheeseMaker());
        return SCRIPT_CONTINUE;
    case ScriptCall::IsYarnMakerInstalled:
        engine->stack.Push(engine->save->farm.barn.HasYarnMaker());
        return SCRIPT_CONTINUE;
    case ScriptCall::GetFishCatchCount: {
        u32 record_id = engine->stack.Top();
        engine->stack.Pop();
        engine->stack.Push(engine->save->fishing_records.GetCatchCount(record_id));
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::GetLargestCaughtFishSize: {
        u32 record_id = engine->stack.Top();
        engine->stack.Pop();
        engine->stack.Push(engine->save->fishing_records.GetMaximumSize(record_id));
        return SCRIPT_CONTINUE;
    }
    case ScriptCall::IsRecipeRegistered: {
        u16 recipe_id = engine->stack.Top();
        engine->stack.Pop();
        i32 i;
        for (i = 0; i < engine->save->cooking_recipes.record_count; ++i) {
            CookingRecipeRecord record;
            engine->save->cooking_recipes.CopyRecipe(&record, i);
            if (record.recipe_id == recipe_id) {
                engine->stack.Push(1);
                break;
            }
        }
        if (i == engine->save->cooking_recipes.record_count)
            engine->stack.Push(0);
        break;
    }
    case ScriptCall::GetToolExperience: {
        i32 kind = engine->stack.Top();
        engine->stack.Pop();
        u32 experience = 0;
        switch (kind) {
        case ITEM_TOOL_KIND_SICKLE:
            experience = GetToolUpgradeExperience(GetMutableFarmerToolLevel(engine->save->farmer, Farmer::TOOL_SLOT_SICKLE));
            break;
        case ITEM_TOOL_KIND_HOE:
            experience = GetToolUpgradeExperience(GetMutableFarmerToolLevel(engine->save->farmer, Farmer::TOOL_SLOT_HOE));
            break;
        case ITEM_TOOL_KIND_AXE:
            experience = GetToolUpgradeExperience(GetMutableFarmerToolLevel(engine->save->farmer, Farmer::TOOL_SLOT_AXE));
            break;
        case ITEM_TOOL_KIND_HAMMER:
            experience = GetToolUpgradeExperience(GetMutableFarmerToolLevel(engine->save->farmer, Farmer::TOOL_SLOT_HAMMER));
            break;
        case ITEM_TOOL_KIND_WATERING_CAN:
            experience = GetToolUpgradeExperience(GetMutableFarmerToolLevel(engine->save->farmer, Farmer::TOOL_SLOT_WATERING_CAN));
            break;
        case ITEM_TOOL_KIND_FISHING_ROD:
            experience = GetToolUpgradeExperience(GetMutableFarmerToolLevel(engine->save->farmer, Farmer::TOOL_SLOT_FISHING_ROD));
            break;
        }
        engine->stack.Push(experience);
        break;
    }
    case ScriptCall::CountFestivalWinningAnimals: {
        i32 kind = engine->stack.Top();
        engine->stack.Pop();
        switch (kind) {
        case ANIMAL_KIND_HORSE:
            // A horse without a win leaves the stack unchanged.
            if (engine->save->farm.GetHorse()) {
                if (engine->save->farm.GetHorse()->IsFestivalWinner())
                    engine->stack.Push(1);
            } else {
                engine->stack.Push(0);
            }
            break;
        case ANIMAL_KIND_COW: {
            u32 count = 0;
            for (u16 i = 0; i < engine->save->farm.barn.GetCapacity(); ++i) {
                Cow * animal = engine->save->farm.barn.GetCow(i);
                if (animal && animal->IsFestivalWinner())
                    ++count;
            }
            engine->stack.Push(count);
            break;
        }
        case ANIMAL_KIND_SHEEP: {
            u32 count = 0;
            for (u16 i = 0; i < engine->save->farm.barn.GetCapacity(); ++i) {
                Sheep * animal = engine->save->farm.barn.GetSheep(i);
                if (animal && animal->IsFestivalWinner())
                    ++count;
            }
            engine->stack.Push(count);
            break;
        }
        case ANIMAL_KIND_CHICKEN: {
            u32 count = 0;
            for (u16 i = 0; i < engine->save->farm.coop.GetCapacity(); ++i) {
                Chicken * animal = engine->save->farm.coop.GetChicken(i);
                if (animal && animal->IsFestivalWinner())
                    ++count;
            }
            engine->stack.Push(count);
            break;
        }
        case ANIMAL_KIND_DOG:
            if (engine->save->dog.IsFestivalWinner())
                engine->stack.Push(1);
            else
                engine->stack.Push(0);
            break;
        }
        break;
    }
    // Only the tutorial scene handles these calls.
    case ScriptCall::SetTutorialFieldPlot:
    case ScriptCall::SpawnTutorialFieldEffect:
    case ScriptCall::PlaceTutorialEgg:
    case ScriptCall::HideTutorialEgg:
    case ScriptCall::SetTutorialActorRenderProfile:
        break;
    }
    return SCRIPT_CONTINUE;
}

extern "C" u32 GetScriptFinalEventRivalDays(ScriptEngine * engine, u32 character_id, bool rival)
{
    MarriageCandidate * candidate = engine->save->npcs.GetMarriageCandidate(character_id);
    if (candidate == nullptr)
        return 0;
    if (!rival)
    {
        if (candidate->GetPlayerEventCount() == PLAYER_ROMANCE_PROPOSAL)
            return candidate->GetRivalDaysForPlayerEvent();
    }
    else if (candidate->GetRivalEventCount() == RIVAL_ROMANCE_EVENT_4)
        return candidate->GetDaysSinceRivalEvent();
    return 0;
}

extern "C" u32 GetScriptRomanceEventState(ScriptEngine * engine, u16 event_id,
    u32 character_id, u32 required_count, bool rival)
{
    if (engine->save->event_state.IsActiveRomanceEvent(event_id))
        return EVENT_LIFECYCLE_IN_PROGRESS;
    MarriageCandidate * candidate = engine->save->npcs.GetMarriageCandidate(character_id);
    if (candidate == nullptr)
        return EVENT_LIFECYCLE_NOT_STARTED;
    u32 count = !rival ? candidate->GetPlayerEventCount() : candidate->GetRivalEventCount();
    if (count >= required_count)
        return EVENT_LIFECYCLE_COMPLETED;
    return EVENT_LIFECYCLE_NOT_STARTED;
}

static inline void AdvanceWeddingYear(EncodedGameYear & year)
{
    u32 next = year.digits.remainder + 1;
    if (next > 6) {
        next = 0;
        u32 quotient = year.encoded >> 3;
        if (quotient <= 28)
            year.digits.quotient = quotient + 1;
    }
    year.digits.remainder = next;
}

static inline bool ConflictsWithWeddingDate(GameDate const & date,
    GameDate const & candidate_birthday, GameDate const & player_birthday)
{
    return date == candidate_birthday || date == player_birthday || IsWeddingDateUnavailable(date);
}

extern "C" void UpdateScriptRomanceEvent(ScriptEngine * engine, u16 event_id,
    i32 character_id, i32 mode, u32 required_count, bool rival)
{
    GameStateSaveImage * save = engine->save;
    GameEventState * events = &save->event_state;
    MarriageCandidate * candidate = save->npcs.GetMarriageCandidate(character_id);
    if (candidate == nullptr)
        return;
    switch (mode) {
    case EVENT_LIFECYCLE_NOT_STARTED:
        if (events->IsActiveRomanceEvent(event_id))
            events->ClearActiveRomanceEvent(event_id);
        break;
    case EVENT_LIFECYCLE_IN_PROGRESS: {
        u32 count = !rival ? candidate->GetPlayerEventCount() : candidate->GetRivalEventCount();
        if (count < required_count)
            events->SetActiveRomanceEvent(event_id);
        break;
    }
    case EVENT_LIFECYCLE_COMPLETED:
        while ((!rival ? candidate->GetPlayerEventCount() : candidate->GetRivalEventCount()) < required_count) {
            if (!rival)
                candidate->PlayerEventUpdate();
            else
                candidate->RivalEventUpdate();
        }
        if (events->IsActiveRomanceEvent(event_id))
            events->ClearActiveRomanceEvent(event_id);
        if (!rival && candidate->GetPlayerEventCount() == PLAYER_ROMANCE_PROPOSAL) {
            GameCalendar const & calendar = engine->save->clock.calendar;
            GameDate date = calendar.date + 7;
            EncodedGameYear year = calendar.year;
            if (date.GetSeason() == SEASON_SPRING && date.GetDay() + 1 <= 7)
                AdvanceWeddingYear(year);
            GameDate player_birthday = engine->save->farmer.GetBirthday();
            GameDate candidate_birthday = engine->save->npcs.GetCharacterBirthday(character_id, player_birthday);
            GameDate const first_day(SEASON_SPRING, 0);
            while (ConflictsWithWeddingDate(date, candidate_birthday, player_birthday)) {
                if (++date == first_day)
                    AdvanceWeddingYear(year);
            }
            engine->save->npcs.SetWeddingDate(WeddingDate(year, date));
        }
        break;
    }
}

int ScriptEngine::VarGet(u32 variable_id)
{
    ScriptEngine * const engine = this;
    switch (variable_id) {
    case VAR_YEAR: {
        GameCalendar const & calendar = engine->save->clock.calendar;
        return Min<u32 const &>(200, calendar.GetYear());
    }
    case VAR_SEASON:
        return engine->save->clock.calendar.date.GetSeason();
    case VAR_DAY:
        return engine->save->clock.calendar.date.GetDay() + 1;
    case VAR_HOUR:
        return static_cast<u8>(engine->save->clock.calendar.time.clock_hour);
    case VAR_MINUTE:
        return engine->save->clock.calendar.time.clock_minute;
    case VAR_DAY_OF_WEEK:
        return engine->save->clock.calendar.GetWeekday().value;
    case VAR_WEATHER_TODAY:
        return engine->save->clock.weather_today;
    case VAR_WEATHER_TOMORROW:
        return engine->save->clock.weather_tomorrow;
    case VAR_PLAYER_BIRTHDAY_SEASON:
        return engine->save->farmer.GetBirthday().GetSeason();
    case VAR_PLAYER_BIRTHDAY_DAY:
        return engine->save->farmer.GetBirthday().GetDay() + 1;
    case VAR_PLAYER_STAMINA:
        return GetFarmerStamina(engine->save->farmer);
    case VAR_PLAYER_MAX_STAMINA:
        return GetFarmerMaxStamina(engine->save->farmer);
    case VAR_PLAYER_FATIGUE:
        return GetFarmerFatigue(engine->save->farmer);
    case VAR_PLAYER_HAS_MYSTIC_BERRY:
        return HasFarmerMysticBerry(engine->save->farmer);
    case VAR_FARM_STORED_LUMBER:
        return engine->save->farm.GetStoredLumberCount();
    case VAR_BARN_STORED_FODDER:
        return engine->save->farm.barn.GetStoredBushelCount();
    case VAR_COOP_STORED_CHICKEN_FEED:
        return engine->save->farm.coop.GetStoredBushelCount();
    case VAR_BEEHIVE_HONEY_AVAILABLE:
        return engine->save->farm.HasBeehiveHoney();
    case VAR_FARMHOUSE_UPGRADE_LEVEL:
        return engine->save->farm.farm_house.GetUpgradeLevel();
    case VAR_COOP_UPGRADE_LEVEL:
        return engine->save->farm.coop.GetUpgradeLevel();
    case VAR_BARN_UPGRADE_LEVEL:
        return engine->save->farm.barn.GetUpgradeLevel();
    case VAR_COTTAGE_MOUNTAIN_OWNED:
        return engine->save->HasMountainCottage();
    case VAR_COTTAGE_TOWN_OWNED:
        return engine->save->HasTownCottage();
    case VAR_COTTAGE_SEASIDE_OWNED:
        return engine->save->HasSeasideCottage();
    case VAR_FARMHOUSE_HAS_BATHROOM:
        return engine->save->farm.farm_house.HasBathroom();
    case VAR_FARMHOUSE_HAS_REFRIGERATOR:
        return engine->save->farm.farm_house.GetFridge() != nullptr;
    case VAR_FARMHOUSE_HAS_SHELF:
        return engine->save->farm.farm_house.GetShelf() != nullptr;
    case VAR_FARMHOUSE_HAS_CARPET:
        return engine->save->farm.farm_house.HasCarpet();
    case VAR_FARMHOUSE_HAS_LARGE_BED:
        return engine->save->farm.farm_house.HasLargeBed();
    case VAR_FARMHOUSE_HAS_MIRROR:
        return engine->save->farm.farm_house.HasMirror();
    case VAR_FARMHOUSE_HAS_CLOCK:
        return engine->save->farm.farm_house.HasClock();
    case VAR_FARMHOUSE_HAS_VASE:
        return engine->save->farm.farm_house.HasVase();
    case VAR_FARMHOUSE_HAS_RECORD_PLAYER:
        return engine->save->farm.farm_house.GetRecordPlayer() != nullptr;
    case VAR_FARMHOUSE_HAS_KITCHEN:
        return engine->save->farm.farm_house.HasKitchen();
    case VAR_KITCHEN_HAS_KNIFE:
        return engine->save->farm.farm_house.HasKitchenKnife();
    case VAR_KITCHEN_HAS_FRYING_PAN:
        return engine->save->farm.farm_house.HasKitchenFryingPan();
    case VAR_KITCHEN_HAS_POT:
        return engine->save->farm.farm_house.HasKitchenPot();
    case VAR_KITCHEN_HAS_MIXER:
        return engine->save->farm.farm_house.HasKitchenMixer();
    case VAR_KITCHEN_HAS_WHISK:
        return engine->save->farm.farm_house.HasKitchenWhisk();
    case VAR_KITCHEN_HAS_ROLLING_PIN:
        return engine->save->farm.farm_house.HasKitchenRollingPin();
    case VAR_KITCHEN_HAS_OVEN:
        return engine->save->farm.farm_house.HasKitchenOven();
    case VAR_KITCHEN_HAS_SEASONING_SET:
        return engine->save->farm.farm_house.HasKitchenSeasoningSet();
    case VAR_FARMHOUSE_HAS_STOCKING:
        return engine->save->farm.farm_house.HasStocking();
    case VAR_PLAYER_RUCKSACK_UPGRADE_LEVEL:
        return engine->save->farmer.rucksack.GetUpgradeLevel();
    case VAR_DOG_GROWTH_STAGE:
        return engine->save->dog.GetGrowthStage();
    case VAR_DOG_AFFECTION:
        return engine->save->dog.GetAffection();
    case VAR_PLAYER_STEP_COUNT:
        return engine->save->farmer.GetStepCount();
    case VAR_FARMHOUSE_STOCKING_ARTICLE_ID:
        return engine->save->farm.farm_house.GetStockingArticleId();
    case VAR_ZACK_EMPTY_SHIPPING_BIN_ADVICE_CYCLE:
        return engine->save->npcs.GetZackEmptyShippingBinAdviceCycle();
    case VAR_CHILD_AGE_DAYS: {
        Child * child = engine->save->npcs.GetChild();
        if (child == nullptr)
            return 0;
        return child->GetAgeDays();
    }
    case VAR_CHILD_CAN_WALK: {
        Child * child = engine->save->npcs.GetChild();
        if (child == nullptr)
            return CHILD_WALKING_NOT_YET;
        return child->CanWalk();
    }
    case VAR_CHILD_BIRTHDAY_SEASON: {
        Child * child = engine->save->npcs.GetChild();
        if (child == nullptr)
            return 0;
        return child->GetBirthday().GetSeason();
    }
    case VAR_CHILD_BIRTHDAY_DAY: {
        Child * child = engine->save->npcs.GetChild();
        if (child == nullptr)
            return 0;
        return child->GetBirthday().GetDay() + 1;
    }
    case VAR_RICK_FINAL_PLAYER_EVENT_RIVAL_DAYS:
        return GetScriptFinalEventRivalDays(engine, ENTITY_RICK, false);
    case VAR_KAI_FINAL_PLAYER_EVENT_RIVAL_DAYS:
        return GetScriptFinalEventRivalDays(engine, ENTITY_KAI, false);
    case VAR_GRAY_FINAL_PLAYER_EVENT_RIVAL_DAYS:
        return GetScriptFinalEventRivalDays(engine, ENTITY_GRAY, false);
    case VAR_DOCTOR_FINAL_PLAYER_EVENT_RIVAL_DAYS:
        return GetScriptFinalEventRivalDays(engine, ENTITY_DOCTOR, false);
    case VAR_CLIFF_FINAL_PLAYER_EVENT_RIVAL_DAYS:
        return GetScriptFinalEventRivalDays(engine, ENTITY_CLIFF, false);
    case VAR_KAPPA_FINAL_PLAYER_EVENT_RIVAL_DAYS:
        return GetScriptFinalEventRivalDays(engine, ENTITY_KAPPA, false);
    case VAR_WON_FINAL_PLAYER_EVENT_RIVAL_DAYS:
        return GetScriptFinalEventRivalDays(engine, ENTITY_WON, false);
    case VAR_GOURMET_FINAL_PLAYER_EVENT_RIVAL_DAYS:
        return GetScriptFinalEventRivalDays(engine, ENTITY_GOURMET, false);
    case VAR_RICK_FINAL_RIVAL_EVENT_DAYS:
        return GetScriptFinalEventRivalDays(engine, ENTITY_RICK, true);
    case VAR_KAI_FINAL_RIVAL_EVENT_DAYS:
        return GetScriptFinalEventRivalDays(engine, ENTITY_KAI, true);
    case VAR_GRAY_FINAL_RIVAL_EVENT_DAYS:
        return GetScriptFinalEventRivalDays(engine, ENTITY_GRAY, true);
    case VAR_DOCTOR_FINAL_RIVAL_EVENT_DAYS:
        return GetScriptFinalEventRivalDays(engine, ENTITY_DOCTOR, true);
    case VAR_CLIFF_FINAL_RIVAL_EVENT_DAYS:
        return GetScriptFinalEventRivalDays(engine, ENTITY_CLIFF, true);
    case VAR_DAYS_SINCE_PREGNANCY_EVENT: {
        GameEventState const & event = engine->save->event_state;
        if (event.kai_pregnancy_event_state == EVENT_LIFECYCLE_COMPLETED
            || event.cliff_pregnancy_event_state == EVENT_LIFECYCLE_COMPLETED
            || event.doctor_pregnancy_event_state == EVENT_LIFECYCLE_COMPLETED
            || event.rick_pregnancy_event_state == EVENT_LIFECYCLE_COMPLETED
            || event.gray_pregnancy_event_state == EVENT_LIFECYCLE_COMPLETED
            || event.kappa_pregnancy_event_state == EVENT_LIFECYCLE_COMPLETED
            || event.won_pregnancy_event_state == EVENT_LIFECYCLE_COMPLETED
            || event.gourmet_pregnancy_event_state == EVENT_LIFECYCLE_COMPLETED)
            return engine->save->npcs.days_since_pregnancy_event;
        return 0;
    }
    case VAR_WEDDING_SEASON:
        return engine->save->npcs.GetWeddingDate().date.GetSeason();
    case VAR_WEDDING_DAY:
        return engine->save->npcs.GetWeddingDate().date.GetDay() + 1;
    case VAR_NPC_ROSTER_TAIL_BYTE:
        return engine->save->npcs.npc_roster_tail_byte;
    case VAR_HORSE_PRESENT:
        return engine->save->farm.GetHorse() != nullptr;
    case VAR_HORSE_GROWTH_STAGE: {
        Horse * horse = engine->save->farm.GetHorse();
        if (horse == nullptr)
            return 0;
        return horse->GetGrowthStage();
    }
    case VAR_HORSE_AFFECTION: {
        if (Horse const * horse = engine->save->farm.GetHorse())
            return horse->GetAffection();
        return 0;
    }
    case VAR_COOKING_FESTIVAL_PLAYER_FOOD_ID:
        return gCurrentGameSceneScriptController->cooking_festival_player_food_id;
    case VAR_ALL_RECIPES_LEARNED:
        return engine->save->cooking_recipes.HasLearnedAllRecipes();
    case VAR_BALANCE_REACHED_ONE_BILLION_G: {
        MoneyAccount const & account = engine->save->money_account;
        return account.balance_reached_one_billion_g;
    }
    case VAR_RICK_BLACK_HEART_EVENT_STATE:
        return GetScriptRomanceEventState(engine, VAR_RICK_BLACK_HEART_EVENT_STATE,
            ENTITY_RICK, PLAYER_ROMANCE_BLACK_HEART, false);
    case VAR_RICK_PURPLE_HEART_EVENT_STATE:
        return GetScriptRomanceEventState(engine, VAR_RICK_PURPLE_HEART_EVENT_STATE,
            ENTITY_RICK, PLAYER_ROMANCE_PURPLE_HEART, false);
    case VAR_RICK_BLUE_HEART_EVENT_STATE:
        return GetScriptRomanceEventState(engine, VAR_RICK_BLUE_HEART_EVENT_STATE,
            ENTITY_RICK, PLAYER_ROMANCE_BLUE_HEART, false);
    case VAR_RICK_YELLOW_HEART_EVENT_STATE:
        return GetScriptRomanceEventState(engine, VAR_RICK_YELLOW_HEART_EVENT_STATE,
            ENTITY_RICK, PLAYER_ROMANCE_YELLOW_HEART, false);
    case VAR_RICK_PROPOSAL_EVENT_STATE:
        return GetScriptRomanceEventState(engine, VAR_RICK_PROPOSAL_EVENT_STATE,
            ENTITY_RICK, PLAYER_ROMANCE_PROPOSAL, false);
    case VAR_RICK_MARRIAGE_STATE:
        return GetScriptRomanceEventState(engine, VAR_RICK_MARRIAGE_STATE,
            ENTITY_RICK, PLAYER_ROMANCE_MARRIED, false);
    case VAR_KAI_BLACK_HEART_EVENT_STATE:
        return GetScriptRomanceEventState(engine, VAR_KAI_BLACK_HEART_EVENT_STATE,
            ENTITY_KAI, PLAYER_ROMANCE_BLACK_HEART, false);
    case VAR_KAI_PURPLE_HEART_EVENT_STATE:
        return GetScriptRomanceEventState(engine, VAR_KAI_PURPLE_HEART_EVENT_STATE,
            ENTITY_KAI, PLAYER_ROMANCE_PURPLE_HEART, false);
    case VAR_KAI_BLUE_HEART_EVENT_STATE:
        return GetScriptRomanceEventState(engine, VAR_KAI_BLUE_HEART_EVENT_STATE,
            ENTITY_KAI, PLAYER_ROMANCE_BLUE_HEART, false);
    case VAR_KAI_YELLOW_HEART_EVENT_STATE:
        return GetScriptRomanceEventState(engine, VAR_KAI_YELLOW_HEART_EVENT_STATE,
            ENTITY_KAI, PLAYER_ROMANCE_YELLOW_HEART, false);
    case VAR_KAI_PROPOSAL_EVENT_STATE:
        return GetScriptRomanceEventState(engine, VAR_KAI_PROPOSAL_EVENT_STATE,
            ENTITY_KAI, PLAYER_ROMANCE_PROPOSAL, false);
    case VAR_KAI_MARRIAGE_STATE:
        return GetScriptRomanceEventState(engine, VAR_KAI_MARRIAGE_STATE,
            ENTITY_KAI, PLAYER_ROMANCE_MARRIED, false);
    case VAR_CLIFF_BLACK_HEART_EVENT_STATE:
        return GetScriptRomanceEventState(engine, VAR_CLIFF_BLACK_HEART_EVENT_STATE,
            ENTITY_CLIFF, PLAYER_ROMANCE_BLACK_HEART, false);
    case VAR_CLIFF_PURPLE_HEART_EVENT_STATE:
        return GetScriptRomanceEventState(engine, VAR_CLIFF_PURPLE_HEART_EVENT_STATE,
            ENTITY_CLIFF, PLAYER_ROMANCE_PURPLE_HEART, false);
    case VAR_CLIFF_BLUE_HEART_EVENT_STATE:
        return GetScriptRomanceEventState(engine, VAR_CLIFF_BLUE_HEART_EVENT_STATE,
            ENTITY_CLIFF, PLAYER_ROMANCE_BLUE_HEART, false);
    case VAR_CLIFF_YELLOW_HEART_EVENT_STATE:
        return GetScriptRomanceEventState(engine, VAR_CLIFF_YELLOW_HEART_EVENT_STATE,
            ENTITY_CLIFF, PLAYER_ROMANCE_YELLOW_HEART, false);
    case VAR_CLIFF_PROPOSAL_EVENT_STATE:
        return GetScriptRomanceEventState(engine, VAR_CLIFF_PROPOSAL_EVENT_STATE,
            ENTITY_CLIFF, PLAYER_ROMANCE_PROPOSAL, false);
    case VAR_CLIFF_MARRIAGE_STATE:
        return GetScriptRomanceEventState(engine, VAR_CLIFF_MARRIAGE_STATE,
            ENTITY_CLIFF, PLAYER_ROMANCE_MARRIED, false);
    case VAR_GRAY_BLACK_HEART_EVENT_STATE:
        return GetScriptRomanceEventState(engine, VAR_GRAY_BLACK_HEART_EVENT_STATE,
            ENTITY_GRAY, PLAYER_ROMANCE_BLACK_HEART, false);
    case VAR_GRAY_PURPLE_HEART_EVENT_STATE:
        return GetScriptRomanceEventState(engine, VAR_GRAY_PURPLE_HEART_EVENT_STATE,
            ENTITY_GRAY, PLAYER_ROMANCE_PURPLE_HEART, false);
    case VAR_GRAY_BLUE_HEART_EVENT_STATE:
        return GetScriptRomanceEventState(engine, VAR_GRAY_BLUE_HEART_EVENT_STATE,
            ENTITY_GRAY, PLAYER_ROMANCE_BLUE_HEART, false);
    case VAR_GRAY_YELLOW_HEART_EVENT_STATE:
        return GetScriptRomanceEventState(engine, VAR_GRAY_YELLOW_HEART_EVENT_STATE,
            ENTITY_GRAY, PLAYER_ROMANCE_YELLOW_HEART, false);
    case VAR_GRAY_PROPOSAL_EVENT_STATE:
        return GetScriptRomanceEventState(engine, VAR_GRAY_PROPOSAL_EVENT_STATE,
            ENTITY_GRAY, PLAYER_ROMANCE_PROPOSAL, false);
    case VAR_GRAY_MARRIAGE_STATE:
        return GetScriptRomanceEventState(engine, VAR_GRAY_MARRIAGE_STATE,
            ENTITY_GRAY, PLAYER_ROMANCE_MARRIED, false);
    case VAR_DOCTOR_BLACK_HEART_EVENT_STATE:
        return GetScriptRomanceEventState(engine, VAR_DOCTOR_BLACK_HEART_EVENT_STATE,
            ENTITY_DOCTOR, PLAYER_ROMANCE_BLACK_HEART, false);
    case VAR_DOCTOR_PURPLE_HEART_EVENT_STATE:
        return GetScriptRomanceEventState(engine, VAR_DOCTOR_PURPLE_HEART_EVENT_STATE,
            ENTITY_DOCTOR, PLAYER_ROMANCE_PURPLE_HEART, false);
    case VAR_DOCTOR_BLUE_HEART_EVENT_STATE:
        return GetScriptRomanceEventState(engine, VAR_DOCTOR_BLUE_HEART_EVENT_STATE,
            ENTITY_DOCTOR, PLAYER_ROMANCE_BLUE_HEART, false);
    case VAR_DOCTOR_YELLOW_HEART_EVENT_STATE:
        return GetScriptRomanceEventState(engine, VAR_DOCTOR_YELLOW_HEART_EVENT_STATE,
            ENTITY_DOCTOR, PLAYER_ROMANCE_YELLOW_HEART, false);
    case VAR_DOCTOR_PROPOSAL_EVENT_STATE:
        return GetScriptRomanceEventState(engine, VAR_DOCTOR_PROPOSAL_EVENT_STATE,
            ENTITY_DOCTOR, PLAYER_ROMANCE_PROPOSAL, false);
    case VAR_DOCTOR_MARRIAGE_STATE:
        return GetScriptRomanceEventState(engine, VAR_DOCTOR_MARRIAGE_STATE,
            ENTITY_DOCTOR, PLAYER_ROMANCE_MARRIED, false);
    case VAR_KAPPA_PROPOSAL_EVENT_STATE:
        return GetScriptRomanceEventState(engine, VAR_KAPPA_PROPOSAL_EVENT_STATE,
            ENTITY_KAPPA, PLAYER_ROMANCE_PROPOSAL, false);
    case VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE:
        return GetScriptRomanceEventState(engine, VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE,
            ENTITY_KAPPA, PLAYER_ROMANCE_MARRIED, false);
    case VAR_WON_PROPOSAL_EVENT_STATE:
        return GetScriptRomanceEventState(engine, VAR_WON_PROPOSAL_EVENT_STATE,
            ENTITY_WON, PLAYER_ROMANCE_PROPOSAL, false);
    case VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE:
        return GetScriptRomanceEventState(engine, VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE,
            ENTITY_WON, PLAYER_ROMANCE_MARRIED, false);
    case VAR_GOURMET_PROPOSAL_EVENT_STATE:
        return GetScriptRomanceEventState(engine, VAR_GOURMET_PROPOSAL_EVENT_STATE,
            ENTITY_GOURMET, PLAYER_ROMANCE_PROPOSAL, false);
    case VAR_GOURMET_WEDDING_AND_NICKNAME_EVENT_STATE:
        return GetScriptRomanceEventState(engine, VAR_GOURMET_WEDDING_AND_NICKNAME_EVENT_STATE,
            ENTITY_GOURMET, PLAYER_ROMANCE_MARRIED, false);
    case VAR_RICK_KAREN_RIVAL_EVENT_1_STATE:
        return GetScriptRomanceEventState(engine, VAR_RICK_KAREN_RIVAL_EVENT_1_STATE,
            ENTITY_RICK, RIVAL_ROMANCE_EVENT_1, true);
    case VAR_RICK_KAREN_RIVAL_EVENT_2_STATE:
        return GetScriptRomanceEventState(engine, VAR_RICK_KAREN_RIVAL_EVENT_2_STATE,
            ENTITY_RICK, RIVAL_ROMANCE_EVENT_2, true);
    case VAR_RICK_KAREN_RIVAL_EVENT_3_STATE:
        return GetScriptRomanceEventState(engine, VAR_RICK_KAREN_RIVAL_EVENT_3_STATE,
            ENTITY_RICK, RIVAL_ROMANCE_EVENT_3, true);
    case VAR_RICK_KAREN_RIVAL_EVENT_4_STATE:
        return GetScriptRomanceEventState(engine, VAR_RICK_KAREN_RIVAL_EVENT_4_STATE,
            ENTITY_RICK, RIVAL_ROMANCE_EVENT_4, true);
    case VAR_RICK_KAREN_WEDDING_EVENT_STATE:
        return GetScriptRomanceEventState(engine, VAR_RICK_KAREN_WEDDING_EVENT_STATE,
            ENTITY_RICK, RIVAL_ROMANCE_MARRIED, true);
    case VAR_RICK_KAREN_WEDDING_POPURI_INTRO_EVENT_STATE:
        return GetScriptRomanceEventState(engine, VAR_RICK_KAREN_WEDDING_POPURI_INTRO_EVENT_STATE,
            ENTITY_RICK, RIVAL_ROMANCE_MARRIED, true);
    case VAR_RICK_KAREN_RIVAL_MARRIAGE_STATE:
        return GetScriptRomanceEventState(engine, VAR_RICK_KAREN_RIVAL_MARRIAGE_STATE,
            ENTITY_RICK, RIVAL_ROMANCE_MARRIED, true);
    case VAR_POPURI_KAI_RIVAL_EVENT_1_STATE:
        return GetScriptRomanceEventState(engine, VAR_POPURI_KAI_RIVAL_EVENT_1_STATE,
            ENTITY_KAI, RIVAL_ROMANCE_EVENT_1, true);
    case VAR_POPURI_KAI_RIVAL_EVENT_2_STATE:
        return GetScriptRomanceEventState(engine, VAR_POPURI_KAI_RIVAL_EVENT_2_STATE,
            ENTITY_KAI, RIVAL_ROMANCE_EVENT_2, true);
    case VAR_POPURI_KAI_RIVAL_EVENT_3_STATE:
        return GetScriptRomanceEventState(engine, VAR_POPURI_KAI_RIVAL_EVENT_3_STATE,
            ENTITY_KAI, RIVAL_ROMANCE_EVENT_3, true);
    case VAR_POPURI_KAI_RIVAL_EVENT_4_STATE:
        return GetScriptRomanceEventState(engine, VAR_POPURI_KAI_RIVAL_EVENT_4_STATE,
            ENTITY_KAI, RIVAL_ROMANCE_EVENT_4, true);
    case VAR_POPURI_KAI_WEDDING_EVENT_STATE:
        return GetScriptRomanceEventState(engine, VAR_POPURI_KAI_WEDDING_EVENT_STATE,
            ENTITY_KAI, RIVAL_ROMANCE_MARRIED, true);
    case VAR_POPURI_KAI_RIVAL_MARRIAGE_STATE:
        return GetScriptRomanceEventState(engine, VAR_POPURI_KAI_RIVAL_MARRIAGE_STATE,
            ENTITY_KAI, RIVAL_ROMANCE_MARRIED, true);
    case VAR_ANN_CLIFF_RIVAL_EVENT_1_STATE:
        return GetScriptRomanceEventState(engine, VAR_ANN_CLIFF_RIVAL_EVENT_1_STATE,
            ENTITY_CLIFF, RIVAL_ROMANCE_EVENT_1, true);
    case VAR_ANN_CLIFF_RIVAL_EVENT_2_STATE:
        return GetScriptRomanceEventState(engine, VAR_ANN_CLIFF_RIVAL_EVENT_2_STATE,
            ENTITY_CLIFF, RIVAL_ROMANCE_EVENT_2, true);
    case VAR_ANN_CLIFF_RIVAL_EVENT_3_STATE:
        return GetScriptRomanceEventState(engine, VAR_ANN_CLIFF_RIVAL_EVENT_3_STATE,
            ENTITY_CLIFF, RIVAL_ROMANCE_EVENT_3, true);
    case VAR_ANN_CLIFF_RIVAL_EVENT_4_STATE:
        return GetScriptRomanceEventState(engine, VAR_ANN_CLIFF_RIVAL_EVENT_4_STATE,
            ENTITY_CLIFF, RIVAL_ROMANCE_EVENT_4, true);
    case VAR_ANN_CLIFF_WEDDING_EVENT_STATE:
        return GetScriptRomanceEventState(engine, VAR_ANN_CLIFF_WEDDING_EVENT_STATE,
            ENTITY_CLIFF, RIVAL_ROMANCE_MARRIED, true);
    case VAR_ANN_CLIFF_RIVAL_MARRIAGE_STATE:
        return GetScriptRomanceEventState(engine, VAR_ANN_CLIFF_RIVAL_MARRIAGE_STATE,
            ENTITY_CLIFF, RIVAL_ROMANCE_MARRIED, true);
    case VAR_MARY_GRAY_RIVAL_EVENT_1_STATE:
        return GetScriptRomanceEventState(engine, VAR_MARY_GRAY_RIVAL_EVENT_1_STATE,
            ENTITY_GRAY, RIVAL_ROMANCE_EVENT_1, true);
    case VAR_MARY_GRAY_RIVAL_EVENT_2_STATE:
        return GetScriptRomanceEventState(engine, VAR_MARY_GRAY_RIVAL_EVENT_2_STATE,
            ENTITY_GRAY, RIVAL_ROMANCE_EVENT_2, true);
    case VAR_MARY_GRAY_RIVAL_EVENT_3_STATE:
        return GetScriptRomanceEventState(engine, VAR_MARY_GRAY_RIVAL_EVENT_3_STATE,
            ENTITY_GRAY, RIVAL_ROMANCE_EVENT_3, true);
    case VAR_MARY_GRAY_RIVAL_EVENT_4_STATE:
        return GetScriptRomanceEventState(engine, VAR_MARY_GRAY_RIVAL_EVENT_4_STATE,
            ENTITY_GRAY, RIVAL_ROMANCE_EVENT_4, true);
    case VAR_MARY_GRAY_WEDDING_EVENT_STATE:
        return GetScriptRomanceEventState(engine, VAR_MARY_GRAY_WEDDING_EVENT_STATE,
            ENTITY_GRAY, RIVAL_ROMANCE_MARRIED, true);
    case VAR_MARY_GRAY_RIVAL_MARRIAGE_STATE:
        return GetScriptRomanceEventState(engine, VAR_MARY_GRAY_RIVAL_MARRIAGE_STATE,
            ENTITY_GRAY, RIVAL_ROMANCE_MARRIED, true);
    case VAR_ELLI_DOCTOR_RIVAL_EVENT_1_STATE:
        return GetScriptRomanceEventState(engine, VAR_ELLI_DOCTOR_RIVAL_EVENT_1_STATE,
            ENTITY_DOCTOR, RIVAL_ROMANCE_EVENT_1, true);
    case VAR_ELLI_DOCTOR_RIVAL_EVENT_2_STATE:
        return GetScriptRomanceEventState(engine, VAR_ELLI_DOCTOR_RIVAL_EVENT_2_STATE,
            ENTITY_DOCTOR, RIVAL_ROMANCE_EVENT_2, true);
    case VAR_ELLI_DOCTOR_RIVAL_EVENT_3_STATE:
        return GetScriptRomanceEventState(engine, VAR_ELLI_DOCTOR_RIVAL_EVENT_3_STATE,
            ENTITY_DOCTOR, RIVAL_ROMANCE_EVENT_3, true);
    case VAR_ELLI_DOCTOR_RIVAL_EVENT_4_STATE:
        return GetScriptRomanceEventState(engine, VAR_ELLI_DOCTOR_RIVAL_EVENT_4_STATE,
            ENTITY_DOCTOR, RIVAL_ROMANCE_EVENT_4, true);
    case VAR_ELLI_DOCTOR_WEDDING_EVENT_STATE:
        return GetScriptRomanceEventState(engine, VAR_ELLI_DOCTOR_WEDDING_EVENT_STATE,
            ENTITY_DOCTOR, RIVAL_ROMANCE_MARRIED, true);
    case VAR_ELLI_DOCTOR_RIVAL_MARRIAGE_STATE:
        return GetScriptRomanceEventState(engine, VAR_ELLI_DOCTOR_RIVAL_MARRIAGE_STATE,
            ENTITY_DOCTOR, RIVAL_ROMANCE_MARRIED, true);
    case VAR_RICK_NICKNAME_EVENT_STATE:
        return engine->save->event_state.rick_nickname_event_state;
    case VAR_KAI_NICKNAME_EVENT_STATE:
        return engine->save->event_state.kai_nickname_event_state;
    case VAR_CLIFF_NICKNAME_EVENT_STATE:
        return engine->save->event_state.cliff_nickname_event_state;
    case VAR_GRAY_NICKNAME_EVENT_STATE:
        return engine->save->event_state.gray_nickname_event_state;
    case VAR_DOCTOR_NICKNAME_EVENT_STATE:
        return engine->save->event_state.doctor_nickname_event_state;
    case VAR_RICK_BLACK_HEART_RESPONSE:
        return engine->save->event_state.rick_black_heart_response;
    case VAR_RICK_PURPLE_HEART_RESPONSE:
        return engine->save->event_state.rick_purple_heart_response;
    case VAR_RICK_BLUE_HEART_RESPONSE:
        return engine->save->event_state.rick_blue_heart_response;
    case VAR_KAI_PURPLE_HEART_RESPONSE:
        return engine->save->event_state.kai_purple_heart_response;
    case VAR_STU_AND_MAY_SCHEDULES_DISABLED:
        return engine->save->event_state.stu_and_may_schedules_disabled;
    case VAR_KAI_YELLOW_HEART_RESPONSE:
        return engine->save->event_state.kai_yellow_heart_response;
    case VAR_CLIFF_UNKNOWN_AFTER_PURPLE_HEART:
        return engine->save->event_state.cliff_unknown_after_purple_heart;
    case VAR_CLIFF_UNKNOWN_AFTER_BLUE_HEART:
        return engine->save->event_state.cliff_unknown_after_blue_heart;
    case VAR_CLIFF_YELLOW_HEART_DOUG_FOLLOWUP_STATE:
        return engine->save->event_state.cliff_yellow_heart_doug_followup_state;
    case VAR_GRAY_PURPLE_HEART_RESPONSE:
        return engine->save->event_state.gray_purple_heart_response;
    case VAR_GRAY_YELLOW_HEART_RESPONSE:
        return engine->save->event_state.gray_yellow_heart_response;
    case VAR_DOCTOR_BLACK_HEART_RESPONSE:
        return engine->save->event_state.doctor_black_heart_response;
    case VAR_DOCTOR_UNKNOWN_AFTER_BLUE_HEART:
        return engine->save->event_state.doctor_unknown_after_blue_heart;
    case VAR_DOCTOR_YELLOW_HEART_RESPONSE:
        return engine->save->event_state.doctor_yellow_heart_response;
    case VAR_RICK_KAREN_WEDDING_ATTENDANCE_DEFERRED:
        return engine->save->event_state.rick_karen_wedding_attendance_deferred;
    case VAR_POPURI_KAI_WEDDING_ATTENDANCE_DEFERRED:
        return engine->save->event_state.popuri_kai_wedding_attendance_deferred;
    case VAR_ANN_CLIFF_WEDDING_ATTENDANCE_DEFERRED:
        return engine->save->event_state.ann_cliff_wedding_attendance_deferred;
    case VAR_MARY_GRAY_WEDDING_ATTENDANCE_DEFERRED:
        return engine->save->event_state.mary_gray_wedding_attendance_deferred;
    case VAR_ELLI_DOCTOR_WEDDING_ATTENDANCE_DEFERRED:
        return engine->save->event_state.elli_doctor_wedding_attendance_deferred;
    case VAR_RICK_KAREN_WEDDING_MISSED:
        return engine->save->event_state.rick_karen_wedding_missed;
    case VAR_POPURI_KAI_WEDDING_MISSED:
        return engine->save->event_state.popuri_kai_wedding_missed;
    case VAR_ANN_CLIFF_WEDDING_MISSED:
        return engine->save->event_state.ann_cliff_wedding_missed;
    case VAR_MARY_GRAY_WEDDING_MISSED:
        return engine->save->event_state.mary_gray_wedding_missed;
    case VAR_ELLI_DOCTOR_WEDDING_MISSED:
        return engine->save->event_state.elli_doctor_wedding_missed;
    case VAR_TV_SHOPPING_REFRIGERATOR_DELIVERY_STATE:
        return engine->save->event_state.tv_shopping_refrigerator_delivery_state;
    case VAR_TV_SHOPPING_SHELF_DELIVERY_STATE:
        return engine->save->event_state.tv_shopping_shelf_delivery_state;
    case VAR_TV_SHOPPING_KITCHEN_DELIVERY_STATE:
        return engine->save->event_state.tv_shopping_kitchen_delivery_state;
    case VAR_TV_SHOPPING_CARPET_DELIVERY_STATE:
        return engine->save->event_state.tv_shopping_carpet_delivery_state;
    case VAR_TV_SHOPPING_LARGE_BED_DELIVERY_STATE:
        return engine->save->event_state.tv_shopping_large_bed_delivery_state;
    case VAR_TV_SHOPPING_KNIFE_DELIVERY_STATE:
        return engine->save->event_state.tv_shopping_knife_delivery_state;
    case VAR_TV_SHOPPING_FRYING_PAN_DELIVERY_STATE:
        return engine->save->event_state.tv_shopping_frying_pan_delivery_state;
    case VAR_TV_SHOPPING_POT_DELIVERY_STATE:
        return engine->save->event_state.tv_shopping_pot_delivery_state;
    case VAR_TV_SHOPPING_MIXER_DELIVERY_STATE:
        return engine->save->event_state.tv_shopping_mixer_delivery_state;
    case VAR_TV_SHOPPING_WHISK_DELIVERY_STATE:
        return engine->save->event_state.tv_shopping_whisk_delivery_state;
    case VAR_TV_SHOPPING_ROLLING_PIN_DELIVERY_STATE:
        return engine->save->event_state.tv_shopping_rolling_pin_delivery_state;
    case VAR_TV_SHOPPING_OVEN_DELIVERY_STATE:
        return engine->save->event_state.tv_shopping_oven_delivery_state;
    case VAR_TV_SHOPPING_SEASONING_SET_DELIVERY_STATE:
        return engine->save->event_state.tv_shopping_seasoning_set_delivery_state;
    case VAR_TV_SHOPPING_POWER_BERRY_DELIVERY_STATE:
        return engine->save->event_state.tv_shopping_power_berry_delivery_state;
    case VAR_TV_SHOPPING_MIRROR_DELIVERY_STATE:
        return engine->save->event_state.tv_shopping_mirror_delivery_state;
    case VAR_TV_SHOPPING_CLOCK_DELIVERY_STATE:
        return engine->save->event_state.tv_shopping_clock_delivery_state;
    case VAR_KAI_ANNIVERSARY_EVENT_STATE:
        return engine->save->event_state.kai_anniversary_event_state;
    case VAR_KAI_FIFTIETH_ANNIVERSARY_GIFT_EVENT_STATE:
        return engine->save->event_state.kai_fiftieth_anniversary_gift_event_state;
    case VAR_CLIFF_ANNIVERSARY_EVENT_STATE:
        return engine->save->event_state.cliff_anniversary_event_state;
    case VAR_CLIFF_FIFTIETH_ANNIVERSARY_GIFT_EVENT_STATE:
        return engine->save->event_state.cliff_fiftieth_anniversary_gift_event_state;
    case VAR_DOCTOR_ANNIVERSARY_EVENT_STATE:
        return engine->save->event_state.doctor_anniversary_event_state;
    case VAR_DOCTOR_FIFTIETH_ANNIVERSARY_GIFT_EVENT_STATE:
        return engine->save->event_state.doctor_fiftieth_anniversary_gift_event_state;
    case VAR_RICK_ANNIVERSARY_EVENT_STATE:
        return engine->save->event_state.rick_anniversary_event_state;
    case VAR_RICK_FIFTIETH_ANNIVERSARY_GIFT_EVENT_STATE:
        return engine->save->event_state.rick_fiftieth_anniversary_gift_event_state;
    case VAR_GRAY_ANNIVERSARY_EVENT_STATE:
        return engine->save->event_state.gray_anniversary_event_state;
    case VAR_GRAY_FIFTIETH_ANNIVERSARY_GIFT_EVENT_STATE:
        return engine->save->event_state.gray_fiftieth_anniversary_gift_event_state;
    case VAR_KAI_CHILD_BIRTHDAY_EVENT_STATE:
        return engine->save->event_state.kai_child_birthday_event_state;
    case VAR_CLIFF_CHILD_BIRTHDAY_EVENT_STATE:
        return engine->save->event_state.cliff_child_birthday_event_state;
    case VAR_DOCTOR_CHILD_BIRTHDAY_EVENT_STATE:
        return engine->save->event_state.doctor_child_birthday_event_state;
    case VAR_RICK_CHILD_BIRTHDAY_EVENT_STATE:
        return engine->save->event_state.rick_child_birthday_event_state;
    case VAR_GRAY_CHILD_BIRTHDAY_EVENT_STATE:
        return engine->save->event_state.gray_child_birthday_event_state;
    case VAR_KAI_SPOUSE_BIRTHDAY_EVENT_STATE:
        return engine->save->event_state.kai_spouse_birthday_event_state;
    case VAR_CLIFF_SPOUSE_BIRTHDAY_EVENT_STATE:
        return engine->save->event_state.cliff_spouse_birthday_event_state;
    case VAR_DOCTOR_SPOUSE_BIRTHDAY_EVENT_STATE:
        return engine->save->event_state.doctor_spouse_birthday_event_state;
    case VAR_RICK_SPOUSE_BIRTHDAY_EVENT_STATE:
        return engine->save->event_state.rick_spouse_birthday_event_state;
    case VAR_GRAY_SPOUSE_BIRTHDAY_EVENT_STATE:
        return engine->save->event_state.gray_spouse_birthday_event_state;
    case VAR_KAI_PLAYER_BIRTHDAY_EVENT_STATE:
        return engine->save->event_state.kai_player_birthday_event_state;
    case VAR_CLIFF_PLAYER_BIRTHDAY_EVENT_STATE:
        return engine->save->event_state.cliff_player_birthday_event_state;
    case VAR_DOCTOR_PLAYER_BIRTHDAY_EVENT_STATE:
        return engine->save->event_state.doctor_player_birthday_event_state;
    case VAR_RICK_PLAYER_BIRTHDAY_EVENT_STATE:
        return engine->save->event_state.rick_player_birthday_event_state;
    case VAR_GRAY_PLAYER_BIRTHDAY_EVENT_STATE:
        return engine->save->event_state.gray_player_birthday_event_state;
    case VAR_KAI_PREGNANCY_EVENT_STATE:
        return engine->save->event_state.kai_pregnancy_event_state;
    case VAR_CLIFF_PREGNANCY_EVENT_STATE:
        return engine->save->event_state.cliff_pregnancy_event_state;
    case VAR_DOCTOR_PREGNANCY_EVENT_STATE:
        return engine->save->event_state.doctor_pregnancy_event_state;
    case VAR_RICK_PREGNANCY_EVENT_STATE:
        return engine->save->event_state.rick_pregnancy_event_state;
    case VAR_GRAY_PREGNANCY_EVENT_STATE:
        return engine->save->event_state.gray_pregnancy_event_state;
    case VAR_KAI_CHILDBIRTH_EVENT_STATE:
        return engine->save->event_state.kai_childbirth_event_state;
    case VAR_CLIFF_CHILDBIRTH_EVENT_STATE:
        return engine->save->event_state.cliff_childbirth_event_state;
    case VAR_DOCTOR_CHILDBIRTH_EVENT_STATE:
        return engine->save->event_state.doctor_childbirth_event_state;
    case VAR_RICK_CHILDBIRTH_EVENT_STATE:
        return engine->save->event_state.rick_childbirth_event_state;
    case VAR_GRAY_CHILDBIRTH_EVENT_STATE:
        return engine->save->event_state.gray_childbirth_event_state;
    case VAR_KAI_CHILD_FIRST_STEPS_EVENT_STATE:
        return engine->save->event_state.kai_child_first_steps_event_state;
    case VAR_CLIFF_CHILD_FIRST_STEPS_EVENT_STATE:
        return engine->save->event_state.cliff_child_first_steps_event_state;
    case VAR_DOCTOR_CHILD_FIRST_STEPS_EVENT_STATE:
        return engine->save->event_state.doctor_child_first_steps_event_state;
    case VAR_RICK_CHILD_FIRST_STEPS_EVENT_STATE:
        return engine->save->event_state.rick_child_first_steps_event_state;
    case VAR_GRAY_CHILD_FIRST_STEPS_EVENT_STATE:
        return engine->save->event_state.gray_child_first_steps_event_state;
    case VAR_KAI_SPOUSE_COLLAPSE_EVENT_STATE:
        return engine->save->event_state.kai_spouse_collapse_event_state;
    case VAR_CLIFF_SPOUSE_COLLAPSE_EVENT_STATE:
        return engine->save->event_state.cliff_spouse_collapse_event_state;
    case VAR_DOCTOR_SPOUSE_COLLAPSE_EVENT_STATE:
        return engine->save->event_state.doctor_spouse_collapse_event_state;
    case VAR_RICK_SPOUSE_COLLAPSE_EVENT_STATE:
        return engine->save->event_state.rick_spouse_collapse_event_state;
    case VAR_GRAY_SPOUSE_COLLAPSE_EVENT_STATE:
        return engine->save->event_state.gray_spouse_collapse_event_state;
    case VAR_KAI_CHILD_INJURY_EVENT_STATE:
        return engine->save->event_state.kai_child_injury_event_state;
    case VAR_CLIFF_CHILD_INJURY_EVENT_STATE:
        return engine->save->event_state.cliff_child_injury_event_state;
    case VAR_DOCTOR_CHILD_INJURY_EVENT_STATE:
        return engine->save->event_state.doctor_child_injury_event_state;
    case VAR_RICK_CHILD_INJURY_EVENT_STATE:
        return engine->save->event_state.rick_child_injury_event_state;
    case VAR_GRAY_CHILD_INJURY_EVENT_STATE:
        return engine->save->event_state.gray_child_injury_event_state;
    case VAR_BARLEY_FOAL_OFFER_EVENT_STATE:
        return engine->save->event_state.barley_foal_offer_event_state;
    case VAR_BARLEY_HORSE_YEAR_EVALUATION_EVENT_STATE:
        return engine->save->event_state.barley_horse_year_evaluation_event_state;
    case VAR_BARLEY_HORSE_EVALUATION_FAILURE_DAYS:
        return engine->save->event_state.barley_horse_evaluation_failure_days;
    case VAR_BARLEY_REPLACEMENT_FOAL_EVENT_STATE:
        return engine->save->event_state.barley_replacement_foal_event_state;
    case VAR_EVENT_GUARD_STATE_001:
        return engine->save->event_state.event_guard_state_001;
    case VAR_EVENT_GUARD_STATE_002:
        return engine->save->event_state.event_guard_state_002;
    case VAR_FESTIVAL_DAY_ANNOUNCEMENT_EVENT_STATE:
        return engine->save->event_state.festival_day_announcement_event_state;
    case VAR_PLAYER_COLLAPSE_RECOVERY_EVENT_STATE:
        return engine->save->event_state.player_collapse_recovery_event_state;
    case VAR_RICK_AND_POPURI_RUSH_TO_SICK_LILLIA_EVENT_STATE:
        return engine->save->event_state.rick_and_popuri_rush_to_sick_lillia_event_state;
    case VAR_RICK_AND_POPURI_SICK_LILLIA_FOLLOWUP_TODAY:
        return engine->save->event_state.rick_and_popuri_sick_lillia_followup_today;
    case VAR_LILLIA_READS_RODS_LETTER_EVENT_STATE:
        return engine->save->event_state.lillia_reads_rods_letter_event_state;
    case VAR_RICK_CONFRONTS_KAI_ABOUT_POPURI_EVENT_STATE:
        return engine->save->event_state.rick_confronts_kai_about_popuri_event_state;
    case VAR_KAREN_COMFORTS_LONELY_RICK_EVENT_STATE:
        return engine->save->event_state.karen_comforts_lonely_rick_event_state;
    case VAR_POPURI_ASKS_KAI_FOR_NECKLACE_EVENT_STATE:
        return engine->save->event_state.popuri_asks_kai_for_necklace_event_state;
    case VAR_POPURI_PLANS_LILLIA_BIRTHDAY_GIFT_EVENT_STATE:
        return engine->save->event_state.popuri_plans_lillia_birthday_gift_event_state;
    case VAR_BARLEY_AND_DOUG_DISCUSS_JOANNAS_PHONE_CALL_EVENT_STATE:
        return engine->save->event_state.barley_and_doug_discuss_joannas_phone_call_event_state;
    case VAR_EVENT_GUARD_STATE_003:
        return engine->save->event_state.event_guard_state_003;
    case VAR_EVENT_GUARD_STATE_004:
        return engine->save->event_state.event_guard_state_004;
    case VAR_MAY_PHONE_CALL_WITH_JOANNA_EVENT_STATE:
        return engine->save->event_state.may_phone_call_with_joanna_event_state;
    case VAR_SAIBARA_VISITS_ELLEN_EVENT_1_STATE:
        return engine->save->event_state.saibara_visits_ellen_event_1_state;
    case VAR_SAIBARA_VISITS_ELLEN_EVENT_2_STATE:
        return engine->save->event_state.saibara_visits_ellen_event_2_state;
    case VAR_GRAY_AND_KAI_FRIENDSHIP_EVENT_STATE:
        return engine->save->event_state.gray_and_kai_friendship_event_state;
    case VAR_EVENT_GUARD_STATE_005:
        return engine->save->event_state.event_guard_state_005;
    case VAR_DUKE_GRAPE_HARVEST_INVITATION_EVENT_STATE:
        return engine->save->event_state.duke_grape_harvest_invitation_event_state;
    case VAR_GRAPE_HARVEST_JOB_TOLD_CLIFF:
        return engine->save->event_state.grape_harvest_job_told_cliff;
    case VAR_GRAPE_HARVEST_JOB_TOLD_GRAY:
        return engine->save->event_state.grape_harvest_job_told_gray;
    case VAR_GRAPE_HARVEST_JOB_TOLD_BASIL:
        return engine->save->event_state.grape_harvest_job_told_basil;
    case VAR_GRAPE_HARVEST_JOB_TOLD_JEFF:
        return engine->save->event_state.grape_harvest_job_told_jeff;
    case VAR_GRAPE_HARVEST_JOB_TOLD_CARTER:
        return engine->save->event_state.grape_harvest_job_told_carter;
    case VAR_CLIFF_PERMANENT_WINERY_JOB_EVENT_STATE:
        return engine->save->event_state.cliff_permanent_winery_job_event_state;
    case VAR_CLIFF_WINERY_EMPLOYMENT_STATUS:
        return engine->save->event_state.cliff_winery_employment_status;
    case VAR_DUKE_AND_MANNA_SECRET_DRINKING_ARGUMENT_EVENT_STATE:
        return engine->save->event_state.duke_and_manna_secret_drinking_argument_event_state;
    case VAR_MANNA_FLATTERS_JEFF_EVENT_STATE:
        return engine->save->event_state.manna_flatters_jeff_event_state;
    case VAR_BASIL_LETTER_ADVICE_EVENT_STATE:
        return engine->save->event_state.basil_letter_advice_event_state;
    case VAR_BASIL_LETTER_ADVICE_CHOICE:
        return engine->save->event_state.basil_letter_advice_choice;
    case VAR_BASIL_PUBLISHING_AWARD_EVENT_STATE:
        return engine->save->event_state.basil_publishing_award_event_state;
    case VAR_ANNA_COOKING_LESSONS_INVITATION_EVENT_STATE:
        return engine->save->event_state.anna_cooking_lessons_invitation_event_state;
    case VAR_ANNA_COOKING_LESSONS_ACCEPTED:
        return engine->save->event_state.anna_cooking_lessons_accepted;
    case VAR_ANNA_COOKING_LESSON_EVENT_STATE:
        return engine->save->event_state.anna_cooking_lesson_event_state;
    case VAR_ANNA_COOKING_LESSONS_COMPLETED_COUNT:
        return engine->save->event_state.anna_cooking_lessons_completed_count;
    case VAR_MARY_AND_GRAY_BOOK_AND_HEALTH_EVENT_STATE:
        return engine->save->event_state.mary_and_gray_book_and_health_event_state;
    case VAR_MARY_MARRIED_LIFE_AND_WRITING_EVENT_STATE:
        return engine->save->event_state.mary_married_life_and_writing_event_state;
    case VAR_FARM_INTRODUCTION_AND_SHIPPING_TUTORIAL_EVENT_STATE:
        return engine->save->event_state.farm_introduction_and_shipping_tutorial_event_state;
    case VAR_THOMAS_RANDOM_ITEM_REQUEST_EVENT_STATE:
        return engine->save->event_state.thomas_random_item_request_event_state;
    case VAR_THOMAS_RANDOM_ITEM_REQUEST_ITEM:
        return engine->save->event_state.thomas_random_item_request_item;
    case VAR_THOMAS_RANDOM_ITEM_REQUEST_CHOICE:
        return engine->save->event_state.thomas_random_item_request_choice;
    case VAR_THOMAS_RANDOM_ITEM_REQUEST_DELIVERY_STATE:
        return engine->save->event_state.thomas_random_item_request_delivery_state;
    case VAR_HARRIS_AJA_LETTER_ADVICE_EVENT_STATE:
        return engine->save->event_state.harris_aja_letter_advice_event_state;
    case VAR_HARRIS_AJA_LETTER_ADVICE_CHOICE:
        return engine->save->event_state.harris_aja_letter_advice_choice;
    case VAR_HARRIS_AJA_LETTER_ADVICE_DAYS:
        return engine->save->event_state.harris_aja_letter_advice_days;
    case VAR_HARRIS_AJA_LETTER_REJECTION_FOLLOWUP_EVENT_STATE:
        return engine->save->event_state.harris_aja_letter_rejection_followup_event_state;
    case VAR_ELLEN_WHITE_FLOWER_LEGEND_EVENT_STATE:
        return engine->save->event_state.ellen_white_flower_legend_event_state;
    case VAR_ELLEN_WHITE_FLOWER_DISCOVERY_EVENT_STATE:
        return engine->save->event_state.ellen_white_flower_discovery_event_state;
    case VAR_ELLEN_GRANDFATHERS_HIDDEN_LETTER_EVENT_STATE:
        return engine->save->event_state.ellen_grandfathers_hidden_letter_event_state;
    case VAR_ELLEN_KNITS_STOCKING_EVENT_STATE:
        return engine->save->event_state.ellen_knits_stocking_event_state;
    case VAR_ELLEN_STOCKING_YARN_SPECIAL_RESPONSE_BLOCKED:
        return engine->save->event_state.ellen_stocking_yarn_special_response_blocked;
    case VAR_EVENT_GUARD_STATE_006:
        return engine->save->event_state.event_guard_state_006;
    case VAR_ELLI_AND_STU_PLAY_TOGETHER_EVENT_STATE:
        return engine->save->event_state.elli_and_stu_play_together_event_state;
    case VAR_WON_OFFERS_TO_BUY_JEFFS_PAINTING_EVENT_STATE:
        return engine->save->event_state.won_offers_to_buy_jeffs_painting_event_state;
    case VAR_JEFF_AND_SASHA_STORE_CREDIT_LESSON_EVENT_STATE:
        return engine->save->event_state.jeff_and_sasha_store_credit_lesson_event_state;
    case VAR_MANNA_AJAS_DEPARTURE_ADVICE_FROM_FRIENDS_EVENT_STATE:
        return engine->save->event_state.manna_ajas_departure_advice_from_friends_event_state;
    case VAR_LILLIA_AND_SASHA_REMINISCE_ABOUT_JEFFS_MARRIAGE_EVENT_STATE:
        return engine->save->event_state.lillia_and_sasha_reminisce_about_jeffs_marriage_event_state;
    case VAR_KAREN_AND_DUKE_DRINKING_CONTEST_EVENT_STATE:
        return engine->save->event_state.karen_and_duke_drinking_contest_event_state;
    case VAR_WON_AND_KAREN_FIRST_MEETING_AT_ZACKS_HOUSE_EVENT_STATE:
        return engine->save->event_state.won_and_karen_first_meeting_at_zacks_house_event_state;
    case VAR_DOCTOR_REFLECTS_ON_PARENTS_AND_MEDICAL_CALLING_EVENT_STATE:
        return engine->save->event_state.doctor_reflects_on_parents_and_medical_calling_event_state;
    case VAR_JEFF_BLOOD_TYPE_CORRECTION_EVENT_STATE:
        return engine->save->event_state.jeff_blood_type_correction_event_state;
    case VAR_ELLI_STUDIES_MEDICINE_FOR_ELLENS_LEGS_EVENT_STATE:
        return engine->save->event_state.elli_studies_medicine_for_ellens_legs_event_state;
    case VAR_ELLI_TREATS_STUS_COLD_EVENT_STATE:
        return engine->save->event_state.elli_treats_stus_cold_event_state;
    case VAR_CARTER_CONFESSIONAL_DREAM_PREDICTS_GOOD_FORTUNE_EVENT_STATE:
        return engine->save->event_state.carter_confessional_dream_predicts_good_fortune_event_state;
    case VAR_CARTER_CHURCH_BACK_DOOR_MUSHROOM_SECRET_EVENT_STATE:
        return engine->save->event_state.carter_church_back_door_mushroom_secret_event_state;
    case VAR_PLAYER_SNEAKS_PAST_SLEEPING_CARTER_EVENT_STATE:
        return engine->save->event_state.player_sneaks_past_sleeping_carter_event_state;
    case VAR_CLIFF_COLLAPSES_IN_SNOW_EVENT_STATE:
        return engine->save->event_state.cliff_collapses_in_snow_event_state;
    case VAR_CLIFF_COLLAPSE_FOLLOWUP_EVENT_STATE:
        return engine->save->event_state.cliff_collapse_followup_event_state;
    case VAR_CLIFF_COLLAPSE_FOLLOWUP_DAYS:
        return engine->save->event_state.cliff_collapse_followup_days;
    case VAR_CLIFF_LEAVES_MINERAL_TOWN_EVENT_STATE:
        return engine->save->event_state.cliff_leaves_mineral_town_event_state;
    case VAR_ANN_MOTHERS_DEATH_ANNIVERSARY_EVENT_STATE:
        return engine->save->event_state.ann_mothers_death_anniversary_event_state;
    case VAR_DOUG_AND_DUKE_ARGUMENT_EVENT_STATE:
        return engine->save->event_state.doug_and_duke_argument_event_state;
    case VAR_DOUG_AND_DUKE_ARGUMENT_CHOICE:
        return engine->save->event_state.doug_and_duke_argument_choice;
    case VAR_ANN_GIVES_DOUG_BIRTHDAY_PRESENT_EVENT_STATE:
        return engine->save->event_state.ann_gives_doug_birthday_present_event_state;
    case VAR_ANN_AND_CLIFF_SIBLING_COMPARISON_ARGUMENT_EVENT_STATE:
        return engine->save->event_state.ann_and_cliff_sibling_comparison_argument_event_state;
    case VAR_POPURI_BRINGS_CUSTOMERS_TO_KAIS_BEACH_CAFE_EVENT_STATE:
        return engine->save->event_state.popuri_brings_customers_to_kais_beach_cafe_event_state;
    case VAR_KAI_RETURNS_FOR_SUMMER_EVENT_STATE:
        return engine->save->event_state.kai_returns_for_summer_event_state;
    case VAR_KAI_RETURN_GREETING_EVENT_STATE:
        return engine->save->event_state.kai_return_greeting_event_state;
    case VAR_KAI_LEAVES_AFTER_SUMMER_EVENT_STATE:
        return engine->save->event_state.kai_leaves_after_summer_event_state;
    case VAR_GOTZ_LOSES_MOTIVATION_EVENT_STATE:
        return engine->save->event_state.gotz_loses_motivation_event_state;
    case VAR_GOTZ_WORK_SUSPENDED:
        return engine->save->event_state.gotz_work_suspended;
    case VAR_GOTZ_REGAINS_MOTIVATION_EVENT_STATE:
        return engine->save->event_state.gotz_regains_motivation_event_state;
    case VAR_GOTZ_AND_HARRIS_PATROL_DISCUSSION_EVENT_STATE:
        return engine->save->event_state.gotz_and_harris_patrol_discussion_event_state;
    case VAR_ZACK_VISITS_SICK_LILLIA_EVENT_STATE:
        return engine->save->event_state.zack_visits_sick_lillia_event_state;
    case VAR_ZACK_GIVES_FISHING_ROD_EVENT_STATE:
        return engine->save->event_state.zack_gives_fishing_rod_event_state;
    case VAR_ZACK_CONGRATULATES_CATCHING_EVERY_FISH_EVENT_STATE:
        return engine->save->event_state.zack_congratulates_catching_every_fish_event_state;
    case VAR_WON_INTRODUCTION_EVENT_STATE:
        return engine->save->event_state.won_introduction_event_state;
    case VAR_WON_APPLE_CHALLENGE_EVENT_STATE:
        return engine->save->event_state.won_apple_challenge_event_state;
    case VAR_WON_VASE_PURCHASE_EVENT_STATE:
        return engine->save->event_state.won_vase_purchase_event_state;
    case VAR_EVENT_UNKNOWN_AFTER_WON_VASE_PURCHASE:
        return engine->save->event_state.event_unknown_after_won_vase_purchase;
    case VAR_VAN_INTRODUCTION_EVENT_STATE:
        return engine->save->event_state.van_introduction_event_state;
    case VAR_EVENT_GUARD_STATE_008:
        return engine->save->event_state.event_guard_state_008;
    case VAR_EVENT_GUARD_STATE_009:
        return engine->save->event_state.event_guard_state_009;
    case VAR_LOU_OR_RUBY_INTRODUCTION_EVENT_STATE:
        return engine->save->event_state.lou_or_ruby_introduction_event_state;
    case VAR_EVENT_GUARD_STATE_010:
        return engine->save->event_state.event_guard_state_010;
    case VAR_EVENT_GUARD_STATE_011:
        return engine->save->event_state.event_guard_state_011;
    case VAR_HARVEST_SPRITE_TEA_PARTY_EVENT_STATE:
        return engine->save->event_state.harvest_sprite_tea_party_event_state;
    case VAR_HARVEST_GODDESS_FIRST_OFFERING_EVENT_STATE:
        return engine->save->event_state.harvest_goddess_first_offering_event_state;
    case VAR_HARVEST_GODDESS_MATCHMAKING_EVENT_STATE:
        return engine->save->event_state.harvest_goddess_matchmaking_event_state;
    case VAR_HIDDEN_MARRIAGE_CANDIDATE_PREFERENCE:
        return engine->save->event_state.hidden_marriage_candidate_preference;
    case VAR_HARVEST_GODDESS_POWER_BERRY_EVENT_STATE:
        return engine->save->event_state.harvest_goddess_power_berry_event_state;
    case VAR_HARVEST_GODDESS_JEWEL_EXCHANGE_EVENT_STATE:
        return engine->save->event_state.harvest_goddess_jewel_exchange_event_state;
    case VAR_EVENT_UNKNOWN_AFTER_GODDESS_JEWEL_EXCHANGE:
        return engine->save->event_state.event_unknown_after_goddess_jewel_exchange;
    case VAR_KAPPA_FIRST_CUCUMBER_OFFERING_EVENT_STATE:
        return engine->save->event_state.kappa_first_cucumber_offering_event_state;
    case VAR_COLLECT_POWER_BERRY_EVENT_STATE:
        return engine->save->event_state.collect_power_berry_event_state;
    case VAR_KAPPA_MYSTIC_BERRY_REWARD_EVENT_STATE:
        return engine->save->event_state.kappa_mystic_berry_reward_event_state;
    case VAR_KAPPA_DAILY_APPEARANCE_EVENT_STATE:
        return engine->save->event_state.kappa_daily_appearance_event_state;
    case VAR_KAPPA_JEWEL_EXCHANGE_EVENT_STATE:
        return engine->save->event_state.kappa_jewel_exchange_event_state;
    case VAR_EVENT_UNKNOWN_AFTER_KAPPA_JEWEL_EXCHANGE:
        return engine->save->event_state.event_unknown_after_kappa_jewel_exchange;
    case VAR_VILLAGE_GIRLS_COOKING_REQUEST_EVENT_STATE:
        return engine->save->event_state.village_girls_cooking_request_event_state;
    case VAR_EVENT_GUARD_STATE_014:
        return engine->save->event_state.event_guard_state_014;
    case VAR_EVENT_GUARD_STATE_015:
        return engine->save->event_state.event_guard_state_015;
    case VAR_GOLDEN_LUMBER_ANGER_DIALOGUE_PHASE:
        return engine->save->event_state.golden_lumber_anger_dialogue_phase;
    case VAR_GOLDEN_LUMBER_ANGER_EVENT_TODAY_STATE:
        return engine->save->event_state.golden_lumber_anger_event_today_state;
    case VAR_JEWELS_OF_TRUTH_EXCHANGE_RETRY_STATE:
        return engine->save->event_state.jewels_of_truth_exchange_retry_state;
    case VAR_JEWELS_OF_TRUTH_FOUND_COUNT:
        return engine->save->event_state.jewels_of_truth_found_count;
    case VAR_JEWELS_OF_TRUTH_REWARD_STATE:
        return engine->save->event_state.jewels_of_truth_reward_state;
    case VAR_SHOOTING_STAR_WISH_EVENT_STATE:
        return engine->save->event_state.shooting_star_wish_event_state;
    case VAR_EVENT_UNKNOWN_AFTER_SHOOTING_STAR_WISH:
        return engine->save->event_state.event_unknown_after_shooting_star_wish;
    case VAR_EVENT_GUARD_STATE_017:
        return engine->save->event_state.event_guard_state_017;
    case VAR_ACHIEVEMENT_WALKED_10000_STEPS_STATE:
        return engine->save->event_state.achievement_walked_10000_steps_state;
    case VAR_ACHIEVEMENT_WALKED_100000_STEPS_STATE:
        return engine->save->event_state.achievement_walked_100000_steps_state;
    case VAR_ACHIEVEMENT_WALKED_1000000_STEPS_STATE:
        return engine->save->event_state.achievement_walked_1000000_steps_state;
    case VAR_ACHIEVEMENT_WALKED_10000000_STEPS_STATE:
        return engine->save->event_state.achievement_walked_10000000_steps_state;
    case VAR_ACHIEVEMENT_WALKED_100000000_STEPS_STATE:
        return engine->save->event_state.achievement_walked_100000000_steps_state;
    case VAR_ACHIEVEMENT_WALKED_1000000000_STEPS_STATE:
        return engine->save->event_state.achievement_walked_1000000000_steps_state;
    case VAR_ACHIEVEMENT_SHIPPED_10000_ITEMS_STATE:
        return engine->save->event_state.achievement_shipped_10000_items_state;
    case VAR_ACHIEVEMENT_SHIPPED_100000_ITEMS_STATE:
        return engine->save->event_state.achievement_shipped_100000_items_state;
    case VAR_ACHIEVEMENT_SHIPPED_1000000_ITEMS_STATE:
        return engine->save->event_state.achievement_shipped_1000000_items_state;
    case VAR_ACHIEVEMENT_SHIPPED_10000000_ITEMS_STATE:
        return engine->save->event_state.achievement_shipped_10000000_items_state;
    case VAR_ACHIEVEMENT_SHIPPED_100000000_ITEMS_STATE:
        return engine->save->event_state.achievement_shipped_100000000_items_state;
    case VAR_ACHIEVEMENT_SHIPPED_1000000000_ITEMS_STATE:
        return engine->save->event_state.achievement_shipped_1000000000_items_state;
    case VAR_ACHIEVEMENT_SHIPPED_EVERY_ITEM_KIND_STATE:
        return engine->save->event_state.achievement_shipped_every_item_kind_state;
    case VAR_ACHIEVEMENT_CAUGHT_10000_FISH_STATE:
        return engine->save->event_state.achievement_caught_10000_fish_state;
    case VAR_ACHIEVEMENT_CAUGHT_100000_FISH_STATE:
        return engine->save->event_state.achievement_caught_100000_fish_state;
    case VAR_ACHIEVEMENT_CAUGHT_1000000_FISH_STATE:
        return engine->save->event_state.achievement_caught_1000000_fish_state;
    case VAR_ACHIEVEMENT_CAUGHT_10000000_FISH_STATE:
        return engine->save->event_state.achievement_caught_10000000_fish_state;
    case VAR_ACHIEVEMENT_CAUGHT_100000000_FISH_STATE:
        return engine->save->event_state.achievement_caught_100000000_fish_state;
    case VAR_ACHIEVEMENT_CAUGHT_1000000000_FISH_STATE:
        return engine->save->event_state.achievement_caught_1000000000_fish_state;
    case VAR_ACHIEVEMENT_CAUGHT_EVERY_FISH_SPECIES_STATE:
        return engine->save->event_state.achievement_caught_every_fish_species_state;
    case VAR_ACHIEVEMENT_REACHED_SPRING_MINE_B100_STATE:
        return engine->save->event_state.achievement_reached_spring_mine_b100_state;
    case VAR_ACHIEVEMENT_REACHED_SPRING_MINE_B200_STATE:
        return engine->save->event_state.achievement_reached_spring_mine_b200_state;
    case VAR_ACHIEVEMENT_REACHED_SPRING_MINE_BOTTOM_STATE:
        return engine->save->event_state.achievement_reached_spring_mine_bottom_state;
    case VAR_ACHIEVEMENT_COLLECTED_EVERY_SPRING_MINE_ITEM_STATE:
        return engine->save->event_state.achievement_collected_every_spring_mine_item_state;
    case VAR_ACHIEVEMENT_COLLECTED_EVERY_LAKE_MINE_ITEM_STATE:
        return engine->save->event_state.achievement_collected_every_lake_mine_item_state;
    case VAR_KAPPA_ANNIVERSARY_EVENT_STATE:
        return engine->save->event_state.kappa_anniversary_event_state;
    case VAR_KAPPA_FIFTIETH_ANNIVERSARY_GIFT_EVENT_STATE:
        return engine->save->event_state.kappa_fiftieth_anniversary_gift_event_state;
    case VAR_KAPPA_CHILD_BIRTHDAY_EVENT_STATE:
        return engine->save->event_state.kappa_child_birthday_event_state;
    case VAR_KAPPA_SPOUSE_BIRTHDAY_EVENT_STATE:
        return engine->save->event_state.kappa_spouse_birthday_event_state;
    case VAR_KAPPA_PLAYER_BIRTHDAY_EVENT_STATE:
        return engine->save->event_state.kappa_player_birthday_event_state;
    case VAR_KAPPA_PREGNANCY_EVENT_STATE:
        return engine->save->event_state.kappa_pregnancy_event_state;
    case VAR_KAPPA_CHILDBIRTH_EVENT_STATE:
        return engine->save->event_state.kappa_childbirth_event_state;
    case VAR_KAPPA_CHILD_FIRST_STEPS_EVENT_STATE:
        return engine->save->event_state.kappa_child_first_steps_event_state;
    case VAR_KAPPA_CHILD_INJURY_EVENT_STATE:
        return engine->save->event_state.kappa_child_injury_event_state;
    case VAR_WON_ANNIVERSARY_EVENT_STATE:
        return engine->save->event_state.won_anniversary_event_state;
    case VAR_WON_FIFTIETH_ANNIVERSARY_GIFT_EVENT_STATE:
        return engine->save->event_state.won_fiftieth_anniversary_gift_event_state;
    case VAR_WON_CHILD_BIRTHDAY_EVENT_STATE:
        return engine->save->event_state.won_child_birthday_event_state;
    case VAR_WON_SPOUSE_BIRTHDAY_EVENT_STATE:
        return engine->save->event_state.won_spouse_birthday_event_state;
    case VAR_WON_PLAYER_BIRTHDAY_EVENT_STATE:
        return engine->save->event_state.won_player_birthday_event_state;
    case VAR_WON_PREGNANCY_EVENT_STATE:
        return engine->save->event_state.won_pregnancy_event_state;
    case VAR_WON_CHILDBIRTH_EVENT_STATE:
        return engine->save->event_state.won_childbirth_event_state;
    case VAR_WON_CHILD_FIRST_STEPS_EVENT_STATE:
        return engine->save->event_state.won_child_first_steps_event_state;
    case VAR_WON_CHILD_INJURY_EVENT_STATE:
        return engine->save->event_state.won_child_injury_event_state;
    case VAR_GOURMET_ANNIVERSARY_EVENT_STATE:
        return engine->save->event_state.gourmet_anniversary_event_state;
    case VAR_GOURMET_FIFTIETH_ANNIVERSARY_GIFT_EVENT_STATE:
        return engine->save->event_state.gourmet_fiftieth_anniversary_gift_event_state;
    case VAR_GOURMET_CHILD_BIRTHDAY_EVENT_STATE:
        return engine->save->event_state.gourmet_child_birthday_event_state;
    case VAR_GOURMET_SPOUSE_BIRTHDAY_EVENT_STATE:
        return engine->save->event_state.gourmet_spouse_birthday_event_state;
    case VAR_GOURMET_PLAYER_BIRTHDAY_EVENT_STATE:
        return engine->save->event_state.gourmet_player_birthday_event_state;
    case VAR_GOURMET_PREGNANCY_EVENT_STATE:
        return engine->save->event_state.gourmet_pregnancy_event_state;
    case VAR_GOURMET_CHILDBIRTH_EVENT_STATE:
        return engine->save->event_state.gourmet_childbirth_event_state;
    case VAR_GOURMET_CHILD_FIRST_STEPS_EVENT_STATE:
        return engine->save->event_state.gourmet_child_first_steps_event_state;
    case VAR_GOURMET_CHILD_INJURY_EVENT_STATE:
        return engine->save->event_state.gourmet_child_injury_event_state;
    case VAR_EVENT_GUARD_STATE_018:
        return engine->save->event_state.event_guard_state_018;
    case VAR_EVENT_GUARD_STATE_019:
        return engine->save->event_state.event_guard_state_019;
    case VAR_EVENT_GUARD_STATE_020:
        return engine->save->event_state.event_guard_state_020;
    case VAR_NEW_YEAR_RICE_CAKE_FESTIVAL_EVENT_STATE:
        return engine->save->event_state.new_year_rice_cake_festival_event_state;
    case VAR_EVENT_GUARD_STATE_021:
        return engine->save->event_state.event_guard_state_021;
    case VAR_SPRING_THANKSGIVING_GIFT_EXCHANGED_WITH_KAREN:
        return engine->save->event_state.spring_thanksgiving_gift_exchanged_with_karen;
    case VAR_SPRING_THANKSGIVING_GIFT_EXCHANGED_WITH_POPURI:
        return engine->save->event_state.spring_thanksgiving_gift_exchanged_with_popuri;
    case VAR_SPRING_THANKSGIVING_GIFT_EXCHANGED_WITH_MARY:
        return engine->save->event_state.spring_thanksgiving_gift_exchanged_with_mary;
    case VAR_SPRING_THANKSGIVING_GIFT_EXCHANGED_WITH_ELLI:
        return engine->save->event_state.spring_thanksgiving_gift_exchanged_with_elli;
    case VAR_SPRING_THANKSGIVING_GIFT_EXCHANGED_WITH_ANN:
        return engine->save->event_state.spring_thanksgiving_gift_exchanged_with_ann;
    case VAR_SPRING_THANKSGIVING_GIFT_EXCHANGED_WITH_RICK:
        return engine->save->event_state.spring_thanksgiving_gift_exchanged_with_rick;
    case VAR_SPRING_THANKSGIVING_GIFT_EXCHANGED_WITH_KAI:
        return engine->save->event_state.spring_thanksgiving_gift_exchanged_with_kai;
    case VAR_SPRING_THANKSGIVING_GIFT_EXCHANGED_WITH_GRAY:
        return engine->save->event_state.spring_thanksgiving_gift_exchanged_with_gray;
    case VAR_SPRING_THANKSGIVING_GIFT_EXCHANGED_WITH_DOCTOR:
        return engine->save->event_state.spring_thanksgiving_gift_exchanged_with_doctor;
    case VAR_SPRING_THANKSGIVING_GIFT_EXCHANGED_WITH_CLIFF:
        return engine->save->event_state.spring_thanksgiving_gift_exchanged_with_cliff;
    case VAR_SPRING_THANKSGIVING_GIFT_EXCHANGED_WITH_WON:
        return engine->save->event_state.spring_thanksgiving_gift_exchanged_with_won;
    case VAR_SPRING_THANKSGIVING_GIFT_EXCHANGED_WITH_GOURMET:
        return engine->save->event_state.spring_thanksgiving_gift_exchanged_with_gourmet;
    case VAR_THANKSGIVING_RICK_GIFT_EVENT_STATE:
        return engine->save->event_state.thanksgiving_rick_gift_event_state;
    case VAR_THANKSGIVING_KAI_GIFT_EVENT_STATE:
        return engine->save->event_state.thanksgiving_kai_gift_event_state;
    case VAR_THANKSGIVING_GRAY_GIFT_EVENT_STATE:
        return engine->save->event_state.thanksgiving_gray_gift_event_state;
    case VAR_THANKSGIVING_DOCTOR_GIFT_EVENT_STATE:
        return engine->save->event_state.thanksgiving_doctor_gift_event_state;
    case VAR_THANKSGIVING_CLIFF_GIFT_EVENT_STATE:
        return engine->save->event_state.thanksgiving_cliff_gift_event_state;
    case VAR_THANKSGIVING_WON_GIFT_EVENT_STATE:
        return engine->save->event_state.thanksgiving_won_gift_event_state;
    case VAR_THANKSGIVING_GOURMET_GIFT_EVENT_STATE:
        return engine->save->event_state.thanksgiving_gourmet_gift_event_state;
    case VAR_SPRING_HORSE_RACE_INVITATION_EVENT_STATE:
        return engine->save->event_state.spring_horse_race_invitation_event_state;
    case VAR_SPRING_HORSE_RACE_PLAYER_ENTRY_SELECTED:
        return engine->save->event_state.spring_horse_race_player_entry_selected;
    case VAR_SPRING_HORSE_RACE_PHASE:
        return engine->save->event_state.spring_horse_race_phase;
    case VAR_SPRING_HORSE_RACE_RESULT:
        return engine->save->event_state.spring_horse_race_result;
    case VAR_COOKING_FESTIVAL_INVITATION_EVENT_STATE:
        return engine->save->event_state.cooking_festival_invitation_event_state;
    case VAR_COOKING_FESTIVAL_OPENING_PHASE:
        return engine->save->event_state.cooking_festival_opening_phase;
    case VAR_COOKING_FESTIVAL_DISH_CATEGORY:
        return engine->save->event_state.cooking_festival_dish_category;
    case VAR_COOKING_FESTIVAL_JUDGING_PHASE:
        return engine->save->event_state.cooking_festival_judging_phase;
    case VAR_COOKING_FESTIVAL_PLAYER_ENTERED:
        return engine->save->event_state.cooking_festival_player_entered;
    case VAR_COOKING_FESTIVAL_PLAYER_DISH_RATING:
        return engine->save->event_state.cooking_festival_player_dish_rating;
    case VAR_FRISBEE_TOURNAMENT_INVITATION_EVENT_STATE:
        return engine->save->event_state.frisbee_tournament_invitation_event_state;
    case VAR_FRISBEE_TOURNAMENT_PLAYER_DOG_ENTRY_SELECTED:
        return engine->save->event_state.frisbee_tournament_player_dog_entry_selected;
    case VAR_BEACH_DAY_FESTIVAL_PHASE:
        return engine->save->event_state.beach_day_festival_phase;
    case VAR_FRISBEE_TOURNAMENT_RESULT:
        return engine->save->event_state.frisbee_tournament_result;
    case VAR_CHICKEN_FESTIVAL_INVITATION_EVENT_STATE:
        return engine->save->event_state.chicken_festival_invitation_event_state;
    case VAR_CHICKEN_FESTIVAL_PLAYER_ENTRY_SELECTED:
        return engine->save->event_state.chicken_festival_player_entry_selected;
    case VAR_CHICKEN_FESTIVAL_PHASE:
        return engine->save->event_state.chicken_festival_phase;
    case VAR_CHICKEN_FESTIVAL_RESULT:
        return engine->save->event_state.chicken_festival_result;
    case VAR_COW_FESTIVAL_INVITATION_EVENT_STATE:
        return engine->save->event_state.cow_festival_invitation_event_state;
    case VAR_COW_FESTIVAL_PLAYER_ENTRY_SELECTED:
        return engine->save->event_state.cow_festival_player_entry_selected;
    case VAR_COW_FESTIVAL_PHASE:
        return engine->save->event_state.cow_festival_phase;
    case VAR_COW_FESTIVAL_RESULT:
        return engine->save->event_state.cow_festival_result;
    case VAR_FIREWORKS_FESTIVAL_PHASE:
        return engine->save->event_state.fireworks_festival_phase;
    case VAR_FIREWORKS_FESTIVAL_PARTNER:
        return engine->save->event_state.fireworks_festival_partner;
    case VAR_MUSIC_FESTIVAL_INVITATION_EVENT_STATE:
        return engine->save->event_state.music_festival_invitation_event_state;
    case VAR_MUSIC_FESTIVAL_PLAYER_PERFORMANCE_ACCEPTED:
        return engine->save->event_state.music_festival_player_performance_accepted;
    case VAR_MUSIC_FESTIVAL_PHASE:
        return engine->save->event_state.music_festival_phase;
    case VAR_HARVEST_FESTIVAL_INVITATION_EVENT_STATE:
        return engine->save->event_state.harvest_festival_invitation_event_state;
    case VAR_HARVEST_FESTIVAL_PHASE:
        return engine->save->event_state.harvest_festival_phase;
    case VAR_HARVEST_FESTIVAL_INGREDIENT_ACCEPTED:
        return engine->save->event_state.harvest_festival_ingredient_accepted;
    case VAR_HARVEST_FESTIVAL_SESSION_PHASE:
        return engine->save->event_state.harvest_festival_session_phase;
    case VAR_DAILY_RESET_EVENT_FLAG:
        return engine->save->event_state.daily_reset_event_flag;
    case VAR_MOON_VIEWING_FESTIVAL_EVENT_STATE:
        return engine->save->event_state.moon_viewing_festival_event_state;
    case VAR_MOON_VIEWING_FESTIVAL_PARTNER:
        return engine->save->event_state.moon_viewing_festival_partner;
    case VAR_FALL_HORSE_RACE_INVITATION_EVENT_STATE:
        return engine->save->event_state.fall_horse_race_invitation_event_state;
    case VAR_FALL_HORSE_RACE_PLAYER_ENTRY_SELECTED:
        return engine->save->event_state.fall_horse_race_player_entry_selected;
    case VAR_FALL_HORSE_RACE_PHASE:
        return engine->save->event_state.fall_horse_race_phase;
    case VAR_FALL_HORSE_RACE_RESULT:
        return engine->save->event_state.fall_horse_race_result;
    case VAR_SHEEP_FESTIVAL_INVITATION_EVENT_STATE:
        return engine->save->event_state.sheep_festival_invitation_event_state;
    case VAR_SHEEP_FESTIVAL_PLAYER_ENTRY_SELECTED:
        return engine->save->event_state.sheep_festival_player_entry_selected;
    case VAR_SHEEP_FESTIVAL_PHASE:
        return engine->save->event_state.sheep_festival_phase;
    case VAR_SHEEP_FESTIVAL_RESULT:
        return engine->save->event_state.sheep_festival_result;
    case VAR_PUMPKIN_FESTIVAL_MAY_TREAT_VISIT_EVENT_STATE:
        return engine->save->event_state.pumpkin_festival_may_treat_visit_event_state;
    case VAR_PUMPKIN_FESTIVAL_STU_TREAT_VISIT_EVENT_STATE:
        return engine->save->event_state.pumpkin_festival_stu_treat_visit_event_state;
    case VAR_PUMPKIN_FESTIVAL_POPURI_TREAT_VISIT_EVENT_STATE:
        return engine->save->event_state.pumpkin_festival_popuri_treat_visit_event_state;
    case VAR_PUMPKIN_FESTIVAL_FARMHOUSE_SPOUSE_EVENT_STATE:
        return engine->save->event_state.pumpkin_festival_farmhouse_spouse_event_state;
    case VAR_WINTER_THANKSGIVING_UNKNOWN_BEFORE_POPURI_GIFT:
        return engine->save->event_state.winter_thanksgiving_unknown_before_popuri_gift;
    case VAR_WINTER_THANKSGIVING_GIFT_GIVEN_TO_POPURI:
        return engine->save->event_state.winter_thanksgiving_gift_given_to_popuri;
    case VAR_WINTER_THANKSGIVING_UNKNOWN_BEFORE_ANN_GIFT:
        return engine->save->event_state.winter_thanksgiving_unknown_before_ann_gift;
    case VAR_WINTER_THANKSGIVING_GIFT_GIVEN_TO_ANN:
        return engine->save->event_state.winter_thanksgiving_gift_given_to_ann;
    case VAR_WINTER_THANKSGIVING_UNKNOWN_BEFORE_ELLI_GIFT:
        return engine->save->event_state.winter_thanksgiving_unknown_before_elli_gift;
    case VAR_WINTER_THANKSGIVING_GIFT_GIVEN_TO_ELLI:
        return engine->save->event_state.winter_thanksgiving_gift_given_to_elli;
    case VAR_WINTER_THANKSGIVING_UNKNOWN_BEFORE_KAREN_GIFT:
        return engine->save->event_state.winter_thanksgiving_unknown_before_karen_gift;
    case VAR_WINTER_THANKSGIVING_GIFT_GIVEN_TO_KAREN:
        return engine->save->event_state.winter_thanksgiving_gift_given_to_karen;
    case VAR_WINTER_THANKSGIVING_UNKNOWN_BEFORE_MARY_GIFT:
        return engine->save->event_state.winter_thanksgiving_unknown_before_mary_gift;
    case VAR_WINTER_THANKSGIVING_GIFT_GIVEN_TO_MARY:
        return engine->save->event_state.winter_thanksgiving_gift_given_to_mary;
    case VAR_WINTER_THANKSGIVING_FARMHOUSE_SPOUSE_GIFT_EVENT_STATE:
        return engine->save->event_state.winter_thanksgiving_farmhouse_spouse_gift_event_state;
    case VAR_WINTER_THANKSGIVING_GIFT_GIVEN_TO_KAI:
        return engine->save->event_state.winter_thanksgiving_gift_given_to_kai;
    case VAR_WINTER_THANKSGIVING_GIFT_GIVEN_TO_CLIFF:
        return engine->save->event_state.winter_thanksgiving_gift_given_to_cliff;
    case VAR_WINTER_THANKSGIVING_GIFT_GIVEN_TO_DOCTOR:
        return engine->save->event_state.winter_thanksgiving_gift_given_to_doctor;
    case VAR_WINTER_THANKSGIVING_GIFT_GIVEN_TO_RICK:
        return engine->save->event_state.winter_thanksgiving_gift_given_to_rick;
    case VAR_WINTER_THANKSGIVING_GIFT_GIVEN_TO_GRAY:
        return engine->save->event_state.winter_thanksgiving_gift_given_to_gray;
    case VAR_WINTER_THANKSGIVING_GIFT_GIVEN_TO_WON:
        return engine->save->event_state.winter_thanksgiving_gift_given_to_won;
    case VAR_WINTER_THANKSGIVING_GIFT_GIVEN_TO_GOURMET:
        return engine->save->event_state.winter_thanksgiving_gift_given_to_gourmet;
    case VAR_STARRY_NIGHT_INVITATION_MAIL_DELIVERY_EVENT_STATE:
        return engine->save->event_state.starry_night_invitation_mail_delivery_event_state;
    case VAR_STARRY_NIGHT_HOST:
        return engine->save->event_state.starry_night_host;
    case VAR_STARRY_NIGHT_POPURI_INVITATION_HANDLED:
        return engine->save->event_state.starry_night_popuri_invitation_handled;
    case VAR_STARRY_NIGHT_ANN_INVITATION_HANDLED:
        return engine->save->event_state.starry_night_ann_invitation_handled;
    case VAR_STARRY_NIGHT_ELLI_INVITATION_HANDLED:
        return engine->save->event_state.starry_night_elli_invitation_handled;
    case VAR_STARRY_NIGHT_KAREN_INVITATION_HANDLED:
        return engine->save->event_state.starry_night_karen_invitation_handled;
    case VAR_STARRY_NIGHT_MARY_INVITATION_HANDLED:
        return engine->save->event_state.starry_night_mary_invitation_handled;
    case VAR_STARRY_NIGHT_KAI_INVITATION_HANDLED:
        return engine->save->event_state.starry_night_kai_invitation_handled;
    case VAR_STARRY_NIGHT_CLIFF_INVITATION_HANDLED:
        return engine->save->event_state.starry_night_cliff_invitation_handled;
    case VAR_STARRY_NIGHT_DOCTOR_INVITATION_HANDLED:
        return engine->save->event_state.starry_night_doctor_invitation_handled;
    case VAR_STARRY_NIGHT_RICK_INVITATION_HANDLED:
        return engine->save->event_state.starry_night_rick_invitation_handled;
    case VAR_STARRY_NIGHT_GRAY_INVITATION_HANDLED:
        return engine->save->event_state.starry_night_gray_invitation_handled;
    case VAR_STARRY_NIGHT_POPURI_HOUSEHOLD_EVENT_STATE:
        return engine->save->event_state.starry_night_popuri_household_event_state;
    case VAR_STARRY_NIGHT_ANN_HOUSEHOLD_EVENT_STATE:
        return engine->save->event_state.starry_night_ann_household_event_state;
    case VAR_STARRY_NIGHT_ELLI_HOUSEHOLD_EVENT_STATE:
        return engine->save->event_state.starry_night_elli_household_event_state;
    case VAR_STARRY_NIGHT_KAREN_HOUSEHOLD_EVENT_STATE:
        return engine->save->event_state.starry_night_karen_household_event_state;
    case VAR_STARRY_NIGHT_MARY_HOUSEHOLD_EVENT_STATE:
        return engine->save->event_state.starry_night_mary_household_event_state;
    case VAR_STARRY_NIGHT_FARMHOUSE_SPOUSE_EVENT_STATE:
        return engine->save->event_state.starry_night_farmhouse_spouse_event_state;
    case VAR_STARRY_NIGHT_KAI_EVENT_STATE:
        return engine->save->event_state.starry_night_kai_event_state;
    case VAR_STARRY_NIGHT_CLIFF_EVENT_STATE:
        return engine->save->event_state.starry_night_cliff_event_state;
    case VAR_STARRY_NIGHT_DOCTOR_EVENT_STATE:
        return engine->save->event_state.starry_night_doctor_event_state;
    case VAR_STARRY_NIGHT_RICK_EVENT_STATE:
        return engine->save->event_state.starry_night_rick_event_state;
    case VAR_STARRY_NIGHT_GRAY_EVENT_STATE:
        return engine->save->event_state.starry_night_gray_event_state;
    case VAR_THOMAS_STOCKING_DELIVERY_EVENT_STATE:
        return engine->save->event_state.thomas_stocking_delivery_event_state;
    case VAR_THOMAS_STOCKING_GIFT_SELECTION:
        return engine->save->event_state.thomas_stocking_gift_selection;
    case VAR_NEW_YEARS_EVE_NOODLE_FESTIVAL_EVENT_STATE:
        return engine->save->event_state.new_years_eve_noodle_festival_event_state;
    case VAR_NEW_YEAR_SUNRISE_EVENT_STATE:
        return engine->save->event_state.new_year_sunrise_event_state;
    case VAR_NEW_YEAR_SUNRISE_SCENE_WRITE_MARKER:
        return engine->save->event_state.new_year_sunrise_scene_write_marker;
    case VAR_KAREN_INTRODUCTION_EVENT_STATE:
        return engine->save->event_state.karen_introduction_event_state;
    case VAR_POPURI_INTRODUCTION_EVENT_STATE:
        return engine->save->event_state.popuri_introduction_event_state;
    case VAR_ANN_INTRODUCTION_EVENT_STATE:
        return engine->save->event_state.ann_introduction_event_state;
    case VAR_MARY_INTRODUCTION_EVENT_STATE:
        return engine->save->event_state.mary_introduction_event_state;
    case VAR_ELLI_INTRODUCTION_EVENT_STATE:
        return engine->save->event_state.elli_introduction_event_state;
    case VAR_RECIPE_LEARNED_FROM_LILLIA:
        return engine->save->event_state.recipe_learned_from_lillia;
    case VAR_RECIPE_LEARNED_FROM_BARLEY:
        return engine->save->event_state.recipe_learned_from_barley;
    case VAR_RECIPE_LEARNED_FROM_SAIBARA:
        return engine->save->event_state.recipe_learned_from_saibara;
    case VAR_RECIPE_LEARNED_FROM_MANNA:
        return engine->save->event_state.recipe_learned_from_manna;
    case VAR_RECIPE_LEARNED_FROM_BASIL:
        return engine->save->event_state.recipe_learned_from_basil;
    case VAR_RECIPE_LEARNED_FROM_HARRIS:
        return engine->save->event_state.recipe_learned_from_harris;
    case VAR_RECIPE_LEARNED_FROM_ELLEN:
        return engine->save->event_state.recipe_learned_from_ellen;
    case VAR_RECIPE_LEARNED_FROM_SASHA:
        return engine->save->event_state.recipe_learned_from_sasha;
    case VAR_RECIPE_LEARNED_FROM_DOCTOR:
        return engine->save->event_state.recipe_learned_from_doctor;
    case VAR_RECIPE_LEARNED_FROM_CARTER:
        return engine->save->event_state.recipe_learned_from_carter;
    case VAR_RECIPE_LEARNED_FROM_DOUG:
        return engine->save->event_state.recipe_learned_from_doug;
    case VAR_RECIPE_LEARNED_FROM_KAI:
        return engine->save->event_state.recipe_learned_from_kai;
    case VAR_RECIPE_LEARNED_FROM_GOTZ:
        return engine->save->event_state.recipe_learned_from_gotz;
    case VAR_RECIPE_LEARNED_FROM_ZACK:
        return engine->save->event_state.recipe_learned_from_zack;
    case VAR_RECIPE_LEARNED_FROM_CHEF:
        return engine->save->event_state.recipe_learned_from_chef;
    case VAR_TV_CARD_COLLECTOR_CHISATO_EPISODE_INDEX:
        return engine->save->event_state.tv_card_collector_chisato_episode_index;
    case VAR_TV_MY_DEAR_PRINCESS_EPISODE_INDEX:
        return engine->save->event_state.tv_my_dear_princess_episode_index;
    case VAR_TV_DUELING_CHEFS_EPISODE_INDEX:
        return engine->save->event_state.tv_dueling_chefs_episode_index;
    case VAR_TV_FAIRY_AND_ME_HIS_STORY_EPISODE_INDEX:
        return engine->save->event_state.tv_fairy_and_me_his_story_episode_index;
    case VAR_TV_FAIRY_AND_ME_HER_STORY_EPISODE_INDEX:
        return engine->save->event_state.tv_fairy_and_me_her_story_episode_index;
    case VAR_TV_AARON_CHANGES_EPISODE_INDEX:
        return engine->save->event_state.tv_aaron_changes_episode_index;
    case VAR_TV_MECHABOT_ULTROR_EPISODE_INDEX:
        return engine->save->event_state.tv_mechabot_ultror_episode_index;
    case VAR_TV_MECHABOT_ULTROR_ZERO_EPISODE_INDEX:
        return engine->save->event_state.tv_mechabot_ultror_zero_episode_index;
    case VAR_TV_STAR_LILY_BANDIT_GIRL_EPISODE_INDEX:
        return engine->save->event_state.tv_star_lily_bandit_girl_episode_index;
    case VAR_TV_ST_EMERALD_ACADEMY_EPISODE_INDEX:
        return engine->save->event_state.tv_st_emerald_academy_episode_index;
    case VAR_TV_MINE_RESEARCH_GROUP_EPISODE_INDEX:
        return engine->save->event_state.tv_mine_research_group_episode_index;
    case VAR_TV_MINERAL_TOWN_FRIENDS_PROFILE_INDEX:
        return engine->save->event_state.tv_mineral_town_friends_profile_index;
    case VAR_TV_HARVEST_GODDESS_NUMBER_GAME_PROGRESS:
        return engine->save->event_state.tv_harvest_goddess_number_game_progress;
    case VAR_TV_FISHING_HOUR_SEGMENT_INDEX:
        return engine->save->event_state.tv_fishing_hour_segment_index;
    case VAR_GAMECUBE_LINK_VAN_DIALOGUE_PENDING:
        return engine->save->event_state.gamecube_link_van_dialogue_pending;
    case VAR_GAMECUBE_LINK_LOU_OR_RUBY_DIALOGUE_PENDING:
        return engine->save->event_state.gamecube_link_lou_or_ruby_dialogue_pending;
    case VAR_GAMECUBE_LINK_ELLEN_DIALOGUE_PENDING:
        return engine->save->event_state.gamecube_link_ellen_dialogue_pending;
    case VAR_GAMECUBE_LINK_BARLEY_DIALOGUE_PENDING:
        return engine->save->event_state.gamecube_link_barley_dialogue_pending;
    case VAR_GAMECUBE_LINK_RICK_DIALOGUE_PENDING:
        return engine->save->event_state.gamecube_link_rick_dialogue_pending;
    case VAR_GAMECUBE_LINK_THOMAS_DIALOGUE_PENDING:
        return engine->save->event_state.gamecube_link_thomas_dialogue_pending;
    case VAR_GAMECUBE_LINK_JEFF_DIALOGUE_PENDING:
        return engine->save->event_state.gamecube_link_jeff_dialogue_pending;
    case VAR_GAMECUBE_LINK_CARTER_DIALOGUE_PENDING:
        return engine->save->event_state.gamecube_link_carter_dialogue_pending;
    case VAR_GAMECUBE_LINK_GOTZ_DIALOGUE_PENDING:
        return engine->save->event_state.gamecube_link_gotz_dialogue_pending;
    case VAR_GAMECUBE_LINK_HARVEST_SPRITES_DIALOGUE_PENDING:
        return engine->save->event_state.gamecube_link_harvest_sprites_dialogue_pending;
    case VAR_GAMECUBE_LINK_THOMAS_COOKING_RECORD_DIALOGUE_PENDING:
        return engine->save->event_state.gamecube_link_thomas_cooking_record_dialogue_pending;
    case VAR_GAMECUBE_LINK_HARRIS_MURREY_DIALOGUE_PENDING:
        return engine->save->event_state.gamecube_link_harris_murrey_dialogue_pending;
    case VAR_GAMECUBE_LINK_CARTER_STRANGE_FOREST_CREATURE_DIALOGUE_PENDING:
        return engine->save->event_state.gamecube_link_carter_strange_forest_creature_dialogue_pending;
    case VAR_GAMECUBE_LINK_STU_VALLEY_LIZARD_DIALOGUE_PENDING:
        return engine->save->event_state.gamecube_link_stu_valley_lizard_dialogue_pending;
    case VAR_GAMECUBE_LINK_BASIL_TARTAN_DIALOGUE_PENDING:
        return engine->save->event_state.gamecube_link_basil_tartan_dialogue_pending;
    case VAR_GAMECUBE_LINK_SASHA_HUGH_TRACK_RECORD_DIALOGUE_PENDING:
        return engine->save->event_state.gamecube_link_sasha_hugh_track_record_dialogue_pending;
    case VAR_GAMECUBE_LINK_ZACK_TAKAKURA_DIALOGUE_PENDING:
        return engine->save->event_state.gamecube_link_zack_takakura_dialogue_pending;
    case VAR_GAMECUBE_LINK_JEFF_CODY_DIALOGUE_PENDING:
        return engine->save->event_state.gamecube_link_jeff_cody_dialogue_pending;
    case VAR_GAMECUBE_LINK_BARLEY_LAND_TURTLE_DIALOGUE_PENDING:
        return engine->save->event_state.gamecube_link_barley_land_turtle_dialogue_pending;
    case VAR_GAMECUBE_LINK_LILLIA_CHIHUAHUA_DIALOGUE_PENDING:
        return engine->save->event_state.gamecube_link_lillia_chihuahua_dialogue_pending;
    case VAR_GAMECUBE_LINK_DOUG_GRIFFIN_DIALOGUE_PENDING:
        return engine->save->event_state.gamecube_link_doug_griffin_dialogue_pending;
    case VAR_GAMECUBE_LINK_MAY_MOVING_TEDDY_BEAR_DIALOGUE_PENDING:
        return engine->save->event_state.gamecube_link_may_moving_teddy_bear_dialogue_pending;
    case VAR_GAMECUBE_LINK_RESERVED_DIALOGUE_PENDING_61:
        return engine->save->event_state.gamecube_link_reserved_dialogue_pending_61;
    case VAR_GAMECUBE_LINK_RESERVED_DIALOGUE_PENDING_62:
        return engine->save->event_state.gamecube_link_reserved_dialogue_pending_62;
    case VAR_GAMECUBE_LINK_RESERVED_DIALOGUE_PENDING_63:
        return engine->save->event_state.gamecube_link_reserved_dialogue_pending_63;
    case VAR_GAMECUBE_LINK_RESERVED_DIALOGUE_PENDING_64:
        return engine->save->event_state.gamecube_link_reserved_dialogue_pending_64;
    case VAR_GAMECUBE_LINK_RESERVED_DIALOGUE_PENDING_65:
        return engine->save->event_state.gamecube_link_reserved_dialogue_pending_65;
    case VAR_GAMECUBE_LINK_RESERVED_DIALOGUE_PENDING_66:
        return engine->save->event_state.gamecube_link_reserved_dialogue_pending_66;
    case VAR_GAMECUBE_LINK_RESERVED_DIALOGUE_PENDING_67:
        return engine->save->event_state.gamecube_link_reserved_dialogue_pending_67;
    case VAR_GAMECUBE_LINK_RESERVED_DIALOGUE_PENDING_68:
        return engine->save->event_state.gamecube_link_reserved_dialogue_pending_68;
    case VAR_GAMECUBE_LINK_VAN_ALBUM_UNLOCK_DIALOGUE_PENDING:
        return engine->save->event_state.gamecube_link_van_album_unlock_dialogue_pending;
    case VAR_GAMECUBE_LINK_UPDATE_IN_PROGRESS:
        return engine->save->event_state.gamecube_link_update_in_progress;
    case VAR_GAMECUBE_LINK_LOU_OR_RUBY_RECIPES_LEARNED:
        return engine->save->event_state.gamecube_link_lou_or_ruby_recipes_learned;
    case VAR_GAMECUBE_LINK_LOU_OR_RUBY_REWARD_DIALOGUES_PENDING:
        return engine->save->event_state.gamecube_link_lou_or_ruby_reward_dialogues_pending;
    case VAR_GAMECUBE_LINK_LOU_OR_RUBY_RECIPE_UNLOCKS_PENDING:
        return engine->save->event_state.gamecube_link_lou_or_ruby_recipe_unlocks_pending;
    case VAR_GAMECUBE_LINK_VAN_INTRODUCTION_AVAILABLE:
        return engine->save->event_state.gamecube_link_van_introduction_available;
    case VAR_GAMECUBE_LINK_LOU_OR_RUBY_INTRODUCTION_AVAILABLE:
        return engine->save->event_state.gamecube_link_lou_or_ruby_introduction_available;
    case VAR_GAMECUBE_LINK_HUNDRED_MILLION_G_MILESTONE_RECORDED:
        return engine->save->event_state.gamecube_link_hundred_million_g_milestone_recorded;
    case VAR_GAMECUBE_LINK_VILLAGER_FRIENDSHIP_MILESTONE_RECORDED:
        return engine->save->event_state.gamecube_link_villager_friendship_milestone_recorded;
    case VAR_GAMECUBE_LINK_ALL_CROPS_SHIPPED_MILESTONE_RECORDED:
        return engine->save->event_state.gamecube_link_all_crops_shipped_milestone_recorded;
    case VAR_GAMECUBE_LINK_FARM_ANIMAL_AFFECTION_MILESTONE_RECORDED:
        return engine->save->event_state.gamecube_link_farm_animal_affection_milestone_recorded;
    case VAR_GAMECUBE_LINK_ALL_MINERALS_SHIPPED_MILESTONE_RECORDED:
        return engine->save->event_state.gamecube_link_all_minerals_shipped_milestone_recorded;
    case VAR_GAMECUBE_LINK_ALL_FISH_SPECIES_CAUGHT_MILESTONE_RECORDED:
        return engine->save->event_state.gamecube_link_all_fish_species_caught_milestone_recorded;
    case VAR_GAMECUBE_LINK_ONE_MILLION_STEPS_MILESTONE_RECORDED:
        return engine->save->event_state.gamecube_link_one_million_steps_milestone_recorded;
    case VAR_GAMECUBE_LINK_FIFTY_YEARS_MILESTONE_RECORDED:
        return engine->save->event_state.gamecube_link_fifty_years_milestone_recorded;
    case VAR_GAMECUBE_LINK_TEN_THOUSAND_FISH_CAUGHT_MILESTONE_RECORDED:
        return engine->save->event_state.gamecube_link_ten_thousand_fish_caught_milestone_recorded;
    case VAR_GAMECUBE_LINK_GOLDEN_LUMBER_ON_FARM_MILESTONE_RECORDED:
        return engine->save->event_state.gamecube_link_golden_lumber_on_farm_milestone_recorded;
    case VAR_GAMECUBE_LINK_MOUNTAIN_AND_SEASIDE_COTTAGES_MILESTONE_RECORDED:
        return engine->save->event_state.gamecube_link_mountain_and_seaside_cottages_milestone_recorded;
    case VAR_GAMECUBE_LINK_MYTHIC_TOOL_MILESTONE_RECORDED:
        return engine->save->event_state.gamecube_link_mythic_tool_milestone_recorded;
    case VAR_GAMECUBE_LINK_TEN_FRISBEE_WINS_MILESTONE_RECORDED:
        return engine->save->event_state.gamecube_link_ten_frisbee_wins_milestone_recorded;
    case VAR_GAMECUBE_LINK_TEN_HORSE_RACE_WINS_MILESTONE_RECORDED:
        return engine->save->event_state.gamecube_link_ten_horse_race_wins_milestone_recorded;
    case VAR_GAMECUBE_LINK_TEN_CHICKEN_FESTIVAL_WINS_MILESTONE_RECORDED:
        return engine->save->event_state.gamecube_link_ten_chicken_festival_wins_milestone_recorded;
    case VAR_GAMECUBE_LINK_TEN_COW_FESTIVAL_WINS_MILESTONE_RECORDED:
        return engine->save->event_state.gamecube_link_ten_cow_festival_wins_milestone_recorded;
    case VAR_GAMECUBE_LINK_TEN_SHEEP_FESTIVAL_WINS_MILESTONE_RECORDED:
        return engine->save->event_state.gamecube_link_ten_sheep_festival_wins_milestone_recorded;
    case VAR_GAMECUBE_LINK_THOMAS_COOKING_RECORD_DIALOGUE_STAGE:
        return engine->save->event_state.gamecube_link_thomas_cooking_record_dialogue_stage;
    case VAR_GAMECUBE_LINK_LEVEL:
        return engine->save->event_state.gamecube_link_level;
    case VAR_JEWEL_OF_TRUTH_FROM_REFRIGERATOR_COLLECTED:
        return engine->save->event_state.jewel_of_truth_from_refrigerator_collected;
    case VAR_JEWEL_OF_TRUTH_FROM_HORSE_RACE_PRIZE_EXCHANGE_COLLECTED:
        return engine->save->event_state.jewel_of_truth_from_horse_race_prize_exchange_collected;
    case VAR_JEWEL_OF_TRUTH_PURCHASED_FROM_WON:
        return engine->save->event_state.jewel_of_truth_purchased_from_won;
    case VAR_JEWEL_OF_TRUTH_FROM_CALENDAR_COLLECTED:
        return engine->save->event_state.jewel_of_truth_from_calendar_collected;
    case VAR_JEWEL_OF_TRUTH_FROM_BOOKSHELF_COLLECTED:
        return engine->save->event_state.jewel_of_truth_from_bookshelf_collected;
    case VAR_JEWEL_OF_TRUTH_FROM_HARVEST_GODDESS_MATH_QUIZ_COLLECTED:
        return engine->save->event_state.jewel_of_truth_from_harvest_goddess_math_quiz_collected;
    case VAR_JEWEL_OF_TRUTH_FROM_DOG_HOUSE_COLLECTED:
        return engine->save->event_state.jewel_of_truth_from_dog_house_collected;
    case VAR_JEWEL_OF_TRUTH_FROM_STREET_LAMP_COLLECTED:
        return engine->save->event_state.jewel_of_truth_from_street_lamp_collected;
    case VAR_JEWEL_OF_TRUTH_FROM_WATER_TANK_COLLECTED:
        return engine->save->event_state.jewel_of_truth_from_water_tank_collected;
    case VAR_GAMECUBE_LINK_AWL_PLAYER_PROFILE_LEVEL:
        return engine->save->event_state.gamecube_link_awl_player_profile_level;
    case VAR_GAMECUBE_LINK_AWL_CHILD_PROFILE_LEVEL:
        return engine->save->event_state.gamecube_link_awl_child_profile_level;
    case VAR_GAMECUBE_LINK_AWL_TAKAKURA_PROFILE_LEVEL:
        return engine->save->event_state.gamecube_link_awl_takakura_profile_level;
    case VAR_GAMECUBE_LINK_AWL_ROMANA_PROFILE_LEVEL:
        return engine->save->event_state.gamecube_link_awl_romana_profile_level;
    case VAR_GAMECUBE_LINK_AWL_LUMINA_PROFILE_LEVEL:
        return engine->save->event_state.gamecube_link_awl_lumina_profile_level;
    case VAR_GAMECUBE_LINK_AWL_SEBASTIAN_PROFILE_LEVEL:
        return engine->save->event_state.gamecube_link_awl_sebastian_profile_level;
    case VAR_GAMECUBE_LINK_AWL_WALLY_PROFILE_LEVEL:
        return engine->save->event_state.gamecube_link_awl_wally_profile_level;
    case VAR_GAMECUBE_LINK_AWL_CHRIS_PROFILE_LEVEL:
        return engine->save->event_state.gamecube_link_awl_chris_profile_level;
    case VAR_GAMECUBE_LINK_AWL_HUGH_PROFILE_LEVEL:
        return engine->save->event_state.gamecube_link_awl_hugh_profile_level;
    case VAR_GAMECUBE_LINK_AWL_GRANT_PROFILE_LEVEL:
        return engine->save->event_state.gamecube_link_awl_grant_profile_level;
    case VAR_GAMECUBE_LINK_AWL_SAMANTHA_PROFILE_LEVEL:
        return engine->save->event_state.gamecube_link_awl_samantha_profile_level;
    case VAR_GAMECUBE_LINK_AWL_KATE_PROFILE_LEVEL:
        return engine->save->event_state.gamecube_link_awl_kate_profile_level;
    case VAR_GAMECUBE_LINK_AWL_GALEN_PROFILE_LEVEL:
        return engine->save->event_state.gamecube_link_awl_galen_profile_level;
    case VAR_GAMECUBE_LINK_AWL_NINA_PROFILE_LEVEL:
        return engine->save->event_state.gamecube_link_awl_nina_profile_level;
    case VAR_GAMECUBE_LINK_AWL_DARYL_PROFILE_LEVEL:
        return engine->save->event_state.gamecube_link_awl_daryl_profile_level;
    case VAR_GAMECUBE_LINK_AWL_GUSTAFA_PROFILE_LEVEL:
        return engine->save->event_state.gamecube_link_awl_gustafa_profile_level;
    case VAR_GAMECUBE_LINK_AWL_CODY_PROFILE_LEVEL:
        return engine->save->event_state.gamecube_link_awl_cody_profile_level;
    case VAR_GAMECUBE_LINK_AWL_KASSEY_PROFILE_LEVEL:
        return engine->save->event_state.gamecube_link_awl_kassey_profile_level;
    case VAR_GAMECUBE_LINK_AWL_PATRICK_PROFILE_LEVEL:
        return engine->save->event_state.gamecube_link_awl_patrick_profile_level;
    case VAR_GAMECUBE_LINK_AWL_MURREY_PROFILE_LEVEL:
        return engine->save->event_state.gamecube_link_awl_murrey_profile_level;
    case VAR_GAMECUBE_LINK_AWL_TIM_PROFILE_LEVEL:
        return engine->save->event_state.gamecube_link_awl_tim_profile_level;
    case VAR_GAMECUBE_LINK_AWL_LOU_OR_RUBY_PROFILE_LEVEL:
        return engine->save->event_state.gamecube_link_awl_lou_or_ruby_profile_level;
    case VAR_GAMECUBE_LINK_AWL_NAMI_PROFILE_LEVEL:
        return engine->save->event_state.gamecube_link_awl_nami_profile_level;
    case VAR_GAMECUBE_LINK_AWL_ROCK_PROFILE_LEVEL:
        return engine->save->event_state.gamecube_link_awl_rock_profile_level;
    case VAR_GAMECUBE_LINK_AWL_GRIFFIN_PROFILE_LEVEL:
        return engine->save->event_state.gamecube_link_awl_griffin_profile_level;
    case VAR_GAMECUBE_LINK_AWL_MUFFY_PROFILE_LEVEL:
        return engine->save->event_state.gamecube_link_awl_muffy_profile_level;
    case VAR_GAMECUBE_LINK_AWL_CARTER_PROFILE_LEVEL:
        return engine->save->event_state.gamecube_link_awl_carter_profile_level;
    case VAR_GAMECUBE_LINK_AWL_FLORA_PROFILE_LEVEL:
        return engine->save->event_state.gamecube_link_awl_flora_profile_level;
    case VAR_GAMECUBE_LINK_AWL_VESTA_PROFILE_LEVEL:
        return engine->save->event_state.gamecube_link_awl_vesta_profile_level;
    case VAR_GAMECUBE_LINK_AWL_MARLIN_PROFILE_LEVEL:
        return engine->save->event_state.gamecube_link_awl_marlin_profile_level;
    case VAR_GAMECUBE_LINK_AWL_CELIA_PROFILE_LEVEL:
        return engine->save->event_state.gamecube_link_awl_celia_profile_level;
    case VAR_GAMECUBE_LINK_AWL_HARDY_PROFILE_LEVEL:
        return engine->save->event_state.gamecube_link_awl_hardy_profile_level;
    case VAR_GAMECUBE_LINK_AWL_VAN_PROFILE_LEVEL:
        return engine->save->event_state.gamecube_link_awl_van_profile_level;
    case VAR_GAMECUBE_LINK_AWL_MOOKY_PROFILE_LEVEL:
        return engine->save->event_state.gamecube_link_awl_mooky_profile_level;
    case VAR_GAMECUBE_LINK_AWL_NAK_PROFILE_LEVEL:
        return engine->save->event_state.gamecube_link_awl_nak_profile_level;
    case VAR_GAMECUBE_LINK_AWL_NIC_PROFILE_LEVEL:
        return engine->save->event_state.gamecube_link_awl_nic_profile_level;
    case VAR_GAMECUBE_LINK_AWL_FLAK_PROFILE_LEVEL:
        return engine->save->event_state.gamecube_link_awl_flak_profile_level;
    case VAR_GOLDEN_LUMBER_WAS_ON_FARM_AT_DAY_START:
        return engine->save->event_state.golden_lumber_was_on_farm_at_day_start;
    case VAR_HARVEST_GODDESS_OFFERING_MADE_TODAY:
        return engine->save->event_state.harvest_goddess_offering_made_today;
    case VAR_HARVEST_GODDESS_OFFERING_REWARD_CYCLE:
        return engine->save->event_state.harvest_goddess_offering_reward_cycle;
    case VAR_KAPPA_CUCUMBER_OFFERING_MADE_TODAY:
        return engine->save->event_state.kappa_cucumber_offering_made_today;
    case VAR_KAPPA_CUCUMBER_OFFERING_REWARD_CYCLE:
        return engine->save->event_state.kappa_cucumber_offering_reward_cycle;
    case VAR_CHURCH_CONFESSION_USED_TODAY:
        return engine->save->event_state.church_confession_used_today;
    case VAR_ENTERED_FARMHOUSE_TODAY:
        return engine->save->event_state.entered_farmhouse_today;
    case VAR_KAPPA_MARRIAGE_BLESSING_RECEIVED:
        return engine->save->event_state.kappa_marriage_blessing_received;
    case VAR_SHARED_CALLED_SCRIPT_ARGUMENT:
        return engine->save->event_state.shared_called_script_argument;
    case VAR_RICK_KAREN_RIVAL_WEDDING_PENDING:
        return engine->save->event_state.rick_karen_rival_wedding_pending;
    case VAR_POPURI_KAI_RIVAL_WEDDING_PENDING:
        return engine->save->event_state.popuri_kai_rival_wedding_pending;
    case VAR_MARY_GRAY_RIVAL_WEDDING_PENDING:
        return engine->save->event_state.mary_gray_rival_wedding_pending;
    case VAR_ELLI_DOCTOR_RIVAL_WEDDING_PENDING:
        return engine->save->event_state.elli_doctor_rival_wedding_pending;
    case VAR_ANN_CLIFF_RIVAL_WEDDING_PENDING:
        return engine->save->event_state.ann_cliff_rival_wedding_pending;
    case VAR_WEDDING_ANNIVERSARIES_ELAPSED:
        return engine->save->event_state.wedding_anniversaries_elapsed;
    case VAR_HORSE_RACE_POWER_BERRY_OBTAINED:
        return engine->save->event_state.horse_race_power_berry_obtained;
    case VAR_FRISBEE_TOURNAMENT_POWER_BERRY_OBTAINED:
        return engine->save->event_state.frisbee_tournament_power_berry_obtained;
    case VAR_FRISBEE_TOURNAMENT_WINS:
        return engine->save->event_state.frisbee_tournament_wins;
    case VAR_HORSE_RACE_WINS:
        return engine->save->event_state.horse_race_wins;
    case VAR_CHICKEN_FESTIVAL_WINS:
        return engine->save->event_state.chicken_festival_wins;
    case VAR_COW_FESTIVAL_WINS:
        return engine->save->event_state.cow_festival_wins;
    case VAR_SHEEP_FESTIVAL_WINS:
        return engine->save->event_state.sheep_festival_wins;
    case VAR_COOKING_FESTIVAL_WINS:
        return engine->save->event_state.cooking_festival_wins;
    case VAR_SHOP_PURCHASE_CYCLE_COUNT:
        return engine->save->event_state.shop_purchase_cycle_count;
    case VAR_QUEEN_OF_THE_NIGHT_OFFERINGS_TOWARD_PRESSED_FLOWER:
        return engine->save->event_state.queen_of_the_night_offerings_toward_pressed_flower;
    case VAR_HARVEST_GODDESS_ROCK_PAPER_SCISSORS_100_WIN_ACHIEVEMENT_RECORDED:
        return engine->save->event_state.harvest_goddess_rock_paper_scissors_100_win_achievement_recorded;
    case VAR_HARVEST_GODDESS_NUMBER_GUESSING_100_WIN_ACHIEVEMENT_RECORDED:
        return engine->save->event_state.harvest_goddess_number_guessing_100_win_achievement_recorded;
    case VAR_GOURMET_LUNCH_VISIT_OCCURRED_THIS_MONTH:
        return engine->save->event_state.gourmet_lunch_visit_occurred_this_month;
    case VAR_GOURMET_DINNER_VISIT_OCCURRED_THIS_MONTH:
        return engine->save->event_state.gourmet_dinner_visit_occurred_this_month;
    case VAR_WON_PURPLE_HEART_APPLE_MIXUP_EVENT_COMPLETED:
        return engine->save->event_state.won_purple_heart_apple_mixup_event_completed;
    case VAR_WON_APPLE_SHUFFLE_GAME_INTRODUCED:
        return engine->save->event_state.won_apple_shuffle_game_introduced;
    case VAR_FARM_DEGREE_100_POINT_EVENT_RECORDED:
        return engine->save->event_state.farm_degree_100_point_event_recorded;
    case VAR_WON_ITEM_SELLING_SERVICE_UNLOCKED:
        return engine->save->event_state.won_item_selling_service_unlocked;
    case VAR_HUNDRED_QUESTION_QUIZ_SCORE_REWARD_RECEIVED:
        return engine->save->event_state.hundred_question_quiz_score_reward_received;
    case VAR_ALL_SEVEN_RINGS_OBTAINED:
        return engine->save->event_state.all_seven_rings_obtained;
    case VAR_TV_FAIRY_AND_ME_HIS_STORY_COMPLETED:
        return engine->save->event_state.tv_fairy_and_me_his_story_completed;
    case VAR_TV_CARD_COLLECTOR_CHISATO_COMPLETED:
        return engine->save->event_state.tv_card_collector_chisato_completed;
    case VAR_TV_MY_DEAR_PRINCESS_COMPLETED:
        return engine->save->event_state.tv_my_dear_princess_completed;
    case VAR_TV_AARON_CHANGES_COMPLETED:
        return engine->save->event_state.tv_aaron_changes_completed;
    case VAR_TV_MECHABOT_ULTROR_COMPLETED:
        return engine->save->event_state.tv_mechabot_ultror_completed;
    case VAR_TV_MECHABOT_ULTROR_ZERO_COMPLETED:
        return engine->save->event_state.tv_mechabot_ultror_zero_completed;
    case VAR_TV_ST_EMERALD_ACADEMY_COMPLETED:
        return engine->save->event_state.tv_st_emerald_academy_completed;
    case VAR_TV_STAR_LILY_BANDIT_GIRL_COMPLETED:
        return engine->save->event_state.tv_star_lily_bandit_girl_completed;
    case VAR_TV_FAIRY_AND_ME_HER_STORY_COMPLETED:
        return engine->save->event_state.tv_fairy_and_me_her_story_completed;
    case VAR_GIRLS_SLEEP_OVER_EVENT_COMPLETED:
        return engine->save->event_state.girls_sleep_over_event_completed;
    case VAR_EVENT_UNKNOWN_AFTER_GIRLS_SLEEP_OVER:
        return engine->save->event_state.event_unknown_after_girls_sleep_over;
    case VAR_POPURI_COOKING_REQUEST_STATE:
        return engine->save->event_state.popuri_cooking_request_state;
    case VAR_ANN_COOKING_REQUEST_STATE:
        return engine->save->event_state.ann_cooking_request_state;
    case VAR_ELLI_COOKING_REQUEST_STATE:
        return engine->save->event_state.elli_cooking_request_state;
    case VAR_KAREN_COOKING_REQUEST_STATE:
        return engine->save->event_state.karen_cooking_request_state;
    case VAR_MARY_COOKING_REQUEST_STATE:
        return engine->save->event_state.mary_cooking_request_state;
    case VAR_FISH_POND_LARGE_FISH_COUNT:
        return engine->save->event_state.fish_pond_large_fish_count;
    case VAR_FISH_POND_MEDIUM_FISH_COUNT:
        return engine->save->event_state.fish_pond_medium_fish_count;
    case VAR_FISH_POND_SMALL_FISH_COUNT:
        return engine->save->event_state.fish_pond_small_fish_count;
    case VAR_ANNIVERSARY_RING_OBTAINED:
        return engine->save->event_state.rings.anniversary;
    case VAR_TEN_MILLION_STEPS_RING_OBTAINED:
        return engine->save->event_state.rings.ten_million_steps;
    case VAR_BIRTHDAY_RING_OBTAINED:
        return engine->save->event_state.rings.birthday;
    case VAR_WEDDING_RING_OBTAINED:
        return engine->save->event_state.rings.wedding;
    case VAR_MAILBOX_RING_OBTAINED:
        return engine->save->event_state.rings.mailbox;
    case VAR_STARRY_NIGHT_RING_OBTAINED:
        return engine->save->event_state.rings.starry_night;
    case VAR_WINTER_THANKSGIVING_RING_OBTAINED:
        return engine->save->event_state.rings.winter_thanksgiving;
    }
    return 0;
}

void ScriptEngine::VarSet(u32 variable_id, int value)
{
    int const previous = VarGet(variable_id);
    switch (variable_id) {
    case VAR_BEEHIVE_HONEY_AVAILABLE:
        if (value == 0 && save->farm.HasBeehiveHoney())
            save->farm.ClearBeehiveHoney();
        break;
    case VAR_FARM_STORED_LUMBER: {
        i32 const delta = static_cast<u32>(value) - save->farm.GetStoredLumberCount();
        if (delta >= 0)
            save->farm.AddStoredLumber(delta);
        else
            save->farm.SubtractStoredLumber(0u - static_cast<u32>(delta));
        break;
    }
    case VAR_BARN_STORED_FODDER: {
        i32 const delta = static_cast<u32>(value) - save->farm.barn.GetStoredBushelCount();
        if (delta >= 0)
            save->farm.barn.AddStoredBushels(delta);
        else
            save->farm.barn.SubtractStoredBushels(0u - static_cast<u32>(delta));
        break;
    }
    case VAR_COOP_STORED_CHICKEN_FEED: {
        i32 const delta = static_cast<u32>(value) - save->farm.coop.GetStoredBushelCount();
        if (delta >= 0)
            save->farm.coop.AddStoredBushels(delta);
        else
            save->farm.coop.SubtractStoredBushels(0u - static_cast<u32>(delta));
        break;
    }
    case VAR_NPC_ROSTER_TAIL_BYTE:
        save->npcs.npc_roster_tail_byte = value != 0;
        break;
    case VAR_CHILD_CAN_WALK: {
        Child * child = save->npcs.GetChild();
        if (child != nullptr && value != CHILD_WALKING_NOT_YET && !child->CanWalk())
            child->SetCanWalk();
        break;
    }
    case VAR_FARMHOUSE_HAS_VASE:
        if (!save->farm.farm_house.HasVase() && value != 0)
            save->farm.farm_house.AddVase();
        break;
    case VAR_FRISBEE_TOURNAMENT_PLAYER_DOG_ENTRY_SELECTED:
        save->event_state.frisbee_tournament_player_dog_entry_selected = value;
        if (value != 0) {
            if (scene != nullptr)
                scene->SetContestAnimal(ANIMAL_KIND_DOG, ANIMAL_SLOT_1);
        } else {
            if (scene != nullptr)
                scene->ClearContestAnimal(ANIMAL_KIND_DOG);
        }
        break;
    case VAR_SPRING_HORSE_RACE_PLAYER_ENTRY_SELECTED:
        save->event_state.spring_horse_race_player_entry_selected = value;
        if (value != 0) {
            if (scene != nullptr)
                scene->SetContestAnimal(ANIMAL_KIND_HORSE, ANIMAL_SLOT_1);
        } else {
            if (scene != nullptr)
                scene->ClearContestAnimal(ANIMAL_KIND_HORSE);
        }
        break;
    case VAR_FALL_HORSE_RACE_PLAYER_ENTRY_SELECTED:
        save->event_state.fall_horse_race_player_entry_selected = value;
        if (value != 0) {
            if (scene != nullptr)
                scene->SetContestAnimal(ANIMAL_KIND_HORSE, ANIMAL_SLOT_1);
        } else {
            if (scene != nullptr)
                scene->ClearContestAnimal(ANIMAL_KIND_HORSE);
        }
        break;
    case VAR_FARMHOUSE_HAS_STOCKING:
        save->farm.farm_house.AddStocking();
        if (scene != nullptr)
            scene->RefreshFarmhouseStocking();
        break;
    case VAR_FARMHOUSE_STOCKING_ARTICLE_ID:
        save->farm.farm_house.SetStockingArticleId(value);
        if (scene != nullptr)
            scene->RefreshFarmhouseStocking();
        break;
    case VAR_ZACK_EMPTY_SHIPPING_BIN_ADVICE_CYCLE:
        save->npcs.SetZackEmptyShippingBinAdviceCycle(value);
        break;
    case VAR_SPRING_HORSE_RACE_RESULT:
        save->event_state.spring_horse_race_result = value;
        if (value != 0 && scene != nullptr) {
            i32 index = scene->GetContestAnimalIndex(ANIMAL_KIND_HORSE);
            Animal * animal = GetScriptAnimal(this, ANIMAL_KIND_HORSE, index);
            if (animal != nullptr)
                animal->SetFestivalWinner();
        }
        break;
    case VAR_FRISBEE_TOURNAMENT_RESULT:
        save->event_state.frisbee_tournament_result = value;
        if (value != 0 && scene != nullptr) {
            i32 index = scene->GetContestAnimalIndex(ANIMAL_KIND_DOG);
            Animal * animal = GetScriptAnimal(this, ANIMAL_KIND_DOG, index);
            if (animal != nullptr)
                animal->SetFestivalWinner();
        }
        break;
    case VAR_CHICKEN_FESTIVAL_RESULT:
        save->event_state.chicken_festival_result = value;
        if (value != 0 && scene != nullptr) {
            i32 index = scene->GetContestAnimalIndex(ANIMAL_KIND_CHICKEN);
            Animal * animal = GetScriptAnimal(this, ANIMAL_KIND_CHICKEN, index);
            if (animal != nullptr)
                animal->SetFestivalWinner();
        }
        break;
    case VAR_COW_FESTIVAL_RESULT:
        save->event_state.cow_festival_result = value;
        if (value != 0 && scene != nullptr) {
            i32 index = scene->GetContestAnimalIndex(ANIMAL_KIND_COW);
            Animal * animal = GetScriptAnimal(this, ANIMAL_KIND_COW, index);
            if (animal != nullptr)
                animal->SetFestivalWinner();
        }
        break;
    case VAR_FALL_HORSE_RACE_RESULT:
        save->event_state.fall_horse_race_result = value;
        if (value != 0 && scene != nullptr) {
            i32 index = scene->GetContestAnimalIndex(ANIMAL_KIND_HORSE);
            Animal * animal = GetScriptAnimal(this, ANIMAL_KIND_HORSE, index);
            if (animal != nullptr)
                animal->SetFestivalWinner();
        }
        break;
    case VAR_SHEEP_FESTIVAL_RESULT:
        save->event_state.sheep_festival_result = value;
        if (value != 0 && scene != nullptr) {
            i32 index = scene->GetContestAnimalIndex(ANIMAL_KIND_SHEEP);
            Animal * animal = GetScriptAnimal(this, ANIMAL_KIND_SHEEP, index);
            if (animal != nullptr)
                animal->SetFestivalWinner();
        }
        break;
    case VAR_ALL_RECIPES_LEARNED:
        save->cooking_recipes.MarkAllRecipesLearned();
        break;
    case VAR_BALANCE_REACHED_ONE_BILLION_G: {
        MoneyAccount & account = save->money_account;
        account.balance_reached_one_billion_g = 1;
        break;
    }
    case VAR_RICK_BLACK_HEART_EVENT_STATE:
        UpdateScriptRomanceEvent(this, VAR_RICK_BLACK_HEART_EVENT_STATE,
            ENTITY_RICK, value, PLAYER_ROMANCE_BLACK_HEART, false);
        break;
    case VAR_RICK_PURPLE_HEART_EVENT_STATE:
        UpdateScriptRomanceEvent(this, VAR_RICK_PURPLE_HEART_EVENT_STATE,
            ENTITY_RICK, value, PLAYER_ROMANCE_PURPLE_HEART, false);
        break;
    case VAR_RICK_BLUE_HEART_EVENT_STATE:
        UpdateScriptRomanceEvent(this, VAR_RICK_BLUE_HEART_EVENT_STATE,
            ENTITY_RICK, value, PLAYER_ROMANCE_BLUE_HEART, false);
        break;
    case VAR_RICK_YELLOW_HEART_EVENT_STATE:
        UpdateScriptRomanceEvent(this, VAR_RICK_YELLOW_HEART_EVENT_STATE,
            ENTITY_RICK, value, PLAYER_ROMANCE_YELLOW_HEART, false);
        break;
    case VAR_RICK_PROPOSAL_EVENT_STATE:
        UpdateScriptRomanceEvent(this, VAR_RICK_PROPOSAL_EVENT_STATE,
            ENTITY_RICK, value, PLAYER_ROMANCE_PROPOSAL, false);
        break;
    case VAR_RICK_MARRIAGE_STATE:
        UpdateScriptRomanceEvent(this, VAR_RICK_MARRIAGE_STATE,
            ENTITY_RICK, value, PLAYER_ROMANCE_MARRIED, false);
        break;
    case VAR_KAI_BLACK_HEART_EVENT_STATE:
        UpdateScriptRomanceEvent(this, VAR_KAI_BLACK_HEART_EVENT_STATE,
            ENTITY_KAI, value, PLAYER_ROMANCE_BLACK_HEART, false);
        break;
    case VAR_KAI_PURPLE_HEART_EVENT_STATE:
        UpdateScriptRomanceEvent(this, VAR_KAI_PURPLE_HEART_EVENT_STATE,
            ENTITY_KAI, value, PLAYER_ROMANCE_PURPLE_HEART, false);
        break;
    case VAR_KAI_BLUE_HEART_EVENT_STATE:
        UpdateScriptRomanceEvent(this, VAR_KAI_BLUE_HEART_EVENT_STATE,
            ENTITY_KAI, value, PLAYER_ROMANCE_BLUE_HEART, false);
        break;
    case VAR_KAI_YELLOW_HEART_EVENT_STATE:
        UpdateScriptRomanceEvent(this, VAR_KAI_YELLOW_HEART_EVENT_STATE,
            ENTITY_KAI, value, PLAYER_ROMANCE_YELLOW_HEART, false);
        break;
    case VAR_KAI_PROPOSAL_EVENT_STATE:
        UpdateScriptRomanceEvent(this, VAR_KAI_PROPOSAL_EVENT_STATE,
            ENTITY_KAI, value, PLAYER_ROMANCE_PROPOSAL, false);
        break;
    case VAR_KAI_MARRIAGE_STATE:
        UpdateScriptRomanceEvent(this, VAR_KAI_MARRIAGE_STATE,
            ENTITY_KAI, value, PLAYER_ROMANCE_MARRIED, false);
        break;
    case VAR_CLIFF_BLACK_HEART_EVENT_STATE:
        UpdateScriptRomanceEvent(this, VAR_CLIFF_BLACK_HEART_EVENT_STATE,
            ENTITY_CLIFF, value, PLAYER_ROMANCE_BLACK_HEART, false);
        break;
    case VAR_CLIFF_PURPLE_HEART_EVENT_STATE:
        UpdateScriptRomanceEvent(this, VAR_CLIFF_PURPLE_HEART_EVENT_STATE,
            ENTITY_CLIFF, value, PLAYER_ROMANCE_PURPLE_HEART, false);
        break;
    case VAR_CLIFF_BLUE_HEART_EVENT_STATE:
        UpdateScriptRomanceEvent(this, VAR_CLIFF_BLUE_HEART_EVENT_STATE,
            ENTITY_CLIFF, value, PLAYER_ROMANCE_BLUE_HEART, false);
        break;
    case VAR_CLIFF_YELLOW_HEART_EVENT_STATE:
        UpdateScriptRomanceEvent(this, VAR_CLIFF_YELLOW_HEART_EVENT_STATE,
            ENTITY_CLIFF, value, PLAYER_ROMANCE_YELLOW_HEART, false);
        break;
    case VAR_CLIFF_PROPOSAL_EVENT_STATE:
        UpdateScriptRomanceEvent(this, VAR_CLIFF_PROPOSAL_EVENT_STATE,
            ENTITY_CLIFF, value, PLAYER_ROMANCE_PROPOSAL, false);
        break;
    case VAR_CLIFF_MARRIAGE_STATE:
        UpdateScriptRomanceEvent(this, VAR_CLIFF_MARRIAGE_STATE,
            ENTITY_CLIFF, value, PLAYER_ROMANCE_MARRIED, false);
        break;
    case VAR_GRAY_BLACK_HEART_EVENT_STATE:
        UpdateScriptRomanceEvent(this, VAR_GRAY_BLACK_HEART_EVENT_STATE,
            ENTITY_GRAY, value, PLAYER_ROMANCE_BLACK_HEART, false);
        break;
    case VAR_GRAY_PURPLE_HEART_EVENT_STATE:
        UpdateScriptRomanceEvent(this, VAR_GRAY_PURPLE_HEART_EVENT_STATE,
            ENTITY_GRAY, value, PLAYER_ROMANCE_PURPLE_HEART, false);
        break;
    case VAR_GRAY_BLUE_HEART_EVENT_STATE:
        UpdateScriptRomanceEvent(this, VAR_GRAY_BLUE_HEART_EVENT_STATE,
            ENTITY_GRAY, value, PLAYER_ROMANCE_BLUE_HEART, false);
        break;
    case VAR_GRAY_YELLOW_HEART_EVENT_STATE:
        UpdateScriptRomanceEvent(this, VAR_GRAY_YELLOW_HEART_EVENT_STATE,
            ENTITY_GRAY, value, PLAYER_ROMANCE_YELLOW_HEART, false);
        break;
    case VAR_GRAY_PROPOSAL_EVENT_STATE:
        UpdateScriptRomanceEvent(this, VAR_GRAY_PROPOSAL_EVENT_STATE,
            ENTITY_GRAY, value, PLAYER_ROMANCE_PROPOSAL, false);
        break;
    case VAR_GRAY_MARRIAGE_STATE:
        UpdateScriptRomanceEvent(this, VAR_GRAY_MARRIAGE_STATE,
            ENTITY_GRAY, value, PLAYER_ROMANCE_MARRIED, false);
        break;
    case VAR_DOCTOR_BLACK_HEART_EVENT_STATE:
        UpdateScriptRomanceEvent(this, VAR_DOCTOR_BLACK_HEART_EVENT_STATE,
            ENTITY_DOCTOR, value, PLAYER_ROMANCE_BLACK_HEART, false);
        break;
    case VAR_DOCTOR_PURPLE_HEART_EVENT_STATE:
        UpdateScriptRomanceEvent(this, VAR_DOCTOR_PURPLE_HEART_EVENT_STATE,
            ENTITY_DOCTOR, value, PLAYER_ROMANCE_PURPLE_HEART, false);
        break;
    case VAR_DOCTOR_BLUE_HEART_EVENT_STATE:
        UpdateScriptRomanceEvent(this, VAR_DOCTOR_BLUE_HEART_EVENT_STATE,
            ENTITY_DOCTOR, value, PLAYER_ROMANCE_BLUE_HEART, false);
        break;
    case VAR_DOCTOR_YELLOW_HEART_EVENT_STATE:
        UpdateScriptRomanceEvent(this, VAR_DOCTOR_YELLOW_HEART_EVENT_STATE,
            ENTITY_DOCTOR, value, PLAYER_ROMANCE_YELLOW_HEART, false);
        break;
    case VAR_DOCTOR_PROPOSAL_EVENT_STATE:
        UpdateScriptRomanceEvent(this, VAR_DOCTOR_PROPOSAL_EVENT_STATE,
            ENTITY_DOCTOR, value, PLAYER_ROMANCE_PROPOSAL, false);
        break;
    case VAR_DOCTOR_MARRIAGE_STATE:
        UpdateScriptRomanceEvent(this, VAR_DOCTOR_MARRIAGE_STATE,
            ENTITY_DOCTOR, value, PLAYER_ROMANCE_MARRIED, false);
        break;
    case VAR_KAPPA_PROPOSAL_EVENT_STATE:
        UpdateScriptRomanceEvent(this, VAR_KAPPA_PROPOSAL_EVENT_STATE,
            ENTITY_KAPPA, value, PLAYER_ROMANCE_PROPOSAL, false);
        break;
    case VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE:
        UpdateScriptRomanceEvent(this, VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE,
            ENTITY_KAPPA, value, PLAYER_ROMANCE_MARRIED, false);
        break;
    case VAR_WON_PROPOSAL_EVENT_STATE:
        UpdateScriptRomanceEvent(this, VAR_WON_PROPOSAL_EVENT_STATE,
            ENTITY_WON, value, PLAYER_ROMANCE_PROPOSAL, false);
        break;
    case VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE:
        UpdateScriptRomanceEvent(this, VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE,
            ENTITY_WON, value, PLAYER_ROMANCE_MARRIED, false);
        break;
    case VAR_GOURMET_PROPOSAL_EVENT_STATE:
        UpdateScriptRomanceEvent(this, VAR_GOURMET_PROPOSAL_EVENT_STATE,
            ENTITY_GOURMET, value, PLAYER_ROMANCE_PROPOSAL, false);
        break;
    case VAR_GOURMET_WEDDING_AND_NICKNAME_EVENT_STATE:
        UpdateScriptRomanceEvent(this, VAR_GOURMET_WEDDING_AND_NICKNAME_EVENT_STATE,
            ENTITY_GOURMET, value, PLAYER_ROMANCE_MARRIED, false);
        break;
    case VAR_RICK_KAREN_RIVAL_EVENT_1_STATE:
        UpdateScriptRomanceEvent(this, VAR_RICK_KAREN_RIVAL_EVENT_1_STATE,
            ENTITY_RICK, value, RIVAL_ROMANCE_EVENT_1, true);
        break;
    case VAR_RICK_KAREN_RIVAL_EVENT_2_STATE:
        UpdateScriptRomanceEvent(this, VAR_RICK_KAREN_RIVAL_EVENT_2_STATE,
            ENTITY_RICK, value, RIVAL_ROMANCE_EVENT_2, true);
        break;
    case VAR_RICK_KAREN_RIVAL_EVENT_3_STATE:
        UpdateScriptRomanceEvent(this, VAR_RICK_KAREN_RIVAL_EVENT_3_STATE,
            ENTITY_RICK, value, RIVAL_ROMANCE_EVENT_3, true);
        break;
    case VAR_RICK_KAREN_RIVAL_EVENT_4_STATE:
        UpdateScriptRomanceEvent(this, VAR_RICK_KAREN_RIVAL_EVENT_4_STATE,
            ENTITY_RICK, value, RIVAL_ROMANCE_EVENT_4, true);
        break;
    case VAR_RICK_KAREN_WEDDING_EVENT_STATE:
        UpdateScriptRomanceEvent(this, VAR_RICK_KAREN_WEDDING_EVENT_STATE,
            ENTITY_RICK, value, RIVAL_ROMANCE_MARRIED, true);
        break;
    case VAR_RICK_KAREN_WEDDING_POPURI_INTRO_EVENT_STATE:
        UpdateScriptRomanceEvent(this, VAR_RICK_KAREN_WEDDING_POPURI_INTRO_EVENT_STATE,
            ENTITY_RICK, value, RIVAL_ROMANCE_MARRIED, true);
        break;
    case VAR_RICK_KAREN_RIVAL_MARRIAGE_STATE:
        UpdateScriptRomanceEvent(this, VAR_RICK_KAREN_RIVAL_MARRIAGE_STATE,
            ENTITY_RICK, value, RIVAL_ROMANCE_MARRIED, true);
        break;
    case VAR_POPURI_KAI_RIVAL_EVENT_1_STATE:
        UpdateScriptRomanceEvent(this, VAR_POPURI_KAI_RIVAL_EVENT_1_STATE,
            ENTITY_KAI, value, RIVAL_ROMANCE_EVENT_1, true);
        break;
    case VAR_POPURI_KAI_RIVAL_EVENT_2_STATE:
        UpdateScriptRomanceEvent(this, VAR_POPURI_KAI_RIVAL_EVENT_2_STATE,
            ENTITY_KAI, value, RIVAL_ROMANCE_EVENT_2, true);
        break;
    case VAR_POPURI_KAI_RIVAL_EVENT_3_STATE:
        UpdateScriptRomanceEvent(this, VAR_POPURI_KAI_RIVAL_EVENT_3_STATE,
            ENTITY_KAI, value, RIVAL_ROMANCE_EVENT_3, true);
        break;
    case VAR_POPURI_KAI_RIVAL_EVENT_4_STATE:
        UpdateScriptRomanceEvent(this, VAR_POPURI_KAI_RIVAL_EVENT_4_STATE,
            ENTITY_KAI, value, RIVAL_ROMANCE_EVENT_4, true);
        break;
    case VAR_POPURI_KAI_WEDDING_EVENT_STATE:
        UpdateScriptRomanceEvent(this, VAR_POPURI_KAI_WEDDING_EVENT_STATE,
            ENTITY_KAI, value, RIVAL_ROMANCE_MARRIED, true);
        break;
    case VAR_POPURI_KAI_RIVAL_MARRIAGE_STATE:
        UpdateScriptRomanceEvent(this, VAR_POPURI_KAI_RIVAL_MARRIAGE_STATE,
            ENTITY_KAI, value, RIVAL_ROMANCE_MARRIED, true);
        break;
    case VAR_ANN_CLIFF_RIVAL_EVENT_1_STATE:
        UpdateScriptRomanceEvent(this, VAR_ANN_CLIFF_RIVAL_EVENT_1_STATE,
            ENTITY_CLIFF, value, RIVAL_ROMANCE_EVENT_1, true);
        break;
    case VAR_ANN_CLIFF_RIVAL_EVENT_2_STATE:
        UpdateScriptRomanceEvent(this, VAR_ANN_CLIFF_RIVAL_EVENT_2_STATE,
            ENTITY_CLIFF, value, RIVAL_ROMANCE_EVENT_2, true);
        break;
    case VAR_ANN_CLIFF_RIVAL_EVENT_3_STATE:
        UpdateScriptRomanceEvent(this, VAR_ANN_CLIFF_RIVAL_EVENT_3_STATE,
            ENTITY_CLIFF, value, RIVAL_ROMANCE_EVENT_3, true);
        break;
    case VAR_ANN_CLIFF_RIVAL_EVENT_4_STATE:
        UpdateScriptRomanceEvent(this, VAR_ANN_CLIFF_RIVAL_EVENT_4_STATE,
            ENTITY_CLIFF, value, RIVAL_ROMANCE_EVENT_4, true);
        break;
    case VAR_ANN_CLIFF_WEDDING_EVENT_STATE:
        UpdateScriptRomanceEvent(this, VAR_ANN_CLIFF_WEDDING_EVENT_STATE,
            ENTITY_CLIFF, value, RIVAL_ROMANCE_MARRIED, true);
        break;
    case VAR_ANN_CLIFF_RIVAL_MARRIAGE_STATE:
        UpdateScriptRomanceEvent(this, VAR_ANN_CLIFF_RIVAL_MARRIAGE_STATE,
            ENTITY_CLIFF, value, RIVAL_ROMANCE_MARRIED, true);
        break;
    case VAR_MARY_GRAY_RIVAL_EVENT_1_STATE:
        UpdateScriptRomanceEvent(this, VAR_MARY_GRAY_RIVAL_EVENT_1_STATE,
            ENTITY_GRAY, value, RIVAL_ROMANCE_EVENT_1, true);
        break;
    case VAR_MARY_GRAY_RIVAL_EVENT_2_STATE:
        UpdateScriptRomanceEvent(this, VAR_MARY_GRAY_RIVAL_EVENT_2_STATE,
            ENTITY_GRAY, value, RIVAL_ROMANCE_EVENT_2, true);
        break;
    case VAR_MARY_GRAY_RIVAL_EVENT_3_STATE:
        UpdateScriptRomanceEvent(this, VAR_MARY_GRAY_RIVAL_EVENT_3_STATE,
            ENTITY_GRAY, value, RIVAL_ROMANCE_EVENT_3, true);
        break;
    case VAR_MARY_GRAY_RIVAL_EVENT_4_STATE:
        UpdateScriptRomanceEvent(this, VAR_MARY_GRAY_RIVAL_EVENT_4_STATE,
            ENTITY_GRAY, value, RIVAL_ROMANCE_EVENT_4, true);
        break;
    case VAR_MARY_GRAY_WEDDING_EVENT_STATE:
        UpdateScriptRomanceEvent(this, VAR_MARY_GRAY_WEDDING_EVENT_STATE,
            ENTITY_GRAY, value, RIVAL_ROMANCE_MARRIED, true);
        break;
    case VAR_MARY_GRAY_RIVAL_MARRIAGE_STATE:
        UpdateScriptRomanceEvent(this, VAR_MARY_GRAY_RIVAL_MARRIAGE_STATE,
            ENTITY_GRAY, value, RIVAL_ROMANCE_MARRIED, true);
        break;
    case VAR_ELLI_DOCTOR_RIVAL_EVENT_1_STATE:
        UpdateScriptRomanceEvent(this, VAR_ELLI_DOCTOR_RIVAL_EVENT_1_STATE,
            ENTITY_DOCTOR, value, RIVAL_ROMANCE_EVENT_1, true);
        break;
    case VAR_ELLI_DOCTOR_RIVAL_EVENT_2_STATE:
        UpdateScriptRomanceEvent(this, VAR_ELLI_DOCTOR_RIVAL_EVENT_2_STATE,
            ENTITY_DOCTOR, value, RIVAL_ROMANCE_EVENT_2, true);
        break;
    case VAR_ELLI_DOCTOR_RIVAL_EVENT_3_STATE:
        UpdateScriptRomanceEvent(this, VAR_ELLI_DOCTOR_RIVAL_EVENT_3_STATE,
            ENTITY_DOCTOR, value, RIVAL_ROMANCE_EVENT_3, true);
        break;
    case VAR_ELLI_DOCTOR_RIVAL_EVENT_4_STATE:
        UpdateScriptRomanceEvent(this, VAR_ELLI_DOCTOR_RIVAL_EVENT_4_STATE,
            ENTITY_DOCTOR, value, RIVAL_ROMANCE_EVENT_4, true);
        break;
    case VAR_ELLI_DOCTOR_WEDDING_EVENT_STATE:
        UpdateScriptRomanceEvent(this, VAR_ELLI_DOCTOR_WEDDING_EVENT_STATE,
            ENTITY_DOCTOR, value, RIVAL_ROMANCE_MARRIED, true);
        break;
    case VAR_ELLI_DOCTOR_RIVAL_MARRIAGE_STATE:
        UpdateScriptRomanceEvent(this, VAR_ELLI_DOCTOR_RIVAL_MARRIAGE_STATE,
            ENTITY_DOCTOR, value, RIVAL_ROMANCE_MARRIED, true);
        break;
    case VAR_RICK_NICKNAME_EVENT_STATE:
        save->event_state.rick_nickname_event_state = value;
        break;
    case VAR_KAI_NICKNAME_EVENT_STATE:
        save->event_state.kai_nickname_event_state = value;
        break;
    case VAR_CLIFF_NICKNAME_EVENT_STATE:
        save->event_state.cliff_nickname_event_state = value;
        break;
    case VAR_GRAY_NICKNAME_EVENT_STATE:
        save->event_state.gray_nickname_event_state = value;
        break;
    case VAR_DOCTOR_NICKNAME_EVENT_STATE:
        save->event_state.doctor_nickname_event_state = value;
        break;
    case VAR_RICK_BLACK_HEART_RESPONSE:
        save->event_state.rick_black_heart_response = value;
        break;
    case VAR_RICK_PURPLE_HEART_RESPONSE:
        save->event_state.rick_purple_heart_response = value;
        break;
    case VAR_RICK_BLUE_HEART_RESPONSE:
        save->event_state.rick_blue_heart_response = value;
        break;
    case VAR_KAI_PURPLE_HEART_RESPONSE:
        save->event_state.kai_purple_heart_response = value;
        break;
    case VAR_STU_AND_MAY_SCHEDULES_DISABLED:
        save->event_state.stu_and_may_schedules_disabled = value;
        break;
    case VAR_KAI_YELLOW_HEART_RESPONSE:
        save->event_state.kai_yellow_heart_response = value;
        break;
    case VAR_CLIFF_UNKNOWN_AFTER_PURPLE_HEART:
        save->event_state.cliff_unknown_after_purple_heart = value;
        break;
    case VAR_CLIFF_UNKNOWN_AFTER_BLUE_HEART:
        save->event_state.cliff_unknown_after_blue_heart = value;
        break;
    case VAR_CLIFF_YELLOW_HEART_DOUG_FOLLOWUP_STATE:
        save->event_state.cliff_yellow_heart_doug_followup_state = value;
        break;
    case VAR_GRAY_PURPLE_HEART_RESPONSE:
        save->event_state.gray_purple_heart_response = value;
        break;
    case VAR_GRAY_YELLOW_HEART_RESPONSE:
        save->event_state.gray_yellow_heart_response = value;
        break;
    case VAR_DOCTOR_BLACK_HEART_RESPONSE:
        save->event_state.doctor_black_heart_response = value;
        break;
    case VAR_DOCTOR_UNKNOWN_AFTER_BLUE_HEART:
        save->event_state.doctor_unknown_after_blue_heart = value;
        break;
    case VAR_DOCTOR_YELLOW_HEART_RESPONSE:
        save->event_state.doctor_yellow_heart_response = value;
        break;
    case VAR_RICK_KAREN_WEDDING_ATTENDANCE_DEFERRED:
        save->event_state.rick_karen_wedding_attendance_deferred = value;
        break;
    case VAR_POPURI_KAI_WEDDING_ATTENDANCE_DEFERRED:
        save->event_state.popuri_kai_wedding_attendance_deferred = value;
        break;
    case VAR_ANN_CLIFF_WEDDING_ATTENDANCE_DEFERRED:
        save->event_state.ann_cliff_wedding_attendance_deferred = value;
        break;
    case VAR_MARY_GRAY_WEDDING_ATTENDANCE_DEFERRED:
        save->event_state.mary_gray_wedding_attendance_deferred = value;
        break;
    case VAR_ELLI_DOCTOR_WEDDING_ATTENDANCE_DEFERRED:
        save->event_state.elli_doctor_wedding_attendance_deferred = value;
        break;
    case VAR_RICK_KAREN_WEDDING_MISSED:
        save->event_state.rick_karen_wedding_missed = value;
        break;
    case VAR_POPURI_KAI_WEDDING_MISSED:
        save->event_state.popuri_kai_wedding_missed = value;
        break;
    case VAR_ANN_CLIFF_WEDDING_MISSED:
        save->event_state.ann_cliff_wedding_missed = value;
        break;
    case VAR_MARY_GRAY_WEDDING_MISSED:
        save->event_state.mary_gray_wedding_missed = value;
        break;
    case VAR_ELLI_DOCTOR_WEDDING_MISSED:
        save->event_state.elli_doctor_wedding_missed = value;
        break;
    case VAR_TV_SHOPPING_REFRIGERATOR_DELIVERY_STATE:
        save->event_state.tv_shopping_refrigerator_delivery_state = value;
        break;
    case VAR_TV_SHOPPING_SHELF_DELIVERY_STATE:
        save->event_state.tv_shopping_shelf_delivery_state = value;
        break;
    case VAR_TV_SHOPPING_KITCHEN_DELIVERY_STATE:
        save->event_state.tv_shopping_kitchen_delivery_state = value;
        break;
    case VAR_TV_SHOPPING_CARPET_DELIVERY_STATE:
        save->event_state.tv_shopping_carpet_delivery_state = value;
        break;
    case VAR_TV_SHOPPING_LARGE_BED_DELIVERY_STATE:
        save->event_state.tv_shopping_large_bed_delivery_state = value;
        break;
    case VAR_TV_SHOPPING_KNIFE_DELIVERY_STATE:
        save->event_state.tv_shopping_knife_delivery_state = value;
        break;
    case VAR_TV_SHOPPING_FRYING_PAN_DELIVERY_STATE:
        save->event_state.tv_shopping_frying_pan_delivery_state = value;
        break;
    case VAR_TV_SHOPPING_POT_DELIVERY_STATE:
        save->event_state.tv_shopping_pot_delivery_state = value;
        break;
    case VAR_TV_SHOPPING_MIXER_DELIVERY_STATE:
        save->event_state.tv_shopping_mixer_delivery_state = value;
        break;
    case VAR_TV_SHOPPING_WHISK_DELIVERY_STATE:
        save->event_state.tv_shopping_whisk_delivery_state = value;
        break;
    case VAR_TV_SHOPPING_ROLLING_PIN_DELIVERY_STATE:
        save->event_state.tv_shopping_rolling_pin_delivery_state = value;
        break;
    case VAR_TV_SHOPPING_OVEN_DELIVERY_STATE:
        save->event_state.tv_shopping_oven_delivery_state = value;
        break;
    case VAR_TV_SHOPPING_SEASONING_SET_DELIVERY_STATE:
        save->event_state.tv_shopping_seasoning_set_delivery_state = value;
        break;
    case VAR_TV_SHOPPING_POWER_BERRY_DELIVERY_STATE:
        save->event_state.tv_shopping_power_berry_delivery_state = value;
        break;
    case VAR_TV_SHOPPING_MIRROR_DELIVERY_STATE:
        save->event_state.tv_shopping_mirror_delivery_state = value;
        break;
    case VAR_TV_SHOPPING_CLOCK_DELIVERY_STATE:
        save->event_state.tv_shopping_clock_delivery_state = value;
        break;
    case VAR_KAI_ANNIVERSARY_EVENT_STATE:
        save->event_state.kai_anniversary_event_state = value;
        break;
    case VAR_KAI_FIFTIETH_ANNIVERSARY_GIFT_EVENT_STATE:
        save->event_state.kai_fiftieth_anniversary_gift_event_state = value;
        break;
    case VAR_CLIFF_ANNIVERSARY_EVENT_STATE:
        save->event_state.cliff_anniversary_event_state = value;
        break;
    case VAR_CLIFF_FIFTIETH_ANNIVERSARY_GIFT_EVENT_STATE:
        save->event_state.cliff_fiftieth_anniversary_gift_event_state = value;
        break;
    case VAR_DOCTOR_ANNIVERSARY_EVENT_STATE:
        save->event_state.doctor_anniversary_event_state = value;
        break;
    case VAR_DOCTOR_FIFTIETH_ANNIVERSARY_GIFT_EVENT_STATE:
        save->event_state.doctor_fiftieth_anniversary_gift_event_state = value;
        break;
    case VAR_RICK_ANNIVERSARY_EVENT_STATE:
        save->event_state.rick_anniversary_event_state = value;
        break;
    case VAR_RICK_FIFTIETH_ANNIVERSARY_GIFT_EVENT_STATE:
        save->event_state.rick_fiftieth_anniversary_gift_event_state = value;
        break;
    case VAR_GRAY_ANNIVERSARY_EVENT_STATE:
        save->event_state.gray_anniversary_event_state = value;
        break;
    case VAR_GRAY_FIFTIETH_ANNIVERSARY_GIFT_EVENT_STATE:
        save->event_state.gray_fiftieth_anniversary_gift_event_state = value;
        break;
    case VAR_KAI_CHILD_BIRTHDAY_EVENT_STATE:
        save->event_state.kai_child_birthday_event_state = value;
        break;
    case VAR_CLIFF_CHILD_BIRTHDAY_EVENT_STATE:
        save->event_state.cliff_child_birthday_event_state = value;
        break;
    case VAR_DOCTOR_CHILD_BIRTHDAY_EVENT_STATE:
        save->event_state.doctor_child_birthday_event_state = value;
        break;
    case VAR_RICK_CHILD_BIRTHDAY_EVENT_STATE:
        save->event_state.rick_child_birthday_event_state = value;
        break;
    case VAR_GRAY_CHILD_BIRTHDAY_EVENT_STATE:
        save->event_state.gray_child_birthday_event_state = value;
        break;
    case VAR_KAI_SPOUSE_BIRTHDAY_EVENT_STATE:
        save->event_state.kai_spouse_birthday_event_state = value;
        break;
    case VAR_CLIFF_SPOUSE_BIRTHDAY_EVENT_STATE:
        save->event_state.cliff_spouse_birthday_event_state = value;
        break;
    case VAR_DOCTOR_SPOUSE_BIRTHDAY_EVENT_STATE:
        save->event_state.doctor_spouse_birthday_event_state = value;
        break;
    case VAR_RICK_SPOUSE_BIRTHDAY_EVENT_STATE:
        save->event_state.rick_spouse_birthday_event_state = value;
        break;
    case VAR_GRAY_SPOUSE_BIRTHDAY_EVENT_STATE:
        save->event_state.gray_spouse_birthday_event_state = value;
        break;
    case VAR_KAI_PLAYER_BIRTHDAY_EVENT_STATE:
        save->event_state.kai_player_birthday_event_state = value;
        break;
    case VAR_CLIFF_PLAYER_BIRTHDAY_EVENT_STATE:
        save->event_state.cliff_player_birthday_event_state = value;
        break;
    case VAR_DOCTOR_PLAYER_BIRTHDAY_EVENT_STATE:
        save->event_state.doctor_player_birthday_event_state = value;
        break;
    case VAR_RICK_PLAYER_BIRTHDAY_EVENT_STATE:
        save->event_state.rick_player_birthday_event_state = value;
        break;
    case VAR_GRAY_PLAYER_BIRTHDAY_EVENT_STATE:
        save->event_state.gray_player_birthday_event_state = value;
        break;
    case VAR_KAI_PREGNANCY_EVENT_STATE:
        save->event_state.kai_pregnancy_event_state = value;
        break;
    case VAR_CLIFF_PREGNANCY_EVENT_STATE:
        save->event_state.cliff_pregnancy_event_state = value;
        break;
    case VAR_DOCTOR_PREGNANCY_EVENT_STATE:
        save->event_state.doctor_pregnancy_event_state = value;
        break;
    case VAR_RICK_PREGNANCY_EVENT_STATE:
        save->event_state.rick_pregnancy_event_state = value;
        break;
    case VAR_GRAY_PREGNANCY_EVENT_STATE:
        save->event_state.gray_pregnancy_event_state = value;
        break;
    case VAR_KAI_CHILDBIRTH_EVENT_STATE:
        save->event_state.kai_childbirth_event_state = value;
        break;
    case VAR_CLIFF_CHILDBIRTH_EVENT_STATE:
        save->event_state.cliff_childbirth_event_state = value;
        break;
    case VAR_DOCTOR_CHILDBIRTH_EVENT_STATE:
        save->event_state.doctor_childbirth_event_state = value;
        break;
    case VAR_RICK_CHILDBIRTH_EVENT_STATE:
        save->event_state.rick_childbirth_event_state = value;
        break;
    case VAR_GRAY_CHILDBIRTH_EVENT_STATE:
        save->event_state.gray_childbirth_event_state = value;
        break;
    case VAR_KAI_CHILD_FIRST_STEPS_EVENT_STATE:
        save->event_state.kai_child_first_steps_event_state = value;
        break;
    case VAR_CLIFF_CHILD_FIRST_STEPS_EVENT_STATE:
        save->event_state.cliff_child_first_steps_event_state = value;
        break;
    case VAR_DOCTOR_CHILD_FIRST_STEPS_EVENT_STATE:
        save->event_state.doctor_child_first_steps_event_state = value;
        break;
    case VAR_RICK_CHILD_FIRST_STEPS_EVENT_STATE:
        save->event_state.rick_child_first_steps_event_state = value;
        break;
    case VAR_GRAY_CHILD_FIRST_STEPS_EVENT_STATE:
        save->event_state.gray_child_first_steps_event_state = value;
        break;
    case VAR_KAI_SPOUSE_COLLAPSE_EVENT_STATE:
        save->event_state.kai_spouse_collapse_event_state = value;
        break;
    case VAR_CLIFF_SPOUSE_COLLAPSE_EVENT_STATE:
        save->event_state.cliff_spouse_collapse_event_state = value;
        break;
    case VAR_DOCTOR_SPOUSE_COLLAPSE_EVENT_STATE:
        save->event_state.doctor_spouse_collapse_event_state = value;
        break;
    case VAR_RICK_SPOUSE_COLLAPSE_EVENT_STATE:
        save->event_state.rick_spouse_collapse_event_state = value;
        break;
    case VAR_GRAY_SPOUSE_COLLAPSE_EVENT_STATE:
        save->event_state.gray_spouse_collapse_event_state = value;
        break;
    case VAR_KAI_CHILD_INJURY_EVENT_STATE:
        save->event_state.kai_child_injury_event_state = value;
        break;
    case VAR_CLIFF_CHILD_INJURY_EVENT_STATE:
        save->event_state.cliff_child_injury_event_state = value;
        break;
    case VAR_DOCTOR_CHILD_INJURY_EVENT_STATE:
        save->event_state.doctor_child_injury_event_state = value;
        break;
    case VAR_RICK_CHILD_INJURY_EVENT_STATE:
        save->event_state.rick_child_injury_event_state = value;
        break;
    case VAR_GRAY_CHILD_INJURY_EVENT_STATE:
        save->event_state.gray_child_injury_event_state = value;
        break;
    case VAR_BARLEY_FOAL_OFFER_EVENT_STATE:
        save->event_state.barley_foal_offer_event_state = value;
        break;
    case VAR_BARLEY_HORSE_YEAR_EVALUATION_EVENT_STATE:
        save->event_state.barley_horse_year_evaluation_event_state = value;
        break;
    case VAR_BARLEY_HORSE_EVALUATION_FAILURE_DAYS:
        save->event_state.barley_horse_evaluation_failure_days = value;
        break;
    case VAR_BARLEY_REPLACEMENT_FOAL_EVENT_STATE:
        save->event_state.barley_replacement_foal_event_state = value;
        break;
    case VAR_EVENT_GUARD_STATE_001:
        save->event_state.event_guard_state_001 = value;
        break;
    case VAR_EVENT_GUARD_STATE_002:
        save->event_state.event_guard_state_002 = value;
        break;
    case VAR_FESTIVAL_DAY_ANNOUNCEMENT_EVENT_STATE:
        save->event_state.festival_day_announcement_event_state = value;
        break;
    case VAR_PLAYER_COLLAPSE_RECOVERY_EVENT_STATE:
        save->event_state.player_collapse_recovery_event_state = value;
        break;
    case VAR_RICK_AND_POPURI_RUSH_TO_SICK_LILLIA_EVENT_STATE:
        save->event_state.rick_and_popuri_rush_to_sick_lillia_event_state = value;
        break;
    case VAR_RICK_AND_POPURI_SICK_LILLIA_FOLLOWUP_TODAY:
        save->event_state.rick_and_popuri_sick_lillia_followup_today = value;
        break;
    case VAR_LILLIA_READS_RODS_LETTER_EVENT_STATE:
        save->event_state.lillia_reads_rods_letter_event_state = value;
        break;
    case VAR_RICK_CONFRONTS_KAI_ABOUT_POPURI_EVENT_STATE:
        save->event_state.rick_confronts_kai_about_popuri_event_state = value;
        break;
    case VAR_KAREN_COMFORTS_LONELY_RICK_EVENT_STATE:
        save->event_state.karen_comforts_lonely_rick_event_state = value;
        break;
    case VAR_POPURI_ASKS_KAI_FOR_NECKLACE_EVENT_STATE:
        save->event_state.popuri_asks_kai_for_necklace_event_state = value;
        break;
    case VAR_POPURI_PLANS_LILLIA_BIRTHDAY_GIFT_EVENT_STATE:
        save->event_state.popuri_plans_lillia_birthday_gift_event_state = value;
        break;
    case VAR_BARLEY_AND_DOUG_DISCUSS_JOANNAS_PHONE_CALL_EVENT_STATE:
        save->event_state.barley_and_doug_discuss_joannas_phone_call_event_state = value;
        break;
    case VAR_EVENT_GUARD_STATE_003:
        save->event_state.event_guard_state_003 = value;
        break;
    case VAR_EVENT_GUARD_STATE_004:
        save->event_state.event_guard_state_004 = value;
        break;
    case VAR_MAY_PHONE_CALL_WITH_JOANNA_EVENT_STATE:
        save->event_state.may_phone_call_with_joanna_event_state = value;
        break;
    case VAR_SAIBARA_VISITS_ELLEN_EVENT_1_STATE:
        save->event_state.saibara_visits_ellen_event_1_state = value;
        break;
    case VAR_SAIBARA_VISITS_ELLEN_EVENT_2_STATE:
        save->event_state.saibara_visits_ellen_event_2_state = value;
        break;
    case VAR_GRAY_AND_KAI_FRIENDSHIP_EVENT_STATE:
        save->event_state.gray_and_kai_friendship_event_state = value;
        break;
    case VAR_EVENT_GUARD_STATE_005:
        save->event_state.event_guard_state_005 = value;
        break;
    case VAR_DUKE_GRAPE_HARVEST_INVITATION_EVENT_STATE:
        save->event_state.duke_grape_harvest_invitation_event_state = value;
        break;
    case VAR_GRAPE_HARVEST_JOB_TOLD_CLIFF:
        save->event_state.grape_harvest_job_told_cliff = value;
        break;
    case VAR_GRAPE_HARVEST_JOB_TOLD_GRAY:
        save->event_state.grape_harvest_job_told_gray = value;
        break;
    case VAR_GRAPE_HARVEST_JOB_TOLD_BASIL:
        save->event_state.grape_harvest_job_told_basil = value;
        break;
    case VAR_GRAPE_HARVEST_JOB_TOLD_JEFF:
        save->event_state.grape_harvest_job_told_jeff = value;
        break;
    case VAR_GRAPE_HARVEST_JOB_TOLD_CARTER:
        save->event_state.grape_harvest_job_told_carter = value;
        break;
    case VAR_CLIFF_PERMANENT_WINERY_JOB_EVENT_STATE:
        save->event_state.cliff_permanent_winery_job_event_state = value;
        break;
    case VAR_CLIFF_WINERY_EMPLOYMENT_STATUS:
        save->event_state.cliff_winery_employment_status = value;
        break;
    case VAR_DUKE_AND_MANNA_SECRET_DRINKING_ARGUMENT_EVENT_STATE:
        save->event_state.duke_and_manna_secret_drinking_argument_event_state = value;
        break;
    case VAR_MANNA_FLATTERS_JEFF_EVENT_STATE:
        save->event_state.manna_flatters_jeff_event_state = value;
        break;
    case VAR_BASIL_LETTER_ADVICE_EVENT_STATE:
        save->event_state.basil_letter_advice_event_state = value;
        break;
    case VAR_BASIL_LETTER_ADVICE_CHOICE:
        save->event_state.basil_letter_advice_choice = value;
        break;
    case VAR_BASIL_PUBLISHING_AWARD_EVENT_STATE:
        save->event_state.basil_publishing_award_event_state = value;
        break;
    case VAR_ANNA_COOKING_LESSONS_INVITATION_EVENT_STATE:
        save->event_state.anna_cooking_lessons_invitation_event_state = value;
        break;
    case VAR_ANNA_COOKING_LESSONS_ACCEPTED:
        save->event_state.anna_cooking_lessons_accepted = value;
        break;
    case VAR_ANNA_COOKING_LESSON_EVENT_STATE:
        save->event_state.anna_cooking_lesson_event_state = value;
        break;
    case VAR_ANNA_COOKING_LESSONS_COMPLETED_COUNT:
        save->event_state.anna_cooking_lessons_completed_count = value;
        break;
    case VAR_MARY_AND_GRAY_BOOK_AND_HEALTH_EVENT_STATE:
        save->event_state.mary_and_gray_book_and_health_event_state = value;
        break;
    case VAR_MARY_MARRIED_LIFE_AND_WRITING_EVENT_STATE:
        save->event_state.mary_married_life_and_writing_event_state = value;
        break;
    case VAR_FARM_INTRODUCTION_AND_SHIPPING_TUTORIAL_EVENT_STATE:
        save->event_state.farm_introduction_and_shipping_tutorial_event_state = value;
        break;
    case VAR_THOMAS_RANDOM_ITEM_REQUEST_EVENT_STATE:
        save->event_state.thomas_random_item_request_event_state = value;
        break;
    case VAR_THOMAS_RANDOM_ITEM_REQUEST_ITEM:
        save->event_state.thomas_random_item_request_item = value;
        break;
    case VAR_THOMAS_RANDOM_ITEM_REQUEST_CHOICE:
        save->event_state.thomas_random_item_request_choice = value;
        break;
    case VAR_THOMAS_RANDOM_ITEM_REQUEST_DELIVERY_STATE:
        save->event_state.thomas_random_item_request_delivery_state = value;
        break;
    case VAR_HARRIS_AJA_LETTER_ADVICE_EVENT_STATE:
        save->event_state.harris_aja_letter_advice_event_state = value;
        break;
    case VAR_HARRIS_AJA_LETTER_ADVICE_CHOICE:
        save->event_state.harris_aja_letter_advice_choice = value;
        break;
    case VAR_HARRIS_AJA_LETTER_ADVICE_DAYS:
        save->event_state.harris_aja_letter_advice_days = value;
        break;
    case VAR_HARRIS_AJA_LETTER_REJECTION_FOLLOWUP_EVENT_STATE:
        save->event_state.harris_aja_letter_rejection_followup_event_state = value;
        break;
    case VAR_ELLEN_WHITE_FLOWER_LEGEND_EVENT_STATE:
        save->event_state.ellen_white_flower_legend_event_state = value;
        break;
    case VAR_ELLEN_WHITE_FLOWER_DISCOVERY_EVENT_STATE:
        save->event_state.ellen_white_flower_discovery_event_state = value;
        break;
    case VAR_ELLEN_GRANDFATHERS_HIDDEN_LETTER_EVENT_STATE:
        save->event_state.ellen_grandfathers_hidden_letter_event_state = value;
        break;
    case VAR_ELLEN_KNITS_STOCKING_EVENT_STATE:
        save->event_state.ellen_knits_stocking_event_state = value;
        break;
    case VAR_ELLEN_STOCKING_YARN_SPECIAL_RESPONSE_BLOCKED:
        save->event_state.ellen_stocking_yarn_special_response_blocked = value;
        break;
    case VAR_EVENT_GUARD_STATE_006:
        save->event_state.event_guard_state_006 = value;
        break;
    case VAR_ELLI_AND_STU_PLAY_TOGETHER_EVENT_STATE:
        save->event_state.elli_and_stu_play_together_event_state = value;
        break;
    case VAR_WON_OFFERS_TO_BUY_JEFFS_PAINTING_EVENT_STATE:
        save->event_state.won_offers_to_buy_jeffs_painting_event_state = value;
        break;
    case VAR_JEFF_AND_SASHA_STORE_CREDIT_LESSON_EVENT_STATE:
        save->event_state.jeff_and_sasha_store_credit_lesson_event_state = value;
        break;
    case VAR_MANNA_AJAS_DEPARTURE_ADVICE_FROM_FRIENDS_EVENT_STATE:
        save->event_state.manna_ajas_departure_advice_from_friends_event_state = value;
        break;
    case VAR_LILLIA_AND_SASHA_REMINISCE_ABOUT_JEFFS_MARRIAGE_EVENT_STATE:
        save->event_state.lillia_and_sasha_reminisce_about_jeffs_marriage_event_state = value;
        break;
    case VAR_KAREN_AND_DUKE_DRINKING_CONTEST_EVENT_STATE:
        save->event_state.karen_and_duke_drinking_contest_event_state = value;
        break;
    case VAR_WON_AND_KAREN_FIRST_MEETING_AT_ZACKS_HOUSE_EVENT_STATE:
        save->event_state.won_and_karen_first_meeting_at_zacks_house_event_state = value;
        break;
    case VAR_DOCTOR_REFLECTS_ON_PARENTS_AND_MEDICAL_CALLING_EVENT_STATE:
        save->event_state.doctor_reflects_on_parents_and_medical_calling_event_state = value;
        break;
    case VAR_JEFF_BLOOD_TYPE_CORRECTION_EVENT_STATE:
        save->event_state.jeff_blood_type_correction_event_state = value;
        break;
    case VAR_ELLI_STUDIES_MEDICINE_FOR_ELLENS_LEGS_EVENT_STATE:
        save->event_state.elli_studies_medicine_for_ellens_legs_event_state = value;
        break;
    case VAR_ELLI_TREATS_STUS_COLD_EVENT_STATE:
        save->event_state.elli_treats_stus_cold_event_state = value;
        break;
    case VAR_CARTER_CONFESSIONAL_DREAM_PREDICTS_GOOD_FORTUNE_EVENT_STATE:
        save->event_state.carter_confessional_dream_predicts_good_fortune_event_state = value;
        break;
    case VAR_CARTER_CHURCH_BACK_DOOR_MUSHROOM_SECRET_EVENT_STATE:
        save->event_state.carter_church_back_door_mushroom_secret_event_state = value;
        break;
    case VAR_PLAYER_SNEAKS_PAST_SLEEPING_CARTER_EVENT_STATE:
        save->event_state.player_sneaks_past_sleeping_carter_event_state = value;
        break;
    case VAR_CLIFF_COLLAPSES_IN_SNOW_EVENT_STATE:
        save->event_state.cliff_collapses_in_snow_event_state = value;
        break;
    case VAR_CLIFF_COLLAPSE_FOLLOWUP_EVENT_STATE:
        save->event_state.cliff_collapse_followup_event_state = value;
        break;
    case VAR_CLIFF_COLLAPSE_FOLLOWUP_DAYS:
        save->event_state.cliff_collapse_followup_days = value;
        break;
    case VAR_CLIFF_LEAVES_MINERAL_TOWN_EVENT_STATE:
        save->event_state.cliff_leaves_mineral_town_event_state = value;
        break;
    case VAR_ANN_MOTHERS_DEATH_ANNIVERSARY_EVENT_STATE:
        save->event_state.ann_mothers_death_anniversary_event_state = value;
        break;
    case VAR_DOUG_AND_DUKE_ARGUMENT_EVENT_STATE:
        save->event_state.doug_and_duke_argument_event_state = value;
        break;
    case VAR_DOUG_AND_DUKE_ARGUMENT_CHOICE:
        save->event_state.doug_and_duke_argument_choice = value;
        break;
    case VAR_ANN_GIVES_DOUG_BIRTHDAY_PRESENT_EVENT_STATE:
        save->event_state.ann_gives_doug_birthday_present_event_state = value;
        break;
    case VAR_ANN_AND_CLIFF_SIBLING_COMPARISON_ARGUMENT_EVENT_STATE:
        save->event_state.ann_and_cliff_sibling_comparison_argument_event_state = value;
        break;
    case VAR_POPURI_BRINGS_CUSTOMERS_TO_KAIS_BEACH_CAFE_EVENT_STATE:
        save->event_state.popuri_brings_customers_to_kais_beach_cafe_event_state = value;
        break;
    case VAR_KAI_RETURNS_FOR_SUMMER_EVENT_STATE:
        save->event_state.kai_returns_for_summer_event_state = value;
        break;
    case VAR_KAI_RETURN_GREETING_EVENT_STATE:
        save->event_state.kai_return_greeting_event_state = value;
        break;
    case VAR_KAI_LEAVES_AFTER_SUMMER_EVENT_STATE:
        save->event_state.kai_leaves_after_summer_event_state = value;
        break;
    case VAR_GOTZ_LOSES_MOTIVATION_EVENT_STATE:
        save->event_state.gotz_loses_motivation_event_state = value;
        break;
    case VAR_GOTZ_WORK_SUSPENDED:
        save->event_state.gotz_work_suspended = value;
        break;
    case VAR_GOTZ_REGAINS_MOTIVATION_EVENT_STATE:
        save->event_state.gotz_regains_motivation_event_state = value;
        break;
    case VAR_GOTZ_AND_HARRIS_PATROL_DISCUSSION_EVENT_STATE:
        save->event_state.gotz_and_harris_patrol_discussion_event_state = value;
        break;
    case VAR_ZACK_VISITS_SICK_LILLIA_EVENT_STATE:
        save->event_state.zack_visits_sick_lillia_event_state = value;
        break;
    case VAR_ZACK_GIVES_FISHING_ROD_EVENT_STATE:
        save->event_state.zack_gives_fishing_rod_event_state = value;
        break;
    case VAR_ZACK_CONGRATULATES_CATCHING_EVERY_FISH_EVENT_STATE:
        save->event_state.zack_congratulates_catching_every_fish_event_state = value;
        break;
    case VAR_WON_INTRODUCTION_EVENT_STATE:
        save->event_state.won_introduction_event_state = value;
        break;
    case VAR_WON_APPLE_CHALLENGE_EVENT_STATE:
        save->event_state.won_apple_challenge_event_state = value;
        break;
    case VAR_WON_VASE_PURCHASE_EVENT_STATE:
        save->event_state.won_vase_purchase_event_state = value;
        break;
    case VAR_EVENT_UNKNOWN_AFTER_WON_VASE_PURCHASE:
        save->event_state.event_unknown_after_won_vase_purchase = value;
        break;
    case VAR_VAN_INTRODUCTION_EVENT_STATE:
        save->event_state.van_introduction_event_state = value;
        break;
    case VAR_EVENT_GUARD_STATE_008:
        save->event_state.event_guard_state_008 = value;
        break;
    case VAR_EVENT_GUARD_STATE_009:
        save->event_state.event_guard_state_009 = value;
        break;
    case VAR_LOU_OR_RUBY_INTRODUCTION_EVENT_STATE:
        save->event_state.lou_or_ruby_introduction_event_state = value;
        break;
    case VAR_EVENT_GUARD_STATE_010:
        save->event_state.event_guard_state_010 = value;
        break;
    case VAR_EVENT_GUARD_STATE_011:
        save->event_state.event_guard_state_011 = value;
        break;
    case VAR_HARVEST_SPRITE_TEA_PARTY_EVENT_STATE:
        save->event_state.harvest_sprite_tea_party_event_state = value;
        break;
    case VAR_HARVEST_GODDESS_FIRST_OFFERING_EVENT_STATE:
        save->event_state.harvest_goddess_first_offering_event_state = value;
        break;
    case VAR_HARVEST_GODDESS_MATCHMAKING_EVENT_STATE:
        save->event_state.harvest_goddess_matchmaking_event_state = value;
        break;
    case VAR_HIDDEN_MARRIAGE_CANDIDATE_PREFERENCE:
        save->event_state.hidden_marriage_candidate_preference = value;
        break;
    case VAR_HARVEST_GODDESS_POWER_BERRY_EVENT_STATE:
        save->event_state.harvest_goddess_power_berry_event_state = value;
        break;
    case VAR_HARVEST_GODDESS_JEWEL_EXCHANGE_EVENT_STATE:
        save->event_state.harvest_goddess_jewel_exchange_event_state = value;
        break;
    case VAR_EVENT_UNKNOWN_AFTER_GODDESS_JEWEL_EXCHANGE:
        save->event_state.event_unknown_after_goddess_jewel_exchange = value;
        break;
    case VAR_KAPPA_FIRST_CUCUMBER_OFFERING_EVENT_STATE:
        save->event_state.kappa_first_cucumber_offering_event_state = value;
        break;
    case VAR_COLLECT_POWER_BERRY_EVENT_STATE:
        save->event_state.collect_power_berry_event_state = value;
        break;
    case VAR_KAPPA_MYSTIC_BERRY_REWARD_EVENT_STATE:
        save->event_state.kappa_mystic_berry_reward_event_state = value;
        break;
    case VAR_KAPPA_DAILY_APPEARANCE_EVENT_STATE:
        save->event_state.kappa_daily_appearance_event_state = value;
        break;
    case VAR_KAPPA_JEWEL_EXCHANGE_EVENT_STATE:
        save->event_state.kappa_jewel_exchange_event_state = value;
        break;
    case VAR_EVENT_UNKNOWN_AFTER_KAPPA_JEWEL_EXCHANGE:
        save->event_state.event_unknown_after_kappa_jewel_exchange = value;
        break;
    case VAR_VILLAGE_GIRLS_COOKING_REQUEST_EVENT_STATE:
        save->event_state.village_girls_cooking_request_event_state = value;
        break;
    case VAR_EVENT_GUARD_STATE_014:
        save->event_state.event_guard_state_014 = value;
        break;
    case VAR_EVENT_GUARD_STATE_015:
        save->event_state.event_guard_state_015 = value;
        break;
    case VAR_GOLDEN_LUMBER_ANGER_DIALOGUE_PHASE:
        save->event_state.golden_lumber_anger_dialogue_phase = value;
        break;
    case VAR_GOLDEN_LUMBER_ANGER_EVENT_TODAY_STATE:
        save->event_state.golden_lumber_anger_event_today_state = value;
        break;
    case VAR_JEWELS_OF_TRUTH_EXCHANGE_RETRY_STATE:
        save->event_state.jewels_of_truth_exchange_retry_state = value;
        break;
    case VAR_JEWELS_OF_TRUTH_FOUND_COUNT:
        save->event_state.jewels_of_truth_found_count = value;
        break;
    case VAR_JEWELS_OF_TRUTH_REWARD_STATE:
        save->event_state.jewels_of_truth_reward_state = value;
        break;
    case VAR_SHOOTING_STAR_WISH_EVENT_STATE:
        save->event_state.shooting_star_wish_event_state = value;
        break;
    case VAR_EVENT_UNKNOWN_AFTER_SHOOTING_STAR_WISH:
        save->event_state.event_unknown_after_shooting_star_wish = value;
        break;
    case VAR_EVENT_GUARD_STATE_017:
        save->event_state.event_guard_state_017 = value;
        break;
    case VAR_ACHIEVEMENT_WALKED_10000_STEPS_STATE:
        save->event_state.achievement_walked_10000_steps_state = value;
        break;
    case VAR_ACHIEVEMENT_WALKED_100000_STEPS_STATE:
        save->event_state.achievement_walked_100000_steps_state = value;
        break;
    case VAR_ACHIEVEMENT_WALKED_1000000_STEPS_STATE:
        save->event_state.achievement_walked_1000000_steps_state = value;
        break;
    case VAR_ACHIEVEMENT_WALKED_10000000_STEPS_STATE:
        save->event_state.achievement_walked_10000000_steps_state = value;
        break;
    case VAR_ACHIEVEMENT_WALKED_100000000_STEPS_STATE:
        save->event_state.achievement_walked_100000000_steps_state = value;
        break;
    case VAR_ACHIEVEMENT_WALKED_1000000000_STEPS_STATE:
        save->event_state.achievement_walked_1000000000_steps_state = value;
        break;
    case VAR_ACHIEVEMENT_SHIPPED_10000_ITEMS_STATE:
        save->event_state.achievement_shipped_10000_items_state = value;
        break;
    case VAR_ACHIEVEMENT_SHIPPED_100000_ITEMS_STATE:
        save->event_state.achievement_shipped_100000_items_state = value;
        break;
    case VAR_ACHIEVEMENT_SHIPPED_1000000_ITEMS_STATE:
        save->event_state.achievement_shipped_1000000_items_state = value;
        break;
    case VAR_ACHIEVEMENT_SHIPPED_10000000_ITEMS_STATE:
        save->event_state.achievement_shipped_10000000_items_state = value;
        break;
    case VAR_ACHIEVEMENT_SHIPPED_100000000_ITEMS_STATE:
        save->event_state.achievement_shipped_100000000_items_state = value;
        break;
    case VAR_ACHIEVEMENT_SHIPPED_1000000000_ITEMS_STATE:
        save->event_state.achievement_shipped_1000000000_items_state = value;
        break;
    case VAR_ACHIEVEMENT_SHIPPED_EVERY_ITEM_KIND_STATE:
        save->event_state.achievement_shipped_every_item_kind_state = value;
        break;
    case VAR_ACHIEVEMENT_CAUGHT_10000_FISH_STATE:
        save->event_state.achievement_caught_10000_fish_state = value;
        break;
    case VAR_ACHIEVEMENT_CAUGHT_100000_FISH_STATE:
        save->event_state.achievement_caught_100000_fish_state = value;
        break;
    case VAR_ACHIEVEMENT_CAUGHT_1000000_FISH_STATE:
        save->event_state.achievement_caught_1000000_fish_state = value;
        break;
    case VAR_ACHIEVEMENT_CAUGHT_10000000_FISH_STATE:
        save->event_state.achievement_caught_10000000_fish_state = value;
        break;
    case VAR_ACHIEVEMENT_CAUGHT_100000000_FISH_STATE:
        save->event_state.achievement_caught_100000000_fish_state = value;
        break;
    case VAR_ACHIEVEMENT_CAUGHT_1000000000_FISH_STATE:
        save->event_state.achievement_caught_1000000000_fish_state = value;
        break;
    case VAR_ACHIEVEMENT_CAUGHT_EVERY_FISH_SPECIES_STATE:
        save->event_state.achievement_caught_every_fish_species_state = value;
        break;
    case VAR_ACHIEVEMENT_REACHED_SPRING_MINE_B100_STATE:
        save->event_state.achievement_reached_spring_mine_b100_state = value;
        break;
    case VAR_ACHIEVEMENT_REACHED_SPRING_MINE_B200_STATE:
        save->event_state.achievement_reached_spring_mine_b200_state = value;
        break;
    case VAR_ACHIEVEMENT_REACHED_SPRING_MINE_BOTTOM_STATE:
        save->event_state.achievement_reached_spring_mine_bottom_state = value;
        break;
    case VAR_ACHIEVEMENT_COLLECTED_EVERY_SPRING_MINE_ITEM_STATE:
        save->event_state.achievement_collected_every_spring_mine_item_state = value;
        break;
    case VAR_ACHIEVEMENT_COLLECTED_EVERY_LAKE_MINE_ITEM_STATE:
        save->event_state.achievement_collected_every_lake_mine_item_state = value;
        break;
    case VAR_KAPPA_ANNIVERSARY_EVENT_STATE:
        save->event_state.kappa_anniversary_event_state = value;
        break;
    case VAR_KAPPA_FIFTIETH_ANNIVERSARY_GIFT_EVENT_STATE:
        save->event_state.kappa_fiftieth_anniversary_gift_event_state = value;
        break;
    case VAR_KAPPA_CHILD_BIRTHDAY_EVENT_STATE:
        save->event_state.kappa_child_birthday_event_state = value;
        break;
    case VAR_KAPPA_SPOUSE_BIRTHDAY_EVENT_STATE:
        save->event_state.kappa_spouse_birthday_event_state = value;
        break;
    case VAR_KAPPA_PLAYER_BIRTHDAY_EVENT_STATE:
        save->event_state.kappa_player_birthday_event_state = value;
        break;
    case VAR_KAPPA_PREGNANCY_EVENT_STATE:
        save->event_state.kappa_pregnancy_event_state = value;
        break;
    case VAR_KAPPA_CHILDBIRTH_EVENT_STATE:
        save->event_state.kappa_childbirth_event_state = value;
        break;
    case VAR_KAPPA_CHILD_FIRST_STEPS_EVENT_STATE:
        save->event_state.kappa_child_first_steps_event_state = value;
        break;
    case VAR_KAPPA_CHILD_INJURY_EVENT_STATE:
        save->event_state.kappa_child_injury_event_state = value;
        break;
    case VAR_WON_ANNIVERSARY_EVENT_STATE:
        save->event_state.won_anniversary_event_state = value;
        break;
    case VAR_WON_FIFTIETH_ANNIVERSARY_GIFT_EVENT_STATE:
        save->event_state.won_fiftieth_anniversary_gift_event_state = value;
        break;
    case VAR_WON_CHILD_BIRTHDAY_EVENT_STATE:
        save->event_state.won_child_birthday_event_state = value;
        break;
    case VAR_WON_SPOUSE_BIRTHDAY_EVENT_STATE:
        save->event_state.won_spouse_birthday_event_state = value;
        break;
    case VAR_WON_PLAYER_BIRTHDAY_EVENT_STATE:
        save->event_state.won_player_birthday_event_state = value;
        break;
    case VAR_WON_PREGNANCY_EVENT_STATE:
        save->event_state.won_pregnancy_event_state = value;
        break;
    case VAR_WON_CHILDBIRTH_EVENT_STATE:
        save->event_state.won_childbirth_event_state = value;
        break;
    case VAR_WON_CHILD_FIRST_STEPS_EVENT_STATE:
        save->event_state.won_child_first_steps_event_state = value;
        break;
    case VAR_WON_CHILD_INJURY_EVENT_STATE:
        save->event_state.won_child_injury_event_state = value;
        break;
    case VAR_GOURMET_ANNIVERSARY_EVENT_STATE:
        save->event_state.gourmet_anniversary_event_state = value;
        break;
    case VAR_GOURMET_FIFTIETH_ANNIVERSARY_GIFT_EVENT_STATE:
        save->event_state.gourmet_fiftieth_anniversary_gift_event_state = value;
        break;
    case VAR_GOURMET_CHILD_BIRTHDAY_EVENT_STATE:
        save->event_state.gourmet_child_birthday_event_state = value;
        break;
    case VAR_GOURMET_SPOUSE_BIRTHDAY_EVENT_STATE:
        save->event_state.gourmet_spouse_birthday_event_state = value;
        break;
    case VAR_GOURMET_PLAYER_BIRTHDAY_EVENT_STATE:
        save->event_state.gourmet_player_birthday_event_state = value;
        break;
    case VAR_GOURMET_PREGNANCY_EVENT_STATE:
        save->event_state.gourmet_pregnancy_event_state = value;
        break;
    case VAR_GOURMET_CHILDBIRTH_EVENT_STATE:
        save->event_state.gourmet_childbirth_event_state = value;
        break;
    case VAR_GOURMET_CHILD_FIRST_STEPS_EVENT_STATE:
        save->event_state.gourmet_child_first_steps_event_state = value;
        break;
    case VAR_GOURMET_CHILD_INJURY_EVENT_STATE:
        save->event_state.gourmet_child_injury_event_state = value;
        break;
    case VAR_EVENT_GUARD_STATE_018:
        save->event_state.event_guard_state_018 = value;
        break;
    case VAR_EVENT_GUARD_STATE_019:
        save->event_state.event_guard_state_019 = value;
        break;
    case VAR_EVENT_GUARD_STATE_020:
        save->event_state.event_guard_state_020 = value;
        break;
    case VAR_NEW_YEAR_RICE_CAKE_FESTIVAL_EVENT_STATE:
        save->event_state.new_year_rice_cake_festival_event_state = value;
        break;
    case VAR_EVENT_GUARD_STATE_021:
        save->event_state.event_guard_state_021 = value;
        break;
    case VAR_SPRING_THANKSGIVING_GIFT_EXCHANGED_WITH_KAREN:
        save->event_state.spring_thanksgiving_gift_exchanged_with_karen = value;
        break;
    case VAR_SPRING_THANKSGIVING_GIFT_EXCHANGED_WITH_POPURI:
        save->event_state.spring_thanksgiving_gift_exchanged_with_popuri = value;
        break;
    case VAR_SPRING_THANKSGIVING_GIFT_EXCHANGED_WITH_MARY:
        save->event_state.spring_thanksgiving_gift_exchanged_with_mary = value;
        break;
    case VAR_SPRING_THANKSGIVING_GIFT_EXCHANGED_WITH_ELLI:
        save->event_state.spring_thanksgiving_gift_exchanged_with_elli = value;
        break;
    case VAR_SPRING_THANKSGIVING_GIFT_EXCHANGED_WITH_ANN:
        save->event_state.spring_thanksgiving_gift_exchanged_with_ann = value;
        break;
    case VAR_SPRING_THANKSGIVING_GIFT_EXCHANGED_WITH_RICK:
        save->event_state.spring_thanksgiving_gift_exchanged_with_rick = value;
        break;
    case VAR_SPRING_THANKSGIVING_GIFT_EXCHANGED_WITH_KAI:
        save->event_state.spring_thanksgiving_gift_exchanged_with_kai = value;
        break;
    case VAR_SPRING_THANKSGIVING_GIFT_EXCHANGED_WITH_GRAY:
        save->event_state.spring_thanksgiving_gift_exchanged_with_gray = value;
        break;
    case VAR_SPRING_THANKSGIVING_GIFT_EXCHANGED_WITH_DOCTOR:
        save->event_state.spring_thanksgiving_gift_exchanged_with_doctor = value;
        break;
    case VAR_SPRING_THANKSGIVING_GIFT_EXCHANGED_WITH_CLIFF:
        save->event_state.spring_thanksgiving_gift_exchanged_with_cliff = value;
        break;
    case VAR_SPRING_THANKSGIVING_GIFT_EXCHANGED_WITH_WON:
        save->event_state.spring_thanksgiving_gift_exchanged_with_won = value;
        break;
    case VAR_SPRING_THANKSGIVING_GIFT_EXCHANGED_WITH_GOURMET:
        save->event_state.spring_thanksgiving_gift_exchanged_with_gourmet = value;
        break;
    case VAR_THANKSGIVING_RICK_GIFT_EVENT_STATE:
        save->event_state.thanksgiving_rick_gift_event_state = value;
        break;
    case VAR_THANKSGIVING_KAI_GIFT_EVENT_STATE:
        save->event_state.thanksgiving_kai_gift_event_state = value;
        break;
    case VAR_THANKSGIVING_GRAY_GIFT_EVENT_STATE:
        save->event_state.thanksgiving_gray_gift_event_state = value;
        break;
    case VAR_THANKSGIVING_DOCTOR_GIFT_EVENT_STATE:
        save->event_state.thanksgiving_doctor_gift_event_state = value;
        break;
    case VAR_THANKSGIVING_CLIFF_GIFT_EVENT_STATE:
        save->event_state.thanksgiving_cliff_gift_event_state = value;
        break;
    case VAR_THANKSGIVING_WON_GIFT_EVENT_STATE:
        save->event_state.thanksgiving_won_gift_event_state = value;
        break;
    case VAR_THANKSGIVING_GOURMET_GIFT_EVENT_STATE:
        save->event_state.thanksgiving_gourmet_gift_event_state = value;
        break;
    case VAR_SPRING_HORSE_RACE_INVITATION_EVENT_STATE:
        save->event_state.spring_horse_race_invitation_event_state = value;
        break;
    case VAR_SPRING_HORSE_RACE_PHASE:
        save->event_state.spring_horse_race_phase = value;
        break;
    case VAR_COOKING_FESTIVAL_INVITATION_EVENT_STATE:
        save->event_state.cooking_festival_invitation_event_state = value;
        break;
    case VAR_COOKING_FESTIVAL_OPENING_PHASE:
        save->event_state.cooking_festival_opening_phase = value;
        break;
    case VAR_COOKING_FESTIVAL_DISH_CATEGORY:
        save->event_state.cooking_festival_dish_category = value;
        break;
    case VAR_COOKING_FESTIVAL_JUDGING_PHASE:
        save->event_state.cooking_festival_judging_phase = value;
        break;
    case VAR_COOKING_FESTIVAL_PLAYER_ENTERED:
        save->event_state.cooking_festival_player_entered = value;
        break;
    case VAR_COOKING_FESTIVAL_PLAYER_DISH_RATING:
        save->event_state.cooking_festival_player_dish_rating = value;
        break;
    case VAR_FRISBEE_TOURNAMENT_INVITATION_EVENT_STATE:
        save->event_state.frisbee_tournament_invitation_event_state = value;
        break;
    case VAR_BEACH_DAY_FESTIVAL_PHASE:
        save->event_state.beach_day_festival_phase = value;
        break;
    case VAR_CHICKEN_FESTIVAL_INVITATION_EVENT_STATE:
        save->event_state.chicken_festival_invitation_event_state = value;
        break;
    case VAR_CHICKEN_FESTIVAL_PLAYER_ENTRY_SELECTED:
        save->event_state.chicken_festival_player_entry_selected = value;
        break;
    case VAR_CHICKEN_FESTIVAL_PHASE:
        save->event_state.chicken_festival_phase = value;
        break;
    case VAR_COW_FESTIVAL_INVITATION_EVENT_STATE:
        save->event_state.cow_festival_invitation_event_state = value;
        break;
    case VAR_COW_FESTIVAL_PLAYER_ENTRY_SELECTED:
        save->event_state.cow_festival_player_entry_selected = value;
        break;
    case VAR_COW_FESTIVAL_PHASE:
        save->event_state.cow_festival_phase = value;
        break;
    case VAR_FIREWORKS_FESTIVAL_PHASE:
        save->event_state.fireworks_festival_phase = value;
        break;
    case VAR_FIREWORKS_FESTIVAL_PARTNER:
        save->event_state.fireworks_festival_partner = value;
        break;
    case VAR_MUSIC_FESTIVAL_INVITATION_EVENT_STATE:
        save->event_state.music_festival_invitation_event_state = value;
        break;
    case VAR_MUSIC_FESTIVAL_PLAYER_PERFORMANCE_ACCEPTED:
        save->event_state.music_festival_player_performance_accepted = value;
        break;
    case VAR_MUSIC_FESTIVAL_PHASE:
        save->event_state.music_festival_phase = value;
        break;
    case VAR_HARVEST_FESTIVAL_INVITATION_EVENT_STATE:
        save->event_state.harvest_festival_invitation_event_state = value;
        break;
    case VAR_HARVEST_FESTIVAL_PHASE:
        save->event_state.harvest_festival_phase = value;
        break;
    case VAR_HARVEST_FESTIVAL_INGREDIENT_ACCEPTED:
        save->event_state.harvest_festival_ingredient_accepted = value;
        break;
    case VAR_HARVEST_FESTIVAL_SESSION_PHASE:
        save->event_state.harvest_festival_session_phase = value;
        break;
    case VAR_DAILY_RESET_EVENT_FLAG:
        save->event_state.daily_reset_event_flag = value;
        break;
    case VAR_MOON_VIEWING_FESTIVAL_EVENT_STATE:
        save->event_state.moon_viewing_festival_event_state = value;
        break;
    case VAR_MOON_VIEWING_FESTIVAL_PARTNER:
        save->event_state.moon_viewing_festival_partner = value;
        break;
    case VAR_FALL_HORSE_RACE_INVITATION_EVENT_STATE:
        save->event_state.fall_horse_race_invitation_event_state = value;
        break;
    case VAR_FALL_HORSE_RACE_PHASE:
        save->event_state.fall_horse_race_phase = value;
        break;
    case VAR_SHEEP_FESTIVAL_INVITATION_EVENT_STATE:
        save->event_state.sheep_festival_invitation_event_state = value;
        break;
    case VAR_SHEEP_FESTIVAL_PLAYER_ENTRY_SELECTED:
        save->event_state.sheep_festival_player_entry_selected = value;
        break;
    case VAR_SHEEP_FESTIVAL_PHASE:
        save->event_state.sheep_festival_phase = value;
        break;
    case VAR_PUMPKIN_FESTIVAL_MAY_TREAT_VISIT_EVENT_STATE:
        save->event_state.pumpkin_festival_may_treat_visit_event_state = value;
        break;
    case VAR_PUMPKIN_FESTIVAL_STU_TREAT_VISIT_EVENT_STATE:
        save->event_state.pumpkin_festival_stu_treat_visit_event_state = value;
        break;
    case VAR_PUMPKIN_FESTIVAL_POPURI_TREAT_VISIT_EVENT_STATE:
        save->event_state.pumpkin_festival_popuri_treat_visit_event_state = value;
        break;
    case VAR_PUMPKIN_FESTIVAL_FARMHOUSE_SPOUSE_EVENT_STATE:
        save->event_state.pumpkin_festival_farmhouse_spouse_event_state = value;
        break;
    case VAR_WINTER_THANKSGIVING_UNKNOWN_BEFORE_POPURI_GIFT:
        save->event_state.winter_thanksgiving_unknown_before_popuri_gift = value;
        break;
    case VAR_WINTER_THANKSGIVING_GIFT_GIVEN_TO_POPURI:
        save->event_state.winter_thanksgiving_gift_given_to_popuri = value;
        break;
    case VAR_WINTER_THANKSGIVING_UNKNOWN_BEFORE_ANN_GIFT:
        save->event_state.winter_thanksgiving_unknown_before_ann_gift = value;
        break;
    case VAR_WINTER_THANKSGIVING_GIFT_GIVEN_TO_ANN:
        save->event_state.winter_thanksgiving_gift_given_to_ann = value;
        break;
    case VAR_WINTER_THANKSGIVING_UNKNOWN_BEFORE_ELLI_GIFT:
        save->event_state.winter_thanksgiving_unknown_before_elli_gift = value;
        break;
    case VAR_WINTER_THANKSGIVING_GIFT_GIVEN_TO_ELLI:
        save->event_state.winter_thanksgiving_gift_given_to_elli = value;
        break;
    case VAR_WINTER_THANKSGIVING_UNKNOWN_BEFORE_KAREN_GIFT:
        save->event_state.winter_thanksgiving_unknown_before_karen_gift = value;
        break;
    case VAR_WINTER_THANKSGIVING_GIFT_GIVEN_TO_KAREN:
        save->event_state.winter_thanksgiving_gift_given_to_karen = value;
        break;
    case VAR_WINTER_THANKSGIVING_UNKNOWN_BEFORE_MARY_GIFT:
        save->event_state.winter_thanksgiving_unknown_before_mary_gift = value;
        break;
    case VAR_WINTER_THANKSGIVING_GIFT_GIVEN_TO_MARY:
        save->event_state.winter_thanksgiving_gift_given_to_mary = value;
        break;
    case VAR_WINTER_THANKSGIVING_FARMHOUSE_SPOUSE_GIFT_EVENT_STATE:
        save->event_state.winter_thanksgiving_farmhouse_spouse_gift_event_state = value;
        break;
    case VAR_WINTER_THANKSGIVING_GIFT_GIVEN_TO_KAI:
        save->event_state.winter_thanksgiving_gift_given_to_kai = value;
        break;
    case VAR_WINTER_THANKSGIVING_GIFT_GIVEN_TO_CLIFF:
        save->event_state.winter_thanksgiving_gift_given_to_cliff = value;
        break;
    case VAR_WINTER_THANKSGIVING_GIFT_GIVEN_TO_DOCTOR:
        save->event_state.winter_thanksgiving_gift_given_to_doctor = value;
        break;
    case VAR_WINTER_THANKSGIVING_GIFT_GIVEN_TO_RICK:
        save->event_state.winter_thanksgiving_gift_given_to_rick = value;
        break;
    case VAR_WINTER_THANKSGIVING_GIFT_GIVEN_TO_GRAY:
        save->event_state.winter_thanksgiving_gift_given_to_gray = value;
        break;
    case VAR_WINTER_THANKSGIVING_GIFT_GIVEN_TO_WON:
        save->event_state.winter_thanksgiving_gift_given_to_won = value;
        break;
    case VAR_WINTER_THANKSGIVING_GIFT_GIVEN_TO_GOURMET:
        save->event_state.winter_thanksgiving_gift_given_to_gourmet = value;
        break;
    case VAR_STARRY_NIGHT_INVITATION_MAIL_DELIVERY_EVENT_STATE:
        save->event_state.starry_night_invitation_mail_delivery_event_state = value;
        break;
    case VAR_STARRY_NIGHT_HOST:
        save->event_state.starry_night_host = value;
        break;
    case VAR_STARRY_NIGHT_POPURI_INVITATION_HANDLED:
        save->event_state.starry_night_popuri_invitation_handled = value;
        break;
    case VAR_STARRY_NIGHT_ANN_INVITATION_HANDLED:
        save->event_state.starry_night_ann_invitation_handled = value;
        break;
    case VAR_STARRY_NIGHT_ELLI_INVITATION_HANDLED:
        save->event_state.starry_night_elli_invitation_handled = value;
        break;
    case VAR_STARRY_NIGHT_KAREN_INVITATION_HANDLED:
        save->event_state.starry_night_karen_invitation_handled = value;
        break;
    case VAR_STARRY_NIGHT_MARY_INVITATION_HANDLED:
        save->event_state.starry_night_mary_invitation_handled = value;
        break;
    case VAR_STARRY_NIGHT_KAI_INVITATION_HANDLED:
        save->event_state.starry_night_kai_invitation_handled = value;
        break;
    case VAR_STARRY_NIGHT_CLIFF_INVITATION_HANDLED:
        save->event_state.starry_night_cliff_invitation_handled = value;
        break;
    case VAR_STARRY_NIGHT_DOCTOR_INVITATION_HANDLED:
        save->event_state.starry_night_doctor_invitation_handled = value;
        break;
    case VAR_STARRY_NIGHT_RICK_INVITATION_HANDLED:
        save->event_state.starry_night_rick_invitation_handled = value;
        break;
    case VAR_STARRY_NIGHT_GRAY_INVITATION_HANDLED:
        save->event_state.starry_night_gray_invitation_handled = value;
        break;
    case VAR_STARRY_NIGHT_POPURI_HOUSEHOLD_EVENT_STATE:
        save->event_state.starry_night_popuri_household_event_state = value;
        break;
    case VAR_STARRY_NIGHT_ANN_HOUSEHOLD_EVENT_STATE:
        save->event_state.starry_night_ann_household_event_state = value;
        break;
    case VAR_STARRY_NIGHT_ELLI_HOUSEHOLD_EVENT_STATE:
        save->event_state.starry_night_elli_household_event_state = value;
        break;
    case VAR_STARRY_NIGHT_KAREN_HOUSEHOLD_EVENT_STATE:
        save->event_state.starry_night_karen_household_event_state = value;
        break;
    case VAR_STARRY_NIGHT_MARY_HOUSEHOLD_EVENT_STATE:
        save->event_state.starry_night_mary_household_event_state = value;
        break;
    case VAR_STARRY_NIGHT_FARMHOUSE_SPOUSE_EVENT_STATE:
        save->event_state.starry_night_farmhouse_spouse_event_state = value;
        break;
    case VAR_STARRY_NIGHT_KAI_EVENT_STATE:
        save->event_state.starry_night_kai_event_state = value;
        break;
    case VAR_STARRY_NIGHT_CLIFF_EVENT_STATE:
        save->event_state.starry_night_cliff_event_state = value;
        break;
    case VAR_STARRY_NIGHT_DOCTOR_EVENT_STATE:
        save->event_state.starry_night_doctor_event_state = value;
        break;
    case VAR_STARRY_NIGHT_RICK_EVENT_STATE:
        save->event_state.starry_night_rick_event_state = value;
        break;
    case VAR_STARRY_NIGHT_GRAY_EVENT_STATE:
        save->event_state.starry_night_gray_event_state = value;
        break;
    case VAR_THOMAS_STOCKING_DELIVERY_EVENT_STATE:
        save->event_state.thomas_stocking_delivery_event_state = value;
        break;
    case VAR_THOMAS_STOCKING_GIFT_SELECTION:
        save->event_state.thomas_stocking_gift_selection = value;
        break;
    case VAR_NEW_YEARS_EVE_NOODLE_FESTIVAL_EVENT_STATE:
        save->event_state.new_years_eve_noodle_festival_event_state = value;
        break;
    case VAR_NEW_YEAR_SUNRISE_EVENT_STATE:
        save->event_state.new_year_sunrise_event_state = value;
        break;
    case VAR_NEW_YEAR_SUNRISE_SCENE_WRITE_MARKER:
        save->event_state.new_year_sunrise_scene_write_marker = value;
        break;
    case VAR_KAREN_INTRODUCTION_EVENT_STATE:
        save->event_state.karen_introduction_event_state = value;
        break;
    case VAR_POPURI_INTRODUCTION_EVENT_STATE:
        save->event_state.popuri_introduction_event_state = value;
        break;
    case VAR_ANN_INTRODUCTION_EVENT_STATE:
        save->event_state.ann_introduction_event_state = value;
        break;
    case VAR_MARY_INTRODUCTION_EVENT_STATE:
        save->event_state.mary_introduction_event_state = value;
        break;
    case VAR_ELLI_INTRODUCTION_EVENT_STATE:
        save->event_state.elli_introduction_event_state = value;
        break;
    case VAR_RECIPE_LEARNED_FROM_LILLIA:
        save->event_state.recipe_learned_from_lillia = value;
        break;
    case VAR_RECIPE_LEARNED_FROM_BARLEY:
        save->event_state.recipe_learned_from_barley = value;
        break;
    case VAR_RECIPE_LEARNED_FROM_SAIBARA:
        save->event_state.recipe_learned_from_saibara = value;
        break;
    case VAR_RECIPE_LEARNED_FROM_MANNA:
        save->event_state.recipe_learned_from_manna = value;
        break;
    case VAR_RECIPE_LEARNED_FROM_BASIL:
        save->event_state.recipe_learned_from_basil = value;
        break;
    case VAR_RECIPE_LEARNED_FROM_HARRIS:
        save->event_state.recipe_learned_from_harris = value;
        break;
    case VAR_RECIPE_LEARNED_FROM_ELLEN:
        save->event_state.recipe_learned_from_ellen = value;
        break;
    case VAR_RECIPE_LEARNED_FROM_SASHA:
        save->event_state.recipe_learned_from_sasha = value;
        break;
    case VAR_RECIPE_LEARNED_FROM_DOCTOR:
        save->event_state.recipe_learned_from_doctor = value;
        break;
    case VAR_RECIPE_LEARNED_FROM_CARTER:
        save->event_state.recipe_learned_from_carter = value;
        break;
    case VAR_RECIPE_LEARNED_FROM_DOUG:
        save->event_state.recipe_learned_from_doug = value;
        break;
    case VAR_RECIPE_LEARNED_FROM_KAI:
        save->event_state.recipe_learned_from_kai = value;
        break;
    case VAR_RECIPE_LEARNED_FROM_GOTZ:
        save->event_state.recipe_learned_from_gotz = value;
        break;
    case VAR_RECIPE_LEARNED_FROM_ZACK:
        save->event_state.recipe_learned_from_zack = value;
        break;
    case VAR_RECIPE_LEARNED_FROM_CHEF:
        save->event_state.recipe_learned_from_chef = value;
        break;
    case VAR_TV_CARD_COLLECTOR_CHISATO_EPISODE_INDEX:
        save->event_state.tv_card_collector_chisato_episode_index = value;
        break;
    case VAR_TV_MY_DEAR_PRINCESS_EPISODE_INDEX:
        save->event_state.tv_my_dear_princess_episode_index = value;
        break;
    case VAR_TV_DUELING_CHEFS_EPISODE_INDEX:
        save->event_state.tv_dueling_chefs_episode_index = value;
        break;
    case VAR_TV_FAIRY_AND_ME_HIS_STORY_EPISODE_INDEX:
        save->event_state.tv_fairy_and_me_his_story_episode_index = value;
        break;
    case VAR_TV_FAIRY_AND_ME_HER_STORY_EPISODE_INDEX:
        save->event_state.tv_fairy_and_me_her_story_episode_index = value;
        break;
    case VAR_TV_AARON_CHANGES_EPISODE_INDEX:
        save->event_state.tv_aaron_changes_episode_index = value;
        break;
    case VAR_TV_MECHABOT_ULTROR_EPISODE_INDEX:
        save->event_state.tv_mechabot_ultror_episode_index = value;
        break;
    case VAR_TV_MECHABOT_ULTROR_ZERO_EPISODE_INDEX:
        save->event_state.tv_mechabot_ultror_zero_episode_index = value;
        break;
    case VAR_TV_STAR_LILY_BANDIT_GIRL_EPISODE_INDEX:
        save->event_state.tv_star_lily_bandit_girl_episode_index = value;
        break;
    case VAR_TV_ST_EMERALD_ACADEMY_EPISODE_INDEX:
        save->event_state.tv_st_emerald_academy_episode_index = value;
        break;
    case VAR_TV_MINE_RESEARCH_GROUP_EPISODE_INDEX:
        save->event_state.tv_mine_research_group_episode_index = value;
        break;
    case VAR_TV_MINERAL_TOWN_FRIENDS_PROFILE_INDEX:
        save->event_state.tv_mineral_town_friends_profile_index = value;
        break;
    case VAR_TV_HARVEST_GODDESS_NUMBER_GAME_PROGRESS:
        save->event_state.tv_harvest_goddess_number_game_progress = value;
        break;
    case VAR_TV_FISHING_HOUR_SEGMENT_INDEX:
        save->event_state.tv_fishing_hour_segment_index = value;
        break;
    case VAR_GAMECUBE_LINK_VAN_DIALOGUE_PENDING:
        save->event_state.gamecube_link_van_dialogue_pending = value;
        break;
    case VAR_GAMECUBE_LINK_LOU_OR_RUBY_DIALOGUE_PENDING:
        save->event_state.gamecube_link_lou_or_ruby_dialogue_pending = value;
        break;
    case VAR_GAMECUBE_LINK_ELLEN_DIALOGUE_PENDING:
        save->event_state.gamecube_link_ellen_dialogue_pending = value;
        break;
    case VAR_GAMECUBE_LINK_BARLEY_DIALOGUE_PENDING:
        save->event_state.gamecube_link_barley_dialogue_pending = value;
        break;
    case VAR_GAMECUBE_LINK_RICK_DIALOGUE_PENDING:
        save->event_state.gamecube_link_rick_dialogue_pending = value;
        break;
    case VAR_GAMECUBE_LINK_THOMAS_DIALOGUE_PENDING:
        save->event_state.gamecube_link_thomas_dialogue_pending = value;
        break;
    case VAR_GAMECUBE_LINK_JEFF_DIALOGUE_PENDING:
        save->event_state.gamecube_link_jeff_dialogue_pending = value;
        break;
    case VAR_GAMECUBE_LINK_CARTER_DIALOGUE_PENDING:
        save->event_state.gamecube_link_carter_dialogue_pending = value;
        break;
    case VAR_GAMECUBE_LINK_GOTZ_DIALOGUE_PENDING:
        save->event_state.gamecube_link_gotz_dialogue_pending = value;
        break;
    case VAR_GAMECUBE_LINK_HARVEST_SPRITES_DIALOGUE_PENDING:
        save->event_state.gamecube_link_harvest_sprites_dialogue_pending = value;
        break;
    case VAR_GAMECUBE_LINK_THOMAS_COOKING_RECORD_DIALOGUE_PENDING:
        save->event_state.gamecube_link_thomas_cooking_record_dialogue_pending = value;
        break;
    case VAR_GAMECUBE_LINK_HARRIS_MURREY_DIALOGUE_PENDING:
        save->event_state.gamecube_link_harris_murrey_dialogue_pending = value;
        break;
    case VAR_GAMECUBE_LINK_CARTER_STRANGE_FOREST_CREATURE_DIALOGUE_PENDING:
        save->event_state.gamecube_link_carter_strange_forest_creature_dialogue_pending = value;
        break;
    case VAR_GAMECUBE_LINK_STU_VALLEY_LIZARD_DIALOGUE_PENDING:
        save->event_state.gamecube_link_stu_valley_lizard_dialogue_pending = value;
        break;
    case VAR_GAMECUBE_LINK_BASIL_TARTAN_DIALOGUE_PENDING:
        save->event_state.gamecube_link_basil_tartan_dialogue_pending = value;
        break;
    case VAR_GAMECUBE_LINK_SASHA_HUGH_TRACK_RECORD_DIALOGUE_PENDING:
        save->event_state.gamecube_link_sasha_hugh_track_record_dialogue_pending = value;
        break;
    case VAR_GAMECUBE_LINK_ZACK_TAKAKURA_DIALOGUE_PENDING:
        save->event_state.gamecube_link_zack_takakura_dialogue_pending = value;
        break;
    case VAR_GAMECUBE_LINK_JEFF_CODY_DIALOGUE_PENDING:
        save->event_state.gamecube_link_jeff_cody_dialogue_pending = value;
        break;
    case VAR_GAMECUBE_LINK_BARLEY_LAND_TURTLE_DIALOGUE_PENDING:
        save->event_state.gamecube_link_barley_land_turtle_dialogue_pending = value;
        break;
    case VAR_GAMECUBE_LINK_LILLIA_CHIHUAHUA_DIALOGUE_PENDING:
        save->event_state.gamecube_link_lillia_chihuahua_dialogue_pending = value;
        break;
    case VAR_GAMECUBE_LINK_DOUG_GRIFFIN_DIALOGUE_PENDING:
        save->event_state.gamecube_link_doug_griffin_dialogue_pending = value;
        break;
    case VAR_GAMECUBE_LINK_MAY_MOVING_TEDDY_BEAR_DIALOGUE_PENDING:
        save->event_state.gamecube_link_may_moving_teddy_bear_dialogue_pending = value;
        break;
    case VAR_GAMECUBE_LINK_RESERVED_DIALOGUE_PENDING_61:
        save->event_state.gamecube_link_reserved_dialogue_pending_61 = value;
        break;
    case VAR_GAMECUBE_LINK_RESERVED_DIALOGUE_PENDING_62:
        save->event_state.gamecube_link_reserved_dialogue_pending_62 = value;
        break;
    case VAR_GAMECUBE_LINK_RESERVED_DIALOGUE_PENDING_63:
        save->event_state.gamecube_link_reserved_dialogue_pending_63 = value;
        break;
    case VAR_GAMECUBE_LINK_RESERVED_DIALOGUE_PENDING_64:
        save->event_state.gamecube_link_reserved_dialogue_pending_64 = value;
        break;
    case VAR_GAMECUBE_LINK_RESERVED_DIALOGUE_PENDING_65:
        save->event_state.gamecube_link_reserved_dialogue_pending_65 = value;
        break;
    case VAR_GAMECUBE_LINK_RESERVED_DIALOGUE_PENDING_66:
        save->event_state.gamecube_link_reserved_dialogue_pending_66 = value;
        break;
    case VAR_GAMECUBE_LINK_RESERVED_DIALOGUE_PENDING_67:
        save->event_state.gamecube_link_reserved_dialogue_pending_67 = value;
        break;
    case VAR_GAMECUBE_LINK_RESERVED_DIALOGUE_PENDING_68:
        save->event_state.gamecube_link_reserved_dialogue_pending_68 = value;
        break;
    case VAR_GAMECUBE_LINK_VAN_ALBUM_UNLOCK_DIALOGUE_PENDING:
        save->event_state.gamecube_link_van_album_unlock_dialogue_pending = value;
        break;
    case VAR_GAMECUBE_LINK_UPDATE_IN_PROGRESS:
        save->event_state.gamecube_link_update_in_progress = value;
        break;
    case VAR_GAMECUBE_LINK_LOU_OR_RUBY_RECIPES_LEARNED:
        save->event_state.gamecube_link_lou_or_ruby_recipes_learned = value;
        break;
    case VAR_GAMECUBE_LINK_LOU_OR_RUBY_REWARD_DIALOGUES_PENDING:
        save->event_state.gamecube_link_lou_or_ruby_reward_dialogues_pending = value;
        break;
    case VAR_GAMECUBE_LINK_LOU_OR_RUBY_RECIPE_UNLOCKS_PENDING:
        save->event_state.gamecube_link_lou_or_ruby_recipe_unlocks_pending = value;
        break;
    case VAR_GAMECUBE_LINK_VAN_INTRODUCTION_AVAILABLE:
        save->event_state.gamecube_link_van_introduction_available = value;
        break;
    case VAR_GAMECUBE_LINK_LOU_OR_RUBY_INTRODUCTION_AVAILABLE:
        save->event_state.gamecube_link_lou_or_ruby_introduction_available = value;
        break;
    case VAR_GAMECUBE_LINK_HUNDRED_MILLION_G_MILESTONE_RECORDED:
        save->event_state.gamecube_link_hundred_million_g_milestone_recorded = value;
        break;
    case VAR_GAMECUBE_LINK_VILLAGER_FRIENDSHIP_MILESTONE_RECORDED:
        save->event_state.gamecube_link_villager_friendship_milestone_recorded = value;
        break;
    case VAR_GAMECUBE_LINK_ALL_CROPS_SHIPPED_MILESTONE_RECORDED:
        save->event_state.gamecube_link_all_crops_shipped_milestone_recorded = value;
        break;
    case VAR_GAMECUBE_LINK_FARM_ANIMAL_AFFECTION_MILESTONE_RECORDED:
        save->event_state.gamecube_link_farm_animal_affection_milestone_recorded = value;
        break;
    case VAR_GAMECUBE_LINK_ALL_MINERALS_SHIPPED_MILESTONE_RECORDED:
        save->event_state.gamecube_link_all_minerals_shipped_milestone_recorded = value;
        break;
    case VAR_GAMECUBE_LINK_ALL_FISH_SPECIES_CAUGHT_MILESTONE_RECORDED:
        save->event_state.gamecube_link_all_fish_species_caught_milestone_recorded = value;
        break;
    case VAR_GAMECUBE_LINK_ONE_MILLION_STEPS_MILESTONE_RECORDED:
        save->event_state.gamecube_link_one_million_steps_milestone_recorded = value;
        break;
    case VAR_GAMECUBE_LINK_FIFTY_YEARS_MILESTONE_RECORDED:
        save->event_state.gamecube_link_fifty_years_milestone_recorded = value;
        break;
    case VAR_GAMECUBE_LINK_TEN_THOUSAND_FISH_CAUGHT_MILESTONE_RECORDED:
        save->event_state.gamecube_link_ten_thousand_fish_caught_milestone_recorded = value;
        break;
    case VAR_GAMECUBE_LINK_GOLDEN_LUMBER_ON_FARM_MILESTONE_RECORDED:
        save->event_state.gamecube_link_golden_lumber_on_farm_milestone_recorded = value;
        break;
    case VAR_GAMECUBE_LINK_MOUNTAIN_AND_SEASIDE_COTTAGES_MILESTONE_RECORDED:
        save->event_state.gamecube_link_mountain_and_seaside_cottages_milestone_recorded = value;
        break;
    case VAR_GAMECUBE_LINK_MYTHIC_TOOL_MILESTONE_RECORDED:
        save->event_state.gamecube_link_mythic_tool_milestone_recorded = value;
        break;
    case VAR_GAMECUBE_LINK_TEN_FRISBEE_WINS_MILESTONE_RECORDED:
        save->event_state.gamecube_link_ten_frisbee_wins_milestone_recorded = value;
        break;
    case VAR_GAMECUBE_LINK_TEN_HORSE_RACE_WINS_MILESTONE_RECORDED:
        save->event_state.gamecube_link_ten_horse_race_wins_milestone_recorded = value;
        break;
    case VAR_GAMECUBE_LINK_TEN_CHICKEN_FESTIVAL_WINS_MILESTONE_RECORDED:
        save->event_state.gamecube_link_ten_chicken_festival_wins_milestone_recorded = value;
        break;
    case VAR_GAMECUBE_LINK_TEN_COW_FESTIVAL_WINS_MILESTONE_RECORDED:
        save->event_state.gamecube_link_ten_cow_festival_wins_milestone_recorded = value;
        break;
    case VAR_GAMECUBE_LINK_TEN_SHEEP_FESTIVAL_WINS_MILESTONE_RECORDED:
        save->event_state.gamecube_link_ten_sheep_festival_wins_milestone_recorded = value;
        break;
    case VAR_GAMECUBE_LINK_THOMAS_COOKING_RECORD_DIALOGUE_STAGE:
        save->event_state.gamecube_link_thomas_cooking_record_dialogue_stage = value;
        break;
    case VAR_GAMECUBE_LINK_LEVEL:
        save->event_state.gamecube_link_level = value;
        break;
    case VAR_JEWEL_OF_TRUTH_FROM_REFRIGERATOR_COLLECTED:
        save->event_state.jewel_of_truth_from_refrigerator_collected = value;
        break;
    case VAR_JEWEL_OF_TRUTH_FROM_HORSE_RACE_PRIZE_EXCHANGE_COLLECTED:
        save->event_state.jewel_of_truth_from_horse_race_prize_exchange_collected = value;
        break;
    case VAR_JEWEL_OF_TRUTH_PURCHASED_FROM_WON:
        save->event_state.jewel_of_truth_purchased_from_won = value;
        break;
    case VAR_JEWEL_OF_TRUTH_FROM_CALENDAR_COLLECTED:
        save->event_state.jewel_of_truth_from_calendar_collected = value;
        break;
    case VAR_JEWEL_OF_TRUTH_FROM_BOOKSHELF_COLLECTED:
        save->event_state.jewel_of_truth_from_bookshelf_collected = value;
        break;
    case VAR_JEWEL_OF_TRUTH_FROM_HARVEST_GODDESS_MATH_QUIZ_COLLECTED:
        save->event_state.jewel_of_truth_from_harvest_goddess_math_quiz_collected = value;
        break;
    case VAR_JEWEL_OF_TRUTH_FROM_DOG_HOUSE_COLLECTED:
        save->event_state.jewel_of_truth_from_dog_house_collected = value;
        break;
    case VAR_JEWEL_OF_TRUTH_FROM_STREET_LAMP_COLLECTED:
        save->event_state.jewel_of_truth_from_street_lamp_collected = value;
        break;
    case VAR_JEWEL_OF_TRUTH_FROM_WATER_TANK_COLLECTED:
        save->event_state.jewel_of_truth_from_water_tank_collected = value;
        break;
    case VAR_GAMECUBE_LINK_AWL_PLAYER_PROFILE_LEVEL:
        save->event_state.gamecube_link_awl_player_profile_level = value;
        break;
    case VAR_GAMECUBE_LINK_AWL_CHILD_PROFILE_LEVEL:
        save->event_state.gamecube_link_awl_child_profile_level = value;
        break;
    case VAR_GAMECUBE_LINK_AWL_TAKAKURA_PROFILE_LEVEL:
        save->event_state.gamecube_link_awl_takakura_profile_level = value;
        break;
    case VAR_GAMECUBE_LINK_AWL_ROMANA_PROFILE_LEVEL:
        save->event_state.gamecube_link_awl_romana_profile_level = value;
        break;
    case VAR_GAMECUBE_LINK_AWL_LUMINA_PROFILE_LEVEL:
        save->event_state.gamecube_link_awl_lumina_profile_level = value;
        break;
    case VAR_GAMECUBE_LINK_AWL_SEBASTIAN_PROFILE_LEVEL:
        save->event_state.gamecube_link_awl_sebastian_profile_level = value;
        break;
    case VAR_GAMECUBE_LINK_AWL_WALLY_PROFILE_LEVEL:
        save->event_state.gamecube_link_awl_wally_profile_level = value;
        break;
    case VAR_GAMECUBE_LINK_AWL_CHRIS_PROFILE_LEVEL:
        save->event_state.gamecube_link_awl_chris_profile_level = value;
        break;
    case VAR_GAMECUBE_LINK_AWL_HUGH_PROFILE_LEVEL:
        save->event_state.gamecube_link_awl_hugh_profile_level = value;
        break;
    case VAR_GAMECUBE_LINK_AWL_GRANT_PROFILE_LEVEL:
        save->event_state.gamecube_link_awl_grant_profile_level = value;
        break;
    case VAR_GAMECUBE_LINK_AWL_SAMANTHA_PROFILE_LEVEL:
        save->event_state.gamecube_link_awl_samantha_profile_level = value;
        break;
    case VAR_GAMECUBE_LINK_AWL_KATE_PROFILE_LEVEL:
        save->event_state.gamecube_link_awl_kate_profile_level = value;
        break;
    case VAR_GAMECUBE_LINK_AWL_GALEN_PROFILE_LEVEL:
        save->event_state.gamecube_link_awl_galen_profile_level = value;
        break;
    case VAR_GAMECUBE_LINK_AWL_NINA_PROFILE_LEVEL:
        save->event_state.gamecube_link_awl_nina_profile_level = value;
        break;
    case VAR_GAMECUBE_LINK_AWL_DARYL_PROFILE_LEVEL:
        save->event_state.gamecube_link_awl_daryl_profile_level = value;
        break;
    case VAR_GAMECUBE_LINK_AWL_GUSTAFA_PROFILE_LEVEL:
        save->event_state.gamecube_link_awl_gustafa_profile_level = value;
        break;
    case VAR_GAMECUBE_LINK_AWL_CODY_PROFILE_LEVEL:
        save->event_state.gamecube_link_awl_cody_profile_level = value;
        break;
    case VAR_GAMECUBE_LINK_AWL_KASSEY_PROFILE_LEVEL:
        save->event_state.gamecube_link_awl_kassey_profile_level = value;
        break;
    case VAR_GAMECUBE_LINK_AWL_PATRICK_PROFILE_LEVEL:
        save->event_state.gamecube_link_awl_patrick_profile_level = value;
        break;
    case VAR_GAMECUBE_LINK_AWL_MURREY_PROFILE_LEVEL:
        save->event_state.gamecube_link_awl_murrey_profile_level = value;
        break;
    case VAR_GAMECUBE_LINK_AWL_TIM_PROFILE_LEVEL:
        save->event_state.gamecube_link_awl_tim_profile_level = value;
        break;
    case VAR_GAMECUBE_LINK_AWL_LOU_OR_RUBY_PROFILE_LEVEL:
        save->event_state.gamecube_link_awl_lou_or_ruby_profile_level = value;
        break;
    case VAR_GAMECUBE_LINK_AWL_NAMI_PROFILE_LEVEL:
        save->event_state.gamecube_link_awl_nami_profile_level = value;
        break;
    case VAR_GAMECUBE_LINK_AWL_ROCK_PROFILE_LEVEL:
        save->event_state.gamecube_link_awl_rock_profile_level = value;
        break;
    case VAR_GAMECUBE_LINK_AWL_GRIFFIN_PROFILE_LEVEL:
        save->event_state.gamecube_link_awl_griffin_profile_level = value;
        break;
    case VAR_GAMECUBE_LINK_AWL_MUFFY_PROFILE_LEVEL:
        save->event_state.gamecube_link_awl_muffy_profile_level = value;
        break;
    case VAR_GAMECUBE_LINK_AWL_CARTER_PROFILE_LEVEL:
        save->event_state.gamecube_link_awl_carter_profile_level = value;
        break;
    case VAR_GAMECUBE_LINK_AWL_FLORA_PROFILE_LEVEL:
        save->event_state.gamecube_link_awl_flora_profile_level = value;
        break;
    case VAR_GAMECUBE_LINK_AWL_VESTA_PROFILE_LEVEL:
        save->event_state.gamecube_link_awl_vesta_profile_level = value;
        break;
    case VAR_GAMECUBE_LINK_AWL_MARLIN_PROFILE_LEVEL:
        save->event_state.gamecube_link_awl_marlin_profile_level = value;
        break;
    case VAR_GAMECUBE_LINK_AWL_CELIA_PROFILE_LEVEL:
        save->event_state.gamecube_link_awl_celia_profile_level = value;
        break;
    case VAR_GAMECUBE_LINK_AWL_HARDY_PROFILE_LEVEL:
        save->event_state.gamecube_link_awl_hardy_profile_level = value;
        break;
    case VAR_GAMECUBE_LINK_AWL_VAN_PROFILE_LEVEL:
        save->event_state.gamecube_link_awl_van_profile_level = value;
        break;
    case VAR_GAMECUBE_LINK_AWL_MOOKY_PROFILE_LEVEL:
        save->event_state.gamecube_link_awl_mooky_profile_level = value;
        break;
    case VAR_GAMECUBE_LINK_AWL_NAK_PROFILE_LEVEL:
        save->event_state.gamecube_link_awl_nak_profile_level = value;
        break;
    case VAR_GAMECUBE_LINK_AWL_NIC_PROFILE_LEVEL:
        save->event_state.gamecube_link_awl_nic_profile_level = value;
        break;
    case VAR_GAMECUBE_LINK_AWL_FLAK_PROFILE_LEVEL:
        save->event_state.gamecube_link_awl_flak_profile_level = value;
        break;
    case VAR_GOLDEN_LUMBER_WAS_ON_FARM_AT_DAY_START:
        save->event_state.golden_lumber_was_on_farm_at_day_start = value;
        break;
    case VAR_HARVEST_GODDESS_OFFERING_MADE_TODAY:
        save->event_state.harvest_goddess_offering_made_today = value;
        break;
    case VAR_HARVEST_GODDESS_OFFERING_REWARD_CYCLE:
        save->event_state.harvest_goddess_offering_reward_cycle = value;
        break;
    case VAR_KAPPA_CUCUMBER_OFFERING_MADE_TODAY:
        save->event_state.kappa_cucumber_offering_made_today = value;
        break;
    case VAR_KAPPA_CUCUMBER_OFFERING_REWARD_CYCLE:
        save->event_state.kappa_cucumber_offering_reward_cycle = value;
        break;
    case VAR_CHURCH_CONFESSION_USED_TODAY:
        save->event_state.church_confession_used_today = value;
        break;
    case VAR_ENTERED_FARMHOUSE_TODAY:
        save->event_state.entered_farmhouse_today = value;
        break;
    case VAR_KAPPA_MARRIAGE_BLESSING_RECEIVED:
        save->event_state.kappa_marriage_blessing_received = value;
        break;
    case VAR_SHARED_CALLED_SCRIPT_ARGUMENT:
        save->event_state.shared_called_script_argument = value;
        break;
    case VAR_RICK_KAREN_RIVAL_WEDDING_PENDING:
        save->event_state.rick_karen_rival_wedding_pending = value;
        break;
    case VAR_POPURI_KAI_RIVAL_WEDDING_PENDING:
        save->event_state.popuri_kai_rival_wedding_pending = value;
        break;
    case VAR_MARY_GRAY_RIVAL_WEDDING_PENDING:
        save->event_state.mary_gray_rival_wedding_pending = value;
        break;
    case VAR_ELLI_DOCTOR_RIVAL_WEDDING_PENDING:
        save->event_state.elli_doctor_rival_wedding_pending = value;
        break;
    case VAR_ANN_CLIFF_RIVAL_WEDDING_PENDING:
        save->event_state.ann_cliff_rival_wedding_pending = value;
        break;
    case VAR_WEDDING_ANNIVERSARIES_ELAPSED:
        save->event_state.wedding_anniversaries_elapsed = value;
        break;
    case VAR_HORSE_RACE_POWER_BERRY_OBTAINED:
        save->event_state.horse_race_power_berry_obtained = value;
        break;
    case VAR_FRISBEE_TOURNAMENT_POWER_BERRY_OBTAINED:
        save->event_state.frisbee_tournament_power_berry_obtained = value;
        break;
    case VAR_FRISBEE_TOURNAMENT_WINS:
        save->event_state.frisbee_tournament_wins = value;
        break;
    case VAR_HORSE_RACE_WINS:
        save->event_state.horse_race_wins = value;
        break;
    case VAR_CHICKEN_FESTIVAL_WINS:
        save->event_state.chicken_festival_wins = value;
        break;
    case VAR_COW_FESTIVAL_WINS:
        save->event_state.cow_festival_wins = value;
        break;
    case VAR_SHEEP_FESTIVAL_WINS:
        save->event_state.sheep_festival_wins = value;
        break;
    case VAR_COOKING_FESTIVAL_WINS:
        save->event_state.cooking_festival_wins = value;
        break;
    case VAR_SHOP_PURCHASE_CYCLE_COUNT:
        save->event_state.shop_purchase_cycle_count = value;
        break;
    case VAR_QUEEN_OF_THE_NIGHT_OFFERINGS_TOWARD_PRESSED_FLOWER:
        save->event_state.queen_of_the_night_offerings_toward_pressed_flower = value;
        break;
    case VAR_HARVEST_GODDESS_ROCK_PAPER_SCISSORS_100_WIN_ACHIEVEMENT_RECORDED:
        save->event_state.harvest_goddess_rock_paper_scissors_100_win_achievement_recorded = value;
        break;
    case VAR_HARVEST_GODDESS_NUMBER_GUESSING_100_WIN_ACHIEVEMENT_RECORDED:
        save->event_state.harvest_goddess_number_guessing_100_win_achievement_recorded = value;
        break;
    case VAR_GOURMET_LUNCH_VISIT_OCCURRED_THIS_MONTH:
        save->event_state.gourmet_lunch_visit_occurred_this_month = value;
        break;
    case VAR_GOURMET_DINNER_VISIT_OCCURRED_THIS_MONTH:
        save->event_state.gourmet_dinner_visit_occurred_this_month = value;
        break;
    case VAR_WON_PURPLE_HEART_APPLE_MIXUP_EVENT_COMPLETED:
        save->event_state.won_purple_heart_apple_mixup_event_completed = value;
        break;
    case VAR_WON_APPLE_SHUFFLE_GAME_INTRODUCED:
        save->event_state.won_apple_shuffle_game_introduced = value;
        break;
    case VAR_FARM_DEGREE_100_POINT_EVENT_RECORDED:
        save->event_state.farm_degree_100_point_event_recorded = value;
        break;
    case VAR_WON_ITEM_SELLING_SERVICE_UNLOCKED:
        save->event_state.won_item_selling_service_unlocked = value;
        break;
    case VAR_HUNDRED_QUESTION_QUIZ_SCORE_REWARD_RECEIVED:
        save->event_state.hundred_question_quiz_score_reward_received = value;
        break;
    case VAR_ALL_SEVEN_RINGS_OBTAINED:
        save->event_state.all_seven_rings_obtained = value;
        break;
    case VAR_TV_FAIRY_AND_ME_HIS_STORY_COMPLETED:
        save->event_state.tv_fairy_and_me_his_story_completed = value;
        break;
    case VAR_TV_CARD_COLLECTOR_CHISATO_COMPLETED:
        save->event_state.tv_card_collector_chisato_completed = value;
        break;
    case VAR_TV_MY_DEAR_PRINCESS_COMPLETED:
        save->event_state.tv_my_dear_princess_completed = value;
        break;
    case VAR_TV_AARON_CHANGES_COMPLETED:
        save->event_state.tv_aaron_changes_completed = value;
        break;
    case VAR_TV_MECHABOT_ULTROR_COMPLETED:
        save->event_state.tv_mechabot_ultror_completed = value;
        break;
    case VAR_TV_MECHABOT_ULTROR_ZERO_COMPLETED:
        save->event_state.tv_mechabot_ultror_zero_completed = value;
        break;
    case VAR_TV_ST_EMERALD_ACADEMY_COMPLETED:
        save->event_state.tv_st_emerald_academy_completed = value;
        break;
    case VAR_TV_STAR_LILY_BANDIT_GIRL_COMPLETED:
        save->event_state.tv_star_lily_bandit_girl_completed = value;
        break;
    case VAR_TV_FAIRY_AND_ME_HER_STORY_COMPLETED:
        save->event_state.tv_fairy_and_me_her_story_completed = value;
        break;
    case VAR_GIRLS_SLEEP_OVER_EVENT_COMPLETED:
        save->event_state.girls_sleep_over_event_completed = value;
        break;
    case VAR_EVENT_UNKNOWN_AFTER_GIRLS_SLEEP_OVER:
        save->event_state.event_unknown_after_girls_sleep_over = value;
        break;
    case VAR_POPURI_COOKING_REQUEST_STATE:
        save->event_state.popuri_cooking_request_state = value;
        break;
    case VAR_ANN_COOKING_REQUEST_STATE:
        save->event_state.ann_cooking_request_state = value;
        break;
    case VAR_ELLI_COOKING_REQUEST_STATE:
        save->event_state.elli_cooking_request_state = value;
        break;
    case VAR_KAREN_COOKING_REQUEST_STATE:
        save->event_state.karen_cooking_request_state = value;
        break;
    case VAR_MARY_COOKING_REQUEST_STATE:
        save->event_state.mary_cooking_request_state = value;
        break;
    case VAR_FISH_POND_LARGE_FISH_COUNT:
        save->event_state.fish_pond_large_fish_count = value;
        break;
    case VAR_FISH_POND_MEDIUM_FISH_COUNT:
        save->event_state.fish_pond_medium_fish_count = value;
        break;
    case VAR_FISH_POND_SMALL_FISH_COUNT:
        save->event_state.fish_pond_small_fish_count = value;
        break;
    case VAR_ANNIVERSARY_RING_OBTAINED:
        save->event_state.rings.anniversary = value;
        break;
    case VAR_TEN_MILLION_STEPS_RING_OBTAINED:
        save->event_state.rings.ten_million_steps = value;
        break;
    case VAR_BIRTHDAY_RING_OBTAINED:
        save->event_state.rings.birthday = value;
        break;
    case VAR_WEDDING_RING_OBTAINED:
        save->event_state.rings.wedding = value;
        break;
    case VAR_MAILBOX_RING_OBTAINED:
        save->event_state.rings.mailbox = value;
        break;
    case VAR_STARRY_NIGHT_RING_OBTAINED:
        save->event_state.rings.starry_night = value;
        break;
    case VAR_WINTER_THANKSGIVING_RING_OBTAINED:
        save->event_state.rings.winter_thanksgiving = value;
        break;
    }

    int const stored = VarGet(variable_id);
    switch (variable_id) {
    case VAR_RICK_BLACK_HEART_EVENT_STATE:
    case VAR_RICK_PURPLE_HEART_EVENT_STATE:
    case VAR_RICK_BLUE_HEART_EVENT_STATE:
    case VAR_RICK_YELLOW_HEART_EVENT_STATE:
    case VAR_RICK_PROPOSAL_EVENT_STATE:
    case VAR_RICK_MARRIAGE_STATE:
    case VAR_RICK_NICKNAME_EVENT_STATE:
    case VAR_KAI_BLACK_HEART_EVENT_STATE:
    case VAR_KAI_PURPLE_HEART_EVENT_STATE:
    case VAR_KAI_BLUE_HEART_EVENT_STATE:
    case VAR_KAI_YELLOW_HEART_EVENT_STATE:
    case VAR_KAI_PROPOSAL_EVENT_STATE:
    case VAR_KAI_MARRIAGE_STATE:
    case VAR_KAI_NICKNAME_EVENT_STATE:
    case VAR_CLIFF_BLACK_HEART_EVENT_STATE:
    case VAR_CLIFF_PURPLE_HEART_EVENT_STATE:
    case VAR_CLIFF_BLUE_HEART_EVENT_STATE:
    case VAR_CLIFF_YELLOW_HEART_EVENT_STATE:
    case VAR_CLIFF_PROPOSAL_EVENT_STATE:
    case VAR_CLIFF_MARRIAGE_STATE:
    case VAR_CLIFF_NICKNAME_EVENT_STATE:
    case VAR_GRAY_BLACK_HEART_EVENT_STATE:
    case VAR_GRAY_PURPLE_HEART_EVENT_STATE:
    case VAR_GRAY_BLUE_HEART_EVENT_STATE:
    case VAR_GRAY_YELLOW_HEART_EVENT_STATE:
    case VAR_GRAY_PROPOSAL_EVENT_STATE:
    case VAR_GRAY_MARRIAGE_STATE:
    case VAR_GRAY_NICKNAME_EVENT_STATE:
    case VAR_DOCTOR_BLACK_HEART_EVENT_STATE:
    case VAR_DOCTOR_PURPLE_HEART_EVENT_STATE:
    case VAR_DOCTOR_BLUE_HEART_EVENT_STATE:
    case VAR_DOCTOR_YELLOW_HEART_EVENT_STATE:
    case VAR_DOCTOR_PROPOSAL_EVENT_STATE:
    case VAR_DOCTOR_MARRIAGE_STATE:
    case VAR_DOCTOR_NICKNAME_EVENT_STATE:
    case VAR_RICK_KAREN_RIVAL_EVENT_1_STATE:
    case VAR_RICK_KAREN_RIVAL_EVENT_2_STATE:
    case VAR_RICK_KAREN_RIVAL_EVENT_3_STATE:
    case VAR_RICK_KAREN_RIVAL_EVENT_4_STATE:
    case VAR_RICK_KAREN_WEDDING_EVENT_STATE:
    case VAR_RICK_KAREN_WEDDING_POPURI_INTRO_EVENT_STATE:
    case VAR_RICK_KAREN_RIVAL_MARRIAGE_STATE:
    case VAR_POPURI_KAI_RIVAL_EVENT_1_STATE:
    case VAR_POPURI_KAI_RIVAL_EVENT_2_STATE:
    case VAR_POPURI_KAI_RIVAL_EVENT_3_STATE:
    case VAR_POPURI_KAI_RIVAL_EVENT_4_STATE:
    case VAR_POPURI_KAI_WEDDING_EVENT_STATE:
    case VAR_POPURI_KAI_RIVAL_MARRIAGE_STATE:
    case VAR_ANN_CLIFF_RIVAL_EVENT_1_STATE:
    case VAR_ANN_CLIFF_RIVAL_EVENT_2_STATE:
    case VAR_ANN_CLIFF_RIVAL_EVENT_3_STATE:
    case VAR_ANN_CLIFF_RIVAL_EVENT_4_STATE:
    case VAR_ANN_CLIFF_WEDDING_EVENT_STATE:
    case VAR_ANN_CLIFF_RIVAL_MARRIAGE_STATE:
    case VAR_MARY_GRAY_RIVAL_EVENT_1_STATE:
    case VAR_MARY_GRAY_RIVAL_EVENT_2_STATE:
    case VAR_MARY_GRAY_RIVAL_EVENT_3_STATE:
    case VAR_MARY_GRAY_RIVAL_EVENT_4_STATE:
    case VAR_MARY_GRAY_WEDDING_EVENT_STATE:
    case VAR_MARY_GRAY_RIVAL_MARRIAGE_STATE:
    case VAR_ELLI_DOCTOR_RIVAL_EVENT_1_STATE:
    case VAR_ELLI_DOCTOR_RIVAL_EVENT_2_STATE:
    case VAR_ELLI_DOCTOR_RIVAL_EVENT_3_STATE:
    case VAR_ELLI_DOCTOR_RIVAL_EVENT_4_STATE:
    case VAR_ELLI_DOCTOR_WEDDING_EVENT_STATE:
    case VAR_ELLI_DOCTOR_RIVAL_MARRIAGE_STATE:
    case VAR_TV_SHOPPING_REFRIGERATOR_DELIVERY_STATE:
    case VAR_TV_SHOPPING_SHELF_DELIVERY_STATE:
    case VAR_TV_SHOPPING_KITCHEN_DELIVERY_STATE:
    case VAR_TV_SHOPPING_CARPET_DELIVERY_STATE:
    case VAR_TV_SHOPPING_LARGE_BED_DELIVERY_STATE:
    case VAR_TV_SHOPPING_KNIFE_DELIVERY_STATE:
    case VAR_TV_SHOPPING_FRYING_PAN_DELIVERY_STATE:
    case VAR_TV_SHOPPING_POT_DELIVERY_STATE:
    case VAR_TV_SHOPPING_MIXER_DELIVERY_STATE:
    case VAR_TV_SHOPPING_WHISK_DELIVERY_STATE:
    case VAR_TV_SHOPPING_ROLLING_PIN_DELIVERY_STATE:
    case VAR_TV_SHOPPING_OVEN_DELIVERY_STATE:
    case VAR_TV_SHOPPING_SEASONING_SET_DELIVERY_STATE:
    case VAR_TV_SHOPPING_POWER_BERRY_DELIVERY_STATE:
    case VAR_TV_SHOPPING_MIRROR_DELIVERY_STATE:
    case VAR_TV_SHOPPING_CLOCK_DELIVERY_STATE:
    case VAR_KAI_ANNIVERSARY_EVENT_STATE:
    case VAR_KAI_FIFTIETH_ANNIVERSARY_GIFT_EVENT_STATE:
    case VAR_CLIFF_ANNIVERSARY_EVENT_STATE:
    case VAR_CLIFF_FIFTIETH_ANNIVERSARY_GIFT_EVENT_STATE:
    case VAR_DOCTOR_ANNIVERSARY_EVENT_STATE:
    case VAR_DOCTOR_FIFTIETH_ANNIVERSARY_GIFT_EVENT_STATE:
    case VAR_RICK_ANNIVERSARY_EVENT_STATE:
    case VAR_RICK_FIFTIETH_ANNIVERSARY_GIFT_EVENT_STATE:
    case VAR_GRAY_ANNIVERSARY_EVENT_STATE:
    case VAR_GRAY_FIFTIETH_ANNIVERSARY_GIFT_EVENT_STATE:
    case VAR_KAI_CHILD_BIRTHDAY_EVENT_STATE:
    case VAR_CLIFF_CHILD_BIRTHDAY_EVENT_STATE:
    case VAR_DOCTOR_CHILD_BIRTHDAY_EVENT_STATE:
    case VAR_RICK_CHILD_BIRTHDAY_EVENT_STATE:
    case VAR_GRAY_CHILD_BIRTHDAY_EVENT_STATE:
    case VAR_KAI_SPOUSE_BIRTHDAY_EVENT_STATE:
    case VAR_CLIFF_SPOUSE_BIRTHDAY_EVENT_STATE:
    case VAR_DOCTOR_SPOUSE_BIRTHDAY_EVENT_STATE:
    case VAR_RICK_SPOUSE_BIRTHDAY_EVENT_STATE:
    case VAR_GRAY_SPOUSE_BIRTHDAY_EVENT_STATE:
    case VAR_KAI_PLAYER_BIRTHDAY_EVENT_STATE:
    case VAR_CLIFF_PLAYER_BIRTHDAY_EVENT_STATE:
    case VAR_DOCTOR_PLAYER_BIRTHDAY_EVENT_STATE:
    case VAR_RICK_PLAYER_BIRTHDAY_EVENT_STATE:
    case VAR_GRAY_PLAYER_BIRTHDAY_EVENT_STATE:
    case VAR_KAI_PREGNANCY_EVENT_STATE:
    case VAR_CLIFF_PREGNANCY_EVENT_STATE:
    case VAR_DOCTOR_PREGNANCY_EVENT_STATE:
    case VAR_RICK_PREGNANCY_EVENT_STATE:
    case VAR_GRAY_PREGNANCY_EVENT_STATE:
    case VAR_KAI_CHILDBIRTH_EVENT_STATE:
    case VAR_CLIFF_CHILDBIRTH_EVENT_STATE:
    case VAR_DOCTOR_CHILDBIRTH_EVENT_STATE:
    case VAR_RICK_CHILDBIRTH_EVENT_STATE:
    case VAR_GRAY_CHILDBIRTH_EVENT_STATE:
    case VAR_KAI_CHILD_FIRST_STEPS_EVENT_STATE:
    case VAR_CLIFF_CHILD_FIRST_STEPS_EVENT_STATE:
    case VAR_DOCTOR_CHILD_FIRST_STEPS_EVENT_STATE:
    case VAR_RICK_CHILD_FIRST_STEPS_EVENT_STATE:
    case VAR_GRAY_CHILD_FIRST_STEPS_EVENT_STATE:
    case VAR_KAI_SPOUSE_COLLAPSE_EVENT_STATE:
    case VAR_CLIFF_SPOUSE_COLLAPSE_EVENT_STATE:
    case VAR_DOCTOR_SPOUSE_COLLAPSE_EVENT_STATE:
    case VAR_RICK_SPOUSE_COLLAPSE_EVENT_STATE:
    case VAR_GRAY_SPOUSE_COLLAPSE_EVENT_STATE:
    case VAR_KAI_CHILD_INJURY_EVENT_STATE:
    case VAR_CLIFF_CHILD_INJURY_EVENT_STATE:
    case VAR_DOCTOR_CHILD_INJURY_EVENT_STATE:
    case VAR_RICK_CHILD_INJURY_EVENT_STATE:
    case VAR_GRAY_CHILD_INJURY_EVENT_STATE:
    case VAR_BARLEY_FOAL_OFFER_EVENT_STATE:
    case VAR_BARLEY_HORSE_YEAR_EVALUATION_EVENT_STATE:
    case VAR_BARLEY_REPLACEMENT_FOAL_EVENT_STATE:
    case VAR_EVENT_GUARD_STATE_001:
    case VAR_EVENT_GUARD_STATE_002:
    case VAR_FESTIVAL_DAY_ANNOUNCEMENT_EVENT_STATE:
    case VAR_PLAYER_COLLAPSE_RECOVERY_EVENT_STATE:
    case VAR_RICK_AND_POPURI_RUSH_TO_SICK_LILLIA_EVENT_STATE:
    case VAR_LILLIA_READS_RODS_LETTER_EVENT_STATE:
    case VAR_RICK_CONFRONTS_KAI_ABOUT_POPURI_EVENT_STATE:
    case VAR_KAREN_COMFORTS_LONELY_RICK_EVENT_STATE:
    case VAR_POPURI_ASKS_KAI_FOR_NECKLACE_EVENT_STATE:
    case VAR_POPURI_PLANS_LILLIA_BIRTHDAY_GIFT_EVENT_STATE:
    case VAR_BARLEY_AND_DOUG_DISCUSS_JOANNAS_PHONE_CALL_EVENT_STATE:
    case VAR_EVENT_GUARD_STATE_003:
    case VAR_EVENT_GUARD_STATE_004:
    case VAR_MAY_PHONE_CALL_WITH_JOANNA_EVENT_STATE:
    case VAR_SAIBARA_VISITS_ELLEN_EVENT_1_STATE:
    case VAR_SAIBARA_VISITS_ELLEN_EVENT_2_STATE:
    case VAR_GRAY_AND_KAI_FRIENDSHIP_EVENT_STATE:
    case VAR_EVENT_GUARD_STATE_005:
    case VAR_DUKE_GRAPE_HARVEST_INVITATION_EVENT_STATE:
    case VAR_CLIFF_PERMANENT_WINERY_JOB_EVENT_STATE:
    case VAR_CLIFF_WINERY_EMPLOYMENT_STATUS:
    case VAR_DUKE_AND_MANNA_SECRET_DRINKING_ARGUMENT_EVENT_STATE:
    case VAR_MANNA_FLATTERS_JEFF_EVENT_STATE:
    case VAR_BASIL_LETTER_ADVICE_EVENT_STATE:
    case VAR_BASIL_PUBLISHING_AWARD_EVENT_STATE:
    case VAR_ANNA_COOKING_LESSONS_INVITATION_EVENT_STATE:
    case VAR_ANNA_COOKING_LESSON_EVENT_STATE:
    case VAR_MARY_AND_GRAY_BOOK_AND_HEALTH_EVENT_STATE:
    case VAR_MARY_MARRIED_LIFE_AND_WRITING_EVENT_STATE:
    case VAR_FARM_INTRODUCTION_AND_SHIPPING_TUTORIAL_EVENT_STATE:
    case VAR_THOMAS_RANDOM_ITEM_REQUEST_EVENT_STATE:
    case VAR_THOMAS_RANDOM_ITEM_REQUEST_DELIVERY_STATE:
    case VAR_HARRIS_AJA_LETTER_ADVICE_EVENT_STATE:
    case VAR_HARRIS_AJA_LETTER_REJECTION_FOLLOWUP_EVENT_STATE:
    case VAR_ELLEN_WHITE_FLOWER_LEGEND_EVENT_STATE:
    case VAR_ELLEN_WHITE_FLOWER_DISCOVERY_EVENT_STATE:
    case VAR_ELLEN_GRANDFATHERS_HIDDEN_LETTER_EVENT_STATE:
    case VAR_ELLEN_KNITS_STOCKING_EVENT_STATE:
    case VAR_EVENT_GUARD_STATE_006:
    case VAR_ELLI_AND_STU_PLAY_TOGETHER_EVENT_STATE:
    case VAR_WON_OFFERS_TO_BUY_JEFFS_PAINTING_EVENT_STATE:
    case VAR_JEFF_AND_SASHA_STORE_CREDIT_LESSON_EVENT_STATE:
    case VAR_MANNA_AJAS_DEPARTURE_ADVICE_FROM_FRIENDS_EVENT_STATE:
    case VAR_LILLIA_AND_SASHA_REMINISCE_ABOUT_JEFFS_MARRIAGE_EVENT_STATE:
    case VAR_KAREN_AND_DUKE_DRINKING_CONTEST_EVENT_STATE:
    case VAR_WON_AND_KAREN_FIRST_MEETING_AT_ZACKS_HOUSE_EVENT_STATE:
    case VAR_DOCTOR_REFLECTS_ON_PARENTS_AND_MEDICAL_CALLING_EVENT_STATE:
    case VAR_JEFF_BLOOD_TYPE_CORRECTION_EVENT_STATE:
    case VAR_ELLI_STUDIES_MEDICINE_FOR_ELLENS_LEGS_EVENT_STATE:
    case VAR_ELLI_TREATS_STUS_COLD_EVENT_STATE:
    case VAR_CARTER_CONFESSIONAL_DREAM_PREDICTS_GOOD_FORTUNE_EVENT_STATE:
    case VAR_CARTER_CHURCH_BACK_DOOR_MUSHROOM_SECRET_EVENT_STATE:
    case VAR_PLAYER_SNEAKS_PAST_SLEEPING_CARTER_EVENT_STATE:
    case VAR_CLIFF_COLLAPSES_IN_SNOW_EVENT_STATE:
    case VAR_CLIFF_LEAVES_MINERAL_TOWN_EVENT_STATE:
    case VAR_ANN_MOTHERS_DEATH_ANNIVERSARY_EVENT_STATE:
    case VAR_DOUG_AND_DUKE_ARGUMENT_EVENT_STATE:
    case VAR_ANN_GIVES_DOUG_BIRTHDAY_PRESENT_EVENT_STATE:
    case VAR_ANN_AND_CLIFF_SIBLING_COMPARISON_ARGUMENT_EVENT_STATE:
    case VAR_POPURI_BRINGS_CUSTOMERS_TO_KAIS_BEACH_CAFE_EVENT_STATE:
    case VAR_KAI_RETURNS_FOR_SUMMER_EVENT_STATE:
    case VAR_KAI_RETURN_GREETING_EVENT_STATE:
    case VAR_KAI_LEAVES_AFTER_SUMMER_EVENT_STATE:
    case VAR_GOTZ_LOSES_MOTIVATION_EVENT_STATE:
    case VAR_GOTZ_REGAINS_MOTIVATION_EVENT_STATE:
    case VAR_GOTZ_AND_HARRIS_PATROL_DISCUSSION_EVENT_STATE:
    case VAR_ZACK_VISITS_SICK_LILLIA_EVENT_STATE:
    case VAR_ZACK_GIVES_FISHING_ROD_EVENT_STATE:
    case VAR_ZACK_CONGRATULATES_CATCHING_EVERY_FISH_EVENT_STATE:
    case VAR_WON_INTRODUCTION_EVENT_STATE:
    case VAR_WON_APPLE_CHALLENGE_EVENT_STATE:
    case VAR_WON_VASE_PURCHASE_EVENT_STATE:
    case VAR_VAN_INTRODUCTION_EVENT_STATE:
    case VAR_EVENT_GUARD_STATE_008:
    case VAR_EVENT_GUARD_STATE_009:
    case VAR_LOU_OR_RUBY_INTRODUCTION_EVENT_STATE:
    case VAR_EVENT_GUARD_STATE_010:
    case VAR_EVENT_GUARD_STATE_011:
    case VAR_HARVEST_SPRITE_TEA_PARTY_EVENT_STATE:
    case VAR_HARVEST_GODDESS_FIRST_OFFERING_EVENT_STATE:
    case VAR_HARVEST_GODDESS_MATCHMAKING_EVENT_STATE:
    case VAR_HARVEST_GODDESS_POWER_BERRY_EVENT_STATE:
    case VAR_HARVEST_GODDESS_JEWEL_EXCHANGE_EVENT_STATE:
    case VAR_KAPPA_FIRST_CUCUMBER_OFFERING_EVENT_STATE:
    case VAR_COLLECT_POWER_BERRY_EVENT_STATE:
    case VAR_KAPPA_MYSTIC_BERRY_REWARD_EVENT_STATE:
    case VAR_KAPPA_DAILY_APPEARANCE_EVENT_STATE:
    case VAR_KAPPA_JEWEL_EXCHANGE_EVENT_STATE:
    case VAR_VILLAGE_GIRLS_COOKING_REQUEST_EVENT_STATE:
    case VAR_EVENT_GUARD_STATE_014:
    case VAR_EVENT_GUARD_STATE_015:
    case VAR_GOLDEN_LUMBER_ANGER_DIALOGUE_PHASE:
    case VAR_GOLDEN_LUMBER_ANGER_EVENT_TODAY_STATE:
    case VAR_JEWELS_OF_TRUTH_EXCHANGE_RETRY_STATE:
    case VAR_JEWELS_OF_TRUTH_REWARD_STATE:
    case VAR_SHOOTING_STAR_WISH_EVENT_STATE:
    case VAR_EVENT_GUARD_STATE_017:
    case VAR_ACHIEVEMENT_WALKED_10000_STEPS_STATE:
    case VAR_ACHIEVEMENT_WALKED_100000_STEPS_STATE:
    case VAR_ACHIEVEMENT_WALKED_1000000_STEPS_STATE:
    case VAR_ACHIEVEMENT_WALKED_10000000_STEPS_STATE:
    case VAR_ACHIEVEMENT_WALKED_100000000_STEPS_STATE:
    case VAR_ACHIEVEMENT_WALKED_1000000000_STEPS_STATE:
    case VAR_ACHIEVEMENT_SHIPPED_10000_ITEMS_STATE:
    case VAR_ACHIEVEMENT_SHIPPED_100000_ITEMS_STATE:
    case VAR_ACHIEVEMENT_SHIPPED_1000000_ITEMS_STATE:
    case VAR_ACHIEVEMENT_SHIPPED_10000000_ITEMS_STATE:
    case VAR_ACHIEVEMENT_SHIPPED_100000000_ITEMS_STATE:
    case VAR_ACHIEVEMENT_SHIPPED_1000000000_ITEMS_STATE:
    case VAR_ACHIEVEMENT_SHIPPED_EVERY_ITEM_KIND_STATE:
    case VAR_ACHIEVEMENT_CAUGHT_10000_FISH_STATE:
    case VAR_ACHIEVEMENT_CAUGHT_100000_FISH_STATE:
    case VAR_ACHIEVEMENT_CAUGHT_1000000_FISH_STATE:
    case VAR_ACHIEVEMENT_CAUGHT_10000000_FISH_STATE:
    case VAR_ACHIEVEMENT_CAUGHT_100000000_FISH_STATE:
    case VAR_ACHIEVEMENT_CAUGHT_1000000000_FISH_STATE:
    case VAR_ACHIEVEMENT_CAUGHT_EVERY_FISH_SPECIES_STATE:
    case VAR_ACHIEVEMENT_REACHED_SPRING_MINE_B100_STATE:
    case VAR_ACHIEVEMENT_REACHED_SPRING_MINE_B200_STATE:
    case VAR_ACHIEVEMENT_REACHED_SPRING_MINE_BOTTOM_STATE:
    case VAR_ACHIEVEMENT_COLLECTED_EVERY_SPRING_MINE_ITEM_STATE:
    case VAR_ACHIEVEMENT_COLLECTED_EVERY_LAKE_MINE_ITEM_STATE:
    case VAR_KAPPA_PROPOSAL_EVENT_STATE:
    case VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE:
    case VAR_KAPPA_ANNIVERSARY_EVENT_STATE:
    case VAR_KAPPA_FIFTIETH_ANNIVERSARY_GIFT_EVENT_STATE:
    case VAR_KAPPA_CHILD_BIRTHDAY_EVENT_STATE:
    case VAR_KAPPA_SPOUSE_BIRTHDAY_EVENT_STATE:
    case VAR_KAPPA_PLAYER_BIRTHDAY_EVENT_STATE:
    case VAR_KAPPA_PREGNANCY_EVENT_STATE:
    case VAR_KAPPA_CHILDBIRTH_EVENT_STATE:
    case VAR_KAPPA_CHILD_FIRST_STEPS_EVENT_STATE:
    case VAR_KAPPA_CHILD_INJURY_EVENT_STATE:
    case VAR_WON_PROPOSAL_EVENT_STATE:
    case VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE:
    case VAR_WON_ANNIVERSARY_EVENT_STATE:
    case VAR_WON_FIFTIETH_ANNIVERSARY_GIFT_EVENT_STATE:
    case VAR_WON_CHILD_BIRTHDAY_EVENT_STATE:
    case VAR_WON_SPOUSE_BIRTHDAY_EVENT_STATE:
    case VAR_WON_PLAYER_BIRTHDAY_EVENT_STATE:
    case VAR_WON_PREGNANCY_EVENT_STATE:
    case VAR_WON_CHILDBIRTH_EVENT_STATE:
    case VAR_WON_CHILD_FIRST_STEPS_EVENT_STATE:
    case VAR_WON_CHILD_INJURY_EVENT_STATE:
    case VAR_GOURMET_PROPOSAL_EVENT_STATE:
    case VAR_GOURMET_WEDDING_AND_NICKNAME_EVENT_STATE:
    case VAR_GOURMET_ANNIVERSARY_EVENT_STATE:
    case VAR_GOURMET_FIFTIETH_ANNIVERSARY_GIFT_EVENT_STATE:
    case VAR_GOURMET_CHILD_BIRTHDAY_EVENT_STATE:
    case VAR_GOURMET_SPOUSE_BIRTHDAY_EVENT_STATE:
    case VAR_GOURMET_PLAYER_BIRTHDAY_EVENT_STATE:
    case VAR_GOURMET_PREGNANCY_EVENT_STATE:
    case VAR_GOURMET_CHILDBIRTH_EVENT_STATE:
    case VAR_GOURMET_CHILD_FIRST_STEPS_EVENT_STATE:
    case VAR_GOURMET_CHILD_INJURY_EVENT_STATE:
    case VAR_EVENT_GUARD_STATE_018:
    case VAR_EVENT_GUARD_STATE_019:
    case VAR_EVENT_GUARD_STATE_020:
    case VAR_NEW_YEAR_RICE_CAKE_FESTIVAL_EVENT_STATE:
    case VAR_SPRING_HORSE_RACE_INVITATION_EVENT_STATE:
    case VAR_SPRING_HORSE_RACE_PHASE:
    case VAR_COOKING_FESTIVAL_INVITATION_EVENT_STATE:
    case VAR_COOKING_FESTIVAL_OPENING_PHASE:
    case VAR_COOKING_FESTIVAL_JUDGING_PHASE:
    case VAR_FRISBEE_TOURNAMENT_INVITATION_EVENT_STATE:
    case VAR_BEACH_DAY_FESTIVAL_PHASE:
    case VAR_CHICKEN_FESTIVAL_INVITATION_EVENT_STATE:
    case VAR_CHICKEN_FESTIVAL_PHASE:
    case VAR_COW_FESTIVAL_INVITATION_EVENT_STATE:
    case VAR_COW_FESTIVAL_PHASE:
    case VAR_FIREWORKS_FESTIVAL_PHASE:
    case VAR_MUSIC_FESTIVAL_INVITATION_EVENT_STATE:
    case VAR_MUSIC_FESTIVAL_PHASE:
    case VAR_HARVEST_FESTIVAL_INVITATION_EVENT_STATE:
    case VAR_HARVEST_FESTIVAL_PHASE:
    case VAR_MOON_VIEWING_FESTIVAL_EVENT_STATE:
    case VAR_FALL_HORSE_RACE_INVITATION_EVENT_STATE:
    case VAR_FALL_HORSE_RACE_PHASE:
    case VAR_SHEEP_FESTIVAL_INVITATION_EVENT_STATE:
    case VAR_SHEEP_FESTIVAL_PHASE:
    case VAR_PUMPKIN_FESTIVAL_MAY_TREAT_VISIT_EVENT_STATE:
    case VAR_PUMPKIN_FESTIVAL_STU_TREAT_VISIT_EVENT_STATE:
    case VAR_PUMPKIN_FESTIVAL_POPURI_TREAT_VISIT_EVENT_STATE:
    case VAR_PUMPKIN_FESTIVAL_FARMHOUSE_SPOUSE_EVENT_STATE:
    case VAR_WINTER_THANKSGIVING_UNKNOWN_BEFORE_POPURI_GIFT:
    case VAR_WINTER_THANKSGIVING_UNKNOWN_BEFORE_ANN_GIFT:
    case VAR_WINTER_THANKSGIVING_UNKNOWN_BEFORE_ELLI_GIFT:
    case VAR_WINTER_THANKSGIVING_UNKNOWN_BEFORE_KAREN_GIFT:
    case VAR_WINTER_THANKSGIVING_UNKNOWN_BEFORE_MARY_GIFT:
    case VAR_WINTER_THANKSGIVING_FARMHOUSE_SPOUSE_GIFT_EVENT_STATE:
    case VAR_STARRY_NIGHT_INVITATION_MAIL_DELIVERY_EVENT_STATE:
    case VAR_STARRY_NIGHT_POPURI_HOUSEHOLD_EVENT_STATE:
    case VAR_STARRY_NIGHT_ANN_HOUSEHOLD_EVENT_STATE:
    case VAR_STARRY_NIGHT_ELLI_HOUSEHOLD_EVENT_STATE:
    case VAR_STARRY_NIGHT_KAREN_HOUSEHOLD_EVENT_STATE:
    case VAR_STARRY_NIGHT_MARY_HOUSEHOLD_EVENT_STATE:
    case VAR_STARRY_NIGHT_FARMHOUSE_SPOUSE_EVENT_STATE:
    case VAR_STARRY_NIGHT_KAI_EVENT_STATE:
    case VAR_STARRY_NIGHT_CLIFF_EVENT_STATE:
    case VAR_STARRY_NIGHT_DOCTOR_EVENT_STATE:
    case VAR_STARRY_NIGHT_RICK_EVENT_STATE:
    case VAR_STARRY_NIGHT_GRAY_EVENT_STATE:
    case VAR_THOMAS_STOCKING_DELIVERY_EVENT_STATE:
    case VAR_NEW_YEARS_EVE_NOODLE_FESTIVAL_EVENT_STATE:
    case VAR_NEW_YEAR_SUNRISE_EVENT_STATE:
    case VAR_KAREN_INTRODUCTION_EVENT_STATE:
    case VAR_POPURI_INTRODUCTION_EVENT_STATE:
    case VAR_ANN_INTRODUCTION_EVENT_STATE:
    case VAR_MARY_INTRODUCTION_EVENT_STATE:
    case VAR_ELLI_INTRODUCTION_EVENT_STATE:
        if (stored != previous) {
            switch (stored) {
            case EVENT_LIFECYCLE_IN_PROGRESS:
                if (scene != nullptr)
                    scene->ClearTalkWindowAndHud();
                save->event_state.RegisterEventVariable(variable_id);
                break;
            case EVENT_LIFECYCLE_NOT_STARTED:
            case EVENT_LIFECYCLE_COMPLETED:
                save->event_state.RemoveEventVariable(variable_id);
                break;
            }
        }
        break;
    }
}

bool CanStoreScriptTool(ScriptEngine * engine, u32 tool_id)
{
    ToolStack & stack =
        engine->save->farmer.held_tool;

    if (stack.IsEmpty())
        return true;

    if (stack.GetTool().GetId() == tool_id && stack.GetAmount() != 0x63)
        return true;

    if (engine->save->farmer.rucksack
            .GetAvailableSpaceForTool(tool_id) != 0)
        return true;

    if (engine->save->farm.farm_house
            .tool_chest.GetAvailableSpaceFor(tool_id) != 0)
        return true;

    return false;
}

EC bool CanStoreScriptFood(ScriptEngine * engine, u32 food_id)
{
    if (IsHeldItemEmpty(&engine->save->farmer.held_item))
        return true;
    if (engine->save->farmer.rucksack.GetEmptyItemSlotCount() != 0)
        return true;
    Fridge * fridge = engine->save->farm.farm_house.GetFridge();
    if (fridge != nullptr && fridge->GetAvailableSpaceFor(food_id) != 0)
        return true;
    return false;
}

EC bool CanStoreScriptArticle(ScriptEngine * engine, u32 article_id)
{
    if (IsHeldItemEmpty(&engine->save->farmer.held_item))
        return true;
    if (engine->save->farmer.rucksack.GetEmptyItemSlotCount() != 0)
        return true;
    Shelf * shelf = engine->save->farm.farm_house.GetShelf();
    if (shelf != nullptr && shelf->GetAvailableSpaceFor(article_id) != 0)
        return true;
    return false;
}

EC bool HasScriptArticle(ScriptEngine * engine, u32 article_id)
{
    HeldItem const & held = engine->save->farmer.held_item;
    if (!IsHeldItemEmpty(&held) && held.GetKind() == HELD_ITEM_KIND_ARTICLE) {
        Article article = held.GetArticle();
        bool matches = article.GetId() == article_id;
        if (matches)
            return true;
    }
    u32 slot = engine->save->farmer.rucksack.GetFirstSlotWithArticle(article_id);
    if (slot != RUCKSACK_SLOT_NOT_FOUND)
        return true;
    Shelf * shelf = engine->save->farm.farm_house.GetShelf();
    if (shelf != nullptr && shelf->GetFirstSlotWith(article_id) != slot)
        return true;
    return false;
}

EC bool HasScriptFood(ScriptEngine * engine, u32 food_id)
{
    HeldItem const & held = engine->save->farmer.held_item;
    if (!IsHeldItemEmpty(&held) && held.GetKind() == HELD_ITEM_KIND_FOOD) {
        Food food = GetHeldFood(&held);
        bool matches = food.GetId() == food_id;
        if (matches)
            return true;
    }
    u32 slot = engine->save->farmer.rucksack.GetFirstSlotWithFood(food_id);
    if (slot != RUCKSACK_SLOT_NOT_FOUND)
        return true;
    Fridge * fridge = engine->save->farm.farm_house.GetFridge();
    if (fridge != nullptr && fridge->GetFirstSlotWith(food_id) != slot)
        return true;
    return false;
}

EC bool HasScriptTool(ScriptEngine * engine, u32 tool_id)
{
    ToolStack const & stack = engine->save->farmer.held_tool;
    if (!stack.IsEmpty()) {
        Tool tool = stack.GetTool();
        bool matches = tool.GetId() == tool_id;
        if (matches)
            return true;
    }
    GameStateSaveImage * const & saved_state = engine->save;
    u32 slot = saved_state->farmer.rucksack.GetFirstSlotWithTool(tool_id);
    if (slot != RUCKSACK_SLOT_NOT_FOUND)
        return true;
    if (saved_state->farm.farm_house.tool_chest.GetFirstSlotWith(tool_id) != slot)
        return true;
    return false;
}

EC Animal * GetScriptAnimal(ScriptEngine * engine, i32 kind, i32 index)
{
    Animal * animal = nullptr;
    switch (kind) {
    case ANIMAL_KIND_HORSE:
        animal = engine->save->farm.GetHorse();
        break;
    case ANIMAL_KIND_COW:
        if (index < static_cast<i32>(engine->save->farm.barn.GetCapacity()))
            animal = engine->save->farm.barn.GetCow(index);
        break;
    case ANIMAL_KIND_SHEEP:
        if (index < static_cast<i32>(engine->save->farm.barn.GetCapacity()))
            animal = engine->save->farm.barn.GetSheep(index);
        break;
    case ANIMAL_KIND_CHICKEN:
        if (index < static_cast<i32>(engine->save->farm.coop.GetCapacity()))
            animal = engine->save->farm.coop.GetChicken(index);
        break;
    case ANIMAL_KIND_DOG:
        animal = &engine->save->dog;
        break;
    }
    return animal;
}

char const gText_ScriptEngineUi_Error[] ALIGN(4) =
    "Error";

char const gText_ScriptEngineUi_FallbackNone[] ALIGN(4) =
#if defined(LANGUAGE_JP)
    "\x82\xC8\x82\xB5"; // "なし"
#else
    "N/A ";
#endif
