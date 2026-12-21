#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0056_LoveEvent_Gray_04_YellowHeart_PromiseToStayInTown_FollowupGrayDialogue.h"

void EventScript_0056_LoveEvent_Gray_04_YellowHeart_PromiseToStayInTown_FollowupGrayDialogue(void)
{
    SetEntityFacing(ENTITY_GRAY, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    if (VarGet(VAR_GRAY_YELLOW_HEART_EVENT_CHOICE) == GRAY_YELLOW_HEART_RESPONSE_BELIEVE_HE_WILL_STAY)
    {
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_GRAY_HAPPY);
        SetTalkNameplateCharacter(ENTITY_GRAY);
        ShowTalkHeartIndicator(ENTITY_GRAY);
        ShowTalkMessage(gText_LoveEvent_Gray_04_YellowHeart_StayPromise_FollowupGrayWantsToTalkAgain);
        CloseTalkWindow();
    }
    else
    {
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_GRAY_AFRAID);
        SetTalkNameplateCharacter(ENTITY_GRAY);
        ShowTalkHeartIndicator(ENTITY_GRAY);
        ShowTalkMessage(gText_LoveEvent_Gray_04_YellowHeart_UncertainResponse_FollowupGrayFallsSilent);
        CloseTalkWindow();
    }
    SetEntityFacing(ENTITY_GRAY, FACING_RIGHT);
    MarkNpcSpokenTo(ENTITY_GRAY);
}
