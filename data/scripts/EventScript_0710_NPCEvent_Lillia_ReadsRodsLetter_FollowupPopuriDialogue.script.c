#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0710_NPCEvent_Lillia_ReadsRodsLetter_FollowupPopuriDialogue.h"

void EventScript_0710_NPCEvent_Lillia_ReadsRodsLetter_FollowupPopuriDialogue(void)
{
    SetEntityFacing(ENTITY_POPURI, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    OpenTalkWindow();
    SetTalkNameplateCharacter(ENTITY_POPURI);
    SetTalkPortrait(TALK_PORTRAIT_POPURI_HAPPY);
    ShowTalkMessage(gText_NPCEvent_Lillia_ReadsRodsLetter_PopuriCelebratesLilliasHappiness);
    CloseTalkWindow();
    MarkNpcSpokenTo(ENTITY_POPURI);
    SetEntityFacing(ENTITY_POPURI, FACING_LEFT);
    return;
}
