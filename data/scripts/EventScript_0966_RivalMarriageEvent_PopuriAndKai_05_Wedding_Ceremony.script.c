#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0966_RivalMarriageEvent_PopuriAndKai_05_Wedding_Ceremony.h"

void EventScript_0966_RivalMarriageEvent_PopuriAndKai_05_Wedding_Ceremony(void)
{
    VarSet(VAR_POPURI_KAI_WEDDING_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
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
    SetEntityPosition(ENTITY_POPURI, X(228), Y(160), FACING_UP);
    SetEntityAnimation(ENTITY_POPURI, ANIMATION_POPURI_IDLE);
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_POPURI_NORMAL);
    SetTalkNameplateCharacter(ENTITY_POPURI);
    ShowTalkMessage(gText_RivalMarriageEvent_PopuriAndKai_05_Wedding_Ceremony_WeddingAnnouncement);
    SetTalkPortrait(TALK_PORTRAIT_POPURI_HAPPY);
    SetTalkNameplateCharacter(ENTITY_POPURI);
    ShowTalkMessage(gText_RivalMarriageEvent_PopuriAndKai_05_Wedding_Ceremony_WeddingInvitationAndCoupleDetails);
    CloseTalkWindow();
    FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    StopBGM();
    ChangeMap(MAP_CHURCH, X(184), Y(160));
    SetEntityPosition(ENTITY_POPURI, X(200), Y(152), FACING_DOWN);
    SetEntityAnimation(ENTITY_POPURI, ANIMATION_POPURI_WEDDING_IDLE);
    SetEntityPosition(ENTITY_KAI, X(168), Y(152), FACING_DOWN);
    SetEntityAnimation(ENTITY_KAI, ANIMATION_KAI_WEDDING_IDLE);
    SetEntityPosition(ENTITY_CARTER, X(184), Y(120), FACING_DOWN);
    SetEntityAnimation(ENTITY_CARTER, ANIMATION_CARTER_IDLE);
    SetEntityPosition(ENTITY_PLAYER, X(104), Y(195), FACING_RIGHT);
    PreparePlayerForScriptedAnimation();
    SetEntityPosition(ENTITY_LILLIA, X(264), Y(155), FACING_LEFT);
    SetEntityAnimation(ENTITY_LILLIA, ANIMATION_LILLIA_IDLE);
    SetEntityPosition(ENTITY_KAREN, X(296), Y(195), FACING_LEFT);
    SetEntityAnimation(ENTITY_KAREN, ANIMATION_KAREN_IDLE);
    SetEntityPosition(ENTITY_RICK, X(264), Y(195), FACING_LEFT);
    SetEntityAnimation(ENTITY_RICK, ANIMATION_RICK_IDLE);
    if (GetEntityMapId(ENTITY_CLIFF) == MAP_CHURCH)
    {
        MoveEntityOffMap(ENTITY_CLIFF);
    }
    if (GetEntityMapId(ENTITY_JEFF) == MAP_CHURCH)
    {
        MoveEntityOffMap(ENTITY_JEFF);
    }
    if (GetEntityMapId(ENTITY_DOCTOR) == MAP_CHURCH)
    {
        MoveEntityOffMap(ENTITY_DOCTOR);
    }
    if (GetEntityMapId(ENTITY_DUKE) == MAP_CHURCH)
    {
        MoveEntityOffMap(ENTITY_DUKE);
    }
    if (GetEntityMapId(ENTITY_MANNA) == MAP_CHURCH)
    {
        MoveEntityOffMap(ENTITY_MANNA);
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
    ShowTalkMessage(gText_RivalMarriageEvent_PopuriAndKai_05_Wedding_Ceremony_CarterInvitesWeddingKiss);
    CloseTalkWindow();
    SetEntityFacing(ENTITY_KAI, FACING_RIGHT);
    SetEntityFacing(ENTITY_POPURI, FACING_LEFT);
    WaitFrames(60);
    SetEntityAnimation(ENTITY_KAI, ANIMATION_KAI_WEDDING_WALK);
    MoveEntityXTo(ENTITY_KAI, X(184), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_KAI);
    SetEntityAnimation(ENTITY_KAI, ANIMATION_KAI_WEDDING_IDLE);
    SetEntityAnimation(ENTITY_KAI, ANIMATION_KAI_WEDDING_KISS);
    SetEntityAnimation(ENTITY_POPURI, ANIMATION_POPURI_WEDDING_KISS);
    WaitFrames(90);
    SetEntityAnimation(ENTITY_KAI, ANIMATION_KAI_WEDDING_IDLE);
    SetEntityAnimation(ENTITY_POPURI, ANIMATION_POPURI_WEDDING_IDLE);
    SetEntityAnimation(ENTITY_KAI, ANIMATION_KAI_WEDDING_WALK);
    MoveEntityXTo(ENTITY_KAI, X(168), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_KAI);
    SetEntityAnimation(ENTITY_KAI, ANIMATION_KAI_WEDDING_IDLE);
    WaitFrames(60);
    SetEntityFacing(ENTITY_KAI, FACING_DOWN);
    SetEntityFacing(ENTITY_POPURI, FACING_DOWN);
    WaitFrames(60);
    SetEntityAnimation(ENTITY_KAI, ANIMATION_KAI_WEDDING_WALK);
    SetEntityAnimation(ENTITY_POPURI, ANIMATION_POPURI_WEDDING_WALK);
    MoveEntityYTo(ENTITY_KAI, Y(179), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    MoveEntityYTo(ENTITY_POPURI, Y(179), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_KAI);
    WaitForEntityMovement(ENTITY_POPURI);
    SetEntityFacing(ENTITY_LILLIA, FACING_DOWN);
    MoveEntityYTo(ENTITY_KAI, Y(219), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    MoveEntityYTo(ENTITY_POPURI, Y(219), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_KAI);
    WaitForEntityMovement(ENTITY_POPURI);
    SetEntityFacing(ENTITY_PLAYER, FACING_DOWN);
    SetEntityFacing(ENTITY_KAREN, FACING_DOWN);
    SetEntityFacing(ENTITY_RICK, FACING_DOWN);
    MoveEntityYTo(ENTITY_KAI, Y(272), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    MoveEntityYTo(ENTITY_POPURI, Y(272), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitFrames(60 * 3);
    FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    OpenTalkWindow();
    ShowTalkMessage(gText_RivalMarriageEvent_PopuriAndKai_05_Wedding_Ceremony_GuestsToastNewlyweds);
    CloseTalkWindow();
    MarkNpcSpokenTo(ENTITY_KAI);
    VarSet(VAR_POPURI_KAI_WEDDING_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
    JumpToScript(EventScript_1056_SystemEvent_PreserveLocationAndAdvanceToNextDay);
}
