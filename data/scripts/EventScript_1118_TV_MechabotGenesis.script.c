#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1118_TV_MechabotGenesis.h"

void EventScript_1118_TV_MechabotGenesis(void)
{
    int var_0;
    SetTextVariableToString(TEXT_VARIABLE_1, gText_TV_MechabotGenesis_ProgramTitle);
    SetTextVariableToString(TEXT_VARIABLE_2, gText_TV_MechabotGenesis_UltrorTitle);
    SetTextVariableToString(TEXT_VARIABLE_3, gText_TV_MechabotGenesis_BeginsHereCaption);
    SetTextVariableToString(TEXT_VARIABLE_4, gText_TV_MechabotGenesis_LayoutPadding);
    switch (VarGet(VAR_TV_MECHABOT_ULTROR_ZERO_EPISODE_INDEX))
    {
        case 0:
            var_0 = ShowTelevisionMessage(gText_TV_MechabotGenesis_Episode01);
            break;
        case 1:
            var_0 = ShowTelevisionMessage(gText_TV_MechabotGenesis_Episode02);
            break;
        case 2:
            var_0 = ShowTelevisionMessage(gText_TV_MechabotGenesis_Episode03);
            break;
        case 3:
            var_0 = ShowTelevisionMessage(gText_TV_MechabotGenesis_Episode04);
            break;
        case 4:
            var_0 = ShowTelevisionMessage(gText_TV_MechabotGenesis_Episode05);
            break;
        case 5:
            var_0 = ShowTelevisionMessage(gText_TV_MechabotGenesis_Episode06);
            break;
        case 6:
            var_0 = ShowTelevisionMessage(gText_TV_MechabotGenesis_Episode07);
            break;
        case 7:
            var_0 = ShowTelevisionMessage(gText_TV_MechabotGenesis_Episode08);
            break;
        case 8:
            var_0 = ShowTelevisionMessage(gText_TV_MechabotGenesis_Episode09);
            break;
        case 9:
            var_0 = ShowTelevisionMessage(gText_TV_MechabotGenesis_Episode10);
            break;
        case 10:
            var_0 = ShowTelevisionMessage(gText_TV_MechabotGenesis_Episode11);
            break;
        case 11:
            var_0 = ShowTelevisionMessage(gText_TV_MechabotGenesis_Episode12);
            break;
        case 12:
            var_0 = ShowTelevisionMessage(gText_TV_MechabotGenesis_Episode13);
            break;
        case 13:
            var_0 = ShowTelevisionMessage(gText_TV_MechabotGenesis_Episode14);
            break;
        case 14:
            var_0 = ShowTelevisionMessage(gText_TV_MechabotGenesis_Episode15);
            break;
        case 15:
            var_0 = ShowTelevisionMessage(gText_TV_MechabotGenesis_Episode16);
            break;
        case 16:
            var_0 = ShowTelevisionMessage(gText_TV_MechabotGenesis_Episode17);
            break;
        case 17:
            var_0 = ShowTelevisionMessage(gText_TV_MechabotGenesis_Episode18);
            break;
        case 18:
            var_0 = ShowTelevisionMessage(gText_TV_MechabotGenesis_Episode19);
            break;
        case 19:
            var_0 = ShowTelevisionMessage(gText_TV_MechabotGenesis_Episode20);
            EndTelevisionProgram();
            CloseTalkWindow();
            VarSet(VAR_TV_MECHABOT_ULTROR_ZERO_COMPLETED, TRUE);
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
            JumpToScript(EventScript_0549_TV_EntertainmentChannel);
            break;
        case TELEVISION_INPUT_ADVANCE_TEXT:
        case TELEVISION_INPUT_TURN_OFF:
            break;
    }
}
