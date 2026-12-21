#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0051_LoveEvent_Gray_01_BlackHeart_EncourageBlacksmithTraining_FollowupMaryDialogue.h"

void EventScript_0051_LoveEvent_Gray_01_BlackHeart_EncourageBlacksmithTraining_FollowupMaryDialogue(void)
{
    if (VarGet(VAR_GRAY_BLACK_HEART_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS)
    {
    }
    SetEntityFacing(ENTITY_MARY, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_MARY_NORMAL);
    SetTalkNameplateCharacter(ENTITY_MARY);
    ShowTalkHeartIndicator(ENTITY_MARY);
    ShowTalkMessage(gText_LoveEvent_Gray_01_BlackHeart_EncourageBlacksmithTraining_FollowupMaryDialogue);
    CloseTalkWindow();
    SetEntityFacing(ENTITY_MARY, FACING_LEFT);
    MarkNpcSpokenTo(ENTITY_MARY);
}
