#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0914_NPCEvent_Won_AppleVarietyConversation.h"

void EventScript_0914_NPCEvent_Won_AppleVarietyConversation(void)
{
    SetEntityFacing(ENTITY_WON, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_WON_NORMAL);
    SetTalkNameplateCharacter(ENTITY_WON);
    ShowTalkHeartIndicator(ENTITY_WON);
    ShowTalkMessage(gText_NPCEvent_Won_AppleVarietyConversation);
    CloseTalkWindow();
    MarkNpcSpokenTo(ENTITY_WON);
    SetEntityFacing(ENTITY_WON, FACING_LEFT);
}
