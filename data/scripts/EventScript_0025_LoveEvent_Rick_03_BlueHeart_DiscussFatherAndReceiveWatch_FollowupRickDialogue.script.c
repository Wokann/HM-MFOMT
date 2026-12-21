#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0025_LoveEvent_Rick_03_BlueHeart_DiscussFatherAndReceiveWatch_FollowupRickDialogue.h"

void EventScript_0025_LoveEvent_Rick_03_BlueHeart_DiscussFatherAndReceiveWatch_FollowupRickDialogue(void)
{
    SetEntityFacing(ENTITY_RICK, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    if (VarGet(VAR_RICK_BLUE_HEART_EVENT_CHOICE) == RICK_BLUE_HEART_RESPONSE_BORED)
    {
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_RICK_NORMAL);
        SetTalkNameplateCharacter(ENTITY_RICK);
        ShowTalkHeartIndicator(ENTITY_RICK);
        ShowTalkMessage(gText_LoveEvent_Rick_03_BlueHeart_DiscussFatherAndReceiveWatch_FollowupRick_BoredResponse);
        CloseTalkWindow();
    }
    else
    {
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_RICK_HAPPY);
        SetTalkNameplateCharacter(ENTITY_RICK);
        ShowTalkHeartIndicator(ENTITY_RICK);
        ShowTalkMessage(gText_LoveEvent_Rick_03_BlueHeart_DiscussFatherAndReceiveWatch_FollowupRick_NotBoredResponse);
        CloseTalkWindow();
    }
    SetEntityFacing(ENTITY_RICK, FACING_RIGHT);
    MarkNpcSpokenTo(ENTITY_RICK);
}
