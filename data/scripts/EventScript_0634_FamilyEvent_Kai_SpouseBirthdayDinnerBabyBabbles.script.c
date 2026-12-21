#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0634_FamilyEvent_Kai_SpouseBirthdayDinnerBabyBabbles.h"

void EventScript_0634_FamilyEvent_Kai_SpouseBirthdayDinnerBabyBabbles(void)
{
    if (VarGet(VAR_CHILD_AGE_DAYS) >= CHILD_AGE_DAYS_FAMILY_SCENE_AND_INJURY_EVENT_START)
    {
        SetEntityFacing(ENTITY_CHILD, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_BABY_NORMAL);
        SetTalkNameplateCharacter(ENTITY_CHILD);
        ShowTalkMessage(gText_FamilyEvent_Kai_SpouseBirthdayDinnerBabyBabbles);
        CloseTalkWindow();
        MarkNpcSpokenTo(ENTITY_CHILD);
        SetEntityFacing(ENTITY_CHILD, FACING_DOWN);
    }
    else
    {
        return;
    }
}
