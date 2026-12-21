#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0969_RivalMarriageEvent_PopuriAndKai_05_Wedding_FollowupPopuriDialogue.h"

void EventScript_0969_RivalMarriageEvent_PopuriAndKai_05_Wedding_FollowupPopuriDialogue(void)
{
    if (HasMetNpc(ENTITY_POPURI) == FALSE)
    {
        MarkNpcSpokenTo(ENTITY_POPURI);
    }
    if (WasNpcSpokenToJustNow(ENTITY_POPURI) == FALSE)
    {
        SetEntityFacing(ENTITY_POPURI, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_POPURI_WEDDING);
        SetTalkNameplateCharacter(ENTITY_POPURI);
        ShowTalkMessage(gText_RivalMarriageEvent_PopuriAndKai_05_Wedding_FollowupPopuriDialogue_PopuriCallsWeddingHappiestDayOfHerLife);
        CloseTalkWindow();
        SetEntityFacing(ENTITY_POPURI, FACING_DOWN);
        MarkNpcSpokenTo(ENTITY_POPURI);
    }
    else
    {
        SetEntityFacing(ENTITY_POPURI, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_POPURI_WEDDING);
        SetTalkNameplateCharacter(ENTITY_POPURI);
        ShowTalkMessage(gText_RivalMarriageEvent_PopuriAndKai_05_Wedding_FollowupPopuriDialogue_PopuriCelebratesWithHerLovedOnes);
        CloseTalkWindow();
        SetEntityFacing(ENTITY_POPURI, FACING_DOWN);
        MarkNpcSpokenTo(ENTITY_POPURI);
    }
}
