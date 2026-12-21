#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0026_LoveEvent_Rick_03_BlueHeart_DiscussFatherAndReceiveWatch_FollowupPopuriDialogue.h"

void EventScript_0026_LoveEvent_Rick_03_BlueHeart_DiscussFatherAndReceiveWatch_FollowupPopuriDialogue(void)
{
    SetEntityFacing(ENTITY_POPURI, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    if (VarGet(VAR_RICK_BLUE_HEART_EVENT_CHOICE) == RICK_BLUE_HEART_RESPONSE_BORED)
    {
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_POPURI_NORMAL);
        SetTalkNameplateCharacter(ENTITY_POPURI);
        ShowTalkMessage(gText_LoveEvent_Rick_03_BlueHeart_DiscussFatherAndReceiveWatch_FollowupPopuri_BoredResponse);
        CloseTalkWindow();
    }
    else
    {
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_POPURI_HAPPY);
        SetTalkNameplateCharacter(ENTITY_POPURI);
        ShowTalkMessage(gText_LoveEvent_Rick_03_BlueHeart_DiscussFatherAndReceiveWatch_FollowupPopuri_NotBoredResponse);
        CloseTalkWindow();
    }
    SetEntityFacing(ENTITY_POPURI, FACING_DOWN);
    MarkNpcSpokenTo(ENTITY_POPURI);
}
