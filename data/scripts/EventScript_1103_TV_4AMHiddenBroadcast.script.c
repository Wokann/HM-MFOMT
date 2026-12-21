#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1103_TV_4AMHiddenBroadcast.h"

void EventScript_1103_TV_4AMHiddenBroadcast(void)
{
    int var_0;
    SetTextVariableToString(TEXT_VARIABLE_1, gText_TV_4AMHiddenBroadcast_RepeatedFourCaption);
    SetTextVariableToString(TEXT_VARIABLE_2, gText_TV_4AMHiddenBroadcast_Day4Time444Caption);
    SetTextVariableToString(TEXT_VARIABLE_3, gText_TV_4AMHiddenBroadcast_Time444Caption);
    SetTextVariableToString(TEXT_VARIABLE_4, gText_TV_4AMHiddenBroadcast_LayoutPadding);
    var_0 = RandomIntInclusive(0, 9);
    do
    {
        if (VarGet(VAR_HOUR) == 4)
        {
            switch (VarGet(VAR_DAY_OF_WEEK))
            {
                case DAY_OF_WEEK_SUNDAY:
                    SetTelevisionProgram(TELEVISION_PROGRAM_NO_SIGNAL);
                    ShowTalkMessage(gText_TV_4AMHiddenBroadcast_ProgramTransitionBlank);
                    SetTelevisionProgram(TELEVISION_PROGRAM_CARD_COLLECTOR_CHISATO);
                    ShowTalkMessage(gText_TV_4AMHiddenBroadcast_ProgramTransitionBlank);
                    SetTelevisionProgram(TELEVISION_PROGRAM_LATE_NIGHT);
                    ShowTalkMessage(gText_TV_4AMHiddenBroadcast_ProgramTransitionBlank);
                    SetTelevisionProgram(TELEVISION_PROGRAM_MY_DEAR_PRINCESS);
                    ShowTalkMessage(gText_TV_4AMHiddenBroadcast_ProgramTransitionBlank);
                    SetTelevisionProgram(TELEVISION_PROGRAM_DUELING_CHEFS);
                    ShowTalkMessage(gText_TV_4AMHiddenBroadcast_ProgramTransitionBlank);
                    SetTelevisionProgram(TELEVISION_PROGRAM_HARVEST_THEATER);
                    ShowTalkMessage(gText_TV_4AMHiddenBroadcast_ProgramTransitionBlank);
                    SetTelevisionProgram(TELEVISION_PROGRAM_FISHING_HOUR);
                    ShowTalkMessage(gText_TV_4AMHiddenBroadcast_ProgramTransitionBlank);
                    SetTelevisionProgram(TELEVISION_PROGRAM_F314M_GRAND_PRIX);
                    ShowTalkMessage(gText_TV_4AMHiddenBroadcast_ProgramTransitionBlank);
                    SetTelevisionProgram(TELEVISION_PROGRAM_LIFE_ON_THE_FARM_ADVANCED);
                    ShowTalkMessage(gText_TV_4AMHiddenBroadcast_ProgramTransitionBlank);
                    SetTelevisionProgram(TELEVISION_PROGRAM_LIFE_ON_THE_FARM_BEGINNER);
                    ShowTalkMessage(gText_TV_4AMHiddenBroadcast_ProgramTransitionBlank);
                    SetTelevisionProgram(TELEVISION_PROGRAM_AARON_CHANGES);
                    ShowTalkMessage(gText_TV_4AMHiddenBroadcast_ProgramTransitionBlank);
                    SetTelevisionProgram(TELEVISION_PROGRAM_MECHABOT_ULTROR);
                    ShowTalkMessage(gText_TV_4AMHiddenBroadcast_ProgramTransitionBlank);
                    SetTelevisionProgram(TELEVISION_PROGRAM_MECHABOT_ZERO);
                    ShowTalkMessage(gText_TV_4AMHiddenBroadcast_ProgramTransitionBlank);
                    SetTelevisionProgram(TELEVISION_PROGRAM_MINERAL_TOWN_FRIENDS);
                    ShowTalkMessage(gText_TV_4AMHiddenBroadcast_ProgramTransitionBlank);
                    SetTelevisionProgram(TELEVISION_PROGRAM_CALENDAR);
                    ShowTalkMessage(gText_TV_4AMHiddenBroadcast_ProgramTransitionBlank);
                    SetTelevisionProgram(TELEVISION_PROGRAM_STAR_LILY_BANDIT_GIRL);
                    ShowTalkMessage(gText_TV_4AMHiddenBroadcast_ProgramTransitionBlank);
                    SetTelevisionProgram(TELEVISION_PROGRAM_ST_EMERALD_ACADEMY);
                    ShowTalkMessage(gText_TV_4AMHiddenBroadcast_ProgramTransitionBlank);
                    SetTelevisionProgram(TELEVISION_PROGRAM_MINE_RESEARCH_GROUP);
                    ShowTalkMessage(gText_TV_4AMHiddenBroadcast_ProgramTransitionBlank);
                    SetTelevisionProgram(TELEVISION_PROGRAM_TV_SHOPPING);
                    ShowTalkMessage(gText_TV_4AMHiddenBroadcast_ProgramTransitionBlank);
                    SetTelevisionProgram(TELEVISION_PROGRAM_WEATHER_SNOWSTORM);
                    ShowTalkMessage(gText_TV_4AMHiddenBroadcast_ProgramTransitionBlank);
                    SetTelevisionProgram(TELEVISION_PROGRAM_NEW_YEAR_WINTER_SPECIAL);
                    ShowTalkMessage(gText_TV_4AMHiddenBroadcast_ProgramTransitionBlank);
                    if (var_0 == 10)
                    {
                        SetTelevisionProgram(TELEVISION_PROGRAM_NO_SIGNAL);
                        ShowTalkMessage(gText_TV_4AMHiddenBroadcast_FinalPrompt);
                    }
                    break;
                case DAY_OF_WEEK_MONDAY:
                    ShowTalkMessage(gText_TV_4AMHiddenBroadcast_MondayTransmission);
                    break;
                case DAY_OF_WEEK_TUESDAY:
                    ShowTalkMessage(gText_TV_4AMHiddenBroadcast_TuesdayTransmission);
                    break;
                case DAY_OF_WEEK_WEDNESDAY:
                    ShowTalkMessage(gText_TV_4AMHiddenBroadcast_WednesdayTransmission);
                    break;
                case DAY_OF_WEEK_THURSDAY:
                    ShowTalkMessage(gText_TV_4AMHiddenBroadcast_ThursdayTransmission);
                    break;
                case DAY_OF_WEEK_FRIDAY:
                    ShowTalkMessage(gText_TV_4AMHiddenBroadcast_FridayTransmission);
                    break;
                case DAY_OF_WEEK_SATURDAY:
                    ShowTalkMessage(gText_TV_4AMHiddenBroadcast_SaturdayTransmission);
                    break;
            }
        }
        else
        {
            if (VarGet(VAR_DAY) == DAY_04)
            {
                if (VarGet(VAR_YEAR) == 4)
                {
                    ShowTalkMessage(gText_TV_4AMHiddenBroadcast_Day4Year4Pattern);
                }
                else
                {
                    if (VarGet(VAR_YEAR) == 44)
                    {
                        ShowTalkMessage(gText_TV_4AMHiddenBroadcast_Day4Year44Pattern);
                    }
                    else
                    {
                        ShowTalkMessage(gText_TV_4AMHiddenBroadcast_Day4OtherYearPattern);
                    }
                }
            }
            else
            {
                ShowTalkMessage(gText_TV_4AMHiddenBroadcast_OtherDatePattern);
            }
        }
        var_0 = var_0 + 1;
    }
    while (var_0 <= 10);
    EndTelevisionProgram();
    CloseTalkWindow();
}
