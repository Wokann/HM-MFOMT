#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0706_NPCEvent_Rick_WorriesAboutLilliasHealth_FollowupPopuriDialogue.h"

void EventScript_0706_NPCEvent_Rick_WorriesAboutLilliasHealth_FollowupPopuriDialogue(void)
{
    SetEntityFacing(ENTITY_POPURI, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_POPURI_AFRAID);
    SetTalkNameplateCharacter(ENTITY_POPURI);
    ShowTalkMessage(gText_NPCEvent_Rick_WorriesAboutLilliasHealth_PopuriWorriesAboutLilliasIllness);
    CloseTalkWindow();
    MarkNpcSpokenTo(ENTITY_POPURI);
    SetEntityFacing(ENTITY_POPURI, FACING_UP);
    return;
}
