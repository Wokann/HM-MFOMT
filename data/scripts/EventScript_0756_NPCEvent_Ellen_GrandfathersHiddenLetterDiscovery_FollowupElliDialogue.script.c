#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0756_NPCEvent_Ellen_GrandfathersHiddenLetterDiscovery_FollowupElliDialogue.h"

void EventScript_0756_NPCEvent_Ellen_GrandfathersHiddenLetterDiscovery_FollowupElliDialogue(void)
{
    if (VarGet(VAR_ELLEN_GRANDFATHERS_HIDDEN_LETTER_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS)
    {
        SetEntityFacing(ENTITY_ELLI, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
        OpenTalkWindow();
        SetTalkNameplateCharacter(ENTITY_ELLI);
        SetTalkPortrait(TALK_PORTRAIT_ELLI_HAPPY);
        ShowTalkMessage(gText_NPCEvent_Ellen_GrandfathersHiddenLetterDiscovery_FollowupElliDialogue_ElliRemembersGrandfathersShyness);
        SetTalkPortrait(TALK_PORTRAIT_ELLI_NORMAL);
        ShowTalkMessage(gText_NPCEvent_Ellen_GrandfathersHiddenLetterDiscovery_FollowupElliDialogue_ElliIsGladDiscoveryMadeEllenHappy);
        CloseTalkWindow();
        MarkNpcSpokenTo(ENTITY_ELLI);
        SetEntityFacing(ENTITY_ELLI, FACING_LEFT);
    }
}
