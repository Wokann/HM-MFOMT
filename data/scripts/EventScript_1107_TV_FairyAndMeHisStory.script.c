#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1107_TV_FairyAndMeHisStory.h"

void EventScript_1107_TV_FairyAndMeHisStory(void)
{
    int var_0;
    SetTextVariableToString(TEXT_VARIABLE_1, gText_TV_FairyAndMeHisStory_ProgramTitle);
    SetTextVariableToString(TEXT_VARIABLE_2, gText_TV_FairyAndMeHisStory_StoryTitle);
    SetTextVariableToString(TEXT_VARIABLE_3, gText_TV_FairyAndMeHisStory_ToBeContinuedCaption);
    SetTextVariableToString(TEXT_VARIABLE_4, gText_TV_FairyAndMeHisStory_LayoutPadding);
    switch (VarGet(VAR_TV_FAIRY_AND_ME_HIS_STORY_EPISODE_INDEX))
    {
        case 0:
            var_0 = ShowTelevisionMessage(gText_TV_FairyAndMeHisStory_Episode01);
            break;
        case 1:
            var_0 = ShowTelevisionMessage(gText_TV_FairyAndMeHisStory_Episode02);
            break;
        case 2:
            var_0 = ShowTelevisionMessage(gText_TV_FairyAndMeHisStory_Episode03);
            break;
        case 3:
            var_0 = ShowTelevisionMessage(gText_TV_FairyAndMeHisStory_Episode04);
            break;
        case 4:
            var_0 = ShowTelevisionMessage(gText_TV_FairyAndMeHisStory_Episode05);
            break;
        case 5:
            var_0 = ShowTelevisionMessage(gText_TV_FairyAndMeHisStory_Episode06);
            break;
        case 6:
            var_0 = ShowTelevisionMessage(gText_TV_FairyAndMeHisStory_Episode07);
            break;
        case 7:
            var_0 = ShowTelevisionMessage(gText_TV_FairyAndMeHisStory_Episode08);
            break;
        case 8:
            var_0 = ShowTelevisionMessage(gText_TV_FairyAndMeHisStory_Episode09);
            break;
        case 9:
            var_0 = ShowTelevisionMessage(gText_TV_FairyAndMeHisStory_Episode10);
            break;
        case 10:
            var_0 = ShowTelevisionMessage(gText_TV_FairyAndMeHisStory_Episode11);
            break;
        case 11:
            var_0 = ShowTelevisionMessage(gText_TV_FairyAndMeHisStory_Episode12);
            break;
        case 12:
            var_0 = ShowTelevisionMessage(gText_TV_FairyAndMeHisStory_Episode13);
            break;
        case 13:
            var_0 = ShowTelevisionMessage(gText_TV_FairyAndMeHisStory_Episode14);
            break;
        case 14:
            var_0 = ShowTelevisionMessage(gText_TV_FairyAndMeHisStory_Episode15);
            break;
        case 15:
            var_0 = ShowTelevisionMessage(gText_TV_FairyAndMeHisStory_Episode16);
            break;
        case 16:
            var_0 = ShowTelevisionMessage(gText_TV_FairyAndMeHisStory_Episode17);
            break;
        case 17:
            var_0 = ShowTelevisionMessage(gText_TV_FairyAndMeHisStory_Episode18);
            break;
        case 18:
            var_0 = ShowTelevisionMessage(gText_TV_FairyAndMeHisStory_Episode19);
            break;
        case 19:
            var_0 = ShowTelevisionMessage(gText_TV_FairyAndMeHisStory_Episode20);
            break;
        case 20:
            var_0 = ShowTelevisionMessage(gText_TV_FairyAndMeHisStory_Episode21);
            break;
        case 21:
            var_0 = ShowTelevisionMessage(gText_TV_FairyAndMeHisStory_Episode22);
            break;
        case 22:
            var_0 = ShowTelevisionMessage(gText_TV_FairyAndMeHisStory_Episode23);
            break;
        case 23:
            var_0 = ShowTelevisionMessage(gText_TV_FairyAndMeHisStory_Episode24);
            break;
        case 24:
            var_0 = ShowTelevisionMessage(gText_TV_FairyAndMeHisStory_Episode25);
            break;
        case 25:
            var_0 = ShowTelevisionMessage(gText_TV_FairyAndMeHisStory_Episode26);
            break;
        case 26:
            var_0 = ShowTelevisionMessage(gText_TV_FairyAndMeHisStory_Episode27);
            break;
        case 27:
            var_0 = ShowTelevisionMessage(gText_TV_FairyAndMeHisStory_Episode28);
            break;
        case 28:
            var_0 = ShowTelevisionMessage(gText_TV_FairyAndMeHisStory_Episode29);
            break;
        case 29:
            var_0 = ShowTelevisionMessage(gText_TV_FairyAndMeHisStory_Episode30);
            break;
        case 30:
            var_0 = ShowTelevisionMessage(gText_TV_FairyAndMeHisStory_Episode31);
            break;
        case 31:
            var_0 = ShowTelevisionMessage(gText_TV_FairyAndMeHisStory_Episode32);
            break;
        case 32:
            var_0 = ShowTelevisionMessage(gText_TV_FairyAndMeHisStory_Episode33);
            break;
        case 33:
            var_0 = ShowTelevisionMessage(gText_TV_FairyAndMeHisStory_Episode34);
            break;
        case 34:
            var_0 = ShowTelevisionMessage(gText_TV_FairyAndMeHisStory_Episode35);
            break;
        case 35:
            var_0 = ShowTelevisionMessage(gText_TV_FairyAndMeHisStory_Episode36);
            break;
        case 36:
            var_0 = ShowTelevisionMessage(gText_TV_FairyAndMeHisStory_Episode37);
            break;
        case 37:
            var_0 = ShowTelevisionMessage(gText_TV_FairyAndMeHisStory_Episode38);
            EndTelevisionProgram();
            CloseTalkWindow();
            VarSet(VAR_TV_FAIRY_AND_ME_HIS_STORY_COMPLETED, TRUE);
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
        script_dead_jump:
    }
}
