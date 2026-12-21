#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0781_NPCEvent_Jeff_BloodTypeCorrection_FollowupElliDialogue.h"

void EventScript_0781_NPCEvent_Jeff_BloodTypeCorrection_FollowupElliDialogue(void)
{
    if (VarGet(VAR_JEFF_BLOOD_TYPE_CORRECTION_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS)
    {
        SetEntityFacing(ENTITY_ELLI, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
        OpenTalkWindow();
        SetTalkNameplateCharacter(ENTITY_ELLI);
        SetTalkPortrait(TALK_PORTRAIT_ELLI_NORMAL);
        ShowTalkMessage(gText_NPCEvent_Jeff_BloodTypeCorrection_Elli_Followup_ElliReflectsDoctorsCanMakeMistakes);
        CloseTalkWindow();
        MarkNpcSpokenTo(ENTITY_ELLI);
        SetEntityFacing(ENTITY_ELLI, FACING_DOWN);
    }
}
