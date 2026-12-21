#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0941_RivalEvent_RickAndKaren_01_BlackHeart_RodsDepartureDiscussion.h"

void EventScript_0941_RivalEvent_RickAndKaren_01_BlackHeart_RodsDepartureDiscussion(void)
{
    ChangeMap(MAP_MOTHERS_HILL_MIDDLE, X(900), Y(350));
    PlayBGM(AUDIO_START_WEAK, AUDIO_BGM_RIVAL_EVENT);
    VarSet(VAR_RICK_KAREN_RIVAL_EVENT_1_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
    SetEntityPosition(ENTITY_PLAYER, X(900), Y(350), FACING_DOWN);
    if (IsPlayerHoldingNothing())
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    SetEntityPosition(ENTITY_KAREN, X(1162), Y(480), FACING_LEFT);
    SetEntityPosition(ENTITY_RICK, X(1162), Y(480), FACING_LEFT);
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    PanCameraTo(X(1020), Y(468), CAMERA_MOVE_SPEED_NOMINAL_2_PIXELS_PER_UPDATE);
    WaitForCameraMovement();
    SetEntityAnimation(ENTITY_KAREN, ANIMATION_KAREN_WALK);
    MoveEntityXTo(ENTITY_KAREN, X(1020), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_KAREN);
    SetEntityAnimation(ENTITY_KAREN, ANIMATION_KAREN_IDLE);
    SetEntityFacing(ENTITY_KAREN, FACING_UP);
    SetEntityAnimation(ENTITY_KAREN, ANIMATION_KAREN_WALK);
    MoveEntityYTo(ENTITY_KAREN, Y(428), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_KAREN);
    SetEntityAnimation(ENTITY_KAREN, ANIMATION_KAREN_IDLE);
    SetEntityAnimation(ENTITY_RICK, ANIMATION_RICK_WALK);
    MoveEntityXTo(ENTITY_RICK, X(1020), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_RICK);
    SetEntityAnimation(ENTITY_RICK, ANIMATION_RICK_IDLE);
    SetEntityFacing(ENTITY_RICK, FACING_UP);
    SetEntityAnimation(ENTITY_RICK, ANIMATION_RICK_WALK);
    MoveEntityYTo(ENTITY_RICK, Y(468), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_RICK);
    SetEntityAnimation(ENTITY_RICK, ANIMATION_RICK_IDLE);
    SetEntityFacing(ENTITY_KAREN, FACING_DOWN);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_KAREN_NORMAL);
    SetTalkNameplateCharacter(ENTITY_KAREN);
    ShowTalkMessage(gText_RivalEvent_RickAndKaren_01_BlackHeart_RodsDepartureDiscussion_KarenAsksWhetherRickHeardFromRod);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_RICK_SURPRISED);
    SetTalkNameplateCharacter(ENTITY_RICK);
    ShowTalkMessage(gText_RivalEvent_RickAndKaren_01_BlackHeart_RodsDepartureDiscussion_RickSaysHeHasNotHeardFromRod);
    SetTalkPortrait(TALK_PORTRAIT_RICK_ANGRY);
    SetTalkNameplateCharacter(ENTITY_RICK);
    ShowTalkMessage(gText_RivalEvent_RickAndKaren_01_BlackHeart_RodsDepartureDiscussion_RickResentsRodLeavingLillia);
    CloseTalkWindow();
    ShowEntityEmote(ENTITY_RICK, ENTITY_EMOTE_ANGRY, FALSE);
    WaitFrames(60);
    SetEntityFacing(ENTITY_KAREN, FACING_UP);
    WaitFrames(30);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_KAREN_NORMAL);
    SetTalkNameplateCharacter(ENTITY_KAREN);
    ShowTalkMessage(gText_RivalEvent_RickAndKaren_01_BlackHeart_RodsDepartureDiscussion_KarenExplainsRodLeftToFindCureForLillia);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_RICK_NORMAL);
    SetTalkNameplateCharacter(ENTITY_RICK);
    ShowTalkMessage(gText_RivalEvent_RickAndKaren_01_BlackHeart_RodsDepartureDiscussion_RickAcceptsKarensPoint);
    CloseTalkWindow();
    SetEntityFacing(ENTITY_KAREN, FACING_DOWN);
    WaitFrames(30);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_KAREN_HAPPY);
    SetTalkNameplateCharacter(ENTITY_KAREN);
    ShowTalkMessage(gText_RivalEvent_RickAndKaren_01_BlackHeart_RodsDepartureDiscussion_KarenSaysTheyMustSupportLilliaAndPopuri);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_RICK_HAPPY);
    SetTalkNameplateCharacter(ENTITY_RICK);
    ShowTalkMessage(gText_RivalEvent_RickAndKaren_01_BlackHeart_RodsDepartureDiscussion_RickAcknowledgesFamilyResponsibility);
    CloseTalkWindow();
    SetEntityFacing(ENTITY_KAREN, FACING_RIGHT);
    SetEntityAnimation(ENTITY_KAREN, ANIMATION_KAREN_WALK);
    MoveEntityXTo(ENTITY_KAREN, X(1045), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_KAREN);
    SetEntityAnimation(ENTITY_KAREN, ANIMATION_KAREN_IDLE);
    SetEntityFacing(ENTITY_KAREN, FACING_DOWN);
    SetEntityAnimation(ENTITY_KAREN, ANIMATION_KAREN_WALK);
    MoveEntityYTo(ENTITY_KAREN, Y(468), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_KAREN);
    SetEntityAnimation(ENTITY_KAREN, ANIMATION_KAREN_IDLE);
    SetEntityFacing(ENTITY_KAREN, FACING_LEFT);
    SetEntityFacing(ENTITY_RICK, FACING_RIGHT);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_KAREN_HAPPY);
    SetTalkNameplateCharacter(ENTITY_KAREN);
    ShowTalkMessage(gText_RivalEvent_RickAndKaren_01_BlackHeart_RodsDepartureDiscussion_KarenEncouragesRickToStopBrooding);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_RICK_NORMAL);
    SetTalkNameplateCharacter(ENTITY_RICK);
    ShowTalkMessage(gText_RivalEvent_RickAndKaren_01_BlackHeart_RodsDepartureDiscussion_RickAgreesToReturnHome);
    CloseTalkWindow();
    SetEntityFacing(ENTITY_RICK, FACING_DOWN);
    SetEntityFacing(ENTITY_KAREN, FACING_DOWN);
    SetEntityAnimation(ENTITY_RICK, ANIMATION_RICK_WALK);
    SetEntityAnimation(ENTITY_KAREN, ANIMATION_KAREN_WALK);
    MoveEntityYTo(ENTITY_RICK, Y(480), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    MoveEntityYTo(ENTITY_KAREN, Y(480), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_RICK);
    WaitForEntityMovement(ENTITY_KAREN);
    SetEntityAnimation(ENTITY_RICK, ANIMATION_RICK_IDLE);
    SetEntityAnimation(ENTITY_KAREN, ANIMATION_KAREN_IDLE);
    SetEntityFacing(ENTITY_RICK, FACING_RIGHT);
    SetEntityFacing(ENTITY_KAREN, FACING_RIGHT);
    SetEntityAnimation(ENTITY_RICK, ANIMATION_RICK_WALK);
    SetEntityAnimation(ENTITY_KAREN, ANIMATION_KAREN_WALK);
    MoveEntityXTo(ENTITY_RICK, X(1162), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    MoveEntityXTo(ENTITY_KAREN, X(1162), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_RICK);
    WaitForEntityMovement(ENTITY_KAREN);
    MoveEntityOffMap(ENTITY_RICK);
    MoveEntityOffMap(ENTITY_KAREN);
    WaitFrames(60);
    PanCameraTo(X(900), Y(350), CAMERA_MOVE_SPEED_NOMINAL_2_PIXELS_PER_UPDATE);
    WaitForCameraMovement();
    VarSet(VAR_RICK_KAREN_RIVAL_EVENT_1_STATE, EVENT_LIFECYCLE_COMPLETED);
    return;
}
