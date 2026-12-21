#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0780_NPCEvent_Jeff_BloodTypeCorrection_FollowupJeffDialogue.h"

void EventScript_0780_NPCEvent_Jeff_BloodTypeCorrection_FollowupJeffDialogue(void)
{
    if (VarGet(VAR_JEFF_BLOOD_TYPE_CORRECTION_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS)
    {
        SetEntityFacing(ENTITY_JEFF, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_JEFF_AFRAID);
        SetTalkNameplateCharacter(ENTITY_JEFF);
        ShowTalkMessage(gText_NPCEvent_Jeff_BloodTypeCorrection_Jeff_Followup_JeffPlansToTellSashaAboutCorrection);
        CloseTalkWindow();
        MarkNpcSpokenTo(ENTITY_JEFF);
        SetEntityFacing(ENTITY_JEFF, FACING_DOWN);
    }
}
