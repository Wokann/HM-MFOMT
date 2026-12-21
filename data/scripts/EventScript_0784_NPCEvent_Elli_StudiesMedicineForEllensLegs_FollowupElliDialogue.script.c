#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0784_NPCEvent_Elli_StudiesMedicineForEllensLegs_FollowupElliDialogue.h"

void EventScript_0784_NPCEvent_Elli_StudiesMedicineForEllensLegs_FollowupElliDialogue(void)
{
    if (VarGet(VAR_ELLI_STUDIES_MEDICINE_FOR_ELLENS_LEGS_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS)
    {
        SetEntityFacing(ENTITY_ELLI, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
        OpenTalkWindow();
        SetTalkNameplateCharacter(ENTITY_ELLI);
        SetTalkPortrait(TALK_PORTRAIT_ELLI_NORMAL);
        ShowTalkMessage(gText_NPCEvent_Elli_StudiesMedicineForEllensLegs_Elli_Followup_ElliIsDeterminedToHealEllen);
        CloseTalkWindow();
        MarkNpcSpokenTo(ENTITY_ELLI);
        SetEntityFacing(ENTITY_ELLI, FACING_RIGHT);
    }
}
