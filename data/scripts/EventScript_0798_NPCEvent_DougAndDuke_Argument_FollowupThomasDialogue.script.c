#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0798_NPCEvent_DougAndDuke_Argument_FollowupThomasDialogue.h"

void EventScript_0798_NPCEvent_DougAndDuke_Argument_FollowupThomasDialogue(void)
{
    SetEntityFacing(ENTITY_THOMAS, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    OpenTalkWindow();
    SetTalkNameplateCharacter(ENTITY_THOMAS);
    if (VarGet(VAR_DOUG_AND_DUKE_ARGUMENT_CHOICE) == DOUG_DUKE_ARGUMENT_STOP_FIGHT)
    {
        if (WasNpcSpokenToJustNow(ENTITY_THOMAS) == FALSE)
        {
            SetTalkPortrait(TALK_PORTRAIT_THOMAS_AFRAID);
            ShowTalkMessage(gText_NPCEvent_DougAndDuke_Argument_FollowupThomasDialogue_StoppedFight_FirstTalk_ThomasRelievedMealCanResume);
        }
        else
        {
            SetTalkPortrait(TALK_PORTRAIT_THOMAS_NORMAL);
            ShowTalkMessage(gText_NPCEvent_DougAndDuke_Argument_FollowupThomasDialogue_StoppedFight_RepeatTalk_ThomasThanksPlayer);
        }
    }
    else
    {
        if (WasNpcSpokenToJustNow(ENTITY_THOMAS) == FALSE)
        {
            SetTalkPortrait(TALK_PORTRAIT_THOMAS_AFRAID);
            ShowTalkMessage(gText_NPCEvent_DougAndDuke_Argument_FollowupThomasDialogue_NotIntervened_FirstTalk_ThomasWondersWhatCausedFight);
        }
        else
        {
            SetTalkPortrait(TALK_PORTRAIT_THOMAS_AFRAID);
            ShowTalkMessage(gText_NPCEvent_DougAndDuke_Argument_FollowupThomasDialogue_NotIntervened_RepeatTalk_ThomasSaysFightRuinedMeal);
        }
    }
    CloseTalkWindow();
    MarkNpcSpokenTo(ENTITY_THOMAS);
    SetEntityFacing(ENTITY_THOMAS, FACING_RIGHT);
    return;
}
