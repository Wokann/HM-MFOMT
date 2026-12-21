#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0751_NPCEvent_Ellen_WhiteFlowerLegend.h"

void EventScript_0751_NPCEvent_Ellen_WhiteFlowerLegend(void)
{
    ChangeMap(MAP_ELLEN_HOUSE, X(128), Y(119));
    SetEntityPosition(ENTITY_ELLEN, X(128), Y(96), FACING_DOWN);
    SetEntityAnimation(ENTITY_ELLEN, ANIMATION_ELLEN_IDLE);
    SetEntityPosition(ENTITY_BASIL, X(128), Y(250), FACING_UP);
    SetEntityAnimation(ENTITY_BASIL, ANIMATION_BASIL_IDLE);
    SetEntityPosition(ENTITY_PLAYER, X(128), Y(119), FACING_UP);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_ELLEN_HAPPY);
    SetTalkNameplateCharacter(ENTITY_ELLEN);
    ShowTalkMessage(gText_NPCEvent_Ellen_WhiteFlowerLegend_EllenGreetsPlayer);
    SetTalkPortrait(TALK_PORTRAIT_ELLEN_NORMAL);
    ShowTalkMessage(gText_NPCEvent_Ellen_WhiteFlowerLegend_EllenExpectsBasilToVisit);
    CloseTalkWindow();
    WaitFrames(60);
    PlaySoundSequence(AUDIO_START, AUDIO_SFX_OPEN_DOOR);
    SetEntityFacing(ENTITY_PLAYER, FACING_DOWN);
    SetEntityAnimation(ENTITY_BASIL, ANIMATION_BASIL_WALK);
    MoveEntityYTo(ENTITY_BASIL, Y(153), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_BASIL);
    SetEntityFacing(ENTITY_BASIL, FACING_RIGHT);
    MoveEntityXTo(ENTITY_BASIL, X(151), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_BASIL);
    SetEntityFacing(ENTITY_PLAYER, FACING_RIGHT);
    SetEntityFacing(ENTITY_BASIL, FACING_UP);
    MoveEntityYTo(ENTITY_BASIL, Y(96), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_BASIL);
    SetEntityFacing(ENTITY_BASIL, FACING_LEFT);
    SetEntityFacing(ENTITY_PLAYER, FACING_UP);
    SetEntityAnimation(ENTITY_BASIL, ANIMATION_BASIL_IDLE);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_ELLEN_HAPPY);
    SetTalkNameplateCharacter(ENTITY_ELLEN);
    ShowTalkMessage(gText_NPCEvent_Ellen_WhiteFlowerLegend_EllenWelcomesBasil);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_BASIL_HAPPY);
    SetTalkNameplateCharacter(ENTITY_BASIL);
    ShowTalkMessage(gText_NPCEvent_Ellen_WhiteFlowerLegend_BasilThanksEllenForHelpingHisResearch);
    CloseTalkWindow();
    SetEntityFacing(ENTITY_BASIL, FACING_DOWN);
    WaitFrames(30);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_BASIL_HAPPY);
    SetTalkNameplateCharacter(ENTITY_BASIL);
    ShowTalkMessage(gText_NPCEvent_Ellen_WhiteFlowerLegend_BasilGreetsPlayer);
    SetTalkPortrait(TALK_PORTRAIT_BASIL_NORMAL);
    ShowTalkMessage(gText_NPCEvent_Ellen_WhiteFlowerLegend_BasilInvitesPlayerToHearRarePlantStory);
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
    SetTalkPortrait(TALK_PORTRAIT_BASIL_NORMAL);
    SetTalkNameplateCharacter(ENTITY_BASIL);
    ShowTalkMessage(gText_NPCEvent_Ellen_WhiteFlowerLegend_BasilChecksPlayerIsReady);
    CloseTalkWindow();
    SetEntityFacing(ENTITY_BASIL, FACING_LEFT);
    WaitFrames(30);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_BASIL_NORMAL);
    SetTalkNameplateCharacter(ENTITY_BASIL);
    ShowTalkMessage(gText_NPCEvent_Ellen_WhiteFlowerLegend_BasilTellsEllenHeIsReady);
    CloseTalkWindow();
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_ELLEN_NORMAL);
    SetTalkNameplateCharacter(ENTITY_ELLEN);
    ShowTalkMessage(gText_NPCEvent_Ellen_WhiteFlowerLegend_EllenRecallsSummerNightWhiteFlowerStory);
    SetTalkPortrait(TALK_PORTRAIT_ELLEN_HAPPY);
    ShowTalkMessage(gText_NPCEvent_Ellen_WhiteFlowerLegend_EllenExplainsNoLivingWitnessRemains);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_BASIL_HAPPY);
    SetTalkNameplateCharacter(ENTITY_BASIL);
    ShowTalkMessage(gText_NPCEvent_Ellen_WhiteFlowerLegend_BasilResolvesToFindWhiteFlower);
    CloseTalkWindow();
    SetEntityFacing(ENTITY_BASIL, FACING_DOWN);
    WaitFrames(30);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_BASIL_NORMAL);
    SetTalkNameplateCharacter(ENTITY_BASIL);
    ShowTalkMessage(gText_NPCEvent_Ellen_WhiteFlowerLegend_BasilAsksPlayerToBringFlowerToEllen);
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
    SetTalkPortrait(TALK_PORTRAIT_BASIL_NORMAL);
    SetTalkNameplateCharacter(ENTITY_BASIL);
    ShowTalkMessage(gText_NPCEvent_Ellen_WhiteFlowerLegend_BasilLeavesToResearchFlower);
    CloseTalkWindow();
    MarkNpcSpokenTo(ENTITY_BASIL);
    SetEntityAnimation(ENTITY_BASIL, ANIMATION_BASIL_WALK);
    SetEntityFacing(ENTITY_PLAYER, FACING_RIGHT);
    MoveEntityYTo(ENTITY_BASIL, Y(153), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_BASIL);
    SetEntityFacing(ENTITY_PLAYER, FACING_DOWN);
    SetEntityFacing(ENTITY_BASIL, FACING_LEFT);
    MoveEntityXTo(ENTITY_BASIL, X(128), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_BASIL);
    SetEntityFacing(ENTITY_BASIL, FACING_DOWN);
    MoveEntityYTo(ENTITY_BASIL, Y(224), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_BASIL);
    SetEntityAnimation(ENTITY_BASIL, ANIMATION_BASIL_IDLE);
    PlaySoundSequence(AUDIO_START, AUDIO_SFX_CLOSE_DOOR);
    MoveEntityOffMap(ENTITY_BASIL);
    MarkNpcSpokenTo(ENTITY_ELLEN);
    MarkNpcSpokenTo(ENTITY_BASIL);
    EnableScriptedNpcControl();
    PanCameraTo(X(128), Y(119), CAMERA_MOVE_SPEED_NOMINAL_2_PIXELS_PER_UPDATE);
    WaitForCameraMovement();
    VarSet(VAR_ELLEN_WHITE_FLOWER_LEGEND_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
    SetEntityEventScript(ENTITY_ELLEN, EventScript_0752_NPCEvent_Ellen_WhiteFlowerLegend_FollowupEllenDialogue);
}
