#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1106_TV_DuelingChefs.h"

void EventScript_1106_TV_DuelingChefs(void)
{
    int var_0;
    SetTextVariableToString(TEXT_VARIABLE_1, gText_TV_DuelingChefs_ScheduleCaption);
    SetTextVariableToString(TEXT_VARIABLE_2, gText_TV_DuelingChefs_NetworkTitle);
    SetTextVariableToString(TEXT_VARIABLE_3, gText_TV_DuelingChefs_TastingCaption);
    SetTextVariableToString(TEXT_VARIABLE_4, gText_TV_DuelingChefs_LayoutPadding);
    switch (VarGet(VAR_TV_DUELING_CHEFS_EPISODE_INDEX))
    {
        case 0:
            var_0 = ShowTelevisionMessage(gText_TV_DuelingChefs_Episode01);
            break;
        case 1:
            var_0 = ShowTelevisionMessage(gText_TV_DuelingChefs_Episode02);
            break;
        case 2:
            var_0 = ShowTelevisionMessage(gText_TV_DuelingChefs_Episode03);
            break;
        case 3:
            var_0 = ShowTelevisionMessage(gText_TV_DuelingChefs_Episode04);
            break;
        case 4:
            var_0 = ShowTelevisionMessage(gText_TV_DuelingChefs_Episode05);
            break;
        case 5:
            var_0 = ShowTelevisionMessage(gText_TV_DuelingChefs_Episode06);
            break;
        case 6:
            var_0 = ShowTelevisionMessage(gText_TV_DuelingChefs_Episode07);
            break;
        case 7:
            var_0 = ShowTelevisionMessage(gText_TV_DuelingChefs_Episode08);
            break;
        case 8:
            var_0 = ShowTelevisionMessage(gText_TV_DuelingChefs_Episode09);
            break;
        case 9:
            var_0 = ShowTelevisionMessage(gText_TV_DuelingChefs_Episode10);
            break;
        case 10:
            var_0 = ShowTelevisionMessage(gText_TV_DuelingChefs_Episode11);
            break;
        case 11:
            var_0 = ShowTelevisionMessage(gText_TV_DuelingChefs_Episode12);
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
        script_dead_jump:
    }
}
