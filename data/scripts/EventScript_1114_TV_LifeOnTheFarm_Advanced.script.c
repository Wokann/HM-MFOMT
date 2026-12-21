#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1114_TV_LifeOnTheFarm_Advanced.h"

void EventScript_1114_TV_LifeOnTheFarm_Advanced(void)
{
    int var_0;
    SetTextVariableToString(TEXT_VARIABLE_1, gText_TV_LifeOnTheFarm_Advanced_ProgramTitle);
    SetTextVariableToString(TEXT_VARIABLE_2, gText_TV_LifeOnTheFarm_Advanced_LevelTitle);
    SetTextVariableToString(TEXT_VARIABLE_3, gText_TV_LifeOnTheFarm_Advanced_OpeningBigSisterGreeting);
    SetTextVariableToString(TEXT_VARIABLE_4, gText_TV_LifeOnTheFarm_Advanced_LayoutPadding);
    switch (VarGet(VAR_SEASON))
    {
        case SEASON_SPRING:
            switch (VarGet(VAR_DAY))
            {
                case DAY_01:
                    var_0 = ShowTelevisionMessage(gText_TV_LifeOnTheFarm_Advanced_SpringDay01);
                    break;
                case DAY_02:
                    var_0 = ShowTelevisionMessage(gText_TV_LifeOnTheFarm_Advanced_SpringDay02);
                    break;
                case DAY_03:
                    var_0 = ShowTelevisionMessage(gText_TV_LifeOnTheFarm_Advanced_SpringDay03);
                    break;
                case DAY_04:
                    var_0 = ShowTelevisionMessage(gText_TV_LifeOnTheFarm_Advanced_SpringDay04);
                    break;
                case DAY_05:
                    var_0 = ShowTelevisionMessage(gText_TV_LifeOnTheFarm_Advanced_SpringDay05);
                    break;
                case DAY_06:
                    var_0 = ShowTelevisionMessage(gText_TV_LifeOnTheFarm_Advanced_SpringDay06);
                    break;
                case DAY_07:
                    var_0 = ShowTelevisionMessage(gText_TV_LifeOnTheFarm_Advanced_SpringDay07);
                    break;
                case DAY_08:
                    var_0 = ShowTelevisionMessage(gText_TV_LifeOnTheFarm_Advanced_SpringDay08);
                    break;
                case DAY_09:
                    var_0 = ShowTelevisionMessage(gText_TV_LifeOnTheFarm_Advanced_SpringDay09);
                    break;
                case DAY_10:
                    var_0 = ShowTelevisionMessage(gText_TV_LifeOnTheFarm_Advanced_SpringDay10);
                    break;
                case DAY_11:
                    var_0 = ShowTelevisionMessage(gText_TV_LifeOnTheFarm_Advanced_SpringDay11);
                    break;
                case DAY_12:
                    var_0 = ShowTelevisionMessage(gText_TV_LifeOnTheFarm_Advanced_SpringDay12);
                    break;
                case DAY_13:
                    var_0 = ShowTelevisionMessage(gText_TV_LifeOnTheFarm_Advanced_SpringDay13);
                    break;
                case DAY_14:
                    var_0 = ShowTelevisionMessage(gText_TV_LifeOnTheFarm_Advanced_SpringDay14);
                    break;
                case DAY_15:
                    var_0 = ShowTelevisionMessage(gText_TV_LifeOnTheFarm_Advanced_SpringDay15);
                    break;
                case DAY_16:
                    var_0 = ShowTelevisionMessage(gText_TV_LifeOnTheFarm_Advanced_SpringDay16);
                    break;
                case DAY_17:
                    var_0 = ShowTelevisionMessage(gText_TV_LifeOnTheFarm_Advanced_SpringDay17);
                    break;
                case DAY_18:
                    var_0 = ShowTelevisionMessage(gText_TV_LifeOnTheFarm_Advanced_SpringDay18);
                    break;
                case DAY_19:
                    var_0 = ShowTelevisionMessage(gText_TV_LifeOnTheFarm_Advanced_SpringDay19);
                    break;
                case DAY_20:
                    var_0 = ShowTelevisionMessage(gText_TV_LifeOnTheFarm_Advanced_SpringDay20);
                    break;
                case DAY_21:
                    var_0 = ShowTelevisionMessage(gText_TV_LifeOnTheFarm_Advanced_SpringDay21);
                    break;
                case DAY_22:
                    var_0 = ShowTelevisionMessage(gText_TV_LifeOnTheFarm_Advanced_SpringDay22);
                    break;
                case DAY_23:
                    var_0 = ShowTelevisionMessage(gText_TV_LifeOnTheFarm_Advanced_SpringDay23);
                    break;
                case DAY_24:
                    var_0 = ShowTelevisionMessage(gText_TV_LifeOnTheFarm_Advanced_SpringDay24);
                    break;
                case DAY_25:
                    var_0 = ShowTelevisionMessage(gText_TV_LifeOnTheFarm_Advanced_SpringDay25);
                    break;
                case DAY_26:
                    var_0 = ShowTelevisionMessage(gText_TV_LifeOnTheFarm_Advanced_SpringDay26);
                    break;
                case DAY_27:
                    var_0 = ShowTelevisionMessage(gText_TV_LifeOnTheFarm_Advanced_SpringDay27);
                    break;
                case DAY_28:
                    var_0 = ShowTelevisionMessage(gText_TV_LifeOnTheFarm_Advanced_SpringDay28);
                    break;
                case DAY_29:
                    var_0 = ShowTelevisionMessage(gText_TV_LifeOnTheFarm_Advanced_SpringDay29);
                    break;
                case DAY_30:
                    var_0 = ShowTelevisionMessage(gText_TV_LifeOnTheFarm_Advanced_SpringDay30);
                    break;
            }
            break;
        case SEASON_SUMMER:
            switch (VarGet(VAR_DAY))
            {
                case DAY_01:
                    var_0 = ShowTelevisionMessage(gText_TV_LifeOnTheFarm_Advanced_SummerDay01);
                    break;
                case DAY_02:
                    var_0 = ShowTelevisionMessage(gText_TV_LifeOnTheFarm_Advanced_SummerDay02);
                    break;
                case DAY_03:
                    var_0 = ShowTelevisionMessage(gText_TV_LifeOnTheFarm_Advanced_SummerDay03);
                    break;
                case DAY_04:
                    var_0 = ShowTelevisionMessage(gText_TV_LifeOnTheFarm_Advanced_SummerDay04);
                    break;
                case DAY_05:
                    var_0 = ShowTelevisionMessage(gText_TV_LifeOnTheFarm_Advanced_SummerDay05);
                    break;
                case DAY_06:
                    var_0 = ShowTelevisionMessage(gText_TV_LifeOnTheFarm_Advanced_SummerDay06);
                    break;
                case DAY_07:
                    var_0 = ShowTelevisionMessage(gText_TV_LifeOnTheFarm_Advanced_SummerDay07);
                    break;
                case DAY_08:
                    var_0 = ShowTelevisionMessage(gText_TV_LifeOnTheFarm_Advanced_SummerDay08);
                    break;
                case DAY_09:
                    var_0 = ShowTelevisionMessage(gText_TV_LifeOnTheFarm_Advanced_SummerDay09);
                    break;
                case DAY_10:
                    var_0 = ShowTelevisionMessage(gText_TV_LifeOnTheFarm_Advanced_SummerDay10);
                    break;
                case DAY_11:
                    var_0 = ShowTelevisionMessage(gText_TV_LifeOnTheFarm_Advanced_SummerDay11);
                    break;
                case DAY_12:
                    var_0 = ShowTelevisionMessage(gText_TV_LifeOnTheFarm_Advanced_SummerDay12);
                    break;
                case DAY_13:
                    var_0 = ShowTelevisionMessage(gText_TV_LifeOnTheFarm_Advanced_SummerDay13);
                    break;
                case DAY_14:
                    var_0 = ShowTelevisionMessage(gText_TV_LifeOnTheFarm_Advanced_SummerDay14);
                    break;
                case DAY_15:
                    var_0 = ShowTelevisionMessage(gText_TV_LifeOnTheFarm_Advanced_SummerDay15);
                    break;
                case DAY_16:
                    var_0 = ShowTelevisionMessage(gText_TV_LifeOnTheFarm_Advanced_SummerDay16);
                    break;
                case DAY_17:
                    var_0 = ShowTelevisionMessage(gText_TV_LifeOnTheFarm_Advanced_SummerDay17);
                    break;
                case DAY_18:
                    var_0 = ShowTelevisionMessage(gText_TV_LifeOnTheFarm_Advanced_SummerDay18);
                    break;
                case DAY_19:
                    var_0 = ShowTelevisionMessage(gText_TV_LifeOnTheFarm_Advanced_SummerDay19);
                    break;
                case DAY_20:
                    var_0 = ShowTelevisionMessage(gText_TV_LifeOnTheFarm_Advanced_SummerDay20);
                    break;
                case DAY_21:
                    var_0 = ShowTelevisionMessage(gText_TV_LifeOnTheFarm_Advanced_SummerDay21);
                    break;
                case DAY_22:
                    var_0 = ShowTelevisionMessage(gText_TV_LifeOnTheFarm_Advanced_SummerDay22);
                    break;
                case DAY_23:
                    var_0 = ShowTelevisionMessage(gText_TV_LifeOnTheFarm_Advanced_SummerDay23);
                    break;
                case DAY_24:
                    var_0 = ShowTelevisionMessage(gText_TV_LifeOnTheFarm_Advanced_SummerDay24);
                    break;
                case DAY_25:
                    var_0 = ShowTelevisionMessage(gText_TV_LifeOnTheFarm_Advanced_SummerDay25);
                    break;
                case DAY_26:
                    var_0 = ShowTelevisionMessage(gText_TV_LifeOnTheFarm_Advanced_SummerDay26);
                    break;
                case DAY_27:
                    var_0 = ShowTelevisionMessage(gText_TV_LifeOnTheFarm_Advanced_SummerDay27);
                    break;
                case DAY_28:
                    var_0 = ShowTelevisionMessage(gText_TV_LifeOnTheFarm_Advanced_SummerDay28);
                    break;
                case DAY_29:
                    var_0 = ShowTelevisionMessage(gText_TV_LifeOnTheFarm_Advanced_SummerDay29);
                    break;
                case DAY_30:
                    var_0 = ShowTelevisionMessage(gText_TV_LifeOnTheFarm_Advanced_SummerDay30);
                    break;
            }
            break;
        case SEASON_FALL:
            switch (VarGet(VAR_DAY))
            {
                case DAY_01:
                    var_0 = ShowTelevisionMessage(gText_TV_LifeOnTheFarm_Advanced_FallDay01);
                    break;
                case DAY_02:
                    var_0 = ShowTelevisionMessage(gText_TV_LifeOnTheFarm_Advanced_FallDay02);
                    break;
                case DAY_03:
                    var_0 = ShowTelevisionMessage(gText_TV_LifeOnTheFarm_Advanced_FallDay03);
                    break;
                case DAY_04:
                    var_0 = ShowTelevisionMessage(gText_TV_LifeOnTheFarm_Advanced_FallDay04);
                    break;
                case DAY_05:
                    var_0 = ShowTelevisionMessage(gText_TV_LifeOnTheFarm_Advanced_FallDay05);
                    break;
                case DAY_06:
                    var_0 = ShowTelevisionMessage(gText_TV_LifeOnTheFarm_Advanced_FallDay06);
                    break;
                case DAY_07:
                    var_0 = ShowTelevisionMessage(gText_TV_LifeOnTheFarm_Advanced_FallDay07);
                    break;
                case DAY_08:
                    var_0 = ShowTelevisionMessage(gText_TV_LifeOnTheFarm_Advanced_FallDay08);
                    break;
                case DAY_09:
                    var_0 = ShowTelevisionMessage(gText_TV_LifeOnTheFarm_Advanced_FallDay09);
                    break;
                case DAY_10:
                    var_0 = ShowTelevisionMessage(gText_TV_LifeOnTheFarm_Advanced_FallDay10);
                    break;
                case DAY_11:
                    var_0 = ShowTelevisionMessage(gText_TV_LifeOnTheFarm_Advanced_FallDay11);
                    break;
                case DAY_12:
                    var_0 = ShowTelevisionMessage(gText_TV_LifeOnTheFarm_Advanced_FallDay12);
                    break;
                case DAY_13:
                    var_0 = ShowTelevisionMessage(gText_TV_LifeOnTheFarm_Advanced_FallDay13);
                    break;
                case DAY_14:
                    var_0 = ShowTelevisionMessage(gText_TV_LifeOnTheFarm_Advanced_FallDay14);
                    break;
                case DAY_15:
                    var_0 = ShowTelevisionMessage(gText_TV_LifeOnTheFarm_Advanced_FallDay15);
                    break;
                case DAY_16:
                    var_0 = ShowTelevisionMessage(gText_TV_LifeOnTheFarm_Advanced_FallDay16);
                    break;
                case DAY_17:
                    var_0 = ShowTelevisionMessage(gText_TV_LifeOnTheFarm_Advanced_FallDay17);
                    break;
                case DAY_18:
                    var_0 = ShowTelevisionMessage(gText_TV_LifeOnTheFarm_Advanced_FallDay18);
                    break;
                case DAY_19:
                    var_0 = ShowTelevisionMessage(gText_TV_LifeOnTheFarm_Advanced_FallDay19);
                    break;
                case DAY_20:
                    var_0 = ShowTelevisionMessage(gText_TV_LifeOnTheFarm_Advanced_FallDay20);
                    break;
                case DAY_21:
                    var_0 = ShowTelevisionMessage(gText_TV_LifeOnTheFarm_Advanced_FallDay21);
                    break;
                case DAY_22:
                    var_0 = ShowTelevisionMessage(gText_TV_LifeOnTheFarm_Advanced_FallDay22);
                    break;
                case DAY_23:
                    var_0 = ShowTelevisionMessage(gText_TV_LifeOnTheFarm_Advanced_FallDay23);
                    break;
                case DAY_24:
                    var_0 = ShowTelevisionMessage(gText_TV_LifeOnTheFarm_Advanced_FallDay24);
                    break;
                case DAY_25:
                    var_0 = ShowTelevisionMessage(gText_TV_LifeOnTheFarm_Advanced_FallDay25);
                    break;
                case DAY_26:
                    var_0 = ShowTelevisionMessage(gText_TV_LifeOnTheFarm_Advanced_FallDay26);
                    break;
                case DAY_27:
                    var_0 = ShowTelevisionMessage(gText_TV_LifeOnTheFarm_Advanced_FallDay27);
                    break;
                case DAY_28:
                    var_0 = ShowTelevisionMessage(gText_TV_LifeOnTheFarm_Advanced_FallDay28);
                    break;
                case DAY_29:
                    var_0 = ShowTelevisionMessage(gText_TV_LifeOnTheFarm_Advanced_FallDay29);
                    break;
                case DAY_30:
                    var_0 = ShowTelevisionMessage(gText_TV_LifeOnTheFarm_Advanced_FallDay30);
                    break;
            }
            break;
        case SEASON_WINTER:
            switch (VarGet(VAR_DAY))
            {
                case DAY_01:
                    var_0 = ShowTelevisionMessage(gText_TV_LifeOnTheFarm_Advanced_WinterDay01);
                    break;
                case DAY_02:
                    var_0 = ShowTelevisionMessage(gText_TV_LifeOnTheFarm_Advanced_WinterDay02);
                    break;
                case DAY_03:
                    var_0 = ShowTelevisionMessage(gText_TV_LifeOnTheFarm_Advanced_WinterDay03);
                    break;
                case DAY_04:
                    var_0 = ShowTelevisionMessage(gText_TV_LifeOnTheFarm_Advanced_WinterDay04);
                    break;
                case DAY_05:
                    var_0 = ShowTelevisionMessage(gText_TV_LifeOnTheFarm_Advanced_WinterDay05);
                    break;
                case DAY_06:
                    var_0 = ShowTelevisionMessage(gText_TV_LifeOnTheFarm_Advanced_WinterDay06);
                    break;
                case DAY_07:
                    var_0 = ShowTelevisionMessage(gText_TV_LifeOnTheFarm_Advanced_WinterDay07);
                    break;
                case DAY_08:
                    var_0 = ShowTelevisionMessage(gText_TV_LifeOnTheFarm_Advanced_WinterDay08);
                    break;
                case DAY_09:
                    var_0 = ShowTelevisionMessage(gText_TV_LifeOnTheFarm_Advanced_WinterDay09);
                    break;
                case DAY_10:
                    var_0 = ShowTelevisionMessage(gText_TV_LifeOnTheFarm_Advanced_WinterDay10);
                    break;
                case DAY_11:
                    var_0 = ShowTelevisionMessage(gText_TV_LifeOnTheFarm_Advanced_WinterDay11);
                    break;
                case DAY_12:
                    var_0 = ShowTelevisionMessage(gText_TV_LifeOnTheFarm_Advanced_WinterDay12);
                    break;
                case DAY_13:
                    var_0 = ShowTelevisionMessage(gText_TV_LifeOnTheFarm_Advanced_WinterDay13);
                    break;
                case DAY_14:
                    var_0 = ShowTelevisionMessage(gText_TV_LifeOnTheFarm_Advanced_WinterDay14);
                    break;
                case DAY_15:
                    var_0 = ShowTelevisionMessage(gText_TV_LifeOnTheFarm_Advanced_WinterDay15);
                    break;
                case DAY_16:
                    var_0 = ShowTelevisionMessage(gText_TV_LifeOnTheFarm_Advanced_WinterDay16);
                    break;
                case DAY_17:
                    var_0 = ShowTelevisionMessage(gText_TV_LifeOnTheFarm_Advanced_WinterDay17);
                    break;
                case DAY_18:
                    var_0 = ShowTelevisionMessage(gText_TV_LifeOnTheFarm_Advanced_WinterDay18);
                    break;
                case DAY_19:
                    var_0 = ShowTelevisionMessage(gText_TV_LifeOnTheFarm_Advanced_WinterDay19);
                    break;
                case DAY_20:
                    var_0 = ShowTelevisionMessage(gText_TV_LifeOnTheFarm_Advanced_WinterDay20);
                    break;
                case DAY_21:
                    var_0 = ShowTelevisionMessage(gText_TV_LifeOnTheFarm_Advanced_WinterDay21);
                    break;
                case DAY_22:
                    var_0 = ShowTelevisionMessage(gText_TV_LifeOnTheFarm_Advanced_WinterDay22);
                    break;
                case DAY_23:
                    var_0 = ShowTelevisionMessage(gText_TV_LifeOnTheFarm_Advanced_WinterDay23);
                    break;
                case DAY_24:
                    var_0 = ShowTelevisionMessage(gText_TV_LifeOnTheFarm_Advanced_WinterDay24);
                    break;
                case DAY_25:
                    var_0 = ShowTelevisionMessage(gText_TV_LifeOnTheFarm_Advanced_WinterDay25);
                    break;
                case DAY_26:
                    var_0 = ShowTelevisionMessage(gText_TV_LifeOnTheFarm_Advanced_WinterDay26);
                    break;
                case DAY_27:
                    var_0 = ShowTelevisionMessage(gText_TV_LifeOnTheFarm_Advanced_WinterDay27);
                    break;
                case DAY_28:
                    var_0 = ShowTelevisionMessage(gText_TV_LifeOnTheFarm_Advanced_WinterDay28);
                    break;
                case DAY_29:
                    var_0 = ShowTelevisionMessage(gText_TV_LifeOnTheFarm_Advanced_WinterDay29);
                    break;
                case DAY_30:
                    var_0 = ShowTelevisionMessage(gText_TV_LifeOnTheFarm_Advanced_WinterDay30);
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
