#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0079_NPCEvent_Karen_Introduction_FollowupSashaDialogue.h"

void EventScript_0079_NPCEvent_Karen_Introduction_FollowupSashaDialogue(void)
{
    if (VarGet(VAR_KAREN_INTRODUCTION_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS)
    {
    }
    SetEntityFacing(ENTITY_SASHA, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_SASHA_NORMAL);
    SetTalkNameplateCharacter(ENTITY_SASHA);
    ShowTalkMessage(gText_NPCEvent_Karen_Introduction_FollowupSashaDialogue);
    CloseTalkWindow();
    SetEntityFacing(ENTITY_SASHA, FACING_DOWN);
    MarkNpcSpokenTo(ENTITY_SASHA);
}
