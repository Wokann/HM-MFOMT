#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1256_FestivalEvent_CowFestival_StartJudgingChoice_Barley.h"

void EventScript_1256_FestivalEvent_CowFestival_StartJudgingChoice_Barley(void)
{
    int unused_0, var_1, var_2;
    var_2 = GetContestAnimalIndex(ANIMAL_KIND_COW);
    if (HasMetNpc(ENTITY_BARLEY) == FALSE)
    {
        MarkNpcSpokenTo(ENTITY_BARLEY);
    }
    SetEntityFacing(ENTITY_BARLEY, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_BARLEY_NORMAL);
    SetTalkNameplateCharacter(ENTITY_BARLEY);
    ShowTalkMessage(gText_FestivalEvent_CowFestival_StartJudgingChoice_Barley_WereReadyToBeginTheJudging);
    CloseTalkWindow();
    OpenTalkWindow();
    var_1 = Show2TalkChoices(gText_FestivalEvent_CowFestival_StartJudgingChoice_Barley_ImReady, gText_FestivalEvent_CowFestival_StartJudgingChoice_Barley_PleaseWait);
    switch (var_1)
    {
        case CHOICE_OPTION_1:
            CloseTalkWindow();
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_BARLEY_NORMAL);
            SetTalkNameplateCharacter(ENTITY_BARLEY);
            ShowTalkMessage(gText_FestivalEvent_CowFestival_StartJudgingChoice_Barley_LetsStartThen);
            CloseTalkWindow();
            FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
            if (WasNpcSpokenToToday(ENTITY_BARLEY) == FALSE)
            {
                AddNpcFriendship(ENTITY_BARLEY, 5);
            }
            MarkNpcSpokenTo(ENTITY_BARLEY);
            SetEntityFacing(ENTITY_BARLEY, FACING_DOWN);
            if (GetAnimalAffection(ANIMAL_KIND_COW, var_2) >= 200)
            {
                VarSet(VAR_COW_FESTIVAL_PLAYER_RESULT, FESTIVAL_CONTEST_RESULT_WON);
            }
            if (VarGet(VAR_COW_FESTIVAL_PLAYER_RESULT) == FESTIVAL_CONTEST_RESULT_WON)
            {
                JumpToScript(EventScript_1270_FestivalEvent_CowFestival_PlayerVictory);
            }
            else
            {
                JumpToScript(EventScript_1257_FestivalEvent_CowFestival_PostJudgingSceneSetup);
            }
            break;
        case CHOICE_OPTION_2:
            CloseTalkWindow();
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_BARLEY_NORMAL);
            SetTalkNameplateCharacter(ENTITY_BARLEY);
            ShowTalkMessage(gText_FestivalEvent_CowFestival_StartJudgingChoice_Barley_LetMeKnowWhenYoureReady);
            CloseTalkWindow();
            if (WasNpcSpokenToToday(ENTITY_BARLEY) == FALSE)
            {
                AddNpcFriendship(ENTITY_BARLEY, 5);
            }
            MarkNpcSpokenTo(ENTITY_BARLEY);
            SetEntityFacing(ENTITY_BARLEY, FACING_DOWN);
            break;
    }
}
