#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0712_NPCEvent_Rick_ConfrontsKaiAboutPopuri.h"

void EventScript_0712_NPCEvent_Rick_ConfrontsKaiAboutPopuri(void)
{
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    SetEntityPosition(ENTITY_KAI, X(104), Y(128), FACING_DOWN);
    SetEntityAnimation(ENTITY_KAI, ANIMATION_KAI_IDLE);
    PanCameraTo(X(92), Y(128), CAMERA_MOVE_SPEED_NOMINAL_2_PIXELS_PER_UPDATE);
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    WaitForCameraMovement();
    WaitFrames(30);
    SetEntityPosition(ENTITY_RICK, X(80), Y(264), FACING_UP);
    SetEntityAnimation(ENTITY_RICK, ANIMATION_RICK_WALK);
    MoveEntityYTo(ENTITY_RICK, Y(128), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_RICK);
    SetEntityFacing(ENTITY_KAI, FACING_LEFT);
    SetEntityFacing(ENTITY_RICK, FACING_RIGHT);
    SetEntityAnimation(ENTITY_RICK, ANIMATION_RICK_IDLE);
    ShowEntityEmote(ENTITY_RICK, ENTITY_EMOTE_ANGRY, FALSE);
    ShowEntityEmote(ENTITY_KAI, ENTITY_EMOTE_AFRAID, FALSE);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_KAI_SURPRISED);
    SetTalkNameplateCharacter(ENTITY_KAI);
    ShowTalkMessage(gText_NPCEvent_Rick_ConfrontsKaiAboutPopuri_KaiChallengesRick);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_RICK_ANGRY);
    SetTalkNameplateCharacter(ENTITY_RICK);
    ShowTalkMessage(gText_NPCEvent_Rick_ConfrontsKaiAboutPopuri_RickWarnsKaiAwayFromPopuri);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_KAI_SURPRISED);
    SetTalkNameplateCharacter(ENTITY_KAI);
    ShowTalkMessage(gText_NPCEvent_Rick_ConfrontsKaiAboutPopuri_KaiQuestionsRicksAuthority);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_RICK_ANGRY);
    SetTalkNameplateCharacter(ENTITY_RICK);
    ShowTalkMessage(gText_NPCEvent_Rick_ConfrontsKaiAboutPopuri_RickIdentifiesAsProtectiveBrother);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_KAI_AFRAID);
    SetTalkNameplateCharacter(ENTITY_KAI);
    ShowTalkMessage(gText_NPCEvent_Rick_ConfrontsKaiAboutPopuri_KaiDefendsPopurisIndependence);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_RICK_ANGRY);
    SetTalkNameplateCharacter(ENTITY_RICK);
    ShowTalkMessage(gText_NPCEvent_Rick_ConfrontsKaiAboutPopuri_RickClaimsBrotherKnowsBest);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_KAI_AFRAID);
    SetTalkNameplateCharacter(ENTITY_KAI);
    ShowTalkMessage(gText_NPCEvent_Rick_ConfrontsKaiAboutPopuri_KaiPitiesPopuriForControllingBrother);
    CloseTalkWindow();
    ShowEntityEmote(ENTITY_RICK, ENTITY_EMOTE_ANGRY, FALSE);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_RICK_BLUSHING);
    SetTalkNameplateCharacter(ENTITY_RICK);
    ShowTalkMessage(gText_NPCEvent_Rick_ConfrontsKaiAboutPopuri_RickDemandsKaiRetractHisInsult);
    SetTalkPortrait(TALK_PORTRAIT_RICK_ANGRY);
    ShowTalkMessage(gText_NPCEvent_Rick_ConfrontsKaiAboutPopuri_RickForbidsKaiSeeingPopuri);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_KAI_NORMAL);
    SetTalkNameplateCharacter(ENTITY_KAI);
    ShowTalkMessage(gText_NPCEvent_Rick_ConfrontsKaiAboutPopuri_KaiChallengesBanIfPopuriVisits);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_RICK_ANGRY);
    SetTalkNameplateCharacter(ENTITY_RICK);
    ShowTalkMessage(gText_NPCEvent_Rick_ConfrontsKaiAboutPopuri_RickGrowlsInFrustration);
    CloseTalkWindow();
    ShowEntityEmote(ENTITY_RICK, ENTITY_EMOTE_ANGRY, TRUE);
    SetEntityPosition(ENTITY_RICK, X(80), Y(128), FACING_DOWN);
    SetEntityAnimation(ENTITY_RICK, ANIMATION_RICK_WALK);
    MoveEntityYTo(ENTITY_RICK, Y(264), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_RICK);
    MoveEntityOffMap(ENTITY_RICK);
    PanCameraTo(X(24), Y(280), CAMERA_MOVE_SPEED_NOMINAL_2_PIXELS_PER_UPDATE);
    WaitForCameraMovement();
    VarSet(VAR_RICK_CONFRONTS_KAI_ABOUT_POPURI_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
    return;
}
