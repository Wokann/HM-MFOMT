#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0796_NPCEvent_DougAndDuke_Argument_FollowupDougDialogue.h"

void EventScript_0796_NPCEvent_DougAndDuke_Argument_FollowupDougDialogue(void)
{
    SetEntityFacing(ENTITY_DOUG, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    OpenTalkWindow();
    SetTalkNameplateCharacter(ENTITY_DOUG);
    if (VarGet(VAR_DOUG_AND_DUKE_ARGUMENT_CHOICE) == DOUG_DUKE_ARGUMENT_STOP_FIGHT)
    {
        SetTalkPortrait(TALK_PORTRAIT_DOUG_HAPPY);
        ShowTalkMessage(gText_NPCEvent_DougAndDuke_Argument_FollowupDougDialogue_StoppedFight_DougEmbarrassedHeForgotCause);
        SetTalkPortrait(TALK_PORTRAIT_DOUG_NORMAL);
        ShowTalkMessage(gText_NPCEvent_DougAndDuke_Argument_FollowupDougDialogue_StoppedFight_DougApologizesToPlayer);
    }
    else
    {
        SetTalkPortrait(TALK_PORTRAIT_DOUG_ANGRY);
        ShowTalkMessage(gText_NPCEvent_DougAndDuke_Argument_FollowupDougDialogue_NotIntervened_DougBlamesDuke);
    }
    CloseTalkWindow();
    MarkNpcSpokenTo(ENTITY_DOUG);
    SetEntityFacing(ENTITY_DOUG, FACING_RIGHT);
    return;
}
