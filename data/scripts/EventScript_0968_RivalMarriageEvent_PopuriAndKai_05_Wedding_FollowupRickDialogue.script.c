#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0968_RivalMarriageEvent_PopuriAndKai_05_Wedding_FollowupRickDialogue.h"

void EventScript_0968_RivalMarriageEvent_PopuriAndKai_05_Wedding_FollowupRickDialogue(void)
{
    if (HasMetNpc(ENTITY_RICK) == FALSE)
    {
        MarkNpcSpokenTo(ENTITY_RICK);
    }
    SetEntityFacing(ENTITY_RICK, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_RICK_AFRAID);
    SetTalkNameplateCharacter(ENTITY_RICK);
    if (!(VarGet(VAR_KAI_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_CLIFF_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_DOCTOR_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_GOURMET_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_RICK_KAREN_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_RICK_KAREN_WEDDING_POPURI_INTRO_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_RICK_KAREN_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED))
    {
        ShowTalkHeartIndicator(ENTITY_RICK);
    }
    if (WasNpcSpokenToJustNow(ENTITY_RICK) == FALSE)
    {
        ShowTalkMessage(gText_RivalMarriageEvent_PopuriAndKai_05_Wedding_FollowupRickDialogue_RickAdmitsUncertaintyAboutMarriage);
    }
    else
    {
        ShowTalkMessage(gText_RivalMarriageEvent_PopuriAndKai_05_Wedding_FollowupRickDialogue_RickAcceptsMarriageIfPopuriIsHappy);
    }
    CloseTalkWindow();
    SetEntityFacing(ENTITY_RICK, FACING_LEFT);
    MarkNpcSpokenTo(ENTITY_RICK);
}
