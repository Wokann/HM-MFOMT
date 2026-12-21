#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0690_FamilyEvent_Doctor_SpouseCollapse.h"

void EventScript_0690_FamilyEvent_Doctor_SpouseCollapse(void)
{
    ChangeMap(MAP_FARMHOUSE, X(448), Y(100));
    PlayBGM(AUDIO_START_WEAK, AUDIO_BGM_LOVE_EVENT);
    SetEntityPosition(ENTITY_PLAYER, X(448), Y(100), FACING_UP);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    SetEntityPosition(ENTITY_DOCTOR, X(440), Y(NEG(48)), FACING_DOWN);
    SetEntityAnimation(ENTITY_DOCTOR, ANIMATION_DOCTOR_IN_BED);
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    WaitFrames(60);
    SetEntityAnimation(ENTITY_DOCTOR, ANIMATION_DOCTOR_IN_BED_AWAKE);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_DOCTOR_AFRAID);
    SetTalkNameplateCharacter(ENTITY_DOCTOR);
    ShowTalkHeartIndicator(ENTITY_DOCTOR);
    ShowTalkMessage(gText_FamilyEvent_Doctor_SpouseCollapse_ImSorryToMakeYouWorry);
    CloseTalkWindow();
    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_SHAKE_HEAD_NO);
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
    SetTalkPortrait(TALK_PORTRAIT_DOCTOR_SURPRISED);
    SetTalkNameplateCharacter(ENTITY_DOCTOR);
    ShowTalkHeartIndicator(ENTITY_DOCTOR);
    ShowTalkMessage(gText_FamilyEvent_Doctor_SpouseCollapse_IllGoToBedNowSo);
    CloseTalkWindow();
    SetEntityAnimation(ENTITY_DOCTOR, ANIMATION_DOCTOR_SETTLE_IN_BED);
    WaitFrames(60);
    MarkNpcSpokenTo(ENTITY_DOCTOR);
    AddMarriageCandidateLove(ENTITY_DOCTOR, NEG(2000));
    VarSet(VAR_DOCTOR_SPOUSE_COLLAPSE_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
    FadeOutBGM();
    RefreshAllNpcSchedules();
}
