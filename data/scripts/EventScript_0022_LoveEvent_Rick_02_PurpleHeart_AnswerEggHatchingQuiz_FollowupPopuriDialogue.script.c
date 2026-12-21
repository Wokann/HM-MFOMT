#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0022_LoveEvent_Rick_02_PurpleHeart_AnswerEggHatchingQuiz_FollowupPopuriDialogue.h"

void EventScript_0022_LoveEvent_Rick_02_PurpleHeart_AnswerEggHatchingQuiz_FollowupPopuriDialogue(void)
{
    SetEntityFacing(ENTITY_POPURI, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    if (VarGet(VAR_RICK_PURPLE_HEART_EVENT_CHOICE) == RICK_PURPLE_HEART_RESPONSE_THREE_DAYS)
    {
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_POPURI_HAPPY);
        SetTalkNameplateCharacter(ENTITY_POPURI);
        ShowTalkMessage(gText_LoveEvent_Rick_02_PurpleHeart_AnswerEggHatchingQuiz_FollowupPopuri_FavorableChoice);
        CloseTalkWindow();
    }
    else
    {
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_POPURI_SURPRISED);
        SetTalkNameplateCharacter(ENTITY_POPURI);
        ShowTalkMessage(gText_LoveEvent_Rick_02_PurpleHeart_AnswerEggHatchingQuiz_FollowupPopuri_UnfavorableChoice);
        CloseTalkWindow();
    }
    SetEntityFacing(ENTITY_POPURI, FACING_DOWN);
    MarkNpcSpokenTo(ENTITY_POPURI);
}
