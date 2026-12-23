#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0685_FamilyEvent_Gray_ChildFirstSteps.h"

void EventScript_0685_FamilyEvent_Gray_ChildFirstSteps(void)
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
    SetEntityPosition(ENTITY_GRAY, X(360), Y(124), FACING_LEFT);
    SetEntityAnimation(ENTITY_GRAY, ANIMATION_GRAY_IDLE);
    SetEntityPosition(ENTITY_CHILD, X(180), Y(124), FACING_RIGHT);
    SetEntityAnimation(ENTITY_CHILD, ANIMATION_CHILD_WALKING_IDLE);
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_GRAY_BLUSHING);
    SetTalkNameplateCharacter(ENTITY_GRAY);
    ShowTalkHeartIndicator(ENTITY_GRAY);
    ShowTalkMessage(gText_FamilyEvent_Gray_ChildFirstSteps_GrayCallsPlayerToWatch);
    CloseTalkWindow();
    ShowEntityEmote(ENTITY_PLAYER, ENTITY_EMOTE_QUESTION, FALSE);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_GRAY_HAPPY);
    SetTalkNameplateCharacter(ENTITY_GRAY);
    ShowTalkHeartIndicator(ENTITY_GRAY);
    ShowTalkMessage(gText_FamilyEvent_Gray_ChildFirstSteps_BabyShowMommyWhatYouJust);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_CHILD_HAPPY);
    SetTalkNameplateCharacter(ENTITY_CHILD);
    ShowTalkMessage(gText_FamilyEvent_Gray_ChildFirstSteps_Mama);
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
    SetTalkPortrait(TALK_PORTRAIT_GRAY_HAPPY);
    SetTalkNameplateCharacter(ENTITY_GRAY);
    ShowTalkHeartIndicator(ENTITY_GRAY);
    ShowTalkMessage(gText_FamilyEvent_Gray_ChildFirstSteps_GrayAsksIfPlayerIsSurprised);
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
    SetTalkPortrait(TALK_PORTRAIT_GRAY_HAPPY);
    SetTalkNameplateCharacter(ENTITY_GRAY);
    ShowTalkHeartIndicator(ENTITY_GRAY);
    ShowTalkMessage(gText_FamilyEvent_Gray_ChildFirstSteps_KidsAreAmazingTheyCanMake);
    CloseTalkWindow();
    AddMarriageCandidateLove(ENTITY_GRAY, 3000);
    AddNpcFriendship(ENTITY_CHILD, 20);
    MarkNpcSpokenTo(ENTITY_GRAY);
    MarkNpcSpokenTo(ENTITY_CHILD);
    VarSet(VAR_CHILD_CAN_WALK, CHILD_WALKING_CAN_WALK);
    EnableScriptedNpcControl();
    SetEntityEventScript(ENTITY_GRAY, EventScript_0687_FamilyEvent_Gray_ChildFirstSteps_FollowupGrayDialogue);
    SetEntityEventScript(ENTITY_CHILD, EventScript_0686_FamilyEvent_Gray_ChildFirstSteps_FollowupChildDialogue);
    VarSet(VAR_GRAY_CHILD_FIRST_STEPS_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
}
