#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1009_RivalMarriageEvent_MaryAndGray_05_Wedding_AttendanceAfterWorkChoice.h"

void EventScript_1009_RivalMarriageEvent_MaryAndGray_05_Wedding_AttendanceAfterWorkChoice(void)
{
    int var_0;
    SetEntityFacing(ENTITY_CARTER, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_CARTER_NORMAL);
    SetTalkNameplateCharacter(ENTITY_CARTER);
    ShowTalkMessage(gText_RivalMarriageEvent_MaryAndGray_05_Wedding_AttendanceAfterWorkChoice_CarterAsksWhetherPlayerFinishedWork);
    CloseTalkWindow();
    OpenTalkWindow();
    var_0 = Show2TalkChoices(gText_RivalMarriageEvent_MaryAndGray_05_Wedding_AttendanceAfterWorkChoice_ChoiceFinishedWork, gText_RivalMarriageEvent_MaryAndGray_05_Wedding_AttendanceAfterWorkChoice_ChoiceStillWorking);
    switch (var_0)
    {
        case CHOICE_OPTION_1:
            AddNpcFriendship(ENTITY_CARTER, 20);
            AddNpcFriendship(ENTITY_SAIBARA, 20);
            AddNpcFriendship(ENTITY_ANNA, 20);
            AddNpcFriendship(ENTITY_BASIL, 20);
            SetNpcFriendship(ENTITY_MARY, 200);
            SetNpcFriendship(ENTITY_GRAY, 200);
            CloseTalkWindow();
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_CARTER_HAPPY);
            SetTalkNameplateCharacter(ENTITY_CARTER);
            ShowTalkMessage(gText_RivalMarriageEvent_MaryAndGray_05_Wedding_AttendanceAfterWorkChoice_CarterWelcomesPlayerToCelebration);
            CloseTalkWindow();
            FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
            OpenTalkWindow();
            ShowTalkMessage(gText_RivalMarriageEvent_MaryAndGray_05_Wedding_AttendanceAfterWorkChoice_GuestsToastNewlyweds);
            CloseTalkWindow();
            MarkNpcSpokenTo(ENTITY_CARTER);
            DisableScriptedNpcControl();
            ClearEntityEventScript(ENTITY_BASIL);
            ClearEntityEventScript(ENTITY_MARY);
            ClearEntityEventScript(ENTITY_ANNA);
            ClearEntityEventScript(ENTITY_CARTER);
            ClearEntityEventScript(ENTITY_GRAY);
            ClearEntityEventScript(ENTITY_SAIBARA);
            VarSet(VAR_MARY_GRAY_RIVAL_MARRIAGE_STATE, MARRIAGE_STATE_MARRIED);
            VarSet(VAR_MARY_GRAY_WEDDING_MISSED, FALSE);
            VarSet(VAR_MARY_AND_GRAY_RIVAL_WEDDING_ROUTING_STATE, FALSE);
            JumpToScript(EventScript_1056_SystemEvent_PreserveLocationAndAdvanceToNextDay);
            break;
        case CHOICE_OPTION_2:
            VarSet(VAR_MARY_GRAY_WEDDING_ATTENDANCE_DEFERRED, TRUE);
            CloseTalkWindow();
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_CARTER_NORMAL);
            SetTalkNameplateCharacter(ENTITY_CARTER);
            ShowTalkMessage(gText_RivalMarriageEvent_MaryAndGray_05_Wedding_AttendanceAfterWorkChoice_CarterInvitesPlayerToJoinWhenFree);
            CloseTalkWindow();
            SetEntityFacing(ENTITY_CARTER, FACING_RIGHT);
            MarkNpcSpokenTo(ENTITY_CARTER);
            VarSet(VAR_MARY_GRAY_RIVAL_MARRIAGE_STATE, MARRIAGE_STATE_WEDDING_IN_PROGRESS);
            break;
    }
}
