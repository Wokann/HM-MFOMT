#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0019_LoveEvent_Rick_01_BlackHeart_ReceiveSpaBoiledEgg_FollowupLilliaDialogue.h"

void EventScript_0019_LoveEvent_Rick_01_BlackHeart_ReceiveSpaBoiledEgg_FollowupLilliaDialogue(void)
{
    SetEntityFacing(ENTITY_LILLIA, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    if (VarGet(VAR_RICK_BLACK_HEART_RESPONSE) == RICK_BLACK_HEART_RESPONSE_LOVE_SPA_BOILED_EGGS)
    {
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_LILLIA_HAPPY);
#if defined(LANGUAGE_JP) && !defined(BUGFIX)
        SetTalkNameplateCharacter(ENTITY_RICK);
#elif defined(BUGFIX) || defined(LANGUAGE_US)
        SetTalkNameplateCharacter(ENTITY_LILLIA);
#endif
        ShowTalkMessage(gText_LoveEvent_Rick_01_BlackHeart_ReceiveSpaBoiledEgg_FollowupLilliaDialogue_LilliaExplainsEggsAreHealthy);
        CloseTalkWindow();
    }
    else
    {
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_LILLIA_NORMAL);
#ifdef BUGFIX
        SetTalkNameplateCharacter(ENTITY_LILLIA);
#else
        SetTalkNameplateCharacter(ENTITY_RICK);
#endif
        ShowTalkMessage(gText_LoveEvent_Rick_01_BlackHeart_ReceiveSpaBoiledEgg_FollowupLilliaDialogue_RespondsToEggDislike);
        CloseTalkWindow();
    }
    SetEntityFacing(ENTITY_LILLIA, FACING_DOWN);
    MarkNpcSpokenTo(ENTITY_LILLIA);
}
