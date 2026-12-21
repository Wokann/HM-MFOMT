#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0946_RivalMarriageEvent_RickAndKaren_05_Wedding_CeremonyWithPopuriIntroduction.h"

void EventScript_0946_RivalMarriageEvent_RickAndKaren_05_Wedding_CeremonyWithPopuriIntroduction(void)
{
    VarSet(VAR_RICK_KAREN_WEDDING_POPURI_INTRO_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
    PlayBGM(AUDIO_START_WEAK, AUDIO_BGM_RIVAL_EVENT);
    ChangeMap(MAP_FARMHOUSE, X(210), Y(80));
    SetEntityPosition(ENTITY_PLAYER, X(210), Y(80), FACING_DOWN);
    if (IsPlayerHoldingNothing())
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    SetEntityPosition(ENTITY_RICK, X(218), Y(120), FACING_UP);
    SetEntityAnimation(ENTITY_RICK, ANIMATION_RICK_IDLE);
    SetEntityPosition(ENTITY_POPURI, X(202), Y(120), FACING_UP);
    SetEntityAnimation(ENTITY_POPURI, ANIMATION_POPURI_IDLE);
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_POPURI_NORMAL);
    SetTalkNameplateCharacter(ENTITY_POPURI);
    ShowTalkHeartIndicator(ENTITY_POPURI);
    ShowTalkMessage(gText_RivalMarriageEvent_RickAndKaren_05_Wedding_CeremonyWithPopuriIntroduction_PopuriAnnouncesRicksWeddingToKaren);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_RICK_HAPPY);
    SetTalkNameplateCharacter(ENTITY_RICK);
    ShowTalkMessage(gText_RivalMarriageEvent_RickAndKaren_05_Wedding_CeremonyWithPopuriIntroduction_RickExplainsPopurisMarriageRelievedHisWorry);
    CloseTalkWindow();
    SetEntityFacing(ENTITY_POPURI, FACING_RIGHT);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_POPURI_HAPPY);
    SetTalkNameplateCharacter(ENTITY_POPURI);
    ShowTalkMessage(gText_RivalMarriageEvent_RickAndKaren_05_Wedding_CeremonyWithPopuriIntroduction_PopuriTeasesRickThatHerMarriageEnabledHis);
    CloseTalkWindow();
    WaitFrames(30);
    SetEntityFacing(ENTITY_RICK, FACING_LEFT);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_RICK_BLUSHING);
    SetTalkNameplateCharacter(ENTITY_RICK);
    ShowTalkMessage(gText_RivalMarriageEvent_RickAndKaren_05_Wedding_CeremonyWithPopuriIntroduction_RickDismissesPopurisTeasingAndInvitesPlayer);
    CloseTalkWindow();
    FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    StopBGM();
    ChangeMap(MAP_CHURCH, X(184), Y(160));
    SetEntityPosition(ENTITY_KAREN, X(200), Y(152), FACING_DOWN);
    SetEntityAnimation(ENTITY_KAREN, ANIMATION_KAREN_WEDDING_IDLE);
    SetEntityPosition(ENTITY_RICK, X(168), Y(152), FACING_DOWN);
    SetEntityAnimation(ENTITY_RICK, ANIMATION_RICK_WEDDING_IDLE);
    SetEntityPosition(ENTITY_CARTER, X(184), Y(120), FACING_DOWN);
    SetEntityAnimation(ENTITY_CARTER, ANIMATION_CARTER_IDLE);
    SetEntityPosition(ENTITY_PLAYER, X(104), Y(195), FACING_RIGHT);
    PreparePlayerForScriptedAnimation();
    SetEntityPosition(ENTITY_LILLIA, X(104), Y(155), FACING_RIGHT);
    SetEntityAnimation(ENTITY_LILLIA, ANIMATION_LILLIA_IDLE);
    SetEntityPosition(ENTITY_POPURI, X(72), Y(195), FACING_RIGHT);
    SetEntityAnimation(ENTITY_POPURI, ANIMATION_POPURI_IDLE);
    SetEntityPosition(ENTITY_JEFF, X(296), Y(155), FACING_LEFT);
    SetEntityAnimation(ENTITY_JEFF, ANIMATION_JEFF_IDLE);
    SetEntityPosition(ENTITY_SASHA, X(264), Y(155), FACING_LEFT);
    SetEntityAnimation(ENTITY_SASHA, ANIMATION_SASHA_IDLE);
    if (GetEntityMapId(ENTITY_CLIFF) == MAP_CHURCH)
    {
        MoveEntityOffMap(ENTITY_CLIFF);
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
    ShowTalkMessage(gText_RivalMarriageEvent_RickAndKaren_05_Wedding_CeremonyWithPopuriIntroduction_CarterPronouncesCoupleMarried);
    CloseTalkWindow();
    SetEntityFacing(ENTITY_RICK, FACING_RIGHT);
    SetEntityFacing(ENTITY_KAREN, FACING_LEFT);
    SetEntityAnimation(ENTITY_RICK, ANIMATION_RICK_WEDDING_WALK);
    MoveEntityXTo(ENTITY_RICK, X(184), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_RICK);
    SetEntityAnimation(ENTITY_RICK, ANIMATION_RICK_WEDDING_IDLE);
    SetEntityAnimation(ENTITY_RICK, ANIMATION_RICK_WEDDING_KISS);
    SetEntityAnimation(ENTITY_KAREN, ANIMATION_KAREN_WEDDING_KISS);
    WaitFrames(90);
    SetEntityAnimation(ENTITY_RICK, ANIMATION_RICK_WEDDING_IDLE);
    SetEntityAnimation(ENTITY_KAREN, ANIMATION_KAREN_WEDDING_IDLE);
    SetEntityAnimation(ENTITY_RICK, ANIMATION_RICK_WEDDING_WALK);
    MoveEntityXTo(ENTITY_RICK, X(168), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_RICK);
    SetEntityAnimation(ENTITY_RICK, ANIMATION_RICK_WEDDING_IDLE);
    WaitFrames(60);
    SetEntityFacing(ENTITY_RICK, FACING_DOWN);
    SetEntityFacing(ENTITY_KAREN, FACING_DOWN);
    WaitFrames(60);
    SetEntityAnimation(ENTITY_RICK, ANIMATION_RICK_WEDDING_WALK);
    SetEntityAnimation(ENTITY_KAREN, ANIMATION_KAREN_WEDDING_WALK);
    MoveEntityYTo(ENTITY_RICK, Y(179), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    MoveEntityYTo(ENTITY_KAREN, Y(179), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_RICK);
    WaitForEntityMovement(ENTITY_KAREN);
    SetEntityFacing(ENTITY_LILLIA, FACING_DOWN);
    SetEntityFacing(ENTITY_JEFF, FACING_DOWN);
    SetEntityFacing(ENTITY_SASHA, FACING_DOWN);
    MoveEntityYTo(ENTITY_RICK, Y(219), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    MoveEntityYTo(ENTITY_KAREN, Y(219), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_RICK);
    WaitForEntityMovement(ENTITY_KAREN);
    SetEntityFacing(ENTITY_PLAYER, FACING_DOWN);
    SetEntityFacing(ENTITY_POPURI, FACING_DOWN);
    MoveEntityYTo(ENTITY_RICK, Y(272), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    MoveEntityYTo(ENTITY_KAREN, Y(272), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitFrames(60 * 3);
    FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    OpenTalkWindow();
    ShowTalkMessage(gText_RivalMarriageEvent_RickAndKaren_05_Wedding_CeremonyWithPopuriIntroduction_GuestsToastNewlyweds);
    CloseTalkWindow();
    MarkNpcSpokenTo(ENTITY_POPURI);
    MarkNpcSpokenTo(ENTITY_RICK);
    VarSet(VAR_RICK_KAREN_WEDDING_POPURI_INTRO_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
    JumpToScript(EventScript_1056_SystemEvent_PreserveLocationAndAdvanceToNextDay);
}
