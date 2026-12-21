#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0953_RivalMarriageEvent_RickAndKaren_05_Wedding_AttendanceAfterWorkChoice.h"

void EventScript_0953_RivalMarriageEvent_RickAndKaren_05_Wedding_AttendanceAfterWorkChoice(void)
{
    int var_0;
    SetEntityFacing(ENTITY_CARTER, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_CARTER_NORMAL);
    SetTalkNameplateCharacter(ENTITY_CARTER);
    ShowTalkMessage(gText_RivalMarriageEvent_RickAndKaren_05_Wedding_AttendanceAfterWorkChoice_CarterAsksWhetherFarmWorkIsFinished);
    CloseTalkWindow();
    OpenTalkWindow();
    var_0 = Show2TalkChoices(gText_RivalMarriageEvent_RickAndKaren_05_Wedding_AttendanceAfterWorkChoice_ChoiceFinishedWork, gText_RivalMarriageEvent_RickAndKaren_05_Wedding_AttendanceAfterWorkChoice_ChoiceContinueWorking);
    switch (var_0)
    {
        case CHOICE_OPTION_1:
            AddNpcFriendship(ENTITY_CARTER, 20);
            AddNpcFriendship(ENTITY_LILLIA, 20);
            AddNpcFriendship(ENTITY_JEFF, 20);
            AddNpcFriendship(ENTITY_SASHA, 20);
            SetNpcFriendship(ENTITY_KAREN, 200);
            SetNpcFriendship(ENTITY_RICK, 200);
            CloseTalkWindow();
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_CARTER_HAPPY);
            SetTalkNameplateCharacter(ENTITY_CARTER);
            ShowTalkMessage(gText_RivalMarriageEvent_RickAndKaren_05_Wedding_AttendanceAfterWorkChoice_CarterBeginsWeddingCelebration);
            CloseTalkWindow();
            FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
            OpenTalkWindow();
            ShowTalkMessage(gText_RivalMarriageEvent_RickAndKaren_05_Wedding_AttendanceAfterWorkChoice_GuestsToastNewlyweds);
            CloseTalkWindow();
            MarkNpcSpokenTo(ENTITY_CARTER);
            DisableScriptedNpcControl();
            ClearEntityEventScript(ENTITY_CARTER);
            ClearEntityEventScript(ENTITY_RICK);
            ClearEntityEventScript(ENTITY_LILLIA);
            ClearEntityEventScript(ENTITY_JEFF);
            ClearEntityEventScript(ENTITY_KAREN);
            ClearEntityEventScript(ENTITY_SASHA);
            VarSet(VAR_RICK_KAREN_RIVAL_MARRIAGE_STATE, MARRIAGE_STATE_MARRIED);
            VarSet(VAR_RICK_KAREN_WEDDING_MISSED, FALSE);
            VarSet(VAR_RICK_AND_KAREN_RIVAL_WEDDING_ROUTING_STATE, FALSE);
            JumpToScript(EventScript_1056_SystemEvent_PreserveLocationAndAdvanceToNextDay);
            break;
        case CHOICE_OPTION_2:
            VarSet(VAR_RICK_KAREN_WEDDING_ATTENDANCE_DEFERRED, TRUE);
            CloseTalkWindow();
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_CARTER_NORMAL);
            SetTalkNameplateCharacter(ENTITY_CARTER);
            ShowTalkMessage(gText_RivalMarriageEvent_RickAndKaren_05_Wedding_AttendanceAfterWorkChoice_CarterInvitesPlayerWhenReady);
            CloseTalkWindow();
            SetEntityFacing(ENTITY_CARTER, FACING_RIGHT);
            MarkNpcSpokenTo(ENTITY_CARTER);
            VarSet(VAR_RICK_KAREN_RIVAL_MARRIAGE_STATE, MARRIAGE_STATE_WEDDING_IN_PROGRESS);
            break;
    }
}
