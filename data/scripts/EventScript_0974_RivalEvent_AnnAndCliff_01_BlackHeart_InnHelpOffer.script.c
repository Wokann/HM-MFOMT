#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0974_RivalEvent_AnnAndCliff_01_BlackHeart_InnHelpOffer.h"

void EventScript_0974_RivalEvent_AnnAndCliff_01_BlackHeart_InnHelpOffer(void)
{
    ChangeMap(MAP_INN_2F, X(256), Y(80));
    PlayBGM(AUDIO_START_WEAK, AUDIO_BGM_RIVAL_EVENT);
    SetEntityPosition(ENTITY_PLAYER, X(40), Y(248), FACING_DOWN);
    if (IsPlayerHoldingNothing())
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    SetEntityPosition(ENTITY_ANN, X(276), Y(192), FACING_UP);
    SetEntityAnimation(ENTITY_ANN, ANIMATION_ANN_IDLE);
    SetEntityPosition(ENTITY_CLIFF, X(276), Y(64), FACING_UP);
    SetEntityAnimation(ENTITY_CLIFF, ANIMATION_CLIFF_IDLE);
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    PlaySoundSequence(AUDIO_START, AUDIO_SFX_OPEN_DOOR);
    WaitFrames(30);
    SetEntityFacing(ENTITY_CLIFF, FACING_DOWN);
    ShowEntityEmote(ENTITY_CLIFF, ENTITY_EMOTE_EXCLAMATION, FALSE);
    WaitFrames(60);
    SetEntityAnimation(ENTITY_ANN, ANIMATION_ANN_WALK);
    MoveEntityYTo(ENTITY_ANN, Y(88), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_ANN);
    SetEntityAnimation(ENTITY_ANN, ANIMATION_ANN_IDLE);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_CLIFF_AFRAID);
    SetTalkNameplateCharacter(ENTITY_CLIFF);
    ShowTalkMessage(gText_RivalEvent_AnnAndCliff_01_BlackHeart_InnHelpOffer_CliffNoticesAnnApproaching);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_ANN_HAPPY);
    SetTalkNameplateCharacter(ENTITY_ANN);
    ShowTalkMessage(gText_RivalEvent_AnnAndCliff_01_BlackHeart_InnHelpOffer_AnnGreetsCliff);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_CLIFF_AFRAID);
    SetTalkNameplateCharacter(ENTITY_CLIFF);
    ShowTalkMessage(gText_RivalEvent_AnnAndCliff_01_BlackHeart_InnHelpOffer_CliffReturnsAnnsGreeting);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_ANN_NORMAL);
    SetTalkNameplateCharacter(ENTITY_ANN);
    ShowTalkMessage(gText_RivalEvent_AnnAndCliff_01_BlackHeart_InnHelpOffer_AnnNotesTheyHaveNotTalkedAloneBefore);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_CLIFF_AFRAID);
    SetTalkNameplateCharacter(ENTITY_CLIFF);
    ShowTalkMessage(gText_RivalEvent_AnnAndCliff_01_BlackHeart_InnHelpOffer_CliffAgreesTheyHaveNotTalkedMuch);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_ANN_NORMAL);
    SetTalkNameplateCharacter(ENTITY_ANN);
    ShowTalkMessage(gText_RivalEvent_AnnAndCliff_01_BlackHeart_InnHelpOffer_AnnAsksWhyCliffCameToMineralTown);
    CloseTalkWindow();
    ShowEntityEmote(ENTITY_CLIFF, ENTITY_EMOTE_THINKING, FALSE);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_CLIFF_AFRAID);
    SetTalkNameplateCharacter(ENTITY_CLIFF);
    ShowTalkMessage(gText_RivalEvent_AnnAndCliff_01_BlackHeart_InnHelpOffer_CliffDeclinesToExplainWhyHeCame);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_ANN_SURPRISED);
    SetTalkNameplateCharacter(ENTITY_ANN);
    ShowTalkMessage(gText_RivalEvent_AnnAndCliff_01_BlackHeart_InnHelpOffer_AnnApologizesForAskingAboutCliffsPast);
    SetTalkPortrait(TALK_PORTRAIT_ANN_NORMAL);
    SetTalkNameplateCharacter(ENTITY_ANN);
    ShowTalkMessage(gText_RivalEvent_AnnAndCliff_01_BlackHeart_InnHelpOffer_AnnOffersHelpBeforeReturningToWork);
    CloseTalkWindow();
    SetEntityFacing(ENTITY_ANN, FACING_DOWN);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_CLIFF_AFRAID);
    SetTalkNameplateCharacter(ENTITY_CLIFF);
    ShowTalkMessage(gText_RivalEvent_AnnAndCliff_01_BlackHeart_InnHelpOffer_CliffStopsAnnBeforeSheLeaves);
    CloseTalkWindow();
    SetEntityFacing(ENTITY_ANN, FACING_UP);
    ShowEntityEmote(ENTITY_ANN, ENTITY_EMOTE_QUESTION, FALSE);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_ANN_NORMAL);
    SetTalkNameplateCharacter(ENTITY_ANN);
    ShowTalkMessage(gText_RivalEvent_AnnAndCliff_01_BlackHeart_InnHelpOffer_AnnAsksWhatCliffNeeds);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_CLIFF_NORMAL);
    SetTalkNameplateCharacter(ENTITY_CLIFF);
    ShowTalkMessage(gText_RivalEvent_AnnAndCliff_01_BlackHeart_InnHelpOffer_CliffThanksAnnForHerKindness);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_ANN_HAPPY);
    SetTalkNameplateCharacter(ENTITY_ANN);
    ShowTalkMessage(gText_RivalEvent_AnnAndCliff_01_BlackHeart_InnHelpOffer_AnnAcceptsCliffsThanks);
    CloseTalkWindow();
    SetEntityFacing(ENTITY_ANN, FACING_DOWN);
    SetEntityAnimation(ENTITY_ANN, ANIMATION_ANN_WALK);
    MoveEntityYTo(ENTITY_ANN, Y(192), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_ANN);
    SetEntityAnimation(ENTITY_ANN, ANIMATION_ANN_IDLE);
    WaitFrames(30);
    PlaySoundSequence(AUDIO_START, AUDIO_SFX_CLOSE_DOOR);
    MoveEntityOffMap(ENTITY_ANN);
    WaitFrames(90);
    PanCameraTo(X(40), Y(248), CAMERA_MOVE_SPEED_NOMINAL_2_PIXELS_PER_UPDATE);
    WaitForCameraMovement();
    EnableScriptedNpcControl();
    SetEntityEventScript(ENTITY_CLIFF, EventScript_0975_RivalEvent_AnnAndCliff_01_BlackHeart_InnHelpOffer_FollowupCliffDialogue);
    VarSet(VAR_ANN_CLIFF_RIVAL_EVENT_1_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
    return;
}
