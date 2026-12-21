#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0973_RivalMarriageEvent_PopuriAndKai_05_Wedding_FollowupKaiDialogue.h"

void EventScript_0973_RivalMarriageEvent_PopuriAndKai_05_Wedding_FollowupKaiDialogue(void)
{
    if (HasMetNpc(ENTITY_KAI) == FALSE)
    {
        MarkNpcSpokenTo(ENTITY_KAI);
    }
    if (WasNpcSpokenToJustNow(ENTITY_KAI) == FALSE)
    {
        SetEntityFacing(ENTITY_KAI, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_KAI_WEDDING);
        SetTalkNameplateCharacter(ENTITY_KAI);
        ShowTalkMessage(gText_RivalMarriageEvent_PopuriAndKai_05_Wedding_FollowupKaiDialogue_KaiApologizesForPrivateWeddingAndInvitesCelebration);
        CloseTalkWindow();
        SetEntityFacing(ENTITY_KAI, FACING_DOWN);
        MarkNpcSpokenTo(ENTITY_KAI);
    }
    else
    {
        SetEntityFacing(ENTITY_KAI, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_KAI_WEDDING);
        SetTalkNameplateCharacter(ENTITY_KAI);
        ShowTalkMessage(gText_RivalMarriageEvent_PopuriAndKai_05_Wedding_FollowupKaiDialogue_KaiRepeatPostWeddingConversationAboutPopuriAndRick);
        CloseTalkWindow();
        SetEntityFacing(ENTITY_KAI, FACING_DOWN);
        MarkNpcSpokenTo(ENTITY_KAI);
    }
}
