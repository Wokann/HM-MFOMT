#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0943_RivalEvent_RickAndKaren_03_GreenHeart_DogBiteRescue.h"

void EventScript_0943_RivalEvent_RickAndKaren_03_GreenHeart_DogBiteRescue(void)
{
    ChangeMap(MAP_MOTHERS_HILL_MIDDLE, X(900), Y(350));
    PlayBGM(AUDIO_START_WEAK, AUDIO_BGM_RIVAL_EVENT);
    VarSet(VAR_RICK_KAREN_RIVAL_EVENT_3_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
    SetEntityPosition(ENTITY_PLAYER, X(900), Y(350), FACING_DOWN);
    if (IsPlayerHoldingNothing())
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    SetEntityPosition(ENTITY_KAREN, X(1020), Y(448), FACING_RIGHT);
    SetEntityAnimation(ENTITY_KAREN, ANIMATION_KAREN_IDLE);
    SetEntityPosition(ENTITY_RICK, X(1044), Y(448), FACING_LEFT);
    SetEntityAnimation(ENTITY_RICK, ANIMATION_RICK_IDLE);
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    PanCameraTo(X(1020), Y(458), CAMERA_MOVE_SPEED_NOMINAL_2_PIXELS_PER_UPDATE);
    WaitForCameraMovement();
    ShowEntityEmote(ENTITY_KAREN, ENTITY_EMOTE_THINKING, FALSE);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_KAREN_SURPRISED);
    SetTalkNameplateCharacter(ENTITY_KAREN);
    ShowTalkMessage(gText_RivalEvent_RickAndKaren_03_GreenHeart_DogBiteRescue_KarenScoldsInjuredRick);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_RICK_ANGRY);
    SetTalkNameplateCharacter(ENTITY_RICK);
    ShowTalkMessage(gText_RivalEvent_RickAndKaren_03_GreenHeart_DogBiteRescue_RickAsksKarenToStopCriticizing);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_KAREN_SURPRISED);
    SetTalkNameplateCharacter(ENTITY_KAREN);
    ShowTalkMessage(gText_RivalEvent_RickAndKaren_03_GreenHeart_DogBiteRescue_KarenSaysRickWasBittenProtectingHer);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_RICK_NORMAL);
    SetTalkNameplateCharacter(ENTITY_RICK);
    ShowTalkMessage(gText_RivalEvent_RickAndKaren_03_GreenHeart_DogBiteRescue_RickIsRelievedKarenWasNotBitten);
    CloseTalkWindow();
    ShowEntityEmote(ENTITY_KAREN, ENTITY_EMOTE_ANGRY, FALSE);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_KAREN_SURPRISED);
    SetTalkNameplateCharacter(ENTITY_KAREN);
    ShowTalkMessage(gText_RivalEvent_RickAndKaren_03_GreenHeart_DogBiteRescue_KarenInsistsRickTreatTheBite);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_RICK_NORMAL);
    SetTalkNameplateCharacter(ENTITY_RICK);
    ShowTalkMessage(gText_RivalEvent_RickAndKaren_03_GreenHeart_DogBiteRescue_RickAddressesKaren);
    CloseTalkWindow();
    ShowEntityEmote(ENTITY_KAREN, ENTITY_EMOTE_THINKING, FALSE);
    ShowEntityEmote(ENTITY_RICK, ENTITY_EMOTE_THINKING, FALSE);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_KAREN_NORMAL);
    SetTalkNameplateCharacter(ENTITY_KAREN);
    ShowTalkMessage(gText_RivalEvent_RickAndKaren_03_GreenHeart_DogBiteRescue_KarenAddressesRick);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_RICK_NORMAL);
    SetTalkNameplateCharacter(ENTITY_RICK);
    ShowTalkMessage(gText_RivalEvent_RickAndKaren_03_GreenHeart_DogBiteRescue_RickReactsToKarensConcern);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_KAREN_NORMAL);
    SetTalkNameplateCharacter(ENTITY_KAREN);
    ShowTalkMessage(gText_RivalEvent_RickAndKaren_03_GreenHeart_DogBiteRescue_KarenThanksRick);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_RICK_HAPPY);
    SetTalkNameplateCharacter(ENTITY_RICK);
    ShowTalkMessage(gText_RivalEvent_RickAndKaren_03_GreenHeart_DogBiteRescue_RickSuggestsReturningToTown);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_KAREN_NORMAL);
    SetTalkNameplateCharacter(ENTITY_KAREN);
    ShowTalkMessage(gText_RivalEvent_RickAndKaren_03_GreenHeart_DogBiteRescue_KarenAgreesToReturnToTown);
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
    WaitForEntityMovement(ENTITY_KAREN);
    WaitForEntityMovement(ENTITY_RICK);
    MoveEntityOffMap(ENTITY_KAREN);
    MoveEntityOffMap(ENTITY_RICK);
    PanCameraTo(X(900), Y(350), CAMERA_MOVE_SPEED_NOMINAL_2_PIXELS_PER_UPDATE);
    WaitForCameraMovement();
    VarSet(VAR_RICK_KAREN_RIVAL_EVENT_3_STATE, EVENT_LIFECYCLE_COMPLETED);
    return;
}
