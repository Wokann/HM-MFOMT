#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0797_NPCEvent_DougAndDuke_Argument_FollowupAnnDialogue.h"

void EventScript_0797_NPCEvent_DougAndDuke_Argument_FollowupAnnDialogue(void)
{
    SetEntityFacing(ENTITY_ANN, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    OpenTalkWindow();
    SetTalkNameplateCharacter(ENTITY_ANN);
    if (VarGet(VAR_DOUG_AND_DUKE_ARGUMENT_CHOICE) == DOUG_DUKE_ARGUMENT_STOP_FIGHT)
    {
        SetTalkPortrait(TALK_PORTRAIT_ANN_ANGRY);
        ShowTalkMessage(gText_NPCEvent_DougAndDuke_Argument_FollowupAnnDialogue_StoppedFight_AnnExasperatedByForgottenCause);
    }
    else
    {
        SetTalkPortrait(TALK_PORTRAIT_ANN_ANGRY);
        ShowTalkMessage(gText_NPCEvent_DougAndDuke_Argument_FollowupAnnDialogue_NotIntervened_AnnContinuesPleadingWithDoug);
    }
    CloseTalkWindow();
    MarkNpcSpokenTo(ENTITY_ANN);
    SetEntityFacing(ENTITY_ANN, FACING_DOWN);
    return;
}
