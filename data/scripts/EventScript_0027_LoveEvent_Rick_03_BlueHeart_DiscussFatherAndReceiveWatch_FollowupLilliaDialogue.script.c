#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0027_LoveEvent_Rick_03_BlueHeart_DiscussFatherAndReceiveWatch_FollowupLilliaDialogue.h"

void EventScript_0027_LoveEvent_Rick_03_BlueHeart_DiscussFatherAndReceiveWatch_FollowupLilliaDialogue(void)
{
    SetEntityFacing(ENTITY_LILLIA, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    if (VarGet(VAR_RICK_BLUE_HEART_EVENT_CHOICE) == RICK_BLUE_HEART_RESPONSE_BORED)
    {
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_LILLIA_NORMAL);
        SetTalkNameplateCharacter(ENTITY_LILLIA);
        ShowTalkMessage(gText_LoveEvent_Rick_03_BlueHeart_DiscussFatherAndReceiveWatch_FollowupLillia_BoredResponse);
        CloseTalkWindow();
    }
    else
    {
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_LILLIA_HAPPY);
        SetTalkNameplateCharacter(ENTITY_LILLIA);
        ShowTalkMessage(gText_LoveEvent_Rick_03_BlueHeart_DiscussFatherAndReceiveWatch_FollowupLillia_NotBoredResponse);
        CloseTalkWindow();
    }
    SetEntityFacing(ENTITY_LILLIA, FACING_LEFT);
    MarkNpcSpokenTo(ENTITY_LILLIA);
}
