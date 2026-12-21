#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1270_FestivalEvent_CowFestival_PlayerVictory.h"

void EventScript_1270_FestivalEvent_CowFestival_PlayerVictory(void)
{
    int unused_0, var_1;
    var_1 = GetContestAnimalIndex(ANIMAL_KIND_COW);
    SetTextVariableToAnimalName(TEXT_VARIABLE_1, ANIMAL_KIND_COW, var_1);
    ChangeMap(MAP_ROSE_SQUARE, X(220), Y(94));
    StopBGM();
    SetEntityPosition(ENTITY_BARLEY, X(220), Y(76), FACING_DOWN);
    SetEntityAnimation(ENTITY_BARLEY, ANIMATION_BARLEY_IDLE);
    SetEntityPosition(ENTITY_PLAYER, X(220), Y(94), FACING_UP);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    MoveEntityOffMap(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_1);
    MoveEntityOffMap(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_2);
    MoveEntityOffMap(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_3);
    SetEntityPosition(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0, X(200), Y(98), FACING_UP);
    SetEntityAuxRenderProfile(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0, ENTITY_AUX_RENDER_LIVESTOCK);
    SetEntityAnimation(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0, ANIMATION_COW_IDLE);
    if (GetEntityMapId(ENTITY_FARM_DOG) == MAP_ROSE_SQUARE)
    {
        SetEntityPosition(ENTITY_FARM_DOG, X(416), Y(133), FACING_DOWN);
    }
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    WaitFrames(60);
    PlaySoundSequence(AUDIO_START, AUDIO_SFX_SUCCESS);
    WaitFrames(60 * 4);
    PlayBGM(AUDIO_START_WEAK, AUDIO_BGM_ANIMAL_FESTIVAL);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_BARLEY_NORMAL);
    SetTalkNameplateCharacter(ENTITY_BARLEY);
    ShowTalkMessage(gText_FestivalEvent_CowFestival_PlayerVictory_WinnerAnnouncement);
    CloseTalkWindow();
    PlaySoundSequence(AUDIO_START, AUDIO_SFX_VICTORY);
    WaitFrames(60 * 4);
    FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    AddNpcFriendship(ENTITY_RICK, 20);
    AddNpcFriendship(ENTITY_POPURI, 20);
    AddNpcFriendship(ENTITY_BARLEY, 20);
    AddNpcFriendship(ENTITY_MAY, 20);
    AddNpcFriendship(ENTITY_BASIL, 20);
    AddNpcFriendship(ENTITY_MARY, 20);
    AddNpcFriendship(ENTITY_THOMAS, 20);
    AddNpcFriendship(ENTITY_STU, 20);
    AddNpcFriendship(ENTITY_DOCTOR, 20);
    AddNpcFriendship(ENTITY_ELLI, 20);
    AddNpcFriendship(ENTITY_CARTER, 20);
    MoveEntityOffMap(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0);
    if (VarGet(VAR_COW_FESTIVAL_WINS) < 100)
    {
        VarSet(VAR_COW_FESTIVAL_WINS, VarGet(VAR_COW_FESTIVAL_WINS) + 1);
    }
    JumpToScript(EventScript_1257_FestivalEvent_CowFestival_PostJudgingSceneSetup);
}
