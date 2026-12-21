#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1120_TV_Calendar_Program.h"

void EventScript_1120_TV_Calendar_Program(void)
{
    int var_0;
    SetTextVariableToFixedWidthNumber(TEXT_VARIABLE_1, VarGet(VAR_DAY), 2);
    switch (VarGet(VAR_SEASON))
    {
        case SEASON_SPRING:
            switch (VarGet(VAR_DAY))
            {
                case DAY_01:
                    var_0 = ShowTelevisionMessage(gText_TV_Calendar_SpringDay01);
                    break;
                case DAY_02:
                case DAY_03:
                case DAY_04:
                case DAY_05:
                case DAY_06:
                case DAY_07:
                case DAY_08:
                case DAY_09:
                case DAY_10:
                case DAY_11:
                case DAY_12:
                    var_0 = ShowTelevisionMessage(gText_TV_Calendar_SpringSeasonEventsSummary);
                    break;
                case DAY_13:
                    if (VarGet(VAR_DAY_OF_WEEK) == DAY_OF_WEEK_FRIDAY)
                    {
                        SetTelevisionProgram(TELEVISION_PROGRAM_NO_SIGNAL);
                        var_0 = ShowTelevisionMessage(gText_TV_Calendar_SpringDay13Friday13);
                    }
                    else
                    {
                        var_0 = ShowTelevisionMessage(gText_TV_Calendar_SpringDay13);
                    }
                    break;
                case DAY_14:
                    var_0 = ShowTelevisionMessage(gText_TV_Calendar_SpringDay14);
                    break;
                case DAY_15:
                case DAY_16:
                    var_0 = ShowTelevisionMessage(gText_TV_Calendar_SpringHorseRaceReminder);
                    break;
                case DAY_17:
                    var_0 = ShowTelevisionMessage(gText_TV_Calendar_SpringDay17);
                    break;
                case DAY_18:
                    var_0 = ShowTelevisionMessage(gText_TV_Calendar_SpringDay18);
                    break;
                case DAY_19:
                case DAY_20:
                    var_0 = ShowTelevisionMessage(gText_TV_Calendar_SpringCookingFestivalReminder);
                    break;
                case DAY_21:
                    var_0 = ShowTelevisionMessage(gText_TV_Calendar_SpringDay21);
                    break;
                case DAY_22:
                    var_0 = ShowTelevisionMessage(gText_TV_Calendar_SpringDay22);
                    break;
                case DAY_23:
                case DAY_24:
                case DAY_25:
                case DAY_26:
                case DAY_27:
                case DAY_28:
                    var_0 = ShowTelevisionMessage(gText_TV_Calendar_SpringSeasonEndCropReminder);
                    break;
                case DAY_29:
                    var_0 = ShowTelevisionMessage(gText_TV_Calendar_SpringDay29);
                    break;
                case DAY_30:
                    var_0 = ShowTelevisionMessage(gText_TV_Calendar_SpringDay30);
                    break;
            }
            break;
        case SEASON_SUMMER:
            switch (VarGet(VAR_DAY))
            {
                case DAY_01:
                    var_0 = ShowTelevisionMessage(gText_TV_Calendar_SummerDay01);
                    break;
                case DAY_02:
                case DAY_03:
                case DAY_04:
                case DAY_05:
                    var_0 = ShowTelevisionMessage(gText_TV_Calendar_SummerEarlySeasonEventsSummary);
                    break;
                case DAY_06:
                    var_0 = ShowTelevisionMessage(gText_TV_Calendar_SummerDay06);
                    break;
                case DAY_07:
                    var_0 = ShowTelevisionMessage(gText_TV_Calendar_SummerDay07);
                    break;
                case DAY_08:
                case DAY_09:
                case DAY_10:
                case DAY_11:
                case DAY_12:
                case DAY_14:
                case DAY_15:
                    var_0 = ShowTelevisionMessage(gText_TV_Calendar_SummerLateSeasonEventsSummary);
                    break;
                case DAY_13:
                    if (VarGet(VAR_DAY_OF_WEEK) == DAY_OF_WEEK_FRIDAY)
                    {
                        SetTelevisionProgram(TELEVISION_PROGRAM_NO_SIGNAL);
                        var_0 = ShowTelevisionMessage(gText_TV_Calendar_SummerDay13Friday13);
                    }
                    else
                    {
                        var_0 = ShowTelevisionMessage(gText_TV_Calendar_SummerDay13);
                    }
                    break;
                case DAY_16:
                case DAY_17:
                case DAY_18:
                    var_0 = ShowTelevisionMessage(gText_TV_Calendar_SummerCowFestivalReminder);
                    break;
                case DAY_19:
                    var_0 = ShowTelevisionMessage(gText_TV_Calendar_SummerDay19);
                    break;
                case DAY_20:
                    var_0 = ShowTelevisionMessage(gText_TV_Calendar_SummerDay20);
                    break;
                case DAY_21:
                case DAY_22:
                    var_0 = ShowTelevisionMessage(gText_TV_Calendar_SummerFireworksFestivalReminder);
                    break;
                case DAY_23:
                    var_0 = ShowTelevisionMessage(gText_TV_Calendar_SummerDay23);
                    break;
                case DAY_24:
                    var_0 = ShowTelevisionMessage(gText_TV_Calendar_SummerDay24);
                    break;
                case DAY_25:
                case DAY_26:
                case DAY_27:
                case DAY_28:
                case DAY_29:
                case DAY_30:
                    var_0 = ShowTelevisionMessage(gText_TV_Calendar_SummerSeasonEndCropReminder);
                    break;
            }
            break;
        case SEASON_FALL:
            switch (VarGet(VAR_DAY))
            {
                case DAY_01:
                    var_0 = ShowTelevisionMessage(gText_TV_Calendar_FallDay01);
                    break;
                case DAY_02:
                    var_0 = ShowTelevisionMessage(gText_TV_Calendar_FallDay02);
                    break;
                case DAY_03:
                    var_0 = ShowTelevisionMessage(gText_TV_Calendar_FallDay03);
                    break;
                case DAY_04:
                case DAY_05:
                case DAY_06:
                case DAY_07:
                    var_0 = ShowTelevisionMessage(gText_TV_Calendar_FallEarlySeasonEventsSummary);
                    break;
                case DAY_08:
                    var_0 = ShowTelevisionMessage(gText_TV_Calendar_FallDay08);
                    break;
                case DAY_09:
                    var_0 = ShowTelevisionMessage(gText_TV_Calendar_FallDay09);
                    break;
                case DAY_10:
                case DAY_11:
                    var_0 = ShowTelevisionMessage(gText_TV_Calendar_FallMoonViewingFestivalReminder);
                    break;
                case DAY_12:
                    var_0 = ShowTelevisionMessage(gText_TV_Calendar_FallDay12);
                    break;
                case DAY_13:
                    if (VarGet(VAR_DAY_OF_WEEK) == DAY_OF_WEEK_FRIDAY)
                    {
                        SetTelevisionProgram(TELEVISION_PROGRAM_NO_SIGNAL);
                        var_0 = ShowTelevisionMessage(gText_TV_Calendar_FallDay13Friday13);
                    }
                    else
                    {
                        var_0 = ShowTelevisionMessage(gText_TV_Calendar_FallDay13);
                    }
                    break;
                case DAY_14:
                case DAY_15:
                    var_0 = ShowTelevisionMessage(gText_TV_Calendar_FallLateSeasonEventsSummary);
                    break;
                case DAY_16:
                    var_0 = ShowTelevisionMessage(gText_TV_Calendar_FallDay16);
                    break;
                case DAY_17:
                    var_0 = ShowTelevisionMessage(gText_TV_Calendar_FallDay17);
                    break;
                case DAY_18:
                    var_0 = ShowTelevisionMessage(gText_TV_Calendar_FallDay18);
                    break;
                case DAY_19:
                    var_0 = ShowTelevisionMessage(gText_TV_Calendar_FallDay19);
                    break;
                case DAY_20:
                    var_0 = ShowTelevisionMessage(gText_TV_Calendar_FallDay20);
                    break;
                case DAY_21:
                    var_0 = ShowTelevisionMessage(gText_TV_Calendar_FallDay21);
                    break;
                case DAY_22:
                case DAY_23:
                case DAY_24:
                case DAY_25:
                case DAY_26:
                case DAY_27:
                    var_0 = ShowTelevisionMessage(gText_TV_Calendar_FallSeasonEndCropReminder);
                    break;
                case DAY_28:
                case DAY_29:
                    var_0 = ShowTelevisionMessage(gText_TV_Calendar_FallWinterPreparationReminder);
                    break;
                case DAY_30:
                    var_0 = ShowTelevisionMessage(gText_TV_Calendar_FallDay30);
                    break;
            }
            break;
        case SEASON_WINTER:
            switch (VarGet(VAR_DAY))
            {
                case DAY_01:
                case DAY_02:
                case DAY_03:
                case DAY_04:
                case DAY_05:
                case DAY_15:
                case DAY_16:
                case DAY_17:
                case DAY_18:
                case DAY_19:
                case DAY_20:
                    var_0 = ShowTelevisionMessage(gText_TV_Calendar_WinterSeasonEventsSummary);
                    break;
                case DAY_06:
                case DAY_07:
                case DAY_08:
                case DAY_09:
                case DAY_10:
                case DAY_11:
                case DAY_12:
                case DAY_21:
                case DAY_22:
                    var_0 = ShowTelevisionMessage(gText_TV_Calendar_WinterFrozenLakeTip);
                    break;
                case DAY_13:
                    if (VarGet(VAR_DAY_OF_WEEK) == DAY_OF_WEEK_FRIDAY)
                    {
                        SetTelevisionProgram(TELEVISION_PROGRAM_NO_SIGNAL);
                        var_0 = ShowTelevisionMessage(gText_TV_Calendar_WinterDay13Friday13);
                    }
                    else
                    {
                        var_0 = ShowTelevisionMessage(gText_TV_Calendar_WinterDay13);
                    }
                    break;
                case DAY_14:
                    var_0 = ShowTelevisionMessage(gText_TV_Calendar_WinterDay14);
                    break;
                case DAY_23:
                    var_0 = ShowTelevisionMessage(gText_TV_Calendar_WinterDay23);
                    break;
                case DAY_24:
                    var_0 = ShowTelevisionMessage(gText_TV_Calendar_WinterDay24);
                    break;
                case DAY_25:
                    var_0 = ShowTelevisionMessage(gText_TV_Calendar_WinterDay25);
                    break;
                case DAY_26:
                case DAY_27:
                case DAY_28:
                case DAY_29:
                    var_0 = ShowTelevisionMessage(gText_TV_Calendar_WinterSpringPreparationReminder);
                    break;
                case DAY_30:
                    var_0 = ShowTelevisionMessage(gText_TV_Calendar_WinterDay30);
                    break;
            }
            break;
    }
    EndTelevisionProgram();
    CloseTalkWindow();
    switch (var_0)
    {
        case TELEVISION_INPUT_UP_WEATHER:
        case TELEVISION_INPUT_DOWN_FARM_PROGRAM:
        case TELEVISION_INPUT_RIGHT_NEWS:
        case TELEVISION_INPUT_LEFT_VARIETY:
            VarSet(VAR_SHARED_CALLED_SCRIPT_ARGUMENT, var_0);
            JumpToScript(EventScript_0365_TV_MainMenuAndProgramDispatcher);
            break;
        case TELEVISION_INPUT_ADVANCE_TEXT:
        case TELEVISION_INPUT_TURN_OFF:
            break;
    }
}
