#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0673_FamilyEvent_Kai_ChildFirstSteps.h"

void EventScript_0673_FamilyEvent_Kai_ChildFirstSteps(void)
{
    ChangeMap(MAP_FARMHOUSE, X(332), Y(124));
    PlayBGM(AUDIO_START_WEAK, AUDIO_BGM_LOVE_EVENT);
    SetEntityPosition(ENTITY_PLAYER, X(332), Y(124), FACING_RIGHT);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    SetEntityPosition(ENTITY_KAI, X(360), Y(124), FACING_LEFT);
    SetEntityAnimation(ENTITY_KAI, ANIMATION_KAI_IDLE);
    SetEntityPosition(ENTITY_CHILD, X(180), Y(124), FACING_RIGHT);
    SetEntityAnimation(ENTITY_CHILD, ANIMATION_CHILD_WALKING_IDLE);
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_KAI_HAPPY);
    SetTalkNameplateCharacter(ENTITY_KAI);
    ShowTalkHeartIndicator(ENTITY_KAI);
    ShowTalkMessage(gText_FamilyEvent_Kai_ChildFirstSteps_ShowsSomethingToNickName);
    CloseTalkWindow();
    ShowEntityEmote(ENTITY_PLAYER, ENTITY_EMOTE_QUESTION, FALSE);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_KAI_HAPPY);
    SetTalkNameplateCharacter(ENTITY_KAI);
    ShowTalkHeartIndicator(ENTITY_KAI);
    ShowTalkMessage(gText_FamilyEvent_Kai_ChildFirstSteps_ComeComeHereBabyThisWay);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_CHILD_HAPPY);
    SetTalkNameplateCharacter(ENTITY_CHILD);
    ShowTalkMessage(gText_FamilyEvent_Kai_ChildFirstSteps_BabyBabbles);
    CloseTalkWindow();
    SetEntityFacing(ENTITY_PLAYER, FACING_LEFT);
    WaitFrames(60);
    SetEntityAnimation(ENTITY_CHILD, ANIMATION_CHILD_FIRST_STEPS_WALK);
    MoveEntityXTo(ENTITY_CHILD, X(245), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    ShowEntityEmote(ENTITY_PLAYER, ENTITY_EMOTE_EXCLAMATION, FALSE);
    WaitForEntityMovement(ENTITY_CHILD);
    SetEntityAnimation(ENTITY_CHILD, ANIMATION_CHILD_WALKING_IDLE);
    WaitFrames(30);
    SetEntityFacing(ENTITY_PLAYER, FACING_RIGHT);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_KAI_NORMAL);
    SetTalkNameplateCharacter(ENTITY_KAI);
    ShowTalkHeartIndicator(ENTITY_KAI);
    ShowTalkMessage(gText_FamilyEvent_Kai_ChildFirstSteps_IsntSheAmazing);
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
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_KAI_NORMAL);
    SetTalkNameplateCharacter(ENTITY_KAI);
    ShowTalkHeartIndicator(ENTITY_KAI);
    ShowTalkMessage(gText_FamilyEvent_Kai_ChildFirstSteps_SheTookHerFirstStepCan);
    SetTalkPortrait(TALK_PORTRAIT_KAI_HAPPY);
    ShowTalkMessage(gText_FamilyEvent_Kai_ChildFirstSteps_KidsGrowUpSoFastRight);
    CloseTalkWindow();
    AddMarriageCandidateLove(ENTITY_KAI, 3000);
    AddNpcFriendship(ENTITY_CHILD, 20);
    MarkNpcSpokenTo(ENTITY_KAI);
    MarkNpcSpokenTo(ENTITY_CHILD);
    VarSet(VAR_CHILD_CAN_WALK, CHILD_WALKING_CAN_WALK);
    EnableScriptedNpcControl();
    SetEntityEventScript(ENTITY_KAI, EventScript_0675_FamilyEvent_Kai_ChildFirstSteps_FollowupKaiDialogue);
    SetEntityEventScript(ENTITY_CHILD, EventScript_0674_FamilyEvent_Kai_ChildFirstSteps_FollowupChildDialogue);
    VarSet(VAR_KAI_CHILD_FIRST_STEPS_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
}
