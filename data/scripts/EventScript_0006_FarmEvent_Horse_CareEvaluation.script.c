#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0006_FarmEvent_Horse_CareEvaluation.h"

void EventScript_0006_FarmEvent_Horse_CareEvaluation(void)
{
    int var_0;
    SetEntityPosition(ENTITY_PLAYER, X(228), Y(120), FACING_DOWN);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    SetEntityPosition(ENTITY_BARLEY, X(228), Y(145), FACING_UP);
    SetEntityAnimation(ENTITY_BARLEY, ANIMATION_BARLEY_IDLE);
    SetEntityPosition(ENTITY_FARM_HORSE, X(0), Y(0), FACING_UP);
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    SetTextVariableToAnimalName(TEXT_VARIABLE_1, ANIMAL_KIND_HORSE, ANIMAL_PET_INDEX_ARGUMENT_IGNORED_ZERO);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_BARLEY_NORMAL);
    SetTalkNameplateCharacter(ENTITY_BARLEY);
    ShowTalkMessage(gText_FarmEvent_Horse_CareEvaluation_Barley_ArrivesToInspectHorse);
    CloseTalkWindow();
    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_LOWER_HEAD);
    WaitFrames(60);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    WaitFrames(30);
    FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    ChangeMap(MAP_HORSE_STABLE, X(68), Y(124));
    SetEntityPosition(ENTITY_PLAYER, X(68), Y(124), FACING_UP);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    SetEntityPosition(ENTITY_BARLEY, X(90), Y(124), FACING_UP);
    SetEntityAnimation(ENTITY_BARLEY, ANIMATION_BARLEY_IDLE);
    SetEntityPosition(ENTITY_FARM_HORSE, X(83), Y(76), FACING_DOWN);
    SetEntityAnimation(ENTITY_FARM_HORSE, ANIMATION_FARM_HORSE_IDLE);
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    var_0 = VarGet(VAR_HORSE_AFFECTION);
    if (var_0 >= 100)
    {
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_BARLEY_NORMAL);
        SetTalkNameplateCharacter(ENTITY_BARLEY);
        ShowTalkMessage(gText_FarmEvent_Horse_CareEvaluation_Barley_Hesitates);
        ClearTalkPortrait();
        SetTalkPortrait(TALK_PORTRAIT_BARLEY_HAPPY);
        ShowTalkMessage(gText_FarmEvent_Horse_CareEvaluation_Barley_PraisesHorseCare);
        CloseTalkWindow();
        FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
        ChangeMap(MAP_FARM, X(316), Y(116));
        SetEntityPosition(ENTITY_PLAYER, X(316), Y(116), FACING_RIGHT);
        if (IsPlayerHoldingNothing() == TRUE)
        {
            SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
        }
        else
        {
            SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
        }
        SetEntityPosition(ENTITY_BARLEY, X(342), Y(116), FACING_LEFT);
        SetEntityAnimation(ENTITY_BARLEY, ANIMATION_BARLEY_IDLE);
        FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_BARLEY_NORMAL);
        SetTalkNameplateCharacter(ENTITY_BARLEY);
        ShowTalkMessage(gText_FarmEvent_Horse_CareEvaluation_Barley_AwardsHorseOwnership);
        CloseTalkWindow();
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_LOWER_HEAD);
        WaitFrames(60);
        if (IsPlayerHoldingNothing() == TRUE)
        {
            SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
        }
        else
        {
            SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
        }
        SetEntityFacing(ENTITY_BARLEY, FACING_UP);
        SetEntityFacing(ENTITY_PLAYER, FACING_UP);
        SetEntityAnimation(ENTITY_BARLEY, ANIMATION_BARLEY_WALK);
        MoveEntityYTo(ENTITY_BARLEY, Y(0), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
        WaitForEntityMovement(ENTITY_BARLEY);
        MoveEntityOffMap(ENTITY_BARLEY);
        SetEntityFacing(ENTITY_PLAYER, FACING_DOWN);
        AddNpcFriendship(ENTITY_BARLEY, 10);
        VarSet(VAR_BARLEY_HORSE_YEAR_EVALUATION_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
    }
    else
    {
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_BARLEY_NORMAL);
        SetTalkNameplateCharacter(ENTITY_BARLEY);
        ShowTalkMessage(gText_FarmEvent_Horse_CareEvaluation_Barley_Hesitates);
        ClearTalkPortrait();
        SetTalkPortrait(TALK_PORTRAIT_BARLEY_ANGRY);
        ShowTalkMessage(gText_FarmEvent_Horse_CareEvaluation_Barley_ReclaimsNeglectedHorse);
        CloseTalkWindow();
        FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
        ChangeMap(MAP_FARM, X(316), Y(116));
        SetEntityPosition(ENTITY_PLAYER, X(316), Y(116), FACING_RIGHT);
        if (IsPlayerHoldingNothing() == TRUE)
        {
            SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
        }
        else
        {
            SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
        }
        SetEntityPosition(ENTITY_BARLEY, X(342), Y(116), FACING_LEFT);
        SetEntityAnimation(ENTITY_BARLEY, ANIMATION_BARLEY_IDLE);
        SetEntityPosition(ENTITY_FARM_HORSE, X(366), Y(116), FACING_LEFT);
        SetEntityAnimation(ENTITY_FARM_HORSE, ANIMATION_FARM_HORSE_IDLE);
        FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_BARLEY_ANGRY);
        SetTalkNameplateCharacter(ENTITY_BARLEY);
        ShowTalkMessage(gText_FarmEvent_Horse_CareEvaluation_Barley_TakesHorseHome);
        CloseTalkWindow();
        SetEntityFacing(ENTITY_BARLEY, FACING_UP);
        SetEntityFacing(ENTITY_FARM_HORSE, FACING_UP);
        SetEntityAnimation(ENTITY_BARLEY, ANIMATION_BARLEY_WALK);
        SetEntityAnimation(ENTITY_FARM_HORSE, ANIMATION_FARM_HORSE_WALK);
        MoveEntityYTo(ENTITY_BARLEY, Y(0), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
        MoveEntityYTo(ENTITY_FARM_HORSE, Y(0), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
        WaitForEntityMovement(ENTITY_BARLEY);
        WaitForEntityMovement(ENTITY_FARM_HORSE);
        MoveEntityOffMap(ENTITY_BARLEY);
        MoveEntityOffMap(ENTITY_FARM_HORSE);
        AddNpcFriendship(ENTITY_BARLEY, NEG(10));
        RemoveFarmHorse(FALSE, 0);
        VarSet(VAR_BARLEY_HORSE_YEAR_EVALUATION_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
    }
}
