#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0086_NPCEvent_Elli_Introduction_FollowupDoctorDialogue.h"

void EventScript_0086_NPCEvent_Elli_Introduction_FollowupDoctorDialogue(void)
{
    if (VarGet(VAR_ELLI_INTRODUCTION_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS)
    {
    }
    SetEntityFacing(ENTITY_DOCTOR, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_DOCTOR_NORMAL);
    SetTalkNameplateCharacter(ENTITY_DOCTOR);
    ShowTalkHeartIndicator(ENTITY_DOCTOR);
    ShowTalkMessage(gText_NPCEvent_Elli_Introduction_FollowupDoctorDialogue);
    CloseTalkWindow();
    SetEntityFacing(ENTITY_DOCTOR, FACING_DOWN);
    MarkNpcSpokenTo(ENTITY_DOCTOR);
}
