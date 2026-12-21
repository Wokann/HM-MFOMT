#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0971_RivalMarriageEvent_PopuriAndKai_05_Wedding_FollowupKarenDialogue.h"

void EventScript_0971_RivalMarriageEvent_PopuriAndKai_05_Wedding_FollowupKarenDialogue(void)
{
    if (HasMetNpc(ENTITY_KAREN) == FALSE)
    {
        MarkNpcSpokenTo(ENTITY_KAREN);
    }
    if (WasNpcSpokenToJustNow(ENTITY_KAREN) == FALSE)
    {
        SetEntityFacing(ENTITY_KAREN, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_KAREN_NORMAL);
        SetTalkNameplateCharacter(ENTITY_KAREN);
        ShowTalkMessage(gText_RivalMarriageEvent_PopuriAndKai_05_Wedding_FollowupKarenDialogue_KarenPrivatelyApprovesTheCouple);
        CloseTalkWindow();
        SetEntityFacing(ENTITY_KAREN, FACING_LEFT);
        MarkNpcSpokenTo(ENTITY_KAREN);
    }
    else
    {
        SetEntityFacing(ENTITY_KAREN, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_KAREN_HAPPY);
        SetTalkNameplateCharacter(ENTITY_KAREN);
        ShowTalkMessage(gText_RivalMarriageEvent_PopuriAndKai_05_Wedding_FollowupKarenDialogue_KarenEncouragesFollowingYourHeart);
        CloseTalkWindow();
        SetEntityFacing(ENTITY_KAREN, FACING_LEFT);
        MarkNpcSpokenTo(ENTITY_KAREN);
    }
}
