#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0734_NPCEvent_Basil_LetterAdvice_FollowupBasilDialogue.h"

void EventScript_0734_NPCEvent_Basil_LetterAdvice_FollowupBasilDialogue(void)
{
    SetEntityFacing(ENTITY_BASIL, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    OpenTalkWindow();
    SetTalkNameplateCharacter(ENTITY_BASIL);
    if (VarGet(VAR_BASIL_LETTER_ADVICE_CHOICE) == BASIL_LETTER_ADVICE_EXPLAIN_ERROR)
    {
        SetTalkPortrait(TALK_PORTRAIT_BASIL_NORMAL);
        ShowTalkMessage(gText_NPCEvent_Basil_LetterAdvice_FollowupBasilDialogue_BasilReaffirmsConfidenceAndPlansReply);
    }
    else
    {
        SetTalkPortrait(TALK_PORTRAIT_BASIL_AFRAID);
        ShowTalkMessage(gText_NPCEvent_Basil_LetterAdvice_FollowupBasilDialogue_BasilAsksToBeLeftAlone);
    }
    MarkNpcSpokenTo(ENTITY_BASIL);
    CloseTalkWindow();
    SetEntityFacing(ENTITY_BASIL, FACING_UP);
    return;
}
