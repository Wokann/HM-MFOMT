#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0986_RivalMarriageEvent_AnnAndCliff_05_Wedding_Ceremony.h"

void EventScript_0986_RivalMarriageEvent_AnnAndCliff_05_Wedding_Ceremony(void)
{
    VarSet(VAR_ANN_CLIFF_WEDDING_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
    PlayBGM(AUDIO_START_WEAK, AUDIO_BGM_RIVAL_EVENT);
    ChangeMap(MAP_FARM, X(228), Y(160));
    SetEntityPosition(ENTITY_PLAYER, X(228), Y(120), FACING_DOWN);
    if (IsPlayerHoldingNothing())
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    SetEntityPosition(ENTITY_ANN, X(228), Y(160), FACING_UP);
    SetEntityAnimation(ENTITY_ANN, ANIMATION_ANN_IDLE);
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_ANN_NORMAL);
    SetTalkNameplateCharacter(ENTITY_ANN);
    ShowTalkMessage(gText_RivalMarriageEvent_AnnAndCliff_05_Wedding_Ceremony_WeddingAnnouncement);
    SetTalkPortrait(TALK_PORTRAIT_ANN_HAPPY);
    SetTalkNameplateCharacter(ENTITY_ANN);
    ShowTalkMessage(gText_RivalMarriageEvent_AnnAndCliff_05_Wedding_Ceremony_WeddingInvitationAndCoupleDetails);
    CloseTalkWindow();
    FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    StopBGM();
    ChangeMap(MAP_CHURCH, X(184), Y(160));
    SetEntityPosition(ENTITY_ANN, X(200), Y(152), FACING_DOWN);
    SetEntityAnimation(ENTITY_ANN, ANIMATION_ANN_WEDDING_IDLE);
    SetEntityPosition(ENTITY_CLIFF, X(168), Y(152), FACING_DOWN);
    SetEntityAnimation(ENTITY_CLIFF, ANIMATION_CLIFF_WEDDING_IDLE);
    SetEntityPosition(ENTITY_CARTER, X(184), Y(120), FACING_DOWN);
    SetEntityAnimation(ENTITY_CARTER, ANIMATION_CARTER_IDLE);
    SetEntityPosition(ENTITY_PLAYER, X(104), Y(195), FACING_RIGHT);
    PreparePlayerForScriptedAnimation();
    SetEntityPosition(ENTITY_MANNA, X(104), Y(155), FACING_RIGHT);
    SetEntityAnimation(ENTITY_MANNA, ANIMATION_MANNA_IDLE);
    SetEntityPosition(ENTITY_DUKE, X(72), Y(195), FACING_RIGHT);
    SetEntityAnimation(ENTITY_DUKE, ANIMATION_DUKE_IDLE);
    SetEntityPosition(ENTITY_DOUG, X(264), Y(155), FACING_LEFT);
    SetEntityAnimation(ENTITY_DOUG, ANIMATION_DOUG_IDLE);
    if (GetEntityMapId(ENTITY_JEFF) == MAP_CHURCH)
    {
        MoveEntityOffMap(ENTITY_JEFF);
    }
    if (GetEntityMapId(ENTITY_DOCTOR) == MAP_CHURCH)
    {
        MoveEntityOffMap(ENTITY_DOCTOR);
    }
    if (GetEntityMapId(ENTITY_POPURI) == MAP_CHURCH)
    {
        MoveEntityOffMap(ENTITY_POPURI);
    }
    StopAllSoundSequences();
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    PlaySoundSequence(AUDIO_START, AUDIO_SFX_CEREMONIAL_CHIME);
    WaitFrames(60 * 3);
    PlaySoundSequence(AUDIO_START, AUDIO_SFX_CEREMONIAL_CHIME);
    WaitFrames(60 * 3);
    PlayBGM(AUDIO_START_WEAK, AUDIO_BGM_WEDDING);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_CARTER_NORMAL);
    SetTalkNameplateCharacter(ENTITY_CARTER);
    ShowTalkMessage(gText_RivalMarriageEvent_AnnAndCliff_05_Wedding_Ceremony_CarterInvitesWeddingKiss);
    CloseTalkWindow();
    SetEntityFacing(ENTITY_CLIFF, FACING_RIGHT);
    SetEntityFacing(ENTITY_ANN, FACING_LEFT);
    SetEntityAnimation(ENTITY_CLIFF, ANIMATION_CLIFF_WEDDING_WALK);
    MoveEntityXTo(ENTITY_CLIFF, X(184), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_CLIFF);
    SetEntityAnimation(ENTITY_CLIFF, ANIMATION_CLIFF_WEDDING_IDLE);
    SetEntityAnimation(ENTITY_CLIFF, ANIMATION_CLIFF_WEDDING_KISS);
    SetEntityAnimation(ENTITY_ANN, ANIMATION_ANN_WEDDING_KISS);
    WaitFrames(90);
    SetEntityAnimation(ENTITY_CLIFF, ANIMATION_CLIFF_WEDDING_IDLE);
    SetEntityAnimation(ENTITY_ANN, ANIMATION_ANN_WEDDING_IDLE);
    SetEntityAnimation(ENTITY_CLIFF, ANIMATION_CLIFF_WEDDING_WALK);
    MoveEntityXTo(ENTITY_CLIFF, X(168), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_CLIFF);
    SetEntityAnimation(ENTITY_CLIFF, ANIMATION_CLIFF_WEDDING_IDLE);
    WaitFrames(60);
    SetEntityFacing(ENTITY_CLIFF, FACING_DOWN);
    SetEntityFacing(ENTITY_ANN, FACING_DOWN);
    WaitFrames(60);
    SetEntityAnimation(ENTITY_CLIFF, ANIMATION_CLIFF_WEDDING_WALK);
    SetEntityAnimation(ENTITY_ANN, ANIMATION_ANN_WEDDING_WALK);
    MoveEntityYTo(ENTITY_CLIFF, Y(179), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    MoveEntityYTo(ENTITY_ANN, Y(179), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_CLIFF);
    WaitForEntityMovement(ENTITY_ANN);
    SetEntityFacing(ENTITY_MANNA, FACING_DOWN);
    SetEntityFacing(ENTITY_DOUG, FACING_DOWN);
    MoveEntityYTo(ENTITY_CLIFF, Y(219), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    MoveEntityYTo(ENTITY_ANN, Y(219), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_CLIFF);
    WaitForEntityMovement(ENTITY_ANN);
    SetEntityFacing(ENTITY_PLAYER, FACING_DOWN);
    SetEntityFacing(ENTITY_DUKE, FACING_DOWN);
    MoveEntityYTo(ENTITY_CLIFF, Y(272), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    MoveEntityYTo(ENTITY_ANN, Y(272), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitFrames(60 * 3);
    FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    OpenTalkWindow();
    ShowTalkMessage(gText_RivalMarriageEvent_AnnAndCliff_05_Wedding_Ceremony_GuestsToastNewlyweds);
    CloseTalkWindow();
    MarkNpcSpokenTo(ENTITY_CLIFF);
    VarSet(VAR_ANN_CLIFF_WEDDING_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
    JumpToScript(EventScript_1056_SystemEvent_PreserveLocationAndAdvanceToNextDay);
}
