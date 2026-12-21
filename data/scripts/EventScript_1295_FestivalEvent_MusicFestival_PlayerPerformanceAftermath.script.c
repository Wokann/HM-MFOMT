#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1295_FestivalEvent_MusicFestival_PlayerPerformanceAftermath.h"

void EventScript_1295_FestivalEvent_MusicFestival_PlayerPerformanceAftermath(void)
{
    int var_0;
    ChangeMap(MAP_CHURCH, X(184), Y(80));
    PlayBGM(AUDIO_START_WEAK, AUDIO_BGM_MUSIC_FESTIVAL);
    SetEntityPosition(ENTITY_MAY, X(264), Y(195), FACING_UP);
    SetEntityAnimation(ENTITY_MAY, ANIMATION_MAY_IDLE);
    SetEntityPosition(ENTITY_MARY, X(264), Y(NEG(62)), FACING_UP);
    SetEntityAnimation(ENTITY_MARY, ANIMATION_MARY_MUSIC_FESTIVAL_IDLE);
    SetEntityPosition(ENTITY_STU, X(296), Y(195), FACING_UP);
    SetEntityAnimation(ENTITY_STU, ANIMATION_STU_IDLE);
    SetEntityPosition(ENTITY_JEFF, X(104), Y(195), FACING_UP);
    SetEntityAnimation(ENTITY_JEFF, ANIMATION_JEFF_IDLE);
    SetEntityPosition(ENTITY_SASHA, X(72), Y(195), FACING_UP);
    SetEntityAnimation(ENTITY_SASHA, ANIMATION_SASHA_IDLE);
    SetEntityPosition(ENTITY_KAREN, X(184), Y(140), FACING_DOWN);
    SetEntityAnimation(ENTITY_KAREN, ANIMATION_KAREN_IDLE);
    SetEntityPosition(ENTITY_ELLI, X(166), Y(67), FACING_DOWN);
    SetEntityAnimation(ENTITY_ELLI, ANIMATION_ELLI_IDLE);
    SetEntityPosition(ENTITY_CARTER, X(84), Y(100), FACING_RIGHT);
    SetEntityAnimation(ENTITY_CARTER, ANIMATION_CARTER_IDLE);
    SetEntityPosition(ENTITY_ANN, X(198), Y(67), FACING_DOWN);
    SetEntityAnimation(ENTITY_ANN, ANIMATION_ANN_IDLE);
    if (VarGet(VAR_MUSIC_FESTIVAL_PLAYER_PERFORMANCE_ACCEPTED) == TRUE)
    {
        SetEntityPosition(ENTITY_PLAYER, X(264), Y(120), FACING_DOWN);
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
        AddNpcFriendship(ENTITY_ELLI, 10);
        AddNpcFriendship(ENTITY_CARTER, 10);
        AddNpcFriendship(ENTITY_MAY, 10);
        AddNpcFriendship(ENTITY_ANN, 10);
        AddNpcFriendship(ENTITY_KAREN, 10);
        AddNpcFriendship(ENTITY_MARY, 10);
        AddNpcFriendship(ENTITY_JEFF, 10);
        AddNpcFriendship(ENTITY_SASHA, 10);
        AddNpcFriendship(ENTITY_STU, 10);
    }
    else
    {
        SetEntityPosition(ENTITY_PLAYER, X(108), Y(150), FACING_UP);
        PreparePlayerForScriptedAnimation();
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    StopAllSoundSequences();
    WaitFrames(60 * 4);
    PlayBGM(AUDIO_START_WEAK, AUDIO_BGM_MUSIC_FESTIVAL_PERFORMANCE);
    if (VarGet(VAR_MUSIC_FESTIVAL_PLAYER_PERFORMANCE_ACCEPTED) == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_PLAY_OCARINA);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
        var_0 = 1;
    }
    SetEntityAnimation(ENTITY_MARY, ANIMATION_MARY_MUSIC_FESTIVAL_PERFORMANCE);
    SetEntityAnimation(ENTITY_ELLI, ANIMATION_ELLI_MUSIC_FESTIVAL_PERFORMANCE);
    SetEntityAnimation(ENTITY_ANN, ANIMATION_ANN_MUSIC_FESTIVAL_PERFORMANCE);
    WaitFrames(60 * 12);
    SetEntityAnimation(ENTITY_KAREN, ANIMATION_KAREN_MUSIC_FESTIVAL_PERFORMANCE);
    WaitFrames(60 * 34);
    SetEntityAnimation(ENTITY_MARY, ANIMATION_MARY_MUSIC_FESTIVAL_IDLE);
    SetEntityAnimation(ENTITY_ELLI, ANIMATION_ELLI_IDLE);
    SetEntityAnimation(ENTITY_ANN, ANIMATION_ANN_IDLE);
    SetEntityAnimation(ENTITY_KAREN, ANIMATION_KAREN_IDLE);
    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    WaitFrames(60 * 4);
    StopAllSoundSequences();
    PlaySoundSequence(AUDIO_START, AUDIO_SFX_APPLAUSE);
    FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    OpenTalkWindow();
    if (var_0 == 1)
    {
        ShowTalkMessage(gText_FestivalEvent_MusicFestival_PlayerPerformanceAftermath_DeclinedPerformanceWantsToPlayNextTime);
    }
    else
    {
        ShowTalkMessage(gText_FestivalEvent_MusicFestival_PlayerPerformanceAftermath_PerformedAndWantsToPlayAgain);
    }
    CloseTalkWindow();
    DisableScriptedNpcControl();
    ClearEntityEventScript(ENTITY_ELLI);
    ClearEntityEventScript(ENTITY_CARTER);
    ClearEntityEventScript(ENTITY_MAY);
    ClearEntityEventScript(ENTITY_ANN);
    ClearEntityEventScript(ENTITY_KAREN);
    ClearEntityEventScript(ENTITY_MARY);
    ClearEntityEventScript(ENTITY_JEFF);
    ClearEntityEventScript(ENTITY_SASHA);
    ClearEntityEventScript(ENTITY_STU);
    VarSet(VAR_MUSIC_FESTIVAL_ACTIVE, FESTIVAL_PHASE_ADVANCED);
    JumpToScript(EventScript_1056_SystemEvent_PreserveLocationAndAdvanceToNextDay);
}
