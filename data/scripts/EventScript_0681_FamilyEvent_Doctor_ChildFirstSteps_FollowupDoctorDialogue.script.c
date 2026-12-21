#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0681_FamilyEvent_Doctor_ChildFirstSteps_FollowupDoctorDialogue.h"

void EventScript_0681_FamilyEvent_Doctor_ChildFirstSteps_FollowupDoctorDialogue(void)
{
    SetEntityFacing(ENTITY_DOCTOR, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_DOCTOR_HAPPY);
    SetTalkNameplateCharacter(ENTITY_DOCTOR);
    ShowTalkHeartIndicator(ENTITY_DOCTOR);
    ShowTalkMessage(gText_FamilyEvent_Doctor_ChildFirstSteps_FollowupDoctorDialogue_DoctorPlansFamilyOuting);
    CloseTalkWindow();
    MarkNpcSpokenTo(ENTITY_DOCTOR);
    SetEntityFacing(ENTITY_DOCTOR, FACING_LEFT);
}
