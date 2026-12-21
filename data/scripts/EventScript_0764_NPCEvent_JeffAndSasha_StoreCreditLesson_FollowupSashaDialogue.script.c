#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0764_NPCEvent_JeffAndSasha_StoreCreditLesson_FollowupSashaDialogue.h"

void EventScript_0764_NPCEvent_JeffAndSasha_StoreCreditLesson_FollowupSashaDialogue(void)
{
    if (VarGet(VAR_JEFF_AND_SASHA_STORE_CREDIT_LESSON_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS)
    {
        SetEntityFacing(ENTITY_SASHA, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_SASHA_NORMAL);
        SetTalkNameplateCharacter(ENTITY_SASHA);
        ShowTalkMessage(gText_NPCEvent_JeffAndSasha_StoreCreditLesson_Sasha_Followup_SashaHopesLessonCuresJeffsCreditHabit);
        CloseTalkWindow();
        MarkNpcSpokenTo(ENTITY_SASHA);
        SetEntityFacing(ENTITY_SASHA, FACING_RIGHT);
    }
}
