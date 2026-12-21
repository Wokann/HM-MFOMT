#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0922_FamilyEvent_Gourmet_MonthlyDinnerVisit.h"

void EventScript_0922_FamilyEvent_Gourmet_MonthlyDinnerVisit(void)
{
    int var_0, var_1;
    ChangeMap(MAP_FARMHOUSE, X(304), Y(208));
    SetEntityPosition(ENTITY_PLAYER, X(304), Y(208), FACING_UP);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    SetEntityPosition(ENTITY_GOURMET, X(264), Y(116), FACING_RIGHT);
    SetEntityAnimation(ENTITY_GOURMET, ANIMATION_GOURMET_IDLE);
    var_0 = RandomIntInclusive(76, 170);
    CreateEventIcon(EVENT_ICON_SLOT_0, X(288), Y(112), EVENT_ICON_LAYER_HIGH_PRIORITY, GetFoodIconId(var_0));
    var_1 = RandomIntInclusive(76, 170);
    CreateEventIcon(EVENT_ICON_SLOT_1, X(304), Y(112), EVENT_ICON_LAYER_HIGH_PRIORITY, GetFoodIconId(var_1));
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    ShowEntityEmote(ENTITY_GOURMET, ENTITY_EMOTE_EXCLAMATION, FALSE);
    SetEntityFacing(ENTITY_GOURMET, FACING_DOWN);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_GOURMET_HAPPY);
    SetTalkNameplateCharacter(ENTITY_GOURMET);
    ShowTalkMessage(gText_FamilyEvent_Gourmet_MonthlyDinnerVisit_GourmetServesDinnerForPlayer);
    CloseTalkWindow();
    FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    WaitFrames(60);
    ChangePlayerStaminaAndFatigue(50, NEG(20));
    RemoveEventIcon(EVENT_ICON_SLOT_0);
    RemoveEventIcon(EVENT_ICON_SLOT_1);
    SetEntityPosition(ENTITY_PLAYER, X(327), Y(118), FACING_LEFT);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    SetEntityFacing(ENTITY_GOURMET, FACING_RIGHT);
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_GOURMET_ANGRY);
    SetTalkNameplateCharacter(ENTITY_GOURMET);
    ShowTalkMessage(gText_FamilyEvent_Gourmet_MonthlyDinnerVisit_GourmetFinishesDinnerAndSendsPlayerOutsideToClean);
    CloseTalkWindow();
    FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    ChangeMap(MAP_FARM, X(228), Y(120));
    SetEntityPosition(ENTITY_PLAYER, X(228), Y(120), FACING_DOWN);
    PlaySoundSequence(AUDIO_START, AUDIO_SFX_CLOSE_DOOR);
    MarkNpcSpokenTo(ENTITY_GOURMET);
    VarSet(VAR_GOURMET_DINNER_VISIT_OCCURRED_THIS_MONTH, TRUE);
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
}
