#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1031_RivalMarriageEvent_ElliAndDoctor_05_Wedding_AttendanceAfterWorkChoice.h"

void EventScript_1031_RivalMarriageEvent_ElliAndDoctor_05_Wedding_AttendanceAfterWorkChoice(void)
{
    int var_0;
    SetEntityFacing(ENTITY_CARTER, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_CARTER_NORMAL);
    SetTalkNameplateCharacter(ENTITY_CARTER);
    ShowTalkMessage(gText_RivalMarriageEvent_ElliAndDoctor_05_Wedding_AttendanceAfterWorkChoice_CarterAsksIfPlayerFinishedWork);
    CloseTalkWindow();
    OpenTalkWindow();
    var_0 = Show2TalkChoices(gText_RivalMarriageEvent_ElliAndDoctor_05_Wedding_AttendanceAfterWorkChoice_ChoiceFinishedWork, gText_RivalMarriageEvent_ElliAndDoctor_05_Wedding_AttendanceAfterWorkChoice_ChoiceWorkRemains);
    switch (var_0)
    {
        case CHOICE_OPTION_1:
            AddNpcFriendship(ENTITY_CARTER, 20);
            AddNpcFriendship(ENTITY_ELLEN, 20);
            AddNpcFriendship(ENTITY_STU, 20);
            AddNpcFriendship(ENTITY_HARRIS, 20);
            SetNpcFriendship(ENTITY_ELLI, 200);
            SetNpcFriendship(ENTITY_DOCTOR, 200);
            CloseTalkWindow();
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_CARTER_HAPPY);
            SetTalkNameplateCharacter(ENTITY_CARTER);
            ShowTalkMessage(gText_RivalMarriageEvent_ElliAndDoctor_05_Wedding_AttendanceAfterWorkChoice_CarterWelcomesPlayerToCelebration);
            CloseTalkWindow();
            FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
            OpenTalkWindow();
            ShowTalkMessage(gText_RivalMarriageEvent_ElliAndDoctor_05_Wedding_AttendanceAfterWorkChoice_CarterToastsElliAndDoctor);
            CloseTalkWindow();
            MarkNpcSpokenTo(ENTITY_CARTER);
            DisableScriptedNpcControl();
            ClearEntityEventScript(ENTITY_DOCTOR);
            ClearEntityEventScript(ENTITY_ELLEN);
            ClearEntityEventScript(ENTITY_ELLI);
            ClearEntityEventScript(ENTITY_STU);
            ClearEntityEventScript(ENTITY_HARRIS);
            ClearEntityEventScript(ENTITY_CARTER);
            VarSet(VAR_ELLI_DOCTOR_RIVAL_MARRIAGE_STATE, MARRIAGE_STATE_MARRIED);
            VarSet(VAR_ELLI_DOCTOR_WEDDING_MISSED, FALSE);
            VarSet(VAR_ELLI_AND_DOCTOR_RIVAL_WEDDING_ROUTING_STATE, FALSE);
            JumpToScript(EventScript_1056_SystemEvent_PreserveLocationAndAdvanceToNextDay);
            break;
        case CHOICE_OPTION_2:
            VarSet(VAR_ELLI_DOCTOR_WEDDING_ATTENDANCE_DEFERRED, TRUE);
            CloseTalkWindow();
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_CARTER_NORMAL);
            SetTalkNameplateCharacter(ENTITY_CARTER);
            ShowTalkMessage(gText_RivalMarriageEvent_ElliAndDoctor_05_Wedding_AttendanceAfterWorkChoice_CarterInvitesPlayerWhenFree);
            CloseTalkWindow();
            SetEntityFacing(ENTITY_CARTER, FACING_RIGHT);
            MarkNpcSpokenTo(ENTITY_CARTER);
            VarSet(VAR_ELLI_DOCTOR_RIVAL_MARRIAGE_STATE, MARRIAGE_STATE_WEDDING_IN_PROGRESS);
            break;
    }
}
