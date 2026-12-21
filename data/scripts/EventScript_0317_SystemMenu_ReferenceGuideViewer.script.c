#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0317_SystemMenu_ReferenceGuideViewer.h"

void EventScript_0317_SystemMenu_ReferenceGuideViewer(void)
{
    int var_0, var_1, var_2;
    var_1 = 0;
    var_2 = 0;
    if (GetPlayerHeldItemKind() == HELD_ITEM_KIND_ARTICLE)
    {
        if (GetPlayerHeldArticleId() == ITEM_ARTICLE_RIDDLE_BOOK)
        {
            JumpToScript(EventScript_1131_MinigameEvent_OneHundredQuestionQuiz);
        }
        if (GetPlayerHeldArticleId() == ITEM_ARTICLE_ALL_ABOUT_LETTERS)
        {
            do
            {
                OpenTalkWindow();
                if (var_1 == 0)
                {
                    SetTalkNameplateText(gText_SystemMenu_ReferenceGuideViewer_Letters_Page01Of28);
                    var_0 = Show6TalkChoices(gText_SystemMenu_ReferenceGuideViewer_PreviousPage, gText_SystemMenu_ReferenceGuideViewer_Menu_NewYearCliffAtWinery, gText_SystemMenu_ReferenceGuideViewer_Menu_NewYearCliffAtInn, gText_SystemMenu_ReferenceGuideViewer_NextPage, gText_SystemMenu_ReferenceGuideViewer_Menu_NewYearCliffAndAnn, gText_SystemMenu_ReferenceGuideViewer_Exit);
                    switch (var_0)
                    {
                        case CHOICE_OPTION_1:
                            var_1 = 27;
                            break;
                        case CHOICE_OPTION_2:
                            CloseTalkWindow();
                            FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                            ShowReferencePage(REFERENCE_PAGE_NEW_YEAR_CLIFF_AT_WINERY);
                            FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                            break;
                        case CHOICE_OPTION_3:
                            CloseTalkWindow();
                            FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                            ShowReferencePage(REFERENCE_PAGE_NEW_YEAR_CLIFF_AT_INN);
                            FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                            break;
                        case CHOICE_OPTION_4:
                            var_1 = 1;
                            break;
                        case CHOICE_OPTION_5:
                            CloseTalkWindow();
                            FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                            ShowReferencePage(REFERENCE_PAGE_NEW_YEAR_CLIFF_AND_ANN);
                            FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                            break;
                        case CHOICE_OPTION_6:
                            CloseTalkWindow();
                            return;
                        script_dead_jump:
                    }
                }
                else
                {
                    if (var_1 == 1)
                    {
                        SetTalkNameplateText(gText_SystemMenu_ReferenceGuideViewer_Letters_Page02Of28);
                        var_0 = Show6TalkChoices(gText_SystemMenu_ReferenceGuideViewer_PreviousPage, gText_SystemMenu_ReferenceGuideViewer_Menu_NewYearDoctorWithElli, gText_SystemMenu_ReferenceGuideViewer_Menu_NewYearDoctorAndElli, gText_SystemMenu_ReferenceGuideViewer_NextPage, gText_SystemMenu_ReferenceGuideViewer_Menu_NewYearMineralClinic, gText_SystemMenu_ReferenceGuideViewer_Menu_NewYearPoultryFarmFamily);
                        switch (var_0)
                        {
                            case CHOICE_OPTION_1:
                                var_1 = 0;
                                break;
                            case CHOICE_OPTION_2:
                                CloseTalkWindow();
                                FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                ShowReferencePage(REFERENCE_PAGE_NEW_YEAR_DOCTOR_WITH_ELLI);
                                FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                break;
                            case CHOICE_OPTION_3:
                                CloseTalkWindow();
                                FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                ShowReferencePage(REFERENCE_PAGE_NEW_YEAR_DOCTOR_AND_ELLI);
                                FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                break;
                            case CHOICE_OPTION_4:
                                var_1 = 2;
                                break;
                            case CHOICE_OPTION_5:
                                CloseTalkWindow();
                                FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                ShowReferencePage(REFERENCE_PAGE_NEW_YEAR_MINERAL_CLINIC);
                                FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                break;
                            case CHOICE_OPTION_6:
                                CloseTalkWindow();
                                FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                ShowReferencePage(REFERENCE_PAGE_NEW_YEAR_POULTRY_FARM_FAMILY);
                                FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                break;
                        }
                    }
                    else
                    {
                        if (var_1 == 2)
                        {
                            SetTalkNameplateText(gText_SystemMenu_ReferenceGuideViewer_Letters_Page03Of28);
                            var_0 = Show6TalkChoices(gText_SystemMenu_ReferenceGuideViewer_PreviousPage, gText_SystemMenu_ReferenceGuideViewer_Menu_NewYearPoultryFarmWithoutPopuri, gText_SystemMenu_ReferenceGuideViewer_Menu_NewYearPoultryFarmToPopuri, gText_SystemMenu_ReferenceGuideViewer_NextPage, gText_SystemMenu_ReferenceGuideViewer_Menu_NewYearPoultryFarmRickAndKaren, gText_SystemMenu_ReferenceGuideViewer_Menu_NewYearLilliaToRickAndPlayer);
                            switch (var_0)
                            {
                                case CHOICE_OPTION_1:
                                    var_1 = 1;
                                    break;
                                case CHOICE_OPTION_2:
                                    CloseTalkWindow();
                                    FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                    ShowReferencePage(REFERENCE_PAGE_NEW_YEAR_POULTRY_FARM_WITHOUT_POPURI);
                                    FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                    break;
                                case CHOICE_OPTION_3:
                                    CloseTalkWindow();
                                    FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                    ShowReferencePage(REFERENCE_PAGE_NEW_YEAR_POULTRY_FARM_TO_POPURI);
                                    FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                    break;
                                case CHOICE_OPTION_4:
                                    var_1 = 3;
                                    break;
                                case CHOICE_OPTION_5:
                                    CloseTalkWindow();
                                    FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                    ShowReferencePage(REFERENCE_PAGE_NEW_YEAR_POULTRY_FARM_RICK_AND_KAREN);
                                    FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                    break;
                                case CHOICE_OPTION_6:
                                    CloseTalkWindow();
                                    FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                    ShowReferencePage(REFERENCE_PAGE_NEW_YEAR_LILLIA_TO_RICK_AND_PLAYER);
                                    FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                    break;
                            }
                        }
                        else
                        {
                            if (var_1 == 3)
                            {
                                SetTalkNameplateText(gText_SystemMenu_ReferenceGuideViewer_Letters_Page04Of28);
#if defined(REGION_JP)
                                var_0 = Show6TalkChoices(gText_SystemMenu_ReferenceGuideViewer_PreviousPage, gText_SystemMenu_ReferenceGuideViewer_Menu_NewYearGrayFormal, gText_SystemMenu_ReferenceGuideViewer_Menu_NewYearGrayFriendly, gText_SystemMenu_ReferenceGuideViewer_NextPage, gText_SystemMenu_ReferenceGuideViewer_Menu_NewYearNamesStartingWithKa, gText_SystemMenu_ReferenceGuideViewer_Menu_NewYearKaiAndPopuri);
#elif defined(REGION_US)
                                var_0 = Show6TalkChoices(gText_SystemMenu_ReferenceGuideViewer_PreviousPage, gText_SystemMenu_ReferenceGuideViewer_Menu_NewYearGrayFormal, gText_SystemMenu_ReferenceGuideViewer_Menu_NewYearGrayFriendly, gText_SystemMenu_ReferenceGuideViewer_NextPage, gText_SystemMenu_ReferenceGuideViewer_Menu_NewYearKai, gText_SystemMenu_ReferenceGuideViewer_Menu_NewYearKaiAndPopuri);
#endif
                                switch (var_0)
                                {
                                    case CHOICE_OPTION_1:
                                        var_1 = 2;
                                        break;
                                    case CHOICE_OPTION_2:
                                        CloseTalkWindow();
                                        FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                        ShowReferencePage(REFERENCE_PAGE_NEW_YEAR_GRAY_FORMAL);
                                        FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                        break;
                                    case CHOICE_OPTION_3:
                                        CloseTalkWindow();
                                        FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                        ShowReferencePage(REFERENCE_PAGE_NEW_YEAR_GRAY_FRIENDLY);
                                        FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                        break;
                                    case CHOICE_OPTION_4:
                                        var_1 = 4;
                                        break;
                                    case CHOICE_OPTION_5:
                                        CloseTalkWindow();
                                        FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                        ShowReferencePage(REFERENCE_PAGE_NEW_YEAR_KAI);
                                        FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                        break;
                                    case CHOICE_OPTION_6:
                                        CloseTalkWindow();
                                        FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                        ShowReferencePage(REFERENCE_PAGE_NEW_YEAR_KAI_AND_POPURI);
                                        FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                        break;
                                }
                            }
                            else
                            {
                                if (var_1 == 4)
                                {
                                    SetTalkNameplateText(gText_SystemMenu_ReferenceGuideViewer_Letters_Page05Of28);
                                    var_0 = Show6TalkChoices(gText_SystemMenu_ReferenceGuideViewer_PreviousPage, gText_SystemMenu_ReferenceGuideViewer_Menu_NewYearJeff, gText_SystemMenu_ReferenceGuideViewer_Menu_NewYearSaibara, gText_SystemMenu_ReferenceGuideViewer_NextPage, gText_SystemMenu_ReferenceGuideViewer_Menu_NewYearDougInn, gText_SystemMenu_ReferenceGuideViewer_Menu_NewYearDougToAnnAndPlayer);
                                    switch (var_0)
                                    {
                                        case CHOICE_OPTION_1:
                                            var_1 = 3;
                                            break;
                                        case CHOICE_OPTION_2:
                                            CloseTalkWindow();
                                            FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                            ShowReferencePage(REFERENCE_PAGE_NEW_YEAR_JEFF);
                                            FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                            break;
                                        case CHOICE_OPTION_3:
                                            CloseTalkWindow();
                                            FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                            ShowReferencePage(REFERENCE_PAGE_NEW_YEAR_SAIBARA);
                                            FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                            break;
                                        case CHOICE_OPTION_4:
                                            var_1 = 5;
                                            break;
                                        case CHOICE_OPTION_5:
                                            CloseTalkWindow();
                                            FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                            ShowReferencePage(REFERENCE_PAGE_NEW_YEAR_DOUG_INN);
                                            FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                            break;
                                        case CHOICE_OPTION_6:
                                            CloseTalkWindow();
                                            FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                            ShowReferencePage(REFERENCE_PAGE_NEW_YEAR_DOUG_TO_ANN_AND_PLAYER);
                                            FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                            break;
                                    }
                                }
                                else
                                {
                                    if (var_1 == 5)
                                    {
                                        SetTalkNameplateText(gText_SystemMenu_ReferenceGuideViewer_Letters_Page06Of28);
#if defined(REGION_JP)
                                        var_0 = Show6TalkChoices(gText_SystemMenu_ReferenceGuideViewer_PreviousPage, gText_SystemMenu_ReferenceGuideViewer_Menu_NewYearNamesStartingWithKa, gText_SystemMenu_ReferenceGuideViewer_Menu_NewYearBasilAndAnna, gText_SystemMenu_ReferenceGuideViewer_NextPage, gText_SystemMenu_ReferenceGuideViewer_Menu_NewYearMayAndBarley, gText_SystemMenu_ReferenceGuideViewer_Menu_NewYearThomasAndHarris);
#elif defined(REGION_US)
                                        var_0 = Show6TalkChoices(gText_SystemMenu_ReferenceGuideViewer_PreviousPage, gText_SystemMenu_ReferenceGuideViewer_Menu_NewYearCarter, gText_SystemMenu_ReferenceGuideViewer_Menu_NewYearBasilAndAnna, gText_SystemMenu_ReferenceGuideViewer_NextPage, gText_SystemMenu_ReferenceGuideViewer_Menu_NewYearMayAndBarley, gText_SystemMenu_ReferenceGuideViewer_Menu_NewYearThomasAndHarris);
#endif
                                        switch (var_0)
                                        {
                                            case CHOICE_OPTION_1:
                                                var_1 = 4;
                                                break;
                                            case CHOICE_OPTION_2:
                                                CloseTalkWindow();
                                                FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                ShowReferencePage(REFERENCE_PAGE_NEW_YEAR_CARTER);
                                                FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                break;
                                            case CHOICE_OPTION_3:
                                                CloseTalkWindow();
                                                FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                ShowReferencePage(REFERENCE_PAGE_NEW_YEAR_BASIL_AND_ANNA);
                                                FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                break;
                                            case CHOICE_OPTION_4:
                                                var_1 = 6;
                                                break;
                                            case CHOICE_OPTION_5:
                                                CloseTalkWindow();
                                                FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                ShowReferencePage(REFERENCE_PAGE_NEW_YEAR_MAY_AND_BARLEY);
                                                FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                break;
                                            case CHOICE_OPTION_6:
                                                CloseTalkWindow();
                                                FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                ShowReferencePage(REFERENCE_PAGE_NEW_YEAR_THOMAS_AND_HARRIS_FARM);
                                                FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                break;
                                        }
                                    }
                                    else
                                    {
                                        if (var_1 == 6)
                                        {
                                            SetTalkNameplateText(gText_SystemMenu_ReferenceGuideViewer_Letters_Page07Of28);
#if defined(REGION_JP)
                                            var_0 = Show6TalkChoices(gText_SystemMenu_ReferenceGuideViewer_PreviousPage, gText_SystemMenu_ReferenceGuideViewer_Menu_NewYearThomasAndHarris, gText_SystemMenu_ReferenceGuideViewer_Menu_NewYearMannaAndDuke, gText_SystemMenu_ReferenceGuideViewer_NextPage, gText_SystemMenu_ReferenceGuideViewer_Menu_NewYearNamesStartingWithE, gText_SystemMenu_ReferenceGuideViewer_Menu_NewYearHarvestSprites);
#elif defined(REGION_US)
                                            var_0 = Show6TalkChoices(gText_SystemMenu_ReferenceGuideViewer_PreviousPage, gText_SystemMenu_ReferenceGuideViewer_Menu_NewYearThomasAndHarris, gText_SystemMenu_ReferenceGuideViewer_Menu_NewYearMannaAndDuke, gText_SystemMenu_ReferenceGuideViewer_NextPage, gText_SystemMenu_ReferenceGuideViewer_Menu_NewYearEllen, gText_SystemMenu_ReferenceGuideViewer_Menu_NewYearHarvestSprites);
#endif
                                            switch (var_0)
                                            {
                                                case CHOICE_OPTION_1:
                                                    var_1 = 5;
                                                    break;
                                                case CHOICE_OPTION_2:
                                                    CloseTalkWindow();
                                                    FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                    ShowReferencePage(REFERENCE_PAGE_NEW_YEAR_THOMAS_AND_HARRIS_TOWN);
                                                    FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                    break;
                                                case CHOICE_OPTION_3:
                                                    CloseTalkWindow();
                                                    FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                    ShowReferencePage(REFERENCE_PAGE_NEW_YEAR_MANNA_AND_DUKE);
                                                    FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                    break;
                                                case CHOICE_OPTION_4:
                                                    var_1 = 7;
                                                    break;
                                                case CHOICE_OPTION_5:
                                                    CloseTalkWindow();
                                                    FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                    ShowReferencePage(REFERENCE_PAGE_NEW_YEAR_ELLEN);
                                                    FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                    break;
                                                case CHOICE_OPTION_6:
                                                    CloseTalkWindow();
                                                    FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                    ShowReferencePage(REFERENCE_PAGE_NEW_YEAR_HARVEST_SPRITES);
                                                    FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                    break;
                                            }
                                        }
                                        else
                                        {
                                            if (var_1 == 7)
                                            {
                                                SetTalkNameplateText(gText_SystemMenu_ReferenceGuideViewer_Letters_Page08Of28);
#if defined(REGION_JP)
                                                var_0 = Show6TalkChoices(gText_SystemMenu_ReferenceGuideViewer_PreviousPage, gText_SystemMenu_ReferenceGuideViewer_Menu_NewYearPopuri, gText_SystemMenu_ReferenceGuideViewer_Menu_NewYearAnn, gText_SystemMenu_ReferenceGuideViewer_NextPage, gText_SystemMenu_ReferenceGuideViewer_Menu_NewYearNamesStartingWithKa, gText_SystemMenu_ReferenceGuideViewer_Menu_NewYearNamesStartingWithE);
#elif defined(REGION_US)
                                                var_0 = Show6TalkChoices(gText_SystemMenu_ReferenceGuideViewer_PreviousPage, gText_SystemMenu_ReferenceGuideViewer_Menu_NewYearPopuri, gText_SystemMenu_ReferenceGuideViewer_Menu_NewYearAnn, gText_SystemMenu_ReferenceGuideViewer_NextPage, gText_SystemMenu_ReferenceGuideViewer_Menu_NewYearKaren, gText_SystemMenu_ReferenceGuideViewer_Menu_NewYearElli);
#endif
                                                switch (var_0)
                                                {
                                                    case CHOICE_OPTION_1:
                                                        var_1 = 6;
                                                        break;
                                                    case CHOICE_OPTION_2:
                                                        CloseTalkWindow();
                                                        FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                        ShowReferencePage(REFERENCE_PAGE_NEW_YEAR_POPURI);
                                                        FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                        break;
                                                    case CHOICE_OPTION_3:
                                                        CloseTalkWindow();
                                                        FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                        ShowReferencePage(REFERENCE_PAGE_NEW_YEAR_ANN);
                                                        FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                        break;
                                                    case CHOICE_OPTION_4:
                                                        var_1 = 8;
                                                        break;
                                                    case CHOICE_OPTION_5:
                                                        CloseTalkWindow();
                                                        FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                        ShowReferencePage(REFERENCE_PAGE_NEW_YEAR_KAREN);
                                                        FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                        break;
                                                    case CHOICE_OPTION_6:
                                                        CloseTalkWindow();
                                                        FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                        ShowReferencePage(REFERENCE_PAGE_NEW_YEAR_ELLI);
                                                        FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                        break;
                                                }
                                            }
                                            else
                                            {
                                                if (var_1 == 8)
                                                {
                                                    SetTalkNameplateText(gText_SystemMenu_ReferenceGuideViewer_Letters_Page09Of28);
                                                    var_0 = Show6TalkChoices(gText_SystemMenu_ReferenceGuideViewer_PreviousPage, gText_SystemMenu_ReferenceGuideViewer_Menu_NewYearMary, gText_SystemMenu_ReferenceGuideViewer_Menu_DougsInnEarlyClosingNotice, gText_SystemMenu_ReferenceGuideViewer_NextPage, gText_SystemMenu_ReferenceGuideViewer_Menu_BirthdayPopuri, gText_SystemMenu_ReferenceGuideViewer_Menu_BirthdayAnn);
                                                    switch (var_0)
                                                    {
                                                        case CHOICE_OPTION_1:
                                                            var_1 = 7;
                                                            break;
                                                        case CHOICE_OPTION_2:
                                                            CloseTalkWindow();
                                                            FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                            ShowReferencePage(REFERENCE_PAGE_NEW_YEAR_MARY);
                                                            FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                            break;
                                                        case CHOICE_OPTION_3:
                                                            CloseTalkWindow();
                                                            FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                            ShowReferencePage(REFERENCE_PAGE_DOUGS_INN_EARLY_CLOSING_NOTICE);
                                                            FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                            break;
                                                        case CHOICE_OPTION_4:
                                                            var_1 = 9;
                                                            break;
                                                        case CHOICE_OPTION_5:
                                                            CloseTalkWindow();
                                                            FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                            ShowReferencePage(REFERENCE_PAGE_BIRTHDAY_POPURI);
                                                            FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                            break;
                                                        case CHOICE_OPTION_6:
                                                            CloseTalkWindow();
                                                            FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                            ShowReferencePage(REFERENCE_PAGE_BIRTHDAY_ANN);
                                                            FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                            break;
                                                    }
                                                }
                                                else
                                                {
                                                    if (var_1 == 9)
                                                    {
                                                        SetTalkNameplateText(gText_SystemMenu_ReferenceGuideViewer_Letters_Page10Of28);
#if defined(REGION_JP)
                                                        var_0 = Show6TalkChoices(gText_SystemMenu_ReferenceGuideViewer_PreviousPage, gText_SystemMenu_ReferenceGuideViewer_Menu_BirthdayNamesStartingWithKa, gText_SystemMenu_ReferenceGuideViewer_Menu_BirthdayElli, gText_SystemMenu_ReferenceGuideViewer_NextPage, gText_SystemMenu_ReferenceGuideViewer_Menu_BirthdayMary, gText_SystemMenu_ReferenceGuideViewer_Menu_BirthdayNamesStartingWithKa);
#elif defined(REGION_US)
                                                        var_0 = Show6TalkChoices(gText_SystemMenu_ReferenceGuideViewer_PreviousPage, gText_SystemMenu_ReferenceGuideViewer_Menu_BirthdayKaren, gText_SystemMenu_ReferenceGuideViewer_Menu_BirthdayElli, gText_SystemMenu_ReferenceGuideViewer_NextPage, gText_SystemMenu_ReferenceGuideViewer_Menu_BirthdayMary, gText_SystemMenu_ReferenceGuideViewer_Menu_BirthdayKai);
#endif
                                                        switch (var_0)
                                                        {
                                                            case CHOICE_OPTION_1:
                                                                var_1 = 8;
                                                                break;
                                                            case CHOICE_OPTION_2:
                                                                CloseTalkWindow();
                                                                FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                ShowReferencePage(REFERENCE_PAGE_BIRTHDAY_KAREN);
                                                                FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                break;
                                                            case CHOICE_OPTION_3:
                                                                CloseTalkWindow();
                                                                FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                ShowReferencePage(REFERENCE_PAGE_BIRTHDAY_ELLI);
                                                                FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                break;
                                                            case CHOICE_OPTION_4:
                                                                var_1 = 10;
                                                                break;
                                                            case CHOICE_OPTION_5:
                                                                CloseTalkWindow();
                                                                FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                ShowReferencePage(REFERENCE_PAGE_BIRTHDAY_MARY);
                                                                FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                break;
                                                            case CHOICE_OPTION_6:
                                                                CloseTalkWindow();
                                                                FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                ShowReferencePage(REFERENCE_PAGE_BIRTHDAY_KAI);
                                                                FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                break;
                                                        }
                                                    }
                                                    else
                                                    {
                                                        if (var_1 == 10)
                                                        {
                                                            SetTalkNameplateText(gText_SystemMenu_ReferenceGuideViewer_Letters_Page11Of28);
                                                            var_0 = Show6TalkChoices(gText_SystemMenu_ReferenceGuideViewer_PreviousPage, gText_SystemMenu_ReferenceGuideViewer_Menu_BirthdayCliff, gText_SystemMenu_ReferenceGuideViewer_Menu_BirthdayDoctor, gText_SystemMenu_ReferenceGuideViewer_NextPage, gText_SystemMenu_ReferenceGuideViewer_Menu_ChildBirthKaiAndPopuri, gText_SystemMenu_ReferenceGuideViewer_Menu_ChildBirthCliffAndAnn);
                                                            switch (var_0)
                                                            {
                                                                case CHOICE_OPTION_1:
                                                                    var_1 = 9;
                                                                    break;
                                                                case CHOICE_OPTION_2:
                                                                    CloseTalkWindow();
                                                                    FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                    ShowReferencePage(REFERENCE_PAGE_BIRTHDAY_CLIFF);
                                                                    FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                    break;
                                                                case CHOICE_OPTION_3:
                                                                    CloseTalkWindow();
                                                                    FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                    ShowReferencePage(REFERENCE_PAGE_BIRTHDAY_DOCTOR);
                                                                    FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                    break;
                                                                case CHOICE_OPTION_4:
                                                                    var_1 = 11;
                                                                    break;
                                                                case CHOICE_OPTION_5:
                                                                    CloseTalkWindow();
                                                                    FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                    ShowReferencePage(REFERENCE_PAGE_CHILD_BIRTH_KAI_AND_POPURI);
                                                                    FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                    break;
                                                                case CHOICE_OPTION_6:
                                                                    CloseTalkWindow();
                                                                    FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                    ShowReferencePage(REFERENCE_PAGE_CHILD_BIRTH_CLIFF_AND_ANN);
                                                                    FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                    break;
                                                            }
                                                        }
                                                        else
                                                        {
                                                            if (var_1 == 11)
                                                            {
                                                                SetTalkNameplateText(gText_SystemMenu_ReferenceGuideViewer_Letters_Page12Of28);
                                                                var_0 = Show6TalkChoices(gText_SystemMenu_ReferenceGuideViewer_PreviousPage, gText_SystemMenu_ReferenceGuideViewer_Menu_ChildBirthRickAndKaren, gText_SystemMenu_ReferenceGuideViewer_Menu_ChildBirthDoctorAndElli, gText_SystemMenu_ReferenceGuideViewer_NextPage, gText_SystemMenu_ReferenceGuideViewer_Menu_ChildBirthMaryAndGray, gText_SystemMenu_ReferenceGuideViewer_Menu_ChildBirthThomasAndHarris);
                                                                switch (var_0)
                                                                {
                                                                    case CHOICE_OPTION_1:
                                                                        var_1 = 10;
                                                                        break;
                                                                    case CHOICE_OPTION_2:
                                                                        CloseTalkWindow();
                                                                        FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                        ShowReferencePage(REFERENCE_PAGE_CHILD_BIRTH_RICK_AND_KAREN);
                                                                        FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                        break;
                                                                    case CHOICE_OPTION_3:
                                                                        CloseTalkWindow();
                                                                        FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                        ShowReferencePage(REFERENCE_PAGE_CHILD_BIRTH_DOCTOR_AND_ELLI);
                                                                        FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                        break;
                                                                    case CHOICE_OPTION_4:
                                                                        var_1 = 12;
                                                                        break;
                                                                    case CHOICE_OPTION_5:
                                                                        CloseTalkWindow();
                                                                        FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                        ShowReferencePage(REFERENCE_PAGE_CHILD_BIRTH_MARY_AND_GRAY);
                                                                        FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                        break;
                                                                    case CHOICE_OPTION_6:
                                                                        CloseTalkWindow();
                                                                        FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                        ShowReferencePage(REFERENCE_PAGE_CHILD_BIRTH_THOMAS_AND_HARRIS);
                                                                        FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                        break;
                                                                }
                                                            }
                                                            else
                                                            {
                                                                if (var_1 == 12)
                                                                {
                                                                    SetTalkNameplateText(gText_SystemMenu_ReferenceGuideViewer_Letters_Page13Of28);
                                                                    var_0 = Show6TalkChoices(gText_SystemMenu_ReferenceGuideViewer_PreviousPage, gText_SystemMenu_ReferenceGuideViewer_Menu_ShopNewsStrawberrySeeds, gText_SystemMenu_ReferenceGuideViewer_Menu_ShopNewsPumpkinSeeds, gText_SystemMenu_ReferenceGuideViewer_NextPage, gText_SystemMenu_ReferenceGuideViewer_Menu_ShopNewsSpinachSeeds, gText_SystemMenu_ReferenceGuideViewer_Menu_ShopNewsBlueFeather);
                                                                    switch (var_0)
                                                                    {
                                                                        case CHOICE_OPTION_1:
                                                                            var_1 = 11;
                                                                            break;
                                                                        case CHOICE_OPTION_2:
                                                                            CloseTalkWindow();
                                                                            FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                            ShowReferencePage(REFERENCE_PAGE_SHOP_NEWS_STRAWBERRY_SEEDS);
                                                                            FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                            break;
                                                                        case CHOICE_OPTION_3:
                                                                            CloseTalkWindow();
                                                                            FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                            ShowReferencePage(REFERENCE_PAGE_SHOP_NEWS_PUMPKIN_SEEDS);
                                                                            FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                            break;
                                                                        case CHOICE_OPTION_4:
                                                                            var_1 = 13;
                                                                            break;
                                                                        case CHOICE_OPTION_5:
                                                                            CloseTalkWindow();
                                                                            FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                            ShowReferencePage(REFERENCE_PAGE_SHOP_NEWS_SPINACH_SEEDS);
                                                                            FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                            break;
                                                                        case CHOICE_OPTION_6:
                                                                            CloseTalkWindow();
                                                                            FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                            ShowReferencePage(REFERENCE_PAGE_SHOP_NEWS_BLUE_FEATHER);
                                                                            FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                            break;
                                                                    }
                                                                }
                                                                else
                                                                {
                                                                    if (var_1 == 13)
                                                                    {
                                                                        SetTalkNameplateText(gText_SystemMenu_ReferenceGuideViewer_Letters_Page14Of28);
                                                                        var_0 = Show6TalkChoices(gText_SystemMenu_ReferenceGuideViewer_PreviousPage, gText_SystemMenu_ReferenceGuideViewer_Menu_ShopNewsLargeRucksack, gText_SystemMenu_ReferenceGuideViewer_Menu_ShopNewsBodigizerXl, gText_SystemMenu_ReferenceGuideViewer_NextPage, gText_SystemMenu_ReferenceGuideViewer_Menu_ShopNewsTurbojoltXl, gText_SystemMenu_ReferenceGuideViewer_Menu_ShopNewsBrush);
                                                                        switch (var_0)
                                                                        {
                                                                            case CHOICE_OPTION_1:
                                                                                var_1 = 12;
                                                                                break;
                                                                            case CHOICE_OPTION_2:
                                                                                CloseTalkWindow();
                                                                                FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                ShowReferencePage(REFERENCE_PAGE_SHOP_NEWS_LARGE_RUCKSACK);
                                                                                FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                break;
                                                                            case CHOICE_OPTION_3:
                                                                                CloseTalkWindow();
                                                                                FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                ShowReferencePage(REFERENCE_PAGE_SHOP_NEWS_BODIGIZER_XL);
                                                                                FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                break;
                                                                            case CHOICE_OPTION_4:
                                                                                var_1 = 14;
                                                                                break;
                                                                            case CHOICE_OPTION_5:
                                                                                CloseTalkWindow();
                                                                                FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                ShowReferencePage(REFERENCE_PAGE_SHOP_NEWS_TURBOJOLT_XL);
                                                                                FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                break;
                                                                            case CHOICE_OPTION_6:
                                                                                CloseTalkWindow();
                                                                                FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                ShowReferencePage(REFERENCE_PAGE_SHOP_NEWS_BRUSH);
                                                                                FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                break;
                                                                        }
                                                                    }
                                                                    else
                                                                    {
                                                                        if (var_1 == 14)
                                                                        {
                                                                            SetTalkNameplateText(gText_SystemMenu_ReferenceGuideViewer_Letters_Page15Of28);
                                                                            var_0 = Show6TalkChoices(gText_SystemMenu_ReferenceGuideViewer_PreviousPage, gText_SystemMenu_ReferenceGuideViewer_Menu_ShopNewsMilker, gText_SystemMenu_ReferenceGuideViewer_Menu_ShopNewsClippers, gText_SystemMenu_ReferenceGuideViewer_NextPage, gText_SystemMenu_ReferenceGuideViewer_Menu_LibraryDayOffChange, gText_SystemMenu_ReferenceGuideViewer_Menu_HarvestGoddessContinueAfterWedding);
                                                                            switch (var_0)
                                                                            {
                                                                                case CHOICE_OPTION_1:
                                                                                    var_1 = 13;
                                                                                    break;
                                                                                case CHOICE_OPTION_2:
                                                                                    CloseTalkWindow();
                                                                                    FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                    ShowReferencePage(REFERENCE_PAGE_SHOP_NEWS_MILKER);
                                                                                    FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                    break;
                                                                                case CHOICE_OPTION_3:
                                                                                    CloseTalkWindow();
                                                                                    FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                    ShowReferencePage(REFERENCE_PAGE_SHOP_NEWS_CLIPPERS);
                                                                                    FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                    break;
                                                                                case CHOICE_OPTION_4:
                                                                                    var_1 = 15;
                                                                                    break;
                                                                                case CHOICE_OPTION_5:
                                                                                    CloseTalkWindow();
                                                                                    FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                    ShowReferencePage(REFERENCE_PAGE_LIBRARY_DAY_OFF_CHANGE);
                                                                                    FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                    break;
                                                                                case CHOICE_OPTION_6:
                                                                                    CloseTalkWindow();
                                                                                    FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                    ShowReferencePage(REFERENCE_PAGE_HARVEST_GODDESS_CONTINUE_AFTER_WEDDING);
                                                                                    FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                    break;
                                                                            }
                                                                        }
                                                                        else
                                                                        {
                                                                            if (var_1 == 15)
                                                                            {
                                                                                SetTalkNameplateText(gText_SystemMenu_ReferenceGuideViewer_Letters_Page16Of28);
                                                                                var_0 = Show6TalkChoices(gText_SystemMenu_ReferenceGuideViewer_PreviousPage, gText_SystemMenu_ReferenceGuideViewer_Menu_AchievementPedometerOneBillion, gText_SystemMenu_ReferenceGuideViewer_Menu_AchievementShippedEveryProduct, gText_SystemMenu_ReferenceGuideViewer_NextPage, gText_SystemMenu_ReferenceGuideViewer_Menu_AchievementCaughtEveryFish, gText_SystemMenu_ReferenceGuideViewer_Menu_AchievementFoundEveryMineItem);
                                                                                switch (var_0)
                                                                                {
                                                                                    case CHOICE_OPTION_1:
                                                                                        var_1 = 14;
                                                                                        break;
                                                                                    case CHOICE_OPTION_2:
                                                                                        CloseTalkWindow();
                                                                                        FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                        ShowReferencePage(REFERENCE_PAGE_ACHIEVEMENT_PEDOMETER_ONE_BILLION);
                                                                                        FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                        break;
                                                                                    case CHOICE_OPTION_3:
                                                                                        CloseTalkWindow();
                                                                                        FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                        ShowReferencePage(REFERENCE_PAGE_ACHIEVEMENT_SHIPPED_EVERY_PRODUCT);
                                                                                        FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                        break;
                                                                                    case CHOICE_OPTION_4:
                                                                                        var_1 = 16;
                                                                                        break;
                                                                                    case CHOICE_OPTION_5:
                                                                                        CloseTalkWindow();
                                                                                        FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                        ShowReferencePage(REFERENCE_PAGE_ACHIEVEMENT_CAUGHT_EVERY_FISH);
                                                                                        FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                        break;
                                                                                    case CHOICE_OPTION_6:
                                                                                        CloseTalkWindow();
                                                                                        FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                        ShowReferencePage(REFERENCE_PAGE_ACHIEVEMENT_FOUND_EVERY_MINE_ITEM);
                                                                                        FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                        break;
                                                                                }
                                                                            }
                                                                            else
                                                                            {
                                                                                if (var_1 == 16)
                                                                                {
                                                                                    SetTalkNameplateText(gText_SystemMenu_ReferenceGuideViewer_Letters_Page17Of28);
                                                                                    var_0 = Show6TalkChoices(gText_SystemMenu_ReferenceGuideViewer_PreviousPage, gText_SystemMenu_ReferenceGuideViewer_Menu_AchievementReachedMineLevel255, gText_SystemMenu_ReferenceGuideViewer_Menu_AchievementWatchedEveryTvProgram, gText_SystemMenu_ReferenceGuideViewer_NextPage, gText_SystemMenu_ReferenceGuideViewer_Menu_AchievementRockPaperScissorsMaster, gText_SystemMenu_ReferenceGuideViewer_Menu_AchievementOneHundredNumberGuesses);
                                                                                    switch (var_0)
                                                                                    {
                                                                                        case CHOICE_OPTION_1:
                                                                                            var_1 = 15;
                                                                                            break;
                                                                                        case CHOICE_OPTION_2:
                                                                                            CloseTalkWindow();
                                                                                            FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                            ShowReferencePage(REFERENCE_PAGE_ACHIEVEMENT_REACHED_MINE_LEVEL_255);
                                                                                            FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                            break;
                                                                                        case CHOICE_OPTION_3:
                                                                                            CloseTalkWindow();
                                                                                            FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                            ShowReferencePage(REFERENCE_PAGE_ACHIEVEMENT_WATCHED_EVERY_TV_PROGRAM);
                                                                                            FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                            break;
                                                                                        case CHOICE_OPTION_4:
                                                                                            var_1 = 17;
                                                                                            break;
                                                                                        case CHOICE_OPTION_5:
                                                                                            CloseTalkWindow();
                                                                                            FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                            ShowReferencePage(REFERENCE_PAGE_ACHIEVEMENT_ROCK_PAPER_SCISSORS_MASTER);
                                                                                            FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                            break;
                                                                                        case CHOICE_OPTION_6:
                                                                                            CloseTalkWindow();
                                                                                            FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                            ShowReferencePage(REFERENCE_PAGE_ACHIEVEMENT_ONE_HUNDRED_NUMBER_GUESSES);
                                                                                            FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                            break;
                                                                                    }
                                                                                }
                                                                                else
                                                                                {
                                                                                    if (var_1 == 17)
                                                                                    {
                                                                                        SetTalkNameplateText(gText_SystemMenu_ReferenceGuideViewer_Letters_Page18Of28);
                                                                                        var_0 = Show6TalkChoices(gText_SystemMenu_ReferenceGuideViewer_PreviousPage, gText_SystemMenu_ReferenceGuideViewer_Menu_AchievementShippedOneBillionItems, gText_SystemMenu_ReferenceGuideViewer_Menu_AchievementCaughtOneBillionFish, gText_SystemMenu_ReferenceGuideViewer_NextPage, gText_SystemMenu_ReferenceGuideViewer_Menu_AchievementSavedOneBillionG, gText_SystemMenu_ReferenceGuideViewer_Menu_AchievementEnteredYear200);
                                                                                        switch (var_0)
                                                                                        {
                                                                                            case CHOICE_OPTION_1:
                                                                                                var_1 = 16;
                                                                                                break;
                                                                                            case CHOICE_OPTION_2:
                                                                                                CloseTalkWindow();
                                                                                                FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                                ShowReferencePage(REFERENCE_PAGE_ACHIEVEMENT_SHIPPED_ONE_BILLION_ITEMS);
                                                                                                FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                                break;
                                                                                            case CHOICE_OPTION_3:
                                                                                                CloseTalkWindow();
                                                                                                FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                                ShowReferencePage(REFERENCE_PAGE_ACHIEVEMENT_CAUGHT_ONE_BILLION_FISH);
                                                                                                FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                                break;
                                                                                            case CHOICE_OPTION_4:
                                                                                                var_1 = 18;
                                                                                                break;
                                                                                            case CHOICE_OPTION_5:
                                                                                                CloseTalkWindow();
                                                                                                FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                                ShowReferencePage(REFERENCE_PAGE_ACHIEVEMENT_SAVED_ONE_BILLION_G);
                                                                                                FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                                break;
                                                                                            case CHOICE_OPTION_6:
                                                                                                CloseTalkWindow();
                                                                                                FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                                ShowReferencePage(REFERENCE_PAGE_ACHIEVEMENT_ENTERED_YEAR_200);
                                                                                                FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                                break;
                                                                                        }
                                                                                    }
                                                                                    else
                                                                                    {
                                                                                        if (var_1 == 18)
                                                                                        {
                                                                                            SetTalkNameplateText(gText_SystemMenu_ReferenceGuideViewer_Letters_Page19Of28);
                                                                                            var_0 = Show6TalkChoices(gText_SystemMenu_ReferenceGuideViewer_PreviousPage, gText_SystemMenu_ReferenceGuideViewer_Menu_Cooking, gText_SystemMenu_ReferenceGuideViewer_Menu_AchievementFrisbeeOneHundredWins, gText_SystemMenu_ReferenceGuideViewer_NextPage, gText_SystemMenu_ReferenceGuideViewer_Menu_AchievementChickenFestivalOneHundredWins, gText_SystemMenu_ReferenceGuideViewer_Menu_AchievementCowFestivalOneHundredWins);
                                                                                            switch (var_0)
                                                                                            {
                                                                                                case CHOICE_OPTION_1:
                                                                                                    var_1 = 17;
                                                                                                    break;
                                                                                                case CHOICE_OPTION_2:
                                                                                                    CloseTalkWindow();
                                                                                                    FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                                    ShowReferencePage(REFERENCE_PAGE_ACHIEVEMENT_COOKED_EVERY_RECIPE);
                                                                                                    FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                                    break;
                                                                                                case CHOICE_OPTION_3:
                                                                                                    CloseTalkWindow();
                                                                                                    FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                                    ShowReferencePage(REFERENCE_PAGE_ACHIEVEMENT_FRISBEE_ONE_HUNDRED_WINS);
                                                                                                    FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                                    break;
                                                                                                case CHOICE_OPTION_4:
                                                                                                    var_1 = 19;
                                                                                                    break;
                                                                                                case CHOICE_OPTION_5:
                                                                                                    CloseTalkWindow();
                                                                                                    FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                                    ShowReferencePage(REFERENCE_PAGE_ACHIEVEMENT_CHICKEN_FESTIVAL_ONE_HUNDRED_WINS);
                                                                                                    FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                                    break;
                                                                                                case CHOICE_OPTION_6:
                                                                                                    CloseTalkWindow();
                                                                                                    FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                                    ShowReferencePage(REFERENCE_PAGE_ACHIEVEMENT_COW_FESTIVAL_ONE_HUNDRED_WINS);
                                                                                                    FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                                    break;
                                                                                            }
                                                                                        }
                                                                                        else
                                                                                        {
                                                                                            if (var_1 == 19)
                                                                                            {
                                                                                                SetTalkNameplateText(gText_SystemMenu_ReferenceGuideViewer_Letters_Page20Of28);
                                                                                                var_0 = Show6TalkChoices(gText_SystemMenu_ReferenceGuideViewer_PreviousPage, gText_SystemMenu_ReferenceGuideViewer_Menu_AchievementSheepFestivalOneHundredWins, gText_SystemMenu_ReferenceGuideViewer_Menu_AchievementHorseRaceOneHundredWins, gText_SystemMenu_ReferenceGuideViewer_NextPage, gText_SystemMenu_ReferenceGuideViewer_Menu_AchievementCookingFestivalOneHundredWins, gText_SystemMenu_ReferenceGuideViewer_Menu_Anniversary1Paper);
                                                                                                switch (var_0)
                                                                                                {
                                                                                                    case CHOICE_OPTION_1:
                                                                                                        var_1 = 18;
                                                                                                        break;
                                                                                                    case CHOICE_OPTION_2:
                                                                                                        CloseTalkWindow();
                                                                                                        FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                                        ShowReferencePage(REFERENCE_PAGE_ACHIEVEMENT_SHEEP_FESTIVAL_ONE_HUNDRED_WINS);
                                                                                                        FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                                        break;
                                                                                                    case CHOICE_OPTION_3:
                                                                                                        CloseTalkWindow();
                                                                                                        FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                                        ShowReferencePage(REFERENCE_PAGE_ACHIEVEMENT_FESTIVAL_HORSE_RACE_ONE_HUNDRED_WINS);
                                                                                                        FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                                        break;
                                                                                                    case CHOICE_OPTION_4:
                                                                                                        var_1 = 20;
                                                                                                        break;
                                                                                                    case CHOICE_OPTION_5:
                                                                                                        CloseTalkWindow();
                                                                                                        FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                                        ShowReferencePage(REFERENCE_PAGE_ACHIEVEMENT_COOKING_FESTIVAL_ONE_HUNDRED_WINS);
                                                                                                        FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                                        break;
                                                                                                    case CHOICE_OPTION_6:
                                                                                                        CloseTalkWindow();
                                                                                                        FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                                        ShowReferencePage(REFERENCE_PAGE_ANNIVERSARY_1_PAPER);
                                                                                                        FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                                        break;
                                                                                                }
                                                                                            }
                                                                                            else
                                                                                            {
                                                                                                if (var_1 == 20)
                                                                                                {
                                                                                                    SetTalkNameplateText(gText_SystemMenu_ReferenceGuideViewer_Letters_Page21Of28);
                                                                                                    var_0 = Show6TalkChoices(gText_SystemMenu_ReferenceGuideViewer_PreviousPage, gText_SystemMenu_ReferenceGuideViewer_Menu_Anniversary2Cotton, gText_SystemMenu_ReferenceGuideViewer_Menu_Anniversary3Leather, gText_SystemMenu_ReferenceGuideViewer_NextPage, gText_SystemMenu_ReferenceGuideViewer_Menu_Anniversary4Flower, gText_SystemMenu_ReferenceGuideViewer_Menu_Anniversary5Wood);
                                                                                                    switch (var_0)
                                                                                                    {
                                                                                                        case CHOICE_OPTION_1:
                                                                                                            var_1 = 19;
                                                                                                            break;
                                                                                                        case CHOICE_OPTION_2:
                                                                                                            CloseTalkWindow();
                                                                                                            FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                                            ShowReferencePage(REFERENCE_PAGE_ANNIVERSARY_2_COTTON);
                                                                                                            FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                                            break;
                                                                                                        case CHOICE_OPTION_3:
                                                                                                            CloseTalkWindow();
                                                                                                            FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                                            ShowReferencePage(REFERENCE_PAGE_ANNIVERSARY_3_LEATHER);
                                                                                                            FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                                            break;
                                                                                                        case CHOICE_OPTION_4:
                                                                                                            var_1 = 21;
                                                                                                            break;
                                                                                                        case CHOICE_OPTION_5:
                                                                                                            CloseTalkWindow();
                                                                                                            FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                                            ShowReferencePage(REFERENCE_PAGE_ANNIVERSARY_4_FLOWER);
                                                                                                            FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                                            break;
                                                                                                        case CHOICE_OPTION_6:
                                                                                                            CloseTalkWindow();
                                                                                                            FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                                            ShowReferencePage(REFERENCE_PAGE_ANNIVERSARY_5_WOOD);
                                                                                                            FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                                            break;
                                                                                                    }
                                                                                                }
                                                                                                else
                                                                                                {
                                                                                                    if (var_1 == 21)
                                                                                                    {
                                                                                                        SetTalkNameplateText(gText_SystemMenu_ReferenceGuideViewer_Letters_Page22Of28);
                                                                                                        var_0 = Show6TalkChoices(gText_SystemMenu_ReferenceGuideViewer_PreviousPage, gText_SystemMenu_ReferenceGuideViewer_Menu_Anniversary6Iron, gText_SystemMenu_ReferenceGuideViewer_Menu_Anniversary7Copper, gText_SystemMenu_ReferenceGuideViewer_NextPage, gText_SystemMenu_ReferenceGuideViewer_Menu_Anniversary8Electronics, gText_SystemMenu_ReferenceGuideViewer_Menu_Anniversary9Pottery);
                                                                                                        switch (var_0)
                                                                                                        {
                                                                                                            case CHOICE_OPTION_1:
                                                                                                                var_1 = 20;
                                                                                                                break;
                                                                                                            case CHOICE_OPTION_2:
                                                                                                                CloseTalkWindow();
                                                                                                                FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                                                ShowReferencePage(REFERENCE_PAGE_ANNIVERSARY_6_IRON);
                                                                                                                FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                                                break;
                                                                                                            case CHOICE_OPTION_3:
                                                                                                                CloseTalkWindow();
                                                                                                                FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                                                ShowReferencePage(REFERENCE_PAGE_ANNIVERSARY_7_COPPER);
                                                                                                                FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                                                break;
                                                                                                            case CHOICE_OPTION_4:
                                                                                                                var_1 = 22;
                                                                                                                break;
                                                                                                            case CHOICE_OPTION_5:
                                                                                                                CloseTalkWindow();
                                                                                                                FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                                                ShowReferencePage(REFERENCE_PAGE_ANNIVERSARY_8_ELECTRONICS);
                                                                                                                FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                                                break;
                                                                                                            case CHOICE_OPTION_6:
                                                                                                                CloseTalkWindow();
                                                                                                                FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                                                ShowReferencePage(REFERENCE_PAGE_ANNIVERSARY_9_POTTERY);
                                                                                                                FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                                                break;
                                                                                                        }
                                                                                                    }
                                                                                                    else
                                                                                                    {
                                                                                                        if (var_1 == 22)
                                                                                                        {
                                                                                                            SetTalkNameplateText(gText_SystemMenu_ReferenceGuideViewer_Letters_Page23Of28);
                                                                                                            var_0 = Show6TalkChoices(gText_SystemMenu_ReferenceGuideViewer_PreviousPage, gText_SystemMenu_ReferenceGuideViewer_Menu_Anniversary10Tin, gText_SystemMenu_ReferenceGuideViewer_Menu_Anniversary11Steel, gText_SystemMenu_ReferenceGuideViewer_NextPage, gText_SystemMenu_ReferenceGuideViewer_Menu_Anniversary12Silk, gText_SystemMenu_ReferenceGuideViewer_Menu_Anniversary13Lace);
                                                                                                            switch (var_0)
                                                                                                            {
                                                                                                                case CHOICE_OPTION_1:
                                                                                                                    var_1 = 21;
                                                                                                                    break;
                                                                                                                case CHOICE_OPTION_2:
                                                                                                                    CloseTalkWindow();
                                                                                                                    FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                                                    ShowReferencePage(REFERENCE_PAGE_ANNIVERSARY_10_TIN);
                                                                                                                    FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                                                    break;
                                                                                                                case CHOICE_OPTION_3:
                                                                                                                    CloseTalkWindow();
                                                                                                                    FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                                                    ShowReferencePage(REFERENCE_PAGE_ANNIVERSARY_11_STEEL);
                                                                                                                    FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                                                    break;
                                                                                                                case CHOICE_OPTION_4:
                                                                                                                    var_1 = 23;
                                                                                                                    break;
                                                                                                                case CHOICE_OPTION_5:
                                                                                                                    CloseTalkWindow();
                                                                                                                    FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                                                    ShowReferencePage(REFERENCE_PAGE_ANNIVERSARY_12_SILK);
                                                                                                                    FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                                                    break;
                                                                                                                case CHOICE_OPTION_6:
                                                                                                                    CloseTalkWindow();
                                                                                                                    FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                                                    ShowReferencePage(REFERENCE_PAGE_ANNIVERSARY_13_LACE);
                                                                                                                    FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                                                    break;
                                                                                                            }
                                                                                                        }
                                                                                                        else
                                                                                                        {
                                                                                                            if (var_1 == 23)
                                                                                                            {
                                                                                                                SetTalkNameplateText(gText_SystemMenu_ReferenceGuideViewer_Letters_Page24Of28);
                                                                                                                var_0 = Show6TalkChoices(gText_SystemMenu_ReferenceGuideViewer_PreviousPage, gText_SystemMenu_ReferenceGuideViewer_Menu_Anniversary14Ivory, gText_SystemMenu_ReferenceGuideViewer_Menu_Anniversary15Crystal, gText_SystemMenu_ReferenceGuideViewer_NextPage, gText_SystemMenu_ReferenceGuideViewer_Menu_Anniversary20Porcelain, gText_SystemMenu_ReferenceGuideViewer_Menu_Anniversary25Silver);
                                                                                                                switch (var_0)
                                                                                                                {
                                                                                                                    case CHOICE_OPTION_1:
                                                                                                                        var_1 = 22;
                                                                                                                        break;
                                                                                                                    case CHOICE_OPTION_2:
                                                                                                                        CloseTalkWindow();
                                                                                                                        FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                                                        ShowReferencePage(REFERENCE_PAGE_ANNIVERSARY_14_IVORY);
                                                                                                                        FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                                                        break;
                                                                                                                    case CHOICE_OPTION_3:
                                                                                                                        CloseTalkWindow();
                                                                                                                        FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                                                        ShowReferencePage(REFERENCE_PAGE_ANNIVERSARY_15_CRYSTAL);
                                                                                                                        FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                                                        break;
                                                                                                                    case CHOICE_OPTION_4:
                                                                                                                        var_1 = 24;
                                                                                                                        break;
                                                                                                                    case CHOICE_OPTION_5:
                                                                                                                        CloseTalkWindow();
                                                                                                                        FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                                                        ShowReferencePage(REFERENCE_PAGE_ANNIVERSARY_20_PORCELAIN);
                                                                                                                        FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                                                        break;
                                                                                                                    case CHOICE_OPTION_6:
                                                                                                                        CloseTalkWindow();
                                                                                                                        FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                                                        ShowReferencePage(REFERENCE_PAGE_ANNIVERSARY_25_SILVER);
                                                                                                                        FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                                                        break;
                                                                                                                }
                                                                                                            }
                                                                                                            else
                                                                                                            {
                                                                                                                if (var_1 == 24)
                                                                                                                {
                                                                                                                    SetTalkNameplateText(gText_SystemMenu_ReferenceGuideViewer_Letters_Page25Of28);
                                                                                                                    var_0 = Show6TalkChoices(gText_SystemMenu_ReferenceGuideViewer_PreviousPage, gText_SystemMenu_ReferenceGuideViewer_Menu_Anniversary30Pearl, gText_SystemMenu_ReferenceGuideViewer_Menu_Anniversary35Jade, gText_SystemMenu_ReferenceGuideViewer_NextPage, gText_SystemMenu_ReferenceGuideViewer_Menu_Anniversary40Ruby, gText_SystemMenu_ReferenceGuideViewer_Menu_Anniversary45Sapphire);
                                                                                                                    switch (var_0)
                                                                                                                    {
                                                                                                                        case CHOICE_OPTION_1:
                                                                                                                            var_1 = 23;
                                                                                                                            break;
                                                                                                                        case CHOICE_OPTION_2:
                                                                                                                            CloseTalkWindow();
                                                                                                                            FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                                                            ShowReferencePage(REFERENCE_PAGE_ANNIVERSARY_30_PEARL);
                                                                                                                            FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                                                            break;
                                                                                                                        case CHOICE_OPTION_3:
                                                                                                                            CloseTalkWindow();
                                                                                                                            FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                                                            ShowReferencePage(REFERENCE_PAGE_ANNIVERSARY_35_JADE);
                                                                                                                            FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                                                            break;
                                                                                                                        case CHOICE_OPTION_4:
                                                                                                                            var_1 = 25;
                                                                                                                            break;
                                                                                                                        case CHOICE_OPTION_5:
                                                                                                                            CloseTalkWindow();
                                                                                                                            FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                                                            ShowReferencePage(REFERENCE_PAGE_ANNIVERSARY_40_RUBY);
                                                                                                                            FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                                                            break;
                                                                                                                        case CHOICE_OPTION_6:
                                                                                                                            CloseTalkWindow();
                                                                                                                            FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                                                            ShowReferencePage(REFERENCE_PAGE_ANNIVERSARY_45_SAPPHIRE);
                                                                                                                            FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                                                            break;
                                                                                                                    }
                                                                                                                }
                                                                                                                else
                                                                                                                {
                                                                                                                    if (var_1 == 25)
                                                                                                                    {
                                                                                                                        SetTalkNameplateText(gText_SystemMenu_ReferenceGuideViewer_Letters_Page26Of28);
                                                                                                                        var_0 = Show6TalkChoices(gText_SystemMenu_ReferenceGuideViewer_PreviousPage, gText_SystemMenu_ReferenceGuideViewer_Menu_Anniversary50Gold, gText_SystemMenu_ReferenceGuideViewer_Menu_Anniversary55Emerald, gText_SystemMenu_ReferenceGuideViewer_NextPage, gText_SystemMenu_ReferenceGuideViewer_Menu_Anniversary60Diamond, gText_SystemMenu_ReferenceGuideViewer_Menu_Anniversary75Diamond);
                                                                                                                        switch (var_0)
                                                                                                                        {
                                                                                                                            case CHOICE_OPTION_1:
                                                                                                                                var_1 = 24;
                                                                                                                                break;
                                                                                                                            case CHOICE_OPTION_2:
                                                                                                                                CloseTalkWindow();
                                                                                                                                FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                                                                ShowReferencePage(REFERENCE_PAGE_ANNIVERSARY_50_GOLD);
                                                                                                                                FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                                                                break;
                                                                                                                            case CHOICE_OPTION_3:
                                                                                                                                CloseTalkWindow();
                                                                                                                                FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                                                                ShowReferencePage(REFERENCE_PAGE_ANNIVERSARY_55_EMERALD);
                                                                                                                                FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                                                                break;
                                                                                                                            case CHOICE_OPTION_4:
                                                                                                                                var_1 = 26;
                                                                                                                                break;
                                                                                                                            case CHOICE_OPTION_5:
                                                                                                                                CloseTalkWindow();
                                                                                                                                FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                                                                ShowReferencePage(REFERENCE_PAGE_ANNIVERSARY_60_DIAMOND);
                                                                                                                                FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                                                                break;
                                                                                                                            case CHOICE_OPTION_6:
                                                                                                                                CloseTalkWindow();
                                                                                                                                FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                                                                ShowReferencePage(REFERENCE_PAGE_ANNIVERSARY_75_DIAMOND);
                                                                                                                                FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                                                                break;
                                                                                                                        }
                                                                                                                    }
                                                                                                                    else
                                                                                                                    {
                                                                                                                        if (var_1 == 26)
                                                                                                                        {
                                                                                                                            SetTalkNameplateText(gText_SystemMenu_ReferenceGuideViewer_Letters_Page27Of28);
                                                                                                                            var_0 = Show6TalkChoices(gText_SystemMenu_ReferenceGuideViewer_PreviousPage, gText_SystemMenu_ReferenceGuideViewer_Menu_DrawingPrize, gText_SystemMenu_ReferenceGuideViewer_Menu_StarryNightInvitationRick, gText_SystemMenu_ReferenceGuideViewer_NextPage, gText_SystemMenu_ReferenceGuideViewer_Menu_StarryNightInvitationCliffWinery, gText_SystemMenu_ReferenceGuideViewer_Menu_StarryNightInvitationDoctor);
                                                                                                                            switch (var_0)
                                                                                                                            {
                                                                                                                                case CHOICE_OPTION_1:
                                                                                                                                    var_1 = 25;
                                                                                                                                    break;
                                                                                                                                case CHOICE_OPTION_2:
                                                                                                                                    CloseTalkWindow();
                                                                                                                                    FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                                                                    ShowReferencePage(REFERENCE_PAGE_DRAWING_PRIZE);
                                                                                                                                    FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                                                                    break;
                                                                                                                                case CHOICE_OPTION_3:
                                                                                                                                    CloseTalkWindow();
                                                                                                                                    FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                                                                    ShowReferencePage(REFERENCE_PAGE_STARRY_NIGHT_INVITATION_RICK);
                                                                                                                                    FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                                                                    break;
                                                                                                                                case CHOICE_OPTION_4:
                                                                                                                                    var_1 = 27;
                                                                                                                                    break;
                                                                                                                                case CHOICE_OPTION_5:
                                                                                                                                    CloseTalkWindow();
                                                                                                                                    FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                                                                    ShowReferencePage(REFERENCE_PAGE_STARRY_NIGHT_INVITATION_CLIFF_WINERY);
                                                                                                                                    FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                                                                    break;
                                                                                                                                case CHOICE_OPTION_6:
                                                                                                                                    CloseTalkWindow();
                                                                                                                                    FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                                                                    ShowReferencePage(REFERENCE_PAGE_STARRY_NIGHT_INVITATION_DOCTOR);
                                                                                                                                    FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                                                                    break;
                                                                                                                            }
                                                                                                                        }
                                                                                                                        else
                                                                                                                        {
                                                                                                                            SetTalkNameplateText(gText_SystemMenu_ReferenceGuideViewer_Letters_Page28Of28);
                                                                                                                            var_0 = Show5TalkChoices(gText_SystemMenu_ReferenceGuideViewer_PreviousPage, gText_SystemMenu_ReferenceGuideViewer_Menu_GiftFromKai, gText_SystemMenu_ReferenceGuideViewer_Menu_StarryNightInvitationGray, gText_SystemMenu_ReferenceGuideViewer_NextPage, gText_SystemMenu_ReferenceGuideViewer_Menu_HarvestSpriteTeaPartyInvitation);
                                                                                                                            switch (var_0)
                                                                                                                            {
                                                                                                                                case CHOICE_OPTION_1:
                                                                                                                                    var_1 = 26;
                                                                                                                                    break;
                                                                                                                                case CHOICE_OPTION_2:
                                                                                                                                    CloseTalkWindow();
                                                                                                                                    FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                                                                    ShowReferencePage(REFERENCE_PAGE_GIFT_FROM_KAI);
                                                                                                                                    FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                                                                    break;
                                                                                                                                case CHOICE_OPTION_3:
                                                                                                                                    CloseTalkWindow();
                                                                                                                                    FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                                                                    ShowReferencePage(REFERENCE_PAGE_STARRY_NIGHT_INVITATION_GRAY);
                                                                                                                                    FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                                                                    break;
                                                                                                                                case CHOICE_OPTION_4:
                                                                                                                                    var_1 = 0;
                                                                                                                                    break;
                                                                                                                                case CHOICE_OPTION_5:
                                                                                                                                    CloseTalkWindow();
                                                                                                                                    FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                                                                    ShowReferencePage(REFERENCE_PAGE_HARVEST_SPRITE_TEA_PARTY_INVITATION);
                                                                                                                                    FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                                                                    break;
                                                                                                                            }
                                                                                                                        }
                                                                                                                    }
                                                                                                                }
                                                                                                            }
                                                                                                        }
                                                                                                    }
                                                                                                }
                                                                                            }
                                                                                        }
                                                                                    }
                                                                                }
                                                                            }
                                                                        }
                                                                    }
                                                                }
                                                            }
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            while (var_2 == 0);
        }
        if (GetPlayerHeldArticleId() == ITEM_ARTICLE_ALL_ABOUT_BOOKS)
        {
            do
            {
                OpenTalkWindow();
                if (var_1 == 0)
                {
                    SetTalkNameplateText(gText_SystemMenu_ReferenceGuideViewer_Books_Page01Of20);
                    var_0 = Show6TalkChoices(gText_SystemMenu_ReferenceGuideViewer_PreviousPage, gText_SystemMenu_ReferenceGuideViewer_Menu_HarvestSpriteMinigames, gText_SystemMenu_ReferenceGuideViewer_Menu_FestivalMinigames, gText_SystemMenu_ReferenceGuideViewer_NextPage, gText_SystemMenu_ReferenceGuideViewer_Menu_Controls, gText_SystemMenu_ReferenceGuideViewer_Exit);
                    switch (var_0)
                    {
                        case CHOICE_OPTION_1:
                            var_1 = 19;
                            break;
                        case CHOICE_OPTION_2:
                            CloseTalkWindow();
                            FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                            ShowReferencePage(REFERENCE_PAGE_HARVEST_SPRITE_MINIGAMES);
                            FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                            break;
                        case CHOICE_OPTION_3:
                            CloseTalkWindow();
                            FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                            ShowReferencePage(REFERENCE_PAGE_FESTIVAL_MINIGAMES);
                            FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                            break;
                        case CHOICE_OPTION_4:
                            var_1 = 1;
                            break;
                        case CHOICE_OPTION_5:
                            CloseTalkWindow();
                            FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                            ShowReferencePage(REFERENCE_PAGE_CONTROLS);
                            FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                            break;
                        case CHOICE_OPTION_6:
                            CloseTalkWindow();
                            return;
                        script_dead_jump:
                    }
                }
                else
                {
                    if (var_1 == 1)
                    {
                        SetTalkNameplateText(gText_SystemMenu_ReferenceGuideViewer_Books_Page02Of20);
                        var_0 = Show6TalkChoices(gText_SystemMenu_ReferenceGuideViewer_PreviousPage, gText_SystemMenu_ReferenceGuideViewer_Menu_TelevisionControls, gText_SystemMenu_ReferenceGuideViewer_Menu_MessageWindowControls, gText_SystemMenu_ReferenceGuideViewer_NextPage, gText_SystemMenu_ReferenceGuideViewer_Menu_DiaryControls, gText_SystemMenu_ReferenceGuideViewer_Menu_TownMapControls);
                        switch (var_0)
                        {
                            case CHOICE_OPTION_1:
                                var_1 = 0;
                                break;
                            case CHOICE_OPTION_2:
                                CloseTalkWindow();
                                FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                ShowReferencePage(REFERENCE_PAGE_TELEVISION_CONTROLS);
                                FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                break;
                            case CHOICE_OPTION_3:
                                CloseTalkWindow();
                                FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                ShowReferencePage(REFERENCE_PAGE_MESSAGE_WINDOW_CONTROLS);
                                FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                break;
                            case CHOICE_OPTION_4:
                                var_1 = 2;
                                break;
                            case CHOICE_OPTION_5:
                                CloseTalkWindow();
                                FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                ShowReferencePage(REFERENCE_PAGE_DIARY_CONTROLS);
                                FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                break;
                            case CHOICE_OPTION_6:
                                CloseTalkWindow();
                                FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                ShowReferencePage(REFERENCE_PAGE_TOWN_MAP_CONTROLS);
                                FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                break;
                        }
                    }
                    else
                    {
                        if (var_1 == 2)
                        {
                            SetTalkNameplateText(gText_SystemMenu_ReferenceGuideViewer_Books_Page03Of20);
                            var_0 = Show6TalkChoices(gText_SystemMenu_ReferenceGuideViewer_PreviousPage, gText_SystemMenu_ReferenceGuideViewer_Menu_FarmMapControls, gText_SystemMenu_ReferenceGuideViewer_Menu_ToolAndItemControls, gText_SystemMenu_ReferenceGuideViewer_NextPage, gText_SystemMenu_ReferenceGuideViewer_Menu_RaisingCrops, gText_SystemMenu_ReferenceGuideViewer_Menu_SeasonalCrops);
                            switch (var_0)
                            {
                                case CHOICE_OPTION_1:
                                    var_1 = 1;
                                    break;
                                case CHOICE_OPTION_2:
                                    CloseTalkWindow();
                                    FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                    ShowReferencePage(REFERENCE_PAGE_FARM_MAP_CONTROLS);
                                    FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                    break;
                                case CHOICE_OPTION_3:
                                    CloseTalkWindow();
                                    FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                    ShowReferencePage(REFERENCE_PAGE_TOOL_AND_ITEM_CONTROLS);
                                    FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                    break;
                                case CHOICE_OPTION_4:
                                    var_1 = 3;
                                    break;
                                case CHOICE_OPTION_5:
                                    CloseTalkWindow();
                                    FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                    ShowReferencePage(REFERENCE_PAGE_RAISING_CROPS);
                                    FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                    break;
                                case CHOICE_OPTION_6:
                                    CloseTalkWindow();
                                    FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                    ShowReferencePage(REFERENCE_PAGE_SEASONAL_CROPS);
                                    FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                    break;
                            }
                        }
                        else
                        {
                            if (var_1 == 3)
                            {
                                SetTalkNameplateText(gText_SystemMenu_ReferenceGuideViewer_Books_Page04Of20);
                                var_0 = Show6TalkChoices(gText_SystemMenu_ReferenceGuideViewer_PreviousPage, gText_SystemMenu_ReferenceGuideViewer_Menu_Mines, gText_SystemMenu_ReferenceGuideViewer_Menu_Cooking, gText_SystemMenu_ReferenceGuideViewer_NextPage, gText_SystemMenu_ReferenceGuideViewer_Menu_StaminaAndFatigue, gText_SystemMenu_ReferenceGuideViewer_Menu_ShippingPrices);
                                switch (var_0)
                                {
                                    case CHOICE_OPTION_1:
                                        var_1 = 2;
                                        break;
                                    case CHOICE_OPTION_2:
                                        CloseTalkWindow();
                                        FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                        ShowReferencePage(REFERENCE_PAGE_MINES);
                                        FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                        break;
                                    case CHOICE_OPTION_3:
                                        CloseTalkWindow();
                                        FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                        ShowReferencePage(REFERENCE_PAGE_COOKING);
                                        FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                        break;
                                    case CHOICE_OPTION_4:
                                        var_1 = 4;
                                        break;
                                    case CHOICE_OPTION_5:
                                        CloseTalkWindow();
                                        FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                        ShowReferencePage(REFERENCE_PAGE_STAMINA_AND_FATIGUE);
                                        FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                        break;
                                    case CHOICE_OPTION_6:
                                        CloseTalkWindow();
                                        FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                        ShowReferencePage(REFERENCE_PAGE_SHIPPING_PRICES);
                                        FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                        break;
                                }
                            }
                            else
                            {
                                if (var_1 == 4)
                                {
                                    SetTalkNameplateText(gText_SystemMenu_ReferenceGuideViewer_Books_Page05Of20);
                                    var_0 = Show6TalkChoices(gText_SystemMenu_ReferenceGuideViewer_PreviousPage, gText_SystemMenu_ReferenceGuideViewer_Menu_UsingTools, gText_SystemMenu_ReferenceGuideViewer_Menu_Fishing, gText_SystemMenu_ReferenceGuideViewer_NextPage, gText_SystemMenu_ReferenceGuideViewer_Menu_CaringForAnimals, gText_SystemMenu_ReferenceGuideViewer_Menu_AwlTakakura);
                                    switch (var_0)
                                    {
                                        case CHOICE_OPTION_1:
                                            var_1 = 3;
                                            break;
                                        case CHOICE_OPTION_2:
                                            CloseTalkWindow();
                                            FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                            ShowReferencePage(REFERENCE_PAGE_USING_TOOLS);
                                            FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                            break;
                                        case CHOICE_OPTION_3:
                                            CloseTalkWindow();
                                            FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                            ShowReferencePage(REFERENCE_PAGE_FISHING);
                                            FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                            break;
                                        case CHOICE_OPTION_4:
                                            var_1 = 5;
                                            break;
                                        case CHOICE_OPTION_5:
                                            CloseTalkWindow();
                                            FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                            ShowReferencePage(REFERENCE_PAGE_CARING_FOR_ANIMALS);
                                            FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                            break;
                                        case CHOICE_OPTION_6:
                                            CloseTalkWindow();
                                            FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                            ShowReferencePage(REFERENCE_PAGE_AWL_TAKAKURA);
                                            FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                            break;
                                    }
                                }
                                else
                                {
                                    if (var_1 == 5)
                                    {
                                        SetTalkNameplateText(gText_SystemMenu_ReferenceGuideViewer_Books_Page06Of20);
                                        var_0 = Show6TalkChoices(gText_SystemMenu_ReferenceGuideViewer_PreviousPage, gText_SystemMenu_ReferenceGuideViewer_Menu_AwlRomana, gText_SystemMenu_ReferenceGuideViewer_Menu_AwlLumina, gText_SystemMenu_ReferenceGuideViewer_NextPage, gText_SystemMenu_ReferenceGuideViewer_Menu_AwlSebastian, gText_SystemMenu_ReferenceGuideViewer_Menu_AwlWally);
                                        switch (var_0)
                                        {
                                            case CHOICE_OPTION_1:
                                                var_1 = 4;
                                                break;
                                            case CHOICE_OPTION_2:
                                                CloseTalkWindow();
                                                FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                ShowReferencePage(REFERENCE_PAGE_AWL_ROMANA);
                                                FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                break;
                                            case CHOICE_OPTION_3:
                                                CloseTalkWindow();
                                                FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                ShowReferencePage(REFERENCE_PAGE_AWL_LUMINA);
                                                FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                break;
                                            case CHOICE_OPTION_4:
                                                var_1 = 6;
                                                break;
                                            case CHOICE_OPTION_5:
                                                CloseTalkWindow();
                                                FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                ShowReferencePage(REFERENCE_PAGE_AWL_SEBASTIAN);
                                                FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                break;
                                            case CHOICE_OPTION_6:
                                                CloseTalkWindow();
                                                FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                ShowReferencePage(REFERENCE_PAGE_AWL_WALLY);
                                                FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                break;
                                        }
                                    }
                                    else
                                    {
                                        if (var_1 == 6)
                                        {
                                            SetTalkNameplateText(gText_SystemMenu_ReferenceGuideViewer_Books_Page07Of20);
                                            var_0 = Show6TalkChoices(gText_SystemMenu_ReferenceGuideViewer_PreviousPage, gText_SystemMenu_ReferenceGuideViewer_Menu_AwlChris, gText_SystemMenu_ReferenceGuideViewer_Menu_AwlHugh, gText_SystemMenu_ReferenceGuideViewer_NextPage, gText_SystemMenu_ReferenceGuideViewer_Menu_AwlGrant, gText_SystemMenu_ReferenceGuideViewer_Menu_AwlSamantha);
                                            switch (var_0)
                                            {
                                                case CHOICE_OPTION_1:
                                                    var_1 = 5;
                                                    break;
                                                case CHOICE_OPTION_2:
                                                    CloseTalkWindow();
                                                    FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                    ShowReferencePage(REFERENCE_PAGE_AWL_CHRIS);
                                                    FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                    break;
                                                case CHOICE_OPTION_3:
                                                    CloseTalkWindow();
                                                    FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                    ShowReferencePage(REFERENCE_PAGE_AWL_HUGH);
                                                    FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                    break;
                                                case CHOICE_OPTION_4:
                                                    var_1 = 7;
                                                    break;
                                                case CHOICE_OPTION_5:
                                                    CloseTalkWindow();
                                                    FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                    ShowReferencePage(REFERENCE_PAGE_AWL_GRANT);
                                                    FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                    break;
                                                case CHOICE_OPTION_6:
                                                    CloseTalkWindow();
                                                    FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                    ShowReferencePage(REFERENCE_PAGE_AWL_SAMANTHA);
                                                    FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                    break;
                                            }
                                        }
                                        else
                                        {
                                            if (var_1 == 7)
                                            {
                                                SetTalkNameplateText(gText_SystemMenu_ReferenceGuideViewer_Books_Page08Of20);
                                                var_0 = Show6TalkChoices(gText_SystemMenu_ReferenceGuideViewer_PreviousPage, gText_SystemMenu_ReferenceGuideViewer_Menu_AwlKate, gText_SystemMenu_ReferenceGuideViewer_Menu_AwlGalen, gText_SystemMenu_ReferenceGuideViewer_NextPage, gText_SystemMenu_ReferenceGuideViewer_Menu_AwlNina, gText_SystemMenu_ReferenceGuideViewer_Menu_AwlDaryl);
                                                switch (var_0)
                                                {
                                                    case CHOICE_OPTION_1:
                                                        var_1 = 6;
                                                        break;
                                                    case CHOICE_OPTION_2:
                                                        CloseTalkWindow();
                                                        FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                        ShowReferencePage(REFERENCE_PAGE_AWL_KATE);
                                                        FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                        break;
                                                    case CHOICE_OPTION_3:
                                                        CloseTalkWindow();
                                                        FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                        ShowReferencePage(REFERENCE_PAGE_AWL_GALEN);
                                                        FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                        break;
                                                    case CHOICE_OPTION_4:
                                                        var_1 = 8;
                                                        break;
                                                    case CHOICE_OPTION_5:
                                                        CloseTalkWindow();
                                                        FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                        ShowReferencePage(REFERENCE_PAGE_AWL_NINA);
                                                        FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                        break;
                                                    case CHOICE_OPTION_6:
                                                        CloseTalkWindow();
                                                        FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                        ShowReferencePage(REFERENCE_PAGE_AWL_DARYL);
                                                        FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                        break;
                                                }
                                            }
                                            else
                                            {
                                                if (var_1 == 8)
                                                {
                                                    SetTalkNameplateText(gText_SystemMenu_ReferenceGuideViewer_Books_Page09Of20);
                                                    var_0 = Show6TalkChoices(gText_SystemMenu_ReferenceGuideViewer_PreviousPage, gText_SystemMenu_ReferenceGuideViewer_Menu_AwlGustafa, gText_SystemMenu_ReferenceGuideViewer_Menu_AwlCody, gText_SystemMenu_ReferenceGuideViewer_NextPage, gText_SystemMenu_ReferenceGuideViewer_Menu_AwlKassey, gText_SystemMenu_ReferenceGuideViewer_Menu_AwlPatrick);
                                                    switch (var_0)
                                                    {
                                                        case CHOICE_OPTION_1:
                                                            var_1 = 7;
                                                            break;
                                                        case CHOICE_OPTION_2:
                                                            CloseTalkWindow();
                                                            FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                            ShowReferencePage(REFERENCE_PAGE_AWL_GUSTAFA);
                                                            FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                            break;
                                                        case CHOICE_OPTION_3:
                                                            CloseTalkWindow();
                                                            FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                            ShowReferencePage(REFERENCE_PAGE_AWL_CODY);
                                                            FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                            break;
                                                        case CHOICE_OPTION_4:
                                                            var_1 = 9;
                                                            break;
                                                        case CHOICE_OPTION_5:
                                                            CloseTalkWindow();
                                                            FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                            ShowReferencePage(REFERENCE_PAGE_AWL_KASSEY);
                                                            FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                            break;
                                                        case CHOICE_OPTION_6:
                                                            CloseTalkWindow();
                                                            FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                            ShowReferencePage(REFERENCE_PAGE_AWL_PATRICK);
                                                            FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                            break;
                                                    }
                                                }
                                                else
                                                {
                                                    if (var_1 == 9)
                                                    {
                                                        SetTalkNameplateText(gText_SystemMenu_ReferenceGuideViewer_Books_Page10Of20);
                                                        var_0 = Show6TalkChoices(gText_SystemMenu_ReferenceGuideViewer_PreviousPage, gText_SystemMenu_ReferenceGuideViewer_Menu_AwlMurrey, gText_SystemMenu_ReferenceGuideViewer_Menu_AwlTim, gText_SystemMenu_ReferenceGuideViewer_NextPage, gText_SystemMenu_ReferenceGuideViewer_Menu_AwlLouOrRuby, gText_SystemMenu_ReferenceGuideViewer_Menu_AwlNami);
                                                        switch (var_0)
                                                        {
                                                            case CHOICE_OPTION_1:
                                                                var_1 = 8;
                                                                break;
                                                            case CHOICE_OPTION_2:
                                                                CloseTalkWindow();
                                                                FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                ShowReferencePage(REFERENCE_PAGE_AWL_MURREY);
                                                                FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                break;
                                                            case CHOICE_OPTION_3:
                                                                CloseTalkWindow();
                                                                FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                ShowReferencePage(REFERENCE_PAGE_AWL_TIM);
                                                                FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                break;
                                                            case CHOICE_OPTION_4:
                                                                var_1 = 10;
                                                                break;
                                                            case CHOICE_OPTION_5:
                                                                CloseTalkWindow();
                                                                FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                ShowReferencePage(REFERENCE_PAGE_AWL_LOU_OR_RUBY);
                                                                FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                break;
                                                            case CHOICE_OPTION_6:
                                                                CloseTalkWindow();
                                                                FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                ShowReferencePage(REFERENCE_PAGE_AWL_NAMI);
                                                                FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                break;
                                                        }
                                                    }
                                                    else
                                                    {
                                                        if (var_1 == 10)
                                                        {
                                                            SetTalkNameplateText(gText_SystemMenu_ReferenceGuideViewer_Books_Page11Of20);
                                                            var_0 = Show6TalkChoices(gText_SystemMenu_ReferenceGuideViewer_PreviousPage, gText_SystemMenu_ReferenceGuideViewer_Menu_AwlRock, gText_SystemMenu_ReferenceGuideViewer_Menu_AwlGriffin, gText_SystemMenu_ReferenceGuideViewer_NextPage, gText_SystemMenu_ReferenceGuideViewer_Menu_AwlMuffy, gText_SystemMenu_ReferenceGuideViewer_Menu_AwlCarter);
                                                            switch (var_0)
                                                            {
                                                                case CHOICE_OPTION_1:
                                                                    var_1 = 9;
                                                                    break;
                                                                case CHOICE_OPTION_2:
                                                                    CloseTalkWindow();
                                                                    FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                    ShowReferencePage(REFERENCE_PAGE_AWL_ROCK);
                                                                    FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                    break;
                                                                case CHOICE_OPTION_3:
                                                                    CloseTalkWindow();
                                                                    FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                    ShowReferencePage(REFERENCE_PAGE_AWL_GRIFFIN);
                                                                    FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                    break;
                                                                case CHOICE_OPTION_4:
                                                                    var_1 = 11;
                                                                    break;
                                                                case CHOICE_OPTION_5:
                                                                    CloseTalkWindow();
                                                                    FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                    ShowReferencePage(REFERENCE_PAGE_AWL_MUFFY);
                                                                    FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                    break;
                                                                case CHOICE_OPTION_6:
                                                                    CloseTalkWindow();
                                                                    FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                    ShowReferencePage(REFERENCE_PAGE_AWL_CARTER);
                                                                    FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                    break;
                                                            }
                                                        }
                                                        else
                                                        {
                                                            if (var_1 == 11)
                                                            {
                                                                SetTalkNameplateText(gText_SystemMenu_ReferenceGuideViewer_Books_Page12Of20);
                                                                var_0 = Show6TalkChoices(gText_SystemMenu_ReferenceGuideViewer_PreviousPage, gText_SystemMenu_ReferenceGuideViewer_Menu_AwlFlora, gText_SystemMenu_ReferenceGuideViewer_Menu_AwlVesta, gText_SystemMenu_ReferenceGuideViewer_NextPage, gText_SystemMenu_ReferenceGuideViewer_Menu_AwlMarlin, gText_SystemMenu_ReferenceGuideViewer_Menu_AwlCelia);
                                                                switch (var_0)
                                                                {
                                                                    case CHOICE_OPTION_1:
                                                                        var_1 = 10;
                                                                        break;
                                                                    case CHOICE_OPTION_2:
                                                                        CloseTalkWindow();
                                                                        FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                        ShowReferencePage(REFERENCE_PAGE_AWL_FLORA);
                                                                        FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                        break;
                                                                    case CHOICE_OPTION_3:
                                                                        CloseTalkWindow();
                                                                        FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                        ShowReferencePage(REFERENCE_PAGE_AWL_VESTA);
                                                                        FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                        break;
                                                                    case CHOICE_OPTION_4:
                                                                        var_1 = 12;
                                                                        break;
                                                                    case CHOICE_OPTION_5:
                                                                        CloseTalkWindow();
                                                                        FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                        ShowReferencePage(REFERENCE_PAGE_AWL_MARLIN);
                                                                        FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                        break;
                                                                    case CHOICE_OPTION_6:
                                                                        CloseTalkWindow();
                                                                        FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                        ShowReferencePage(REFERENCE_PAGE_AWL_CELIA);
                                                                        FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                        break;
                                                                }
                                                            }
                                                            else
                                                            {
                                                                if (var_1 == 12)
                                                                {
                                                                    SetTalkNameplateText(gText_SystemMenu_ReferenceGuideViewer_Books_Page13Of20);
                                                                    var_0 = Show6TalkChoices(gText_SystemMenu_ReferenceGuideViewer_PreviousPage, gText_SystemMenu_ReferenceGuideViewer_Menu_AwlHardy, gText_SystemMenu_ReferenceGuideViewer_Menu_Van, gText_SystemMenu_ReferenceGuideViewer_NextPage, gText_SystemMenu_ReferenceGuideViewer_Menu_AwlMooky, gText_SystemMenu_ReferenceGuideViewer_Menu_AwlChild);
                                                                    switch (var_0)
                                                                    {
                                                                        case CHOICE_OPTION_1:
                                                                            var_1 = 11;
                                                                            break;
                                                                        case CHOICE_OPTION_2:
                                                                            CloseTalkWindow();
                                                                            FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                            ShowReferencePage(REFERENCE_PAGE_AWL_HARDY);
                                                                            FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                            break;
                                                                        case CHOICE_OPTION_3:
                                                                            CloseTalkWindow();
                                                                            FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                            ShowReferencePage(REFERENCE_PAGE_AWL_VAN);
                                                                            FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                            break;
                                                                        case CHOICE_OPTION_4:
                                                                            var_1 = 13;
                                                                            break;
                                                                        case CHOICE_OPTION_5:
                                                                            CloseTalkWindow();
                                                                            FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                            ShowReferencePage(REFERENCE_PAGE_AWL_MOOKY);
                                                                            FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                            break;
                                                                        case CHOICE_OPTION_6:
                                                                            CloseTalkWindow();
                                                                            FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                            ShowReferencePage(REFERENCE_PAGE_AWL_CHILD);
                                                                            FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                            break;
                                                                    }
                                                                }
                                                                else
                                                                {
                                                                    if (var_1 == 13)
                                                                    {
                                                                        SetTalkNameplateText(gText_SystemMenu_ReferenceGuideViewer_Books_Page14Of20);
                                                                        var_0 = Show6TalkChoices(gText_SystemMenu_ReferenceGuideViewer_PreviousPage, gText_SystemMenu_ReferenceGuideViewer_Menu_AwlNak, gText_SystemMenu_ReferenceGuideViewer_Menu_AwlNic, gText_SystemMenu_ReferenceGuideViewer_NextPage, gText_SystemMenu_ReferenceGuideViewer_Menu_AwlFlak, gText_SystemMenu_ReferenceGuideViewer_Menu_AwlPlayer);
                                                                        switch (var_0)
                                                                        {
                                                                            case CHOICE_OPTION_1:
                                                                                var_1 = 12;
                                                                                break;
                                                                            case CHOICE_OPTION_2:
                                                                                CloseTalkWindow();
                                                                                FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                ShowReferencePage(REFERENCE_PAGE_AWL_NAK);
                                                                                FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                break;
                                                                            case CHOICE_OPTION_3:
                                                                                CloseTalkWindow();
                                                                                FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                ShowReferencePage(REFERENCE_PAGE_AWL_NIC);
                                                                                FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                break;
                                                                            case CHOICE_OPTION_4:
                                                                                var_1 = 14;
                                                                                break;
                                                                            case CHOICE_OPTION_5:
                                                                                CloseTalkWindow();
                                                                                FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                ShowReferencePage(REFERENCE_PAGE_AWL_FLAK);
                                                                                FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                break;
                                                                            case CHOICE_OPTION_6:
                                                                                CloseTalkWindow();
                                                                                FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                ShowReferencePage(REFERENCE_PAGE_AWL_PLAYER);
                                                                                FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                break;
                                                                        }
                                                                    }
                                                                    else
                                                                    {
                                                                        if (var_1 == 14)
                                                                        {
                                                                            SetTalkNameplateText(gText_SystemMenu_ReferenceGuideViewer_Books_Page15Of20);
                                                                            var_0 = Show6TalkChoices(gText_SystemMenu_ReferenceGuideViewer_PreviousPage, gText_SystemMenu_ReferenceGuideViewer_Menu_Cookbook1, gText_SystemMenu_ReferenceGuideViewer_Menu_Cookbook2, gText_SystemMenu_ReferenceGuideViewer_NextPage, gText_SystemMenu_ReferenceGuideViewer_Menu_Cookbook3, gText_SystemMenu_ReferenceGuideViewer_Menu_Cookbook4);
                                                                            switch (var_0)
                                                                            {
                                                                                case CHOICE_OPTION_1:
                                                                                    var_1 = 13;
                                                                                    break;
                                                                                case CHOICE_OPTION_2:
                                                                                    CloseTalkWindow();
                                                                                    FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                    ShowReferencePage(REFERENCE_PAGE_COOKBOOK_1);
                                                                                    FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                    break;
                                                                                case CHOICE_OPTION_3:
                                                                                    CloseTalkWindow();
                                                                                    FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                    ShowReferencePage(REFERENCE_PAGE_COOKBOOK_2);
                                                                                    FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                    break;
                                                                                case CHOICE_OPTION_4:
                                                                                    var_1 = 15;
                                                                                    break;
                                                                                case CHOICE_OPTION_5:
                                                                                    CloseTalkWindow();
                                                                                    FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                    ShowReferencePage(REFERENCE_PAGE_COOKBOOK_3);
                                                                                    FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                    break;
                                                                                case CHOICE_OPTION_6:
                                                                                    CloseTalkWindow();
                                                                                    FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                    ShowReferencePage(REFERENCE_PAGE_COOKBOOK_4);
                                                                                    FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                    break;
                                                                            }
                                                                        }
                                                                        else
                                                                        {
                                                                            if (var_1 == 15)
                                                                            {
                                                                                SetTalkNameplateText(gText_SystemMenu_ReferenceGuideViewer_Books_Page16Of20);
                                                                                var_0 = Show6TalkChoices(gText_SystemMenu_ReferenceGuideViewer_PreviousPage, gText_SystemMenu_ReferenceGuideViewer_Menu_AcquiringAKitchen, gText_SystemMenu_ReferenceGuideViewer_Menu_HarvestSpriteHelp, gText_SystemMenu_ReferenceGuideViewer_NextPage, gText_SystemMenu_ReferenceGuideViewer_Menu_PhoneSaibaraBlacksmith, gText_SystemMenu_ReferenceGuideViewer_Menu_PhoneSupermarket);
                                                                                switch (var_0)
                                                                                {
                                                                                    case CHOICE_OPTION_1:
                                                                                        var_1 = 14;
                                                                                        break;
                                                                                    case CHOICE_OPTION_2:
                                                                                        CloseTalkWindow();
                                                                                        FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                        ShowReferencePage(REFERENCE_PAGE_ACQUIRING_A_KITCHEN);
                                                                                        FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                        break;
                                                                                    case CHOICE_OPTION_3:
                                                                                        CloseTalkWindow();
                                                                                        FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                        ShowReferencePage(REFERENCE_PAGE_HARVEST_SPRITE_HELP);
                                                                                        FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                        break;
                                                                                    case CHOICE_OPTION_4:
                                                                                        var_1 = 16;
                                                                                        break;
                                                                                    case CHOICE_OPTION_5:
                                                                                        CloseTalkWindow();
                                                                                        FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                        ShowReferencePage(REFERENCE_PAGE_PHONE_SAIBARA_BLACKSMITH);
                                                                                        FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                        break;
                                                                                    case CHOICE_OPTION_6:
                                                                                        CloseTalkWindow();
                                                                                        FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                        ShowReferencePage(REFERENCE_PAGE_PHONE_SUPERMARKET);
                                                                                        FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                        break;
                                                                                }
                                                                            }
                                                                            else
                                                                            {
                                                                                if (var_1 == 16)
                                                                                {
                                                                                    SetTalkNameplateText(gText_SystemMenu_ReferenceGuideViewer_Books_Page17Of20);
                                                                                    var_0 = Show6TalkChoices(gText_SystemMenu_ReferenceGuideViewer_PreviousPage, gText_SystemMenu_ReferenceGuideViewer_Menu_PhoneWoodcutterHouse, gText_SystemMenu_ReferenceGuideViewer_Menu_PhoneMineralTownClinic, gText_SystemMenu_ReferenceGuideViewer_NextPage, gText_SystemMenu_ReferenceGuideViewer_Menu_PhoneAjaWinery, gText_SystemMenu_ReferenceGuideViewer_Menu_PhoneDougsInn);
                                                                                    switch (var_0)
                                                                                    {
                                                                                        case CHOICE_OPTION_1:
                                                                                            var_1 = 15;
                                                                                            break;
                                                                                        case CHOICE_OPTION_2:
                                                                                            CloseTalkWindow();
                                                                                            FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                            ShowReferencePage(REFERENCE_PAGE_PHONE_WOODCUTTER_HOUSE);
                                                                                            FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                            break;
                                                                                        case CHOICE_OPTION_3:
                                                                                            CloseTalkWindow();
                                                                                            FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                            ShowReferencePage(REFERENCE_PAGE_PHONE_MINERAL_TOWN_CLINIC);
                                                                                            FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                            break;
                                                                                        case CHOICE_OPTION_4:
                                                                                            var_1 = 17;
                                                                                            break;
                                                                                        case CHOICE_OPTION_5:
                                                                                            CloseTalkWindow();
                                                                                            FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                            ShowReferencePage(REFERENCE_PAGE_PHONE_AJA_WINERY);
                                                                                            FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                            break;
                                                                                        case CHOICE_OPTION_6:
                                                                                            CloseTalkWindow();
                                                                                            FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                            ShowReferencePage(REFERENCE_PAGE_PHONE_DOUGS_INN);
                                                                                            FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                            break;
                                                                                    }
                                                                                }
                                                                                else
                                                                                {
                                                                                    if (var_1 == 17)
                                                                                    {
                                                                                        SetTalkNameplateText(gText_SystemMenu_ReferenceGuideViewer_Books_Page18Of20);
                                                                                        var_0 = Show6TalkChoices(gText_SystemMenu_ReferenceGuideViewer_PreviousPage, gText_SystemMenu_ReferenceGuideViewer_Menu_PhoneKaisSeasideLodge, gText_SystemMenu_ReferenceGuideViewer_Menu_PhonePoultryFarm, gText_SystemMenu_ReferenceGuideViewer_NextPage, gText_SystemMenu_ReferenceGuideViewer_Menu_PhoneYodelFarm, gText_SystemMenu_ReferenceGuideViewer_Menu_PhoneWonsShop);
                                                                                        switch (var_0)
                                                                                        {
                                                                                            case CHOICE_OPTION_1:
                                                                                                var_1 = 16;
                                                                                                break;
                                                                                            case CHOICE_OPTION_2:
                                                                                                CloseTalkWindow();
                                                                                                FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                                ShowReferencePage(REFERENCE_PAGE_PHONE_KAIS_SEASIDE_LODGE);
                                                                                                FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                                break;
                                                                                            case CHOICE_OPTION_3:
                                                                                                CloseTalkWindow();
                                                                                                FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                                ShowReferencePage(REFERENCE_PAGE_PHONE_POULTRY_FARM);
                                                                                                FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                                break;
                                                                                            case CHOICE_OPTION_4:
                                                                                                var_1 = 18;
                                                                                                break;
                                                                                            case CHOICE_OPTION_5:
                                                                                                CloseTalkWindow();
                                                                                                FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                                ShowReferencePage(REFERENCE_PAGE_PHONE_YODEL_FARM);
                                                                                                FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                                break;
                                                                                            case CHOICE_OPTION_6:
                                                                                                CloseTalkWindow();
                                                                                                FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                                ShowReferencePage(REFERENCE_PAGE_PHONE_WONS_SHOP);
                                                                                                FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                                break;
                                                                                        }
                                                                                    }
                                                                                    else
                                                                                    {
                                                                                        if (var_1 == 18)
                                                                                        {
                                                                                            SetTalkNameplateText(gText_SystemMenu_ReferenceGuideViewer_Books_Page19Of20);
#if defined(REGION_JP)
                                                                                            var_0 = Show6TalkChoices(gText_SystemMenu_ReferenceGuideViewer_PreviousPage, gText_SystemMenu_ReferenceGuideViewer_Menu_PhoneVansShop, gText_SystemMenu_ReferenceGuideViewer_Menu_RecordPlayer, gText_SystemMenu_ReferenceGuideViewer_NextPage, gText_SystemMenu_ReferenceGuideViewer_Menu_Bath, gText_SystemMenu_ReferenceGuideViewer_Menu_Vase);
#elif defined(REGION_US)
                                                                                            var_0 = Show6TalkChoices(gText_SystemMenu_ReferenceGuideViewer_PreviousPage, gText_SystemMenu_ReferenceGuideViewer_Menu_Van, gText_SystemMenu_ReferenceGuideViewer_Menu_RecordPlayer, gText_SystemMenu_ReferenceGuideViewer_NextPage, gText_SystemMenu_ReferenceGuideViewer_Menu_Bath, gText_SystemMenu_ReferenceGuideViewer_Menu_Vase);
#endif
                                                                                            switch (var_0)
                                                                                            {
                                                                                                case CHOICE_OPTION_1:
                                                                                                    var_1 = 17;
                                                                                                    break;
                                                                                                case CHOICE_OPTION_2:
                                                                                                    CloseTalkWindow();
                                                                                                    FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                                    ShowReferencePage(REFERENCE_PAGE_PHONE_VANS_SHOP);
                                                                                                    FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                                    break;
                                                                                                case CHOICE_OPTION_3:
                                                                                                    CloseTalkWindow();
                                                                                                    FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                                    ShowReferencePage(REFERENCE_PAGE_RECORD_PLAYER);
                                                                                                    FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                                    break;
                                                                                                case CHOICE_OPTION_4:
                                                                                                    var_1 = 19;
                                                                                                    break;
                                                                                                case CHOICE_OPTION_5:
                                                                                                    CloseTalkWindow();
                                                                                                    FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                                    ShowReferencePage(REFERENCE_PAGE_BATH);
                                                                                                    FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                                    break;
                                                                                                case CHOICE_OPTION_6:
                                                                                                    CloseTalkWindow();
                                                                                                    FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                                    ShowReferencePage(REFERENCE_PAGE_VASE);
                                                                                                    FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                                    break;
                                                                                            }
                                                                                        }
                                                                                        else
                                                                                        {
                                                                                            SetTalkNameplateText(gText_SystemMenu_ReferenceGuideViewer_Books_Page20Of20);
                                                                                            var_0 = Show6TalkChoices(gText_SystemMenu_ReferenceGuideViewer_PreviousPage, gText_SystemMenu_ReferenceGuideViewer_Menu_Refrigerator, gText_SystemMenu_ReferenceGuideViewer_Menu_Shelf, gText_SystemMenu_ReferenceGuideViewer_NextPage, gText_SystemMenu_ReferenceGuideViewer_Menu_StaffCredits, gText_SystemMenu_ReferenceGuideViewer_Menu_UsefulControls);
                                                                                            switch (var_0)
                                                                                            {
                                                                                                case CHOICE_OPTION_1:
                                                                                                    var_1 = 18;
                                                                                                    break;
                                                                                                case CHOICE_OPTION_2:
                                                                                                    CloseTalkWindow();
                                                                                                    FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                                    ShowReferencePage(REFERENCE_PAGE_REFRIGERATOR);
                                                                                                    FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                                    break;
                                                                                                case CHOICE_OPTION_3:
                                                                                                    CloseTalkWindow();
                                                                                                    FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                                    ShowReferencePage(REFERENCE_PAGE_SHELF);
                                                                                                    FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                                    break;
                                                                                                case CHOICE_OPTION_4:
                                                                                                    var_1 = 0;
                                                                                                    break;
                                                                                                case CHOICE_OPTION_5:
                                                                                                    CloseTalkWindow();
                                                                                                    FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                                    ShowReferencePage(REFERENCE_PAGE_STAFF_CREDITS);
                                                                                                    FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                                    break;
                                                                                                case CHOICE_OPTION_6:
                                                                                                    CloseTalkWindow();
                                                                                                    FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                                    ShowReferencePage(REFERENCE_PAGE_USEFUL_CONTROLS);
                                                                                                    FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                                                                    break;
                                                                                            }
                                                                                        }
                                                                                    }
                                                                                }
                                                                            }
                                                                        }
                                                                    }
                                                                }
                                                            }
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            while (var_2 == 0);
        }
    }
    FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    ShowReferencePage(REFERENCE_PAGE_HARVEST_SPRITE_MINIGAMES);
    FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
}
