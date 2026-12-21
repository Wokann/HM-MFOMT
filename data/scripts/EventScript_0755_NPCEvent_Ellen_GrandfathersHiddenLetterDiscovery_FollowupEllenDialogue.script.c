#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0755_NPCEvent_Ellen_GrandfathersHiddenLetterDiscovery_FollowupEllenDialogue.h"

void EventScript_0755_NPCEvent_Ellen_GrandfathersHiddenLetterDiscovery_FollowupEllenDialogue(void)
{
    if (VarGet(VAR_ELLEN_GRANDFATHERS_HIDDEN_LETTER_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS)
    {
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_ELLEN_HAPPY);
        SetTalkNameplateCharacter(ENTITY_ELLEN);
        ShowTalkMessage(gText_NPCEvent_Ellen_GrandfathersHiddenLetterDiscovery_FollowupEllenDialogue_EllenSaysHidingLetterWasLikeHim);
        SetTalkPortrait(TALK_PORTRAIT_ELLEN_NORMAL);
        ShowTalkMessage(gText_NPCEvent_Ellen_GrandfathersHiddenLetterDiscovery_FollowupEllenDialogue_EllenRemembersHusbandsShyness);
        CloseTalkWindow();
        MarkNpcSpokenTo(ENTITY_ELLEN);
    }
}
