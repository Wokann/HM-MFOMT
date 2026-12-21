#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0326_SystemMenu_TelephoneDirectory.h"

void EventScript_0326_SystemMenu_TelephoneDirectory(void)
{
    int var_0, var_1, var_2;
    var_1 = FALSE;
    OpenTalkWindow();
    do
    {
        switch (var_1)
        {
            case FALSE:
                var_0 = Show6TalkChoices(gText_SystemMenu_TelephoneDirectory_Blacksmith, gText_SystemMenu_TelephoneDirectory_Supermarket, gText_SystemMenu_TelephoneDirectory_Woodcutter, gText_SystemMenu_TelephoneDirectory_Clinic, gText_SystemMenu_TelephoneDirectory_AjaWinery, gText_SystemMenu_TelephoneDirectory_Other);
                switch (var_0)
                {
                    case CHOICE_OPTION_1:
                        CloseTalkWindow();
                        FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                        ShowReferencePage(REFERENCE_PAGE_PHONE_SAIBARA_BLACKSMITH);
                        FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                        var_2 = TRUE;
                        break;
                    case CHOICE_OPTION_2:
                        CloseTalkWindow();
                        FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                        ShowReferencePage(REFERENCE_PAGE_PHONE_SUPERMARKET);
                        FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                        var_2 = TRUE;
                        break;
                    case CHOICE_OPTION_3:
                        CloseTalkWindow();
                        FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                        ShowReferencePage(REFERENCE_PAGE_PHONE_WOODCUTTER_HOUSE);
                        FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                        var_2 = TRUE;
                        break;
                    case CHOICE_OPTION_4:
                        CloseTalkWindow();
                        FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                        ShowReferencePage(REFERENCE_PAGE_PHONE_MINERAL_TOWN_CLINIC);
                        FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                        var_2 = TRUE;
                        break;
                    case CHOICE_OPTION_5:
                        CloseTalkWindow();
                        FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                        ShowReferencePage(REFERENCE_PAGE_PHONE_AJA_WINERY);
                        FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                        var_2 = TRUE;
                        break;
                    case CHOICE_OPTION_6:
                        var_1 = TRUE;
                        var_2 = FALSE;
                        break;
                }
                break;
            case TRUE:
                var_0 = Show6TalkChoices(gText_SystemMenu_TelephoneDirectory_Inn, gText_SystemMenu_TelephoneDirectory_KaisSeasideLodge, gText_SystemMenu_TelephoneDirectory_PoultryFarm, gText_SystemMenu_TelephoneDirectory_YodelFarm, gText_SystemMenu_TelephoneDirectory_WonsShop, gText_SystemMenu_TelephoneDirectory_Other);
                switch (var_0)
                {
                    case CHOICE_OPTION_1:
                        CloseTalkWindow();
                        FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                        ShowReferencePage(REFERENCE_PAGE_PHONE_DOUGS_INN);
                        FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                        var_2 = TRUE;
                        break;
                    case CHOICE_OPTION_2:
                        CloseTalkWindow();
                        FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                        ShowReferencePage(REFERENCE_PAGE_PHONE_KAIS_SEASIDE_LODGE);
                        FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                        var_2 = TRUE;
                        break;
                    case CHOICE_OPTION_3:
                        CloseTalkWindow();
                        FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                        ShowReferencePage(REFERENCE_PAGE_PHONE_POULTRY_FARM);
                        FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                        var_2 = TRUE;
                        break;
                    case CHOICE_OPTION_4:
                        CloseTalkWindow();
                        FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                        ShowReferencePage(REFERENCE_PAGE_PHONE_YODEL_FARM);
                        FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                        var_2 = TRUE;
                        break;
                    case CHOICE_OPTION_5:
                        CloseTalkWindow();
                        FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                        ShowReferencePage(REFERENCE_PAGE_PHONE_WONS_SHOP);
                        FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                        var_2 = TRUE;
                        break;
                    case CHOICE_OPTION_6:
                        var_1 = FALSE;
                        var_2 = FALSE;
                        break;
                }
                break;
        }
    }
    while (var_2 == FALSE);
}
