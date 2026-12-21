#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0023_LoveEvent_Rick_02_PurpleHeart_AnswerEggHatchingQuiz_FollowupLilliaDialogue.h"

void EventScript_0023_LoveEvent_Rick_02_PurpleHeart_AnswerEggHatchingQuiz_FollowupLilliaDialogue(void)
{
    SetEntityFacing(ENTITY_LILLIA, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    if (VarGet(VAR_RICK_PURPLE_HEART_EVENT_CHOICE) == RICK_PURPLE_HEART_RESPONSE_THREE_DAYS)
    {
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_LILLIA_HAPPY);
        SetTalkNameplateCharacter(ENTITY_LILLIA);
        ShowTalkMessage(gText_LoveEvent_Rick_02_PurpleHeart_AnswerEggHatchingQuiz_FollowupLillia_FavorableChoice);
        CloseTalkWindow();
    }
    else
    {
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_LILLIA_AFRAID);
        SetTalkNameplateCharacter(ENTITY_LILLIA);
        ShowTalkMessage(gText_LoveEvent_Rick_02_PurpleHeart_AnswerEggHatchingQuiz_FollowupLillia_UnfavorableChoice);
        CloseTalkWindow();
    }
    SetEntityFacing(ENTITY_LILLIA, FACING_DOWN);
    MarkNpcSpokenTo(ENTITY_LILLIA);
}
