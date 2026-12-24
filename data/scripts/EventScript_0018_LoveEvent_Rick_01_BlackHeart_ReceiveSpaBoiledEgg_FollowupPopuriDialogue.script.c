#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0018_LoveEvent_Rick_01_BlackHeart_ReceiveSpaBoiledEgg_FollowupPopuriDialogue.h"

void EventScript_0018_LoveEvent_Rick_01_BlackHeart_ReceiveSpaBoiledEgg_FollowupPopuriDialogue(void)
{
    SetEntityFacing(ENTITY_POPURI, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    if (VarGet(VAR_RICK_BLACK_HEART_RESPONSE) == RICK_BLACK_HEART_RESPONSE_LOVE_SPA_BOILED_EGGS)
    {
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_POPURI_HAPPY);
#if defined(LANGUAGE_JP) && !defined(BUGFIX)
        SetTalkNameplateCharacter(ENTITY_RICK);
#elif defined(BUGFIX) || defined(LANGUAGE_US)
        SetTalkNameplateCharacter(ENTITY_POPURI);
#endif
        ShowTalkMessage(gText_LoveEvent_Rick_01_BlackHeart_ReceiveSpaBoiledEgg_FollowupPopuriDialogue_PraisesSpaBoiledEgg);
        CloseTalkWindow();
        SetEntityFacing(ENTITY_POPURI, FACING_LEFT);
    }
    else
    {
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_POPURI_SURPRISED);
#ifdef BUGFIX
        SetTalkNameplateCharacter(ENTITY_POPURI);
#else
        SetTalkNameplateCharacter(ENTITY_RICK);
#endif
        ShowTalkMessage(gText_LoveEvent_Rick_01_BlackHeart_ReceiveSpaBoiledEgg_FollowupPopuriDialogue_RespondsToEggDislike);
        CloseTalkWindow();
        SetEntityFacing(ENTITY_POPURI, FACING_DOWN);
    }
    MarkNpcSpokenTo(ENTITY_POPURI);
}
