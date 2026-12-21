#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0993_RivalMarriageEvent_AnnAndCliff_05_Wedding_AttendanceAfterWorkChoice.h"

void EventScript_0993_RivalMarriageEvent_AnnAndCliff_05_Wedding_AttendanceAfterWorkChoice(void)
{
    int var_0;
    SetEntityFacing(ENTITY_CARTER, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_CARTER_NORMAL);
    SetTalkNameplateCharacter(ENTITY_CARTER);
    ShowTalkMessage(gText_RivalMarriageEvent_AnnAndCliff_05_Wedding_AttendanceAfterWorkChoice_CarterAsksWhetherPlayerFinishedWork);
    CloseTalkWindow();
    OpenTalkWindow();
    var_0 = Show2TalkChoices(gText_RivalMarriageEvent_AnnAndCliff_05_Wedding_AttendanceAfterWorkChoice_ChoiceFinishedWork, gText_RivalMarriageEvent_AnnAndCliff_05_Wedding_AttendanceAfterWorkChoice_ChoiceStillWorking);
    switch (var_0)
    {
        case CHOICE_OPTION_1:
            AddNpcFriendship(ENTITY_CARTER, 20);
            AddNpcFriendship(ENTITY_MANNA, 20);
            AddNpcFriendship(ENTITY_DUKE, 20);
            AddNpcFriendship(ENTITY_DOUG, 20);
            SetNpcFriendship(ENTITY_ANN, 200);
            SetNpcFriendship(ENTITY_CLIFF, 200);
            CloseTalkWindow();
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_CARTER_HAPPY);
            SetTalkNameplateCharacter(ENTITY_CARTER);
            ShowTalkMessage(gText_RivalMarriageEvent_AnnAndCliff_05_Wedding_AttendanceAfterWorkChoice_CarterWelcomesPlayerToCelebration);
            CloseTalkWindow();
            FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
            OpenTalkWindow();
            ShowTalkMessage(gText_RivalMarriageEvent_AnnAndCliff_05_Wedding_AttendanceAfterWorkChoice_GuestsToastNewlyweds);
            CloseTalkWindow();
            MarkNpcSpokenTo(ENTITY_CARTER);
            DisableScriptedNpcControl();
            ClearEntityEventScript(ENTITY_CLIFF);
            ClearEntityEventScript(ENTITY_DOUG);
            ClearEntityEventScript(ENTITY_ANN);
            ClearEntityEventScript(ENTITY_DUKE);
            ClearEntityEventScript(ENTITY_MANNA);
            ClearEntityEventScript(ENTITY_CARTER);
            VarSet(VAR_ANN_CLIFF_RIVAL_MARRIAGE_STATE, MARRIAGE_STATE_MARRIED);
            VarSet(VAR_ANN_CLIFF_WEDDING_MISSED, FALSE);
            VarSet(VAR_ANN_AND_CLIFF_RIVAL_WEDDING_ROUTING_STATE, FALSE);
            JumpToScript(EventScript_1056_SystemEvent_PreserveLocationAndAdvanceToNextDay);
            break;
        case CHOICE_OPTION_2:
            VarSet(VAR_ANN_CLIFF_WEDDING_ATTENDANCE_DEFERRED, TRUE);
            CloseTalkWindow();
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_CARTER_NORMAL);
            SetTalkNameplateCharacter(ENTITY_CARTER);
            ShowTalkMessage(gText_RivalMarriageEvent_AnnAndCliff_05_Wedding_AttendanceAfterWorkChoice_CarterInvitesPlayerToJoinWhenFree);
            CloseTalkWindow();
            SetEntityFacing(ENTITY_CARTER, FACING_RIGHT);
            MarkNpcSpokenTo(ENTITY_CARTER);
            VarSet(VAR_ANN_CLIFF_RIVAL_MARRIAGE_STATE, MARRIAGE_STATE_WEDDING_IN_PROGRESS);
            break;
    }
}
