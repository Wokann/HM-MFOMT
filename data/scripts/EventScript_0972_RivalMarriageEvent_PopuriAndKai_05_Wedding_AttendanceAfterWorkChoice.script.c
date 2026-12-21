#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0972_RivalMarriageEvent_PopuriAndKai_05_Wedding_AttendanceAfterWorkChoice.h"

void EventScript_0972_RivalMarriageEvent_PopuriAndKai_05_Wedding_AttendanceAfterWorkChoice(void)
{
    int var_0;
    SetEntityFacing(ENTITY_CARTER, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_CARTER_NORMAL);
    SetTalkNameplateCharacter(ENTITY_CARTER);
    ShowTalkMessage(gText_RivalMarriageEvent_PopuriAndKai_05_Wedding_AttendanceAfterWorkChoice_CarterAsksIfPlayerFinishedWork);
    CloseTalkWindow();
    OpenTalkWindow();
    var_0 = Show2TalkChoices(gText_RivalMarriageEvent_PopuriAndKai_05_Wedding_AttendanceAfterWorkChoice_ChoiceFinishedWork, gText_RivalMarriageEvent_PopuriAndKai_05_Wedding_AttendanceAfterWorkChoice_ChoiceStillWorking);
    switch (var_0)
    {
        case CHOICE_OPTION_1:
            AddNpcFriendship(ENTITY_CARTER, 20);
            AddNpcFriendship(ENTITY_LILLIA, 20);
            AddNpcFriendship(ENTITY_RICK, 20);
            AddNpcFriendship(ENTITY_KAREN, 20);
            SetNpcFriendship(ENTITY_POPURI, 200);
            SetNpcFriendship(ENTITY_KAI, 200);
            CloseTalkWindow();
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_CARTER_HAPPY);
            SetTalkNameplateCharacter(ENTITY_CARTER);
            ShowTalkMessage(gText_RivalMarriageEvent_PopuriAndKai_05_Wedding_AttendanceAfterWorkChoice_CarterBeginsWeddingCelebration);
            CloseTalkWindow();
            FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
            OpenTalkWindow();
            ShowTalkMessage(gText_RivalMarriageEvent_PopuriAndKai_05_Wedding_AttendanceAfterWorkChoice_GuestsToastYoungCouple);
            CloseTalkWindow();
            MarkNpcSpokenTo(ENTITY_CARTER);
            DisableScriptedNpcControl();
            ClearEntityEventScript(ENTITY_RICK);
            ClearEntityEventScript(ENTITY_POPURI);
            ClearEntityEventScript(ENTITY_LILLIA);
            ClearEntityEventScript(ENTITY_KAREN);
            ClearEntityEventScript(ENTITY_CARTER);
            ClearEntityEventScript(ENTITY_KAI);
            VarSet(VAR_POPURI_KAI_RIVAL_MARRIAGE_STATE, MARRIAGE_STATE_MARRIED);
            VarSet(VAR_POPURI_KAI_WEDDING_MISSED, FALSE);
            VarSet(VAR_POPURI_AND_KAI_RIVAL_WEDDING_ROUTING_STATE, FALSE);
            JumpToScript(EventScript_1056_SystemEvent_PreserveLocationAndAdvanceToNextDay);
            break;
        case CHOICE_OPTION_2:
            VarSet(VAR_POPURI_KAI_WEDDING_ATTENDANCE_DEFERRED, TRUE);
            CloseTalkWindow();
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_CARTER_NORMAL);
            SetTalkNameplateCharacter(ENTITY_CARTER);
            ShowTalkMessage(gText_RivalMarriageEvent_PopuriAndKai_05_Wedding_AttendanceAfterWorkChoice_CarterInvitesPlayerToJoinLater);
            CloseTalkWindow();
            SetEntityFacing(ENTITY_CARTER, FACING_RIGHT);
            MarkNpcSpokenTo(ENTITY_CARTER);
            VarSet(VAR_POPURI_KAI_RIVAL_MARRIAGE_STATE, MARRIAGE_STATE_WEDDING_IN_PROGRESS);
            break;
    }
}
