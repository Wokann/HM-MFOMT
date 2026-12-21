#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0770_NPCEvent_LilliaAndSasha_ReminisceAboutJeffsMarriage_FollowupLilliaDialogue.h"

void EventScript_0770_NPCEvent_LilliaAndSasha_ReminisceAboutJeffsMarriage_FollowupLilliaDialogue(void)
{
    if (VarGet(VAR_LILLIA_AND_SASHA_REMINISCE_ABOUT_JEFFS_MARRIAGE_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS)
    {
        SetEntityFacing(ENTITY_LILLIA, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
        OpenTalkWindow();
        if (WasNpcSpokenToJustNow(ENTITY_LILLIA) == FALSE)
        {
            SetTalkPortrait(TALK_PORTRAIT_LILLIA_NORMAL);
            SetTalkNameplateCharacter(ENTITY_LILLIA);
            ShowTalkMessage(gText_NPCEvent_LilliaAndSasha_ReminisceAboutJeffsMarriage_FollowupLilliaDialogue_LilliaValuesHavingHusbandByHerSide);
        }
        else
        {
            SetTalkPortrait(TALK_PORTRAIT_LILLIA_HAPPY);
            SetTalkNameplateCharacter(ENTITY_LILLIA);
            ShowTalkMessage(gText_NPCEvent_LilliaAndSasha_ReminisceAboutJeffsMarriage_FollowupLilliaDialogue_LilliaSaysSashaAndJeffMakeAGoodCouple);
        }
        CloseTalkWindow();
        MarkNpcSpokenTo(ENTITY_LILLIA);
        SetEntityFacing(ENTITY_LILLIA, FACING_LEFT);
    }
}
