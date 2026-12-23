#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0676_FamilyEvent_Cliff_ChildFirstSteps.h"

void EventScript_0676_FamilyEvent_Cliff_ChildFirstSteps(void)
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
    SetEntityPosition(ENTITY_CLIFF, X(360), Y(124), FACING_LEFT);
    SetEntityAnimation(ENTITY_CLIFF, ANIMATION_CLIFF_IDLE);
    SetEntityPosition(ENTITY_CHILD, X(180), Y(124), FACING_RIGHT);
    SetEntityAnimation(ENTITY_CHILD, ANIMATION_CHILD_WALKING_IDLE);
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_CLIFF_HAPPY);
    SetTalkNameplateCharacter(ENTITY_CLIFF);
    ShowTalkHeartIndicator(ENTITY_CLIFF);
    ShowTalkMessage(gText_FamilyEvent_Cliff_ChildFirstSteps_ComeHereAndTakeALook);
    CloseTalkWindow();
    ShowEntityEmote(ENTITY_PLAYER, ENTITY_EMOTE_QUESTION, FALSE);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_CLIFF_HAPPY);
    SetTalkNameplateCharacter(ENTITY_CLIFF);
    ShowTalkHeartIndicator(ENTITY_CLIFF);
    ShowTalkMessage(gText_FamilyEvent_Cliff_ChildFirstSteps_BabyShowMommyWhatYouJust);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_CHILD_HAPPY);
    SetTalkNameplateCharacter(ENTITY_CHILD);
    ShowTalkMessage(gText_FamilyEvent_Cliff_ChildFirstSteps_BabyBabbles);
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
    SetTalkPortrait(TALK_PORTRAIT_CLIFF_NORMAL);
    SetTalkNameplateCharacter(ENTITY_CLIFF);
    ShowTalkHeartIndicator(ENTITY_CLIFF);
    ShowTalkMessage(gText_FamilyEvent_Cliff_ChildFirstSteps_IsntSheAmazing);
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
    SetTalkPortrait(TALK_PORTRAIT_CLIFF_NORMAL);
    SetTalkNameplateCharacter(ENTITY_CLIFF);
    ShowTalkHeartIndicator(ENTITY_CLIFF);
    ShowTalkMessage(gText_FamilyEvent_Cliff_ChildFirstSteps_IWokeUpThisMorningAnd);
    SetTalkPortrait(TALK_PORTRAIT_CLIFF_HAPPY);
    ShowTalkMessage(gText_FamilyEvent_Cliff_ChildFirstSteps_ThisFeelingICantPutInto);
    CloseTalkWindow();
    AddMarriageCandidateLove(ENTITY_CLIFF, 3000);
    AddNpcFriendship(ENTITY_CHILD, 20);
    MarkNpcSpokenTo(ENTITY_CLIFF);
    MarkNpcSpokenTo(ENTITY_CHILD);
    VarSet(VAR_CHILD_CAN_WALK, CHILD_WALKING_CAN_WALK);
    EnableScriptedNpcControl();
    SetEntityEventScript(ENTITY_CLIFF, EventScript_0678_FamilyEvent_Cliff_ChildFirstSteps_FollowupCliffDialogue);
    SetEntityEventScript(ENTITY_CHILD, EventScript_0677_FamilyEvent_Cliff_ChildFirstSteps_FollowupChildDialogue);
    VarSet(VAR_CLIFF_CHILD_FIRST_STEPS_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
}
