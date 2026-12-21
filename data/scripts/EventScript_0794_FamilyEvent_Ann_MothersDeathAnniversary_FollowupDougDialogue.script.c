#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0794_FamilyEvent_Ann_MothersDeathAnniversary_FollowupDougDialogue.h"

void EventScript_0794_FamilyEvent_Ann_MothersDeathAnniversary_FollowupDougDialogue(void)
{
    if (VarGet(VAR_ANN_MOTHERS_DEATH_ANNIVERSARY_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS)
    {
        SetEntityFacing(ENTITY_DOUG, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_DOUG_AFRAID);
        SetTalkNameplateCharacter(ENTITY_DOUG);
        ShowTalkMessage(gText_FamilyEvent_Ann_MothersDeathAnniversary_Followup_DougReflectsOnLateWife);
        CloseTalkWindow();
        MarkNpcSpokenTo(ENTITY_DOUG);
        SetEntityFacing(ENTITY_DOUG, FACING_UP);
    }
}
