#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0738_NPCEvent_Basil_PublishingAward_FollowupAnnaDialogue.h"

void EventScript_0738_NPCEvent_Basil_PublishingAward_FollowupAnnaDialogue(void)
{
    SetEntityFacing(ENTITY_ANNA, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_ANNA_NORMAL);
    SetTalkNameplateCharacter(ENTITY_ANNA);
    ShowTalkMessage(gText_NPCEvent_Basil_PublishingAward_AnnaExpressesPrideInBasil);
    CloseTalkWindow();
    MarkNpcSpokenTo(ENTITY_ANNA);
    SetEntityFacing(ENTITY_ANNA, FACING_UP);
    return;
}
