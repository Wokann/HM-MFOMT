#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0799_NPCEvent_DougAndDuke_Argument_FollowupDukeDialogue.h"

void EventScript_0799_NPCEvent_DougAndDuke_Argument_FollowupDukeDialogue(void)
{
    SetEntityFacing(ENTITY_DUKE, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    OpenTalkWindow();
    SetTalkNameplateCharacter(ENTITY_DUKE);
    if (VarGet(VAR_DOUG_AND_DUKE_ARGUMENT_CHOICE) == DOUG_DUKE_ARGUMENT_STOP_FIGHT)
    {
        SetTalkPortrait(TALK_PORTRAIT_DUKE_HAPPY);
        ShowTalkMessage(gText_NPCEvent_DougAndDuke_Argument_FollowupDukeDialogue_StoppedFight_DukeApologizesForJoiningFight);
    }
    else
    {
        SetTalkPortrait(TALK_PORTRAIT_DUKE_ANGRY);
        ShowTalkMessage(gText_NPCEvent_DougAndDuke_Argument_FollowupDukeDialogue_NotIntervened_DukeWarnsPlayerAwayFromDoug);
        SetTalkPortrait(TALK_PORTRAIT_DUKE_ANGRY);
        ShowTalkMessage(gText_NPCEvent_DougAndDuke_Argument_FollowupDukeDialogue_NotIntervened_DukeChallengesDougToSettleFight);
    }
    CloseTalkWindow();
    MarkNpcSpokenTo(ENTITY_DUKE);
    SetEntityFacing(ENTITY_DUKE, FACING_LEFT);
    return;
}
