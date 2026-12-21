#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0769_NPCEvent_LilliaAndSasha_ReminisceAboutJeffsMarriage.h"

void EventScript_0769_NPCEvent_LilliaAndSasha_ReminisceAboutJeffsMarriage(void)
{
    ChangeMap(MAP_POULTRY_FARM_HOUSE_1F, X(161), Y(87));
    SetEntityPosition(ENTITY_LILLIA, X(208), Y(79), FACING_LEFT);
    SetEntityAnimation(ENTITY_LILLIA, ANIMATION_LILLIA_IDLE);
    SetEntityPosition(ENTITY_SASHA, X(190), Y(79), FACING_RIGHT);
    SetEntityAnimation(ENTITY_SASHA, ANIMATION_SASHA_IDLE);
    SetEntityPosition(ENTITY_PLAYER, X(120), Y(208), FACING_UP);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_LILLIA_NORMAL);
    SetTalkNameplateCharacter(ENTITY_LILLIA);
    ShowTalkMessage(gText_NPCEvent_LilliaAndSasha_ReminisceAboutJeffsMarriage_LilliaRemarksOnSashaAndJeffsLongMarriage);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_SASHA_NORMAL);
    SetTalkNameplateCharacter(ENTITY_SASHA);
    ShowTalkMessage(gText_NPCEvent_LilliaAndSasha_ReminisceAboutJeffsMarriage_SashaConfirmsLongMarriage);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_LILLIA_NORMAL);
    SetTalkNameplateCharacter(ENTITY_LILLIA);
    ShowTalkMessage(gText_NPCEvent_LilliaAndSasha_ReminisceAboutJeffsMarriage_LilliaRecallsSashaAndJeffWereChildhoodFriends);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_SASHA_NORMAL);
    SetTalkNameplateCharacter(ENTITY_SASHA);
    ShowTalkMessage(gText_NPCEvent_LilliaAndSasha_ReminisceAboutJeffsMarriage_SashaRecallsJeffAlwaysDependedOnHer);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_LILLIA_NORMAL);
    SetTalkNameplateCharacter(ENTITY_LILLIA);
    ShowTalkMessage(gText_NPCEvent_LilliaAndSasha_ReminisceAboutJeffsMarriage_LilliaRecallsJeffAlwaysStayedBehindSasha);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_SASHA_HAPPY);
    SetTalkNameplateCharacter(ENTITY_SASHA);
    ShowTalkMessage(gText_NPCEvent_LilliaAndSasha_ReminisceAboutJeffsMarriage_SashaRecallsJeffHidingBehindHerWhenScared);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_LILLIA_HAPPY);
    SetTalkNameplateCharacter(ENTITY_LILLIA);
    ShowTalkMessage(gText_NPCEvent_LilliaAndSasha_ReminisceAboutJeffsMarriage_LilliaRecallsSashaProtectingJeffFromDuke);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_SASHA_HAPPY);
    SetTalkNameplateCharacter(ENTITY_SASHA);
    ShowTalkMessage(gText_NPCEvent_LilliaAndSasha_ReminisceAboutJeffsMarriage_SashaRecallsStandingUpToDukeForJeff);
    SetTalkPortrait(TALK_PORTRAIT_SASHA_NORMAL);
    ShowTalkMessage(gText_NPCEvent_LilliaAndSasha_ReminisceAboutJeffsMarriage_SashaAppreciatesJeffAsHusbandAndFather);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_LILLIA_HAPPY);
    SetTalkNameplateCharacter(ENTITY_LILLIA);
    ShowTalkMessage(gText_NPCEvent_LilliaAndSasha_ReminisceAboutJeffsMarriage_LilliaTeasesSashaForSentimentalStory);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_SASHA_HAPPY);
    SetTalkNameplateCharacter(ENTITY_SASHA);
    ShowTalkMessage(gText_NPCEvent_LilliaAndSasha_ReminisceAboutJeffsMarriage_SashaRespondsToLilliasTeasing);
    CloseTalkWindow();
    EnableScriptedNpcControl();
    PanCameraTo(X(120), Y(208), CAMERA_MOVE_SPEED_NOMINAL_2_PIXELS_PER_UPDATE);
    WaitForCameraMovement();
    VarSet(VAR_LILLIA_AND_SASHA_REMINISCE_ABOUT_JEFFS_MARRIAGE_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
    SetEntityEventScript(ENTITY_SASHA, EventScript_0771_NPCEvent_LilliaAndSasha_ReminisceAboutJeffsMarriage_FollowupSashaDialogue);
    SetEntityEventScript(ENTITY_LILLIA, EventScript_0770_NPCEvent_LilliaAndSasha_ReminisceAboutJeffsMarriage_FollowupLilliaDialogue);
}
