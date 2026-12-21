#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0037_LoveEvent_Kai_04_YellowHeart_DiscussChangingHimself_FollowupKaiDialogue.h"

void EventScript_0037_LoveEvent_Kai_04_YellowHeart_DiscussChangingHimself_FollowupKaiDialogue(void)
{
    SetEntityFacing(ENTITY_KAI, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    if (VarGet(VAR_KAI_YELLOW_HEART_EVENT_CHOICE) == KAI_YELLOW_HEART_RESPONSE_FORGET_ABOUT_PAST)
    {
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_KAI_HAPPY);
        SetTalkNameplateCharacter(ENTITY_KAI);
        ShowTalkHeartIndicator(ENTITY_KAI);
        ShowTalkMessage(gText_LoveEvent_Kai_04_YellowHeart_DiscussChangingHimself_FollowupKai_FavorableChoice);
        CloseTalkWindow();
    }
    else
    {
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_KAI_SURPRISED);
        SetTalkNameplateCharacter(ENTITY_KAI);
        ShowTalkHeartIndicator(ENTITY_KAI);
        ShowTalkMessage(gText_LoveEvent_Kai_04_YellowHeart_DiscussChangingHimself_FollowupKai_UnfavorableChoice);
        CloseTalkWindow();
    }
    MarkNpcSpokenTo(ENTITY_KAI);
}
