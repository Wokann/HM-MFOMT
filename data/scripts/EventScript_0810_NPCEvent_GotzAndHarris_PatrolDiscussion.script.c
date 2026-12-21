#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0810_NPCEvent_GotzAndHarris_PatrolDiscussion.h"

void EventScript_0810_NPCEvent_GotzAndHarris_PatrolDiscussion(void)
{
    EnableScriptedNpcControl();
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    SetEntityPosition(ENTITY_GOTZ, X(120), Y(80), FACING_LEFT);
    SetEntityAnimation(ENTITY_GOTZ, ANIMATION_GOTZ_IDLE);
    SetEntityPosition(ENTITY_HARRIS, X(100), Y(80), FACING_RIGHT);
    SetEntityAnimation(ENTITY_HARRIS, ANIMATION_HARRIS_IDLE);
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    PanCameraTo(X(120), Y(100), CAMERA_MOVE_SPEED_NOMINAL_2_PIXELS_PER_UPDATE);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WALK_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WALK_HOLDING_ITEM);
    }
    MoveEntityYTo(ENTITY_PLAYER, Y(100), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_PLAYER);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_GOTZ_HAPPY);
    SetTalkNameplateCharacter(ENTITY_GOTZ);
    ShowTalkMessage(gText_NPCEvent_GotzAndHarris_PatrolDiscussion_GotzAsksAboutHarrisPatrol);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_HARRIS_HAPPY);
    SetTalkNameplateCharacter(ENTITY_HARRIS);
    ShowTalkMessage(gText_NPCEvent_GotzAndHarris_PatrolDiscussion_HarrisReportsTownIsSafe);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_GOTZ_NORMAL);
    SetTalkNameplateCharacter(ENTITY_GOTZ);
    ShowTalkMessage(gText_NPCEvent_GotzAndHarris_PatrolDiscussion_GotzReportsMountainIsSafe);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_HARRIS_AFRAID);
    SetTalkNameplateCharacter(ENTITY_HARRIS);
    ShowTalkMessage(gText_NPCEvent_GotzAndHarris_PatrolDiscussion_HarrisThanksGotzForPatrollingMountain);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_GOTZ_NORMAL);
    SetTalkNameplateCharacter(ENTITY_GOTZ);
    ShowTalkMessage(gText_NPCEvent_GotzAndHarris_PatrolDiscussion_GotzExplainsHeKnowsMountainAndVolunteered);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_HARRIS_AFRAID);
    SetTalkNameplateCharacter(ENTITY_HARRIS);
    ShowTalkMessage(gText_NPCEvent_GotzAndHarris_PatrolDiscussion_HarrisMentionsDeathOfGotzWifeAndDaughter);
    CloseTalkWindow();
    ShowEntityEmote(ENTITY_GOTZ, ENTITY_EMOTE_THINKING, FALSE);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_GOTZ_NORMAL);
    SetTalkNameplateCharacter(ENTITY_GOTZ);
    ShowTalkMessage(gText_NPCEvent_GotzAndHarris_PatrolDiscussion_GotzExplainsPatrolHonorsHisFamily);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_HARRIS_NORMAL);
    SetTalkNameplateCharacter(ENTITY_HARRIS);
    ShowTalkMessage(gText_NPCEvent_GotzAndHarris_PatrolDiscussion_HarrisAgreesTheyCanRestPeacefully);
    CloseTalkWindow();
    EnableScriptedNpcControl();
    VarSet(VAR_GOTZ_AND_HARRIS_PATROL_DISCUSSION_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
    SetEntityEventScript(ENTITY_GOTZ, EventScript_0812_NPCEvent_GotzAndHarris_PatrolDiscussion_FollowupGotzDialogue);
    SetEntityEventScript(ENTITY_HARRIS, EventScript_0811_NPCEvent_GotzAndHarris_PatrolDiscussion_FollowupHarrisDialogue);
    return;
}
