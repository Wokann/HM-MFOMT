#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0112_FestivalEvent_FrisbeeTournament_StartChoice.h"

void EventScript_0112_FestivalEvent_FrisbeeTournament_StartChoice(void)
{
    int var_0, var_1, var_2;
    var_1 = VarGet(VAR_HOUR);
    var_2 = VarGet(VAR_MINUTE);
    if (VarGet(VAR_BEACH_DAY_FESTIVAL_PHASE) == FESTIVAL_PHASE_INITIAL && !(var_1 == 18 && var_2 == 1))
    {
        if (GetEntityFacing(ENTITY_PLAYER) == FACING_UP)
        {
            MarkNpcSpokenTo(ENTITY_ZACK);
            SetEntityFacing(ENTITY_ZACK, FACING_DOWN);
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_ZACK_NORMAL);
            SetTalkNameplateCharacter(ENTITY_ZACK);
            ShowTalkMessage(gText_FestivalEvent_FrisbeeTournament_StartChoice_ZackAsksIfPlayerIsReady);
            CloseTalkWindow();
            OpenTalkWindow();
            var_0 = Show2TalkChoices(gText_FestivalEvent_FrisbeeTournament_StartChoice_StartNowChoice, gText_FestivalEvent_FrisbeeTournament_StartChoice_WaitChoice);
            switch (var_0)
            {
                case CHOICE_OPTION_1:
                    CloseTalkWindow();
                    OpenTalkWindow();
                    SetTalkPortrait(TALK_PORTRAIT_ZACK_NORMAL);
                    SetTalkNameplateCharacter(ENTITY_ZACK);
                    ShowTalkMessage(gText_FestivalEvent_FrisbeeTournament_StartChoice_ZackStartsTournament);
                    CloseTalkWindow();
                    SetEntityFacing(ENTITY_ZACK, FACING_DOWN);
                    FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                    if (VarGet(VAR_FRISBEE_TOURNAMENT_PLAYER_DOG_ENTRY_SELECTED) == FESTIVAL_PLAYER_ENTRY_SELECTED)
                    {
                        VarSet(VAR_FRISBEE_TOURNAMENT_RESULT, RunFrisbeeGame(FESTIVAL_FRISBEE_MODE_CONTEST));
                        if (VarGet(VAR_FRISBEE_TOURNAMENT_RESULT) == FESTIVAL_CONTEST_RESULT_WON)
                        {
                            JumpToScript(EventScript_1225_FestivalEvent_DogFrisbeeTournament_PlayerVictory);
                        }
                    }
                    JumpToScript(EventScript_1218_FestivalEvent_BeachDay_Closing);
                    break;
                case CHOICE_OPTION_2:
                    CloseTalkWindow();
                    OpenTalkWindow();
                    SetTalkPortrait(TALK_PORTRAIT_ZACK_NORMAL);
                    SetTalkNameplateCharacter(ENTITY_ZACK);
                    ShowTalkMessage(gText_FestivalEvent_FrisbeeTournament_StartChoice_ZackInvitesPlayerToReturnWhenReady);
                    CloseTalkWindow();
                    SetEntityFacing(ENTITY_ZACK, FACING_DOWN);
                    break;
            }
        }
        else
        {
            OpenTalkWindow();
            ShowTalkMessage(gText_FestivalEvent_FrisbeeTournament_StartChoice_Counter);
            CloseTalkWindow();
        }
    }
    else
    {
        OpenTalkWindow();
        ShowTalkMessage(gText_FestivalEvent_FrisbeeTournament_StartChoice_Counter);
        CloseTalkWindow();
    }
}
