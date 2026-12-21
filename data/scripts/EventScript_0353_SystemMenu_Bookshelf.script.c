#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0353_SystemMenu_Bookshelf.h"

void EventScript_0353_SystemMenu_Bookshelf(void)
{
    int var_0;
    OpenTalkWindow();
    var_0 = Show3TalkChoices(gText_SystemMenu_Bookshelf_MenuBooks, gText_SystemMenu_Bookshelf_MenuLetters, gText_SystemMenu_Bookshelf_Exit);
    switch (var_0)
    {
        case CHOICE_OPTION_1:
            CloseTalkWindow();
            FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
            OpenBookList();
            FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
            break;
        case CHOICE_OPTION_2:
            if (GetReadLetterCount() == 0)
            {
                ShowInstantTalkMessage(gText_SystemMenu_Bookshelf_NoLetterInside);
                CloseTalkWindow();
            }
            else
            {
                CloseTalkWindow();
                FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                OpenLetterList();
                FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
            }
            break;
        case CHOICE_OPTION_3:
            CloseTalkWindow();
            break;
    }
}
