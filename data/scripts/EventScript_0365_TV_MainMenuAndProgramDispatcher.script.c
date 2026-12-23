#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0365_TV_MainMenuAndProgramDispatcher.h"

void EventScript_0365_TV_MainMenuAndProgramDispatcher(void)
{
    int var_0, var_1, var_2, var_3;
    SetTextVariableToString(TEXT_VARIABLE_3, gText_TV_MainMenuAndProgramDispatcher_GoldenLumberInterferenceDotFill);
    SetTextVariableToString(TEXT_VARIABLE_4, gText_TV_MainMenuAndProgramDispatcher_GoldenLumberInterferenceDashFill);
    OpenTalkWindow();
    if ((VarGet(VAR_HOUR) == 4 || VarGet(VAR_HOUR) == 16) && VarGet(VAR_MINUTE) == 44)
    {
        SetTelevisionProgram(TELEVISION_PROGRAM_NO_SIGNAL);
        JumpToScript(EventScript_1103_TV_4AMHiddenBroadcast);
    }
    else
    {
        if (VarGet(VAR_WEATHER_TODAY) == WEATHER_TYPHOON || VarGet(VAR_WEATHER_TODAY) == WEATHER_SNOWSTORM)
        {
            if (GetPlayerHeldItemKind() == HELD_ITEM_KIND_ARTICLE)
            {
                if (GetPlayerHeldArticleId() == ITEM_ARTICLE_TV_CHANGER)
                {
                    JumpToScript(EventScript_0433_DebugEvent_PortraitExpressionViewer);
                }
            }
            SetTelevisionProgram(TELEVISION_PROGRAM_NO_SIGNAL);
            if (HasGoldenLumberOnFarm())
            {
                var_1 = ShowTelevisionMessage(gText_TV_MainMenuAndProgramDispatcher_StormGoldenLumberSignalInterference);
            }
            else
            {
                var_0 = RandomIntInclusive(0, 10);
                switch (var_0)
                {
                    case 0:
                        var_1 = ShowTelevisionMessage(gText_TV_MainMenuAndProgramDispatcher_StormRareSignalInterference);
                        break;
                    case 1:
                    case 2:
                    case 3:
                    case 4:
                    case 5:
                        var_1 = ShowTelevisionMessage(gText_TV_MainMenuAndProgramDispatcher_StormCommonSignalInterferenceA);
                        break;
                    case 6:
                    case 7:
                    case 8:
                    case 9:
                    case 10:
                        var_1 = ShowTelevisionMessage(gText_TV_MainMenuAndProgramDispatcher_StormCommonSignalInterferenceB);
                        break;
                }
            }
        }
        else
        {
            if (VarGet(VAR_HOUR) < 6)
            {
                if (GetPlayerHeldItemKind() == HELD_ITEM_KIND_ARTICLE)
                {
                    if (GetPlayerHeldArticleId() == ITEM_ARTICLE_TV_CHANGER)
                    {
                        JumpToScript(EventScript_0433_DebugEvent_PortraitExpressionViewer);
                    }
                }
                SetTelevisionProgram(TELEVISION_PROGRAM_LATE_NIGHT);
                if (HasGoldenLumberOnFarm())
                {
                    var_1 = ShowTelevisionMessage(gText_TV_MainMenuAndProgramDispatcher_LateNightGoldenLumberSignalInterference);
                }
                else
                {
                    var_0 = RandomIntInclusive(0, 10);
                    switch (var_0)
                    {
                        case 0:
                            var_1 = ShowTelevisionMessage(gText_TV_MainMenuAndProgramDispatcher_LateNightRareSignalInterference);
                            break;
                        case 1:
                        case 2:
                        case 3:
                        case 4:
                        case 5:
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
                            var_1 = ShowTelevisionMessage(gText_TV_MainMenuAndProgramDispatcher_LateNightCommonSignalInterferenceA);
#elif defined(REGION_US)
                            var_1 = ShowTelevisionMessage(gText_TV_MainMenuAndProgramDispatcher_Shared_LateNightCommonSignalInterferenceAAndB);
#endif
                            break;
                        case 6:
                        case 7:
                        case 8:
                        case 9:
                        case 10:
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
                            var_1 = ShowTelevisionMessage(gText_TV_MainMenuAndProgramDispatcher_LateNightCommonSignalInterferenceB);
#elif defined(REGION_US)
                            var_1 = ShowTelevisionMessage(gText_TV_MainMenuAndProgramDispatcher_Shared_LateNightCommonSignalInterferenceAAndB);
#endif
                            break;
                    }
                }
            }
            else
            {
                script_switch_compact (VarGet(VAR_SHARED_CALLED_SCRIPT_ARGUMENT))
                {
                    case 0:
                        JumpToScript(EventScript_1128_TV_WeatherChannelForecast);
                        break;
                    case 3:
                        SetTelevisionProgram(TELEVISION_PROGRAM_CALENDAR);
                        JumpToScript(EventScript_1120_TV_Calendar_Program);
                        break;
                    case 1:
                        if (VarGet(VAR_HOUR) < 12)
                        {
                            SetTelevisionProgram(TELEVISION_PROGRAM_LIFE_ON_THE_FARM_ADVANCED);
                            JumpToScript(EventScript_1114_TV_LifeOnTheFarm_Advanced);
                        }
                        else
                        {
                            SetTelevisionProgram(TELEVISION_PROGRAM_LIFE_ON_THE_FARM_BEGINNER);
                            JumpToScript(EventScript_1115_TV_LifeOnTheFarm_Beginner);
                        }
                        break;
                    case 2:
                        if (VarGet(VAR_SEASON) == SEASON_SPRING && (VarGet(VAR_DAY) == DAY_01 || VarGet(VAR_DAY) == DAY_02 || VarGet(VAR_DAY) == DAY_03 || VarGet(VAR_DAY) == DAY_04 || VarGet(VAR_DAY) == DAY_05))
                        {
                            var_0 = RandomIntInclusive(0, 1);
                            switch (var_0)
                            {
                                case 0:
                                    JumpToScript(EventScript_1123_TV_NewYearSpecial_Programs);
                                    break;
                                case 1:
                                    SetTelevisionProgram(TELEVISION_PROGRAM_HARVEST_GODDESS_GAME);
                                    JumpToScript(EventScript_1112_TV_HarvestGoddessNumberGuessing);
                                    break;
                            }
                        }
                        else
                        {
                            if (VarGet(VAR_SEASON) == SEASON_WINTER && (VarGet(VAR_DAY) == DAY_29 || VarGet(VAR_DAY) == DAY_30))
                            {
                                JumpToScript(EventScript_1123_TV_NewYearSpecial_Programs);
                            }
                            else
                            {
                                switch (VarGet(VAR_DAY_OF_WEEK))
                                {
                                    case DAY_OF_WEEK_SUNDAY:
                                        if (GetPlayerHeldItemKind() == HELD_ITEM_KIND_ARTICLE)
                                        {
                                            if (GetPlayerHeldArticleId() == ITEM_ARTICLE_TV_CHANGER)
                                            {
                                                do
                                                {
                                                    SetTextVariableToNumber(TEXT_VARIABLE_1, VarGet(VAR_TV_MY_DEAR_PRINCESS_EPISODE_INDEX) + 1);
                                                    var_2 = ShowTalkPromptWith4Choices(gText_TV_MainMenuAndProgramDispatcher_JapaneseMyDearPrincessEpisodeTitle, gText_TV_MainMenuAndProgramDispatcher_Plus1, gText_TV_MainMenuAndProgramDispatcher_Minus1, gText_TV_MainMenuAndProgramDispatcher_WatchTV, gText_TV_MainMenuAndProgramDispatcher_TurnOffTV);
                                                    switch (var_2)
                                                    {
                                                        case PROMPT_CHOICE_OPTION_1:
                                                            if (VarGet(VAR_TV_MY_DEAR_PRINCESS_EPISODE_INDEX) == 33)
                                                            {
                                                                VarSet(VAR_TV_MY_DEAR_PRINCESS_EPISODE_INDEX, 0);
                                                            }
                                                            else
                                                            {
                                                                VarSet(VAR_TV_MY_DEAR_PRINCESS_EPISODE_INDEX, VarGet(VAR_TV_MY_DEAR_PRINCESS_EPISODE_INDEX) + 1);
                                                            }
                                                            var_3 = FALSE;
                                                            break;
                                                        case PROMPT_CHOICE_OPTION_2:
                                                            if (VarGet(VAR_TV_MY_DEAR_PRINCESS_EPISODE_INDEX) == 0)
                                                            {
                                                                VarSet(VAR_TV_MY_DEAR_PRINCESS_EPISODE_INDEX, 33);
                                                            }
                                                            else
                                                            {
                                                                VarSet(VAR_TV_MY_DEAR_PRINCESS_EPISODE_INDEX, VarGet(VAR_TV_MY_DEAR_PRINCESS_EPISODE_INDEX) - 1);
                                                            }
                                                            var_3 = FALSE;
                                                            break;
                                                        case PROMPT_CHOICE_OPTION_3:
                                                            var_3 = TRUE;
                                                            break;
                                                        case PROMPT_CHOICE_OPTION_4:
                                                            EndTelevisionProgram();
                                                            CloseTalkWindow();
                                                            return;
                                                        script_dead_jump:
                                                    }
                                                }
                                                while (var_3 == FALSE);
                                            }
                                        }
                                        SetTelevisionProgram(TELEVISION_PROGRAM_MY_DEAR_PRINCESS);
                                        JumpToScript(EventScript_1105_TV_MyDearPrincess);
                                        break;
                                    case DAY_OF_WEEK_MONDAY:
                                        if (GetPlayerHeldItemKind() == HELD_ITEM_KIND_ARTICLE)
                                        {
                                            if (GetPlayerHeldArticleId() == ITEM_ARTICLE_TV_CHANGER)
                                            {
                                                do
                                                {
                                                    SetTextVariableToNumber(TEXT_VARIABLE_1, VarGet(VAR_TV_FISHING_HOUR_SEGMENT_INDEX) + 1);
                                                    switch (VarGet(VAR_SEASON))
                                                    {
                                                        case SEASON_SPRING:
                                                            SetTextVariableToString(TEXT_VARIABLE_2, gText_TV_MainMenuAndProgramDispatcher_Spring);
                                                            break;
                                                        case SEASON_SUMMER:
                                                            SetTextVariableToString(TEXT_VARIABLE_2, gText_TV_MainMenuAndProgramDispatcher_Summer);
                                                            break;
                                                        case SEASON_FALL:
                                                            SetTextVariableToString(TEXT_VARIABLE_2, gText_TV_MainMenuAndProgramDispatcher_Autumn);
                                                            break;
                                                        case SEASON_WINTER:
                                                            SetTextVariableToString(TEXT_VARIABLE_2, gText_TV_MainMenuAndProgramDispatcher_Winter);
                                                            break;
                                                    }
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
                                                    var_2 = ShowTalkPromptWith4Choices(gText_TV_MainMenuAndProgramDispatcher_FishingHourEpisodeTitle, gText_TV_MainMenuAndProgramDispatcher_Plus1, gText_TV_MainMenuAndProgramDispatcher_Minus1, gText_TV_MainMenuAndProgramDispatcher_WatchTV, gText_TV_MainMenuAndProgramDispatcher_TurnOffTV);
#elif defined(REGION_US)
                                                    var_2 = ShowTalkPromptWith4Choices(gText_TV_MainMenuAndProgramDispatcher_FishingHourEpisodeTitle, gText_TV_MainMenuAndProgramDispatcher_Plus1, gText_TV_MainMenuAndProgramDispatcher_Minus1, gText_TV_MainMenuAndProgramDispatcher_EpisodeBrowserChoiceWatchTV, gText_TV_MainMenuAndProgramDispatcher_EpisodeBrowserChoiceTurnOffTV);
#endif
                                                    switch (var_2)
                                                    {
                                                        case PROMPT_CHOICE_OPTION_1:
                                                            if (VarGet(VAR_TV_FISHING_HOUR_SEGMENT_INDEX) == 3)
                                                            {
                                                                VarSet(VAR_TV_FISHING_HOUR_SEGMENT_INDEX, 0);
                                                            }
                                                            else
                                                            {
                                                                VarSet(VAR_TV_FISHING_HOUR_SEGMENT_INDEX, VarGet(VAR_TV_FISHING_HOUR_SEGMENT_INDEX) + 1);
                                                            }
                                                            var_3 = FALSE;
                                                            break;
                                                        case PROMPT_CHOICE_OPTION_2:
                                                            if (VarGet(VAR_TV_FISHING_HOUR_SEGMENT_INDEX) == 0)
                                                            {
                                                                VarSet(VAR_TV_FISHING_HOUR_SEGMENT_INDEX, 3);
                                                            }
                                                            else
                                                            {
                                                                VarSet(VAR_TV_FISHING_HOUR_SEGMENT_INDEX, VarGet(VAR_TV_FISHING_HOUR_SEGMENT_INDEX) - 1);
                                                            }
                                                            var_3 = FALSE;
                                                            break;
                                                        case PROMPT_CHOICE_OPTION_3:
                                                            var_3 = TRUE;
                                                            break;
                                                        case PROMPT_CHOICE_OPTION_4:
                                                            EndTelevisionProgram();
                                                            CloseTalkWindow();
                                                            return;
                                                        script_dead_jump:
                                                    }
                                                }
                                                while (var_3 == FALSE);
                                            }
                                        }
                                        SetTelevisionProgram(TELEVISION_PROGRAM_FISHING_HOUR);
                                        JumpToScript(EventScript_1109_TV_FishingHour);
                                        break;
                                    case DAY_OF_WEEK_TUESDAY:
                                        if (GetPlayerHeldItemKind() == HELD_ITEM_KIND_ARTICLE)
                                        {
                                            if (GetPlayerHeldArticleId() == ITEM_ARTICLE_TV_CHANGER)
                                            {
                                                do
                                                {
                                                    switch (VarGet(VAR_TV_DUELING_CHEFS_EPISODE_INDEX))
                                                    {
                                                        case 0:
                                                            SetTextVariableToString(TEXT_VARIABLE_1, gText_TV_MainMenuAndProgramDispatcher_Stew);
                                                            break;
                                                        case 1:
                                                            SetTextVariableToString(TEXT_VARIABLE_1, gText_TV_MainMenuAndProgramDispatcher_FriedRice);
                                                            break;
                                                        case 2:
                                                            SetTextVariableToString(TEXT_VARIABLE_1, gText_TV_MainMenuAndProgramDispatcher_Fruits);
                                                            break;
                                                        case 3:
                                                            SetTextVariableToString(TEXT_VARIABLE_1, gText_TV_MainMenuAndProgramDispatcher_Mayonnaise);
                                                            break;
                                                        case 4:
                                                            SetTextVariableToString(TEXT_VARIABLE_1, gText_TV_MainMenuAndProgramDispatcher_SweetPotato);
                                                            break;
                                                        case 5:
                                                            SetTextVariableToString(TEXT_VARIABLE_1, gText_TV_MainMenuAndProgramDispatcher_GrapeJam);
                                                            break;
                                                        case 6:
                                                            SetTextVariableToString(TEXT_VARIABLE_1, gText_TV_MainMenuAndProgramDispatcher_JamBun);
                                                            break;
                                                        case 7:
                                                            SetTextVariableToString(TEXT_VARIABLE_1, gText_TV_MainMenuAndProgramDispatcher_Noodles);
                                                            break;
                                                        case 8:
                                                            SetTextVariableToString(TEXT_VARIABLE_1, gText_TV_MainMenuAndProgramDispatcher_Toast);
                                                            break;
                                                        case 9:
                                                            SetTextVariableToString(TEXT_VARIABLE_1, gText_TV_MainMenuAndProgramDispatcher_Truffle);
                                                            break;
                                                        case 10:
                                                            SetTextVariableToString(TEXT_VARIABLE_1, gText_TV_MainMenuAndProgramDispatcher_MoonDumplings);
                                                            break;
                                                        case 11:
                                                            SetTextVariableToString(TEXT_VARIABLE_1, gText_TV_MainMenuAndProgramDispatcher_BodigizerXL);
                                                            break;
                                                    }
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
                                                    var_2 = ShowTalkPromptWith4Choices(gText_TV_MainMenuAndProgramDispatcher_DuelingChefsEpisodeTitle, gText_TV_MainMenuAndProgramDispatcher_Plus1, gText_TV_MainMenuAndProgramDispatcher_Minus1, gText_TV_MainMenuAndProgramDispatcher_WatchTV, gText_TV_MainMenuAndProgramDispatcher_TurnOffTV);
#elif defined(REGION_US)
                                                    var_2 = ShowTalkPromptWith4Choices(gText_TV_MainMenuAndProgramDispatcher_DuelingChefsEpisodeTitle, gText_TV_MainMenuAndProgramDispatcher_Plus1, gText_TV_MainMenuAndProgramDispatcher_Minus1, gText_TV_MainMenuAndProgramDispatcher_EpisodeBrowserChoiceWatchTV, gText_TV_MainMenuAndProgramDispatcher_EpisodeBrowserChoiceTurnOffTV);
#endif
                                                    switch (var_2)
                                                    {
                                                        case PROMPT_CHOICE_OPTION_1:
                                                            if (VarGet(VAR_TV_DUELING_CHEFS_EPISODE_INDEX) == 11)
                                                            {
                                                                VarSet(VAR_TV_DUELING_CHEFS_EPISODE_INDEX, 0);
                                                            }
                                                            else
                                                            {
                                                                VarSet(VAR_TV_DUELING_CHEFS_EPISODE_INDEX, VarGet(VAR_TV_DUELING_CHEFS_EPISODE_INDEX) + 1);
                                                            }
                                                            var_3 = FALSE;
                                                            break;
                                                        case PROMPT_CHOICE_OPTION_2:
                                                            if (VarGet(VAR_TV_DUELING_CHEFS_EPISODE_INDEX) == 0)
                                                            {
                                                                VarSet(VAR_TV_DUELING_CHEFS_EPISODE_INDEX, 11);
                                                            }
                                                            else
                                                            {
                                                                VarSet(VAR_TV_DUELING_CHEFS_EPISODE_INDEX, VarGet(VAR_TV_DUELING_CHEFS_EPISODE_INDEX) - 1);
                                                            }
                                                            var_3 = FALSE;
                                                            break;
                                                        case PROMPT_CHOICE_OPTION_3:
                                                            var_3 = TRUE;
                                                            break;
                                                        case PROMPT_CHOICE_OPTION_4:
                                                            EndTelevisionProgram();
                                                            CloseTalkWindow();
                                                            return;
                                                        script_dead_jump:
                                                    }
                                                }
                                                while (var_3 == FALSE);
                                            }
                                        }
                                        SetTelevisionProgram(TELEVISION_PROGRAM_DUELING_CHEFS);
                                        JumpToScript(EventScript_1106_TV_DuelingChefs);
                                        break;
                                    case DAY_OF_WEEK_WEDNESDAY:
                                        if (GetPlayerHeldItemKind() == HELD_ITEM_KIND_ARTICLE)
                                        {
                                            if (GetPlayerHeldArticleId() == ITEM_ARTICLE_TV_CHANGER)
                                            {
                                                do
                                                {
                                                    switch (VarGet(VAR_TV_AARON_CHANGES_EPISODE_INDEX))
                                                    {
                                                        case 0:
                                                            SetTextVariableToString(TEXT_VARIABLE_1, gText_TV_MainMenuAndProgramDispatcher_School1);
                                                            break;
                                                        case 1:
                                                            SetTextVariableToString(TEXT_VARIABLE_1, gText_TV_MainMenuAndProgramDispatcher_School2);
                                                            break;
                                                        case 2:
                                                            SetTextVariableToString(TEXT_VARIABLE_1, gText_TV_MainMenuAndProgramDispatcher_School3);
                                                            break;
                                                        case 3:
                                                            SetTextVariableToString(TEXT_VARIABLE_1, gText_TV_MainMenuAndProgramDispatcher_School4);
                                                            break;
                                                        case 4:
                                                            SetTextVariableToString(TEXT_VARIABLE_1, gText_TV_MainMenuAndProgramDispatcher_School5);
                                                            break;
                                                        case 5:
                                                            SetTextVariableToString(TEXT_VARIABLE_1, gText_TV_MainMenuAndProgramDispatcher_School6);
                                                            break;
                                                        case 6:
                                                            SetTextVariableToString(TEXT_VARIABLE_1, gText_TV_MainMenuAndProgramDispatcher_School7);
                                                            break;
                                                        case 7:
                                                            SetTextVariableToString(TEXT_VARIABLE_1, gText_TV_MainMenuAndProgramDispatcher_School8);
                                                            break;
                                                        case 8:
                                                            SetTextVariableToString(TEXT_VARIABLE_1, gText_TV_MainMenuAndProgramDispatcher_School9);
                                                            break;
                                                        case 9:
                                                            SetTextVariableToString(TEXT_VARIABLE_1, gText_TV_MainMenuAndProgramDispatcher_School10);
                                                            break;
                                                        case 10:
                                                            SetTextVariableToString(TEXT_VARIABLE_1, gText_TV_MainMenuAndProgramDispatcher_Sociology1);
                                                            break;
                                                        case 11:
                                                            SetTextVariableToString(TEXT_VARIABLE_1, gText_TV_MainMenuAndProgramDispatcher_Sociology2);
                                                            break;
                                                        case 12:
                                                            SetTextVariableToString(TEXT_VARIABLE_1, gText_TV_MainMenuAndProgramDispatcher_Music);
                                                            break;
                                                        case 13:
                                                            SetTextVariableToString(TEXT_VARIABLE_1, gText_TV_MainMenuAndProgramDispatcher_PE1);
                                                            break;
                                                        case 14:
                                                            SetTextVariableToString(TEXT_VARIABLE_1, gText_TV_MainMenuAndProgramDispatcher_PE2);
                                                            break;
                                                        case 15:
                                                            SetTextVariableToString(TEXT_VARIABLE_1, gText_TV_MainMenuAndProgramDispatcher_PE3);
                                                            break;
                                                        case 16:
                                                            SetTextVariableToString(TEXT_VARIABLE_1, gText_TV_MainMenuAndProgramDispatcher_PE4);
                                                            break;
                                                        case 17:
                                                            SetTextVariableToString(TEXT_VARIABLE_1, gText_TV_MainMenuAndProgramDispatcher_PE5);
                                                            break;
                                                        case 18:
                                                            SetTextVariableToString(TEXT_VARIABLE_1, gText_TV_MainMenuAndProgramDispatcher_PE6);
                                                            break;
                                                        case 19:
                                                            SetTextVariableToString(TEXT_VARIABLE_1, gText_TV_MainMenuAndProgramDispatcher_PE7);
                                                            break;
                                                        case 20:
                                                            SetTextVariableToString(TEXT_VARIABLE_1, gText_TV_MainMenuAndProgramDispatcher_PE8);
                                                            break;
                                                        case 21:
                                                            SetTextVariableToString(TEXT_VARIABLE_1, gText_TV_MainMenuAndProgramDispatcher_Math1);
                                                            break;
                                                        case 22:
                                                            SetTextVariableToString(TEXT_VARIABLE_1, gText_TV_MainMenuAndProgramDispatcher_Math2);
                                                            break;
                                                        case 23:
                                                            SetTextVariableToString(TEXT_VARIABLE_1, gText_TV_MainMenuAndProgramDispatcher_Math3);
                                                            break;
                                                        case 24:
                                                            SetTextVariableToString(TEXT_VARIABLE_1, gText_TV_MainMenuAndProgramDispatcher_Math4);
                                                            break;
                                                        case 25:
                                                            SetTextVariableToString(TEXT_VARIABLE_1, gText_TV_MainMenuAndProgramDispatcher_Math5);
                                                            break;
                                                        case 26:
                                                            SetTextVariableToString(TEXT_VARIABLE_1, gText_TV_MainMenuAndProgramDispatcher_Math6);
                                                            break;
                                                        case 27:
                                                            SetTextVariableToString(TEXT_VARIABLE_1, gText_TV_MainMenuAndProgramDispatcher_Lunch1);
                                                            break;
                                                        case 28:
                                                            SetTextVariableToString(TEXT_VARIABLE_1, gText_TV_MainMenuAndProgramDispatcher_Lunch2);
                                                            break;
                                                        case 29:
                                                            SetTextVariableToString(TEXT_VARIABLE_1, gText_TV_MainMenuAndProgramDispatcher_Lunch3);
                                                            break;
                                                        case 30:
                                                            SetTextVariableToString(TEXT_VARIABLE_1, gText_TV_MainMenuAndProgramDispatcher_Lunch4);
                                                            break;
                                                        case 31:
                                                            SetTextVariableToString(TEXT_VARIABLE_1, gText_TV_MainMenuAndProgramDispatcher_Linguistics1);
                                                            break;
                                                        case 32:
                                                            SetTextVariableToString(TEXT_VARIABLE_1, gText_TV_MainMenuAndProgramDispatcher_Linguistics2);
                                                            break;
                                                        case 33:
                                                            SetTextVariableToString(TEXT_VARIABLE_1, gText_TV_MainMenuAndProgramDispatcher_Linguistics3);
                                                            break;
                                                        case 34:
                                                            SetTextVariableToString(TEXT_VARIABLE_1, gText_TV_MainMenuAndProgramDispatcher_AfterSchool1);
                                                            break;
                                                        case 35:
                                                            SetTextVariableToString(TEXT_VARIABLE_1, gText_TV_MainMenuAndProgramDispatcher_AfterSchool2);
                                                            break;
                                                        case 36:
                                                            SetTextVariableToString(TEXT_VARIABLE_1, gText_TV_MainMenuAndProgramDispatcher_AfterSchool3);
                                                            break;
                                                        case 37:
                                                            SetTextVariableToString(TEXT_VARIABLE_1, gText_TV_MainMenuAndProgramDispatcher_AfterSchool4);
                                                            break;
                                                        case 38:
                                                            SetTextVariableToString(TEXT_VARIABLE_1, gText_TV_MainMenuAndProgramDispatcher_AfterSchool5);
                                                            break;
                                                    }
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
                                                    var_2 = ShowTalkPromptWith4Choices(gText_TV_MainMenuAndProgramDispatcher_AaronChangesEpisodeTitle, gText_TV_MainMenuAndProgramDispatcher_Plus1, gText_TV_MainMenuAndProgramDispatcher_Minus1, gText_TV_MainMenuAndProgramDispatcher_WatchTV, gText_TV_MainMenuAndProgramDispatcher_TurnOffTV);
#elif defined(REGION_US)
                                                    var_2 = ShowTalkPromptWith4Choices(gText_TV_MainMenuAndProgramDispatcher_AaronChangesEpisodeTitle, gText_TV_MainMenuAndProgramDispatcher_Plus1, gText_TV_MainMenuAndProgramDispatcher_Minus1, gText_TV_MainMenuAndProgramDispatcher_EpisodeBrowserChoiceWatchTV, gText_TV_MainMenuAndProgramDispatcher_EpisodeBrowserChoiceTurnOffTV);
#endif
                                                    switch (var_2)
                                                    {
                                                        case PROMPT_CHOICE_OPTION_1:
                                                            if (VarGet(VAR_TV_AARON_CHANGES_EPISODE_INDEX) == 38)
                                                            {
                                                                VarSet(VAR_TV_AARON_CHANGES_EPISODE_INDEX, 0);
                                                            }
                                                            else
                                                            {
                                                                VarSet(VAR_TV_AARON_CHANGES_EPISODE_INDEX, VarGet(VAR_TV_AARON_CHANGES_EPISODE_INDEX) + 1);
                                                            }
                                                            var_3 = FALSE;
                                                            break;
                                                        case PROMPT_CHOICE_OPTION_2:
                                                            if (VarGet(VAR_TV_AARON_CHANGES_EPISODE_INDEX) == 0)
                                                            {
                                                                VarSet(VAR_TV_AARON_CHANGES_EPISODE_INDEX, 38);
                                                            }
                                                            else
                                                            {
                                                                VarSet(VAR_TV_AARON_CHANGES_EPISODE_INDEX, VarGet(VAR_TV_AARON_CHANGES_EPISODE_INDEX) - 1);
                                                            }
                                                            var_3 = FALSE;
                                                            break;
                                                        case PROMPT_CHOICE_OPTION_3:
                                                            var_3 = TRUE;
                                                            break;
                                                        case PROMPT_CHOICE_OPTION_4:
                                                            EndTelevisionProgram();
                                                            CloseTalkWindow();
                                                            return;
                                                        script_dead_jump:
                                                    }
                                                }
                                                while (var_3 == FALSE);
                                            }
                                        }
                                        SetTelevisionProgram(TELEVISION_PROGRAM_AARON_CHANGES);
                                        JumpToScript(EventScript_1116_TV_AaronChanges);
                                        break;
                                    case DAY_OF_WEEK_THURSDAY:
                                        if (GetPlayerHeldItemKind() == HELD_ITEM_KIND_ARTICLE)
                                        {
                                            if (GetPlayerHeldArticleId() == ITEM_ARTICLE_TV_CHANGER)
                                            {
                                                do
                                                {
                                                    SetTextVariableToNumber(TEXT_VARIABLE_1, VarGet(VAR_TV_STAR_LILY_BANDIT_GIRL_EPISODE_INDEX) + 1);
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
                                                    var_2 = ShowTalkPromptWith4Choices(gText_TV_MainMenuAndProgramDispatcher_StarLilyBanditGirlEpisodeTitle, gText_TV_MainMenuAndProgramDispatcher_Plus1, gText_TV_MainMenuAndProgramDispatcher_Minus1, gText_TV_MainMenuAndProgramDispatcher_WatchTV, gText_TV_MainMenuAndProgramDispatcher_TurnOffTV);
#elif defined(REGION_US)
                                                    var_2 = ShowTalkPromptWith4Choices(gText_TV_MainMenuAndProgramDispatcher_StarLilyBanditGirlEpisodeTitle, gText_TV_MainMenuAndProgramDispatcher_Plus1, gText_TV_MainMenuAndProgramDispatcher_Minus1, gText_TV_MainMenuAndProgramDispatcher_EpisodeBrowserChoiceWatchTV, gText_TV_MainMenuAndProgramDispatcher_EpisodeBrowserChoiceTurnOffTV);
#endif
                                                    switch (var_2)
                                                    {
                                                        case PROMPT_CHOICE_OPTION_1:
                                                            if (VarGet(VAR_TV_STAR_LILY_BANDIT_GIRL_EPISODE_INDEX) == 24)
                                                            {
                                                                VarSet(VAR_TV_STAR_LILY_BANDIT_GIRL_EPISODE_INDEX, 0);
                                                            }
                                                            else
                                                            {
                                                                VarSet(VAR_TV_STAR_LILY_BANDIT_GIRL_EPISODE_INDEX, VarGet(VAR_TV_STAR_LILY_BANDIT_GIRL_EPISODE_INDEX) + 1);
                                                            }
                                                            var_3 = FALSE;
                                                            break;
                                                        case PROMPT_CHOICE_OPTION_2:
                                                            if (VarGet(VAR_TV_STAR_LILY_BANDIT_GIRL_EPISODE_INDEX) == 0)
                                                            {
                                                                VarSet(VAR_TV_STAR_LILY_BANDIT_GIRL_EPISODE_INDEX, 24);
                                                            }
                                                            else
                                                            {
                                                                VarSet(VAR_TV_STAR_LILY_BANDIT_GIRL_EPISODE_INDEX, VarGet(VAR_TV_STAR_LILY_BANDIT_GIRL_EPISODE_INDEX) - 1);
                                                            }
                                                            var_3 = FALSE;
                                                            break;
                                                        case PROMPT_CHOICE_OPTION_3:
                                                            var_3 = TRUE;
                                                            break;
                                                        case PROMPT_CHOICE_OPTION_4:
                                                            EndTelevisionProgram();
                                                            CloseTalkWindow();
                                                            return;
                                                        script_dead_jump:
                                                    }
                                                }
                                                while (var_3 == FALSE);
                                            }
                                        }
                                        SetTelevisionProgram(TELEVISION_PROGRAM_STAR_LILY_BANDIT_GIRL);
                                        JumpToScript(EventScript_1125_TV_StarLilyBanditGirl);
                                        break;
                                    case DAY_OF_WEEK_FRIDAY:
                                        if (GetPlayerHeldItemKind() == HELD_ITEM_KIND_ARTICLE)
                                        {
                                            if (GetPlayerHeldArticleId() == ITEM_ARTICLE_TV_CHANGER)
                                            {
                                                do
                                                {
                                                    SetTextVariableToNumber(TEXT_VARIABLE_1, VarGet(VAR_TV_MECHABOT_ULTROR_EPISODE_INDEX));
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
                                                    var_2 = ShowTalkPromptWith4Choices(gText_TV_MainMenuAndProgramDispatcher_MechabotUltrorEpisodeTitle, gText_TV_MainMenuAndProgramDispatcher_Plus1, gText_TV_MainMenuAndProgramDispatcher_Minus1, gText_TV_MainMenuAndProgramDispatcher_WatchTV, gText_TV_MainMenuAndProgramDispatcher_TurnOffTV);
#elif defined(REGION_US)
                                                    var_2 = ShowTalkPromptWith4Choices(gText_TV_MainMenuAndProgramDispatcher_MechabotUltrorEpisodeTitle, gText_TV_MainMenuAndProgramDispatcher_Plus1, gText_TV_MainMenuAndProgramDispatcher_Minus1, gText_TV_MainMenuAndProgramDispatcher_EpisodeBrowserChoiceWatchTV, gText_TV_MainMenuAndProgramDispatcher_EpisodeBrowserChoiceTurnOffTV);
#endif
                                                    switch (var_2)
                                                    {
                                                        case PROMPT_CHOICE_OPTION_1:
                                                            if (VarGet(VAR_TV_MECHABOT_ULTROR_EPISODE_INDEX) == 47)
                                                            {
                                                                VarSet(VAR_TV_MECHABOT_ULTROR_EPISODE_INDEX, 0);
                                                            }
                                                            else
                                                            {
                                                                VarSet(VAR_TV_MECHABOT_ULTROR_EPISODE_INDEX, VarGet(VAR_TV_MECHABOT_ULTROR_EPISODE_INDEX) + 1);
                                                            }
                                                            var_3 = FALSE;
                                                            break;
                                                        case PROMPT_CHOICE_OPTION_2:
                                                            if (VarGet(VAR_TV_MECHABOT_ULTROR_EPISODE_INDEX) == 0)
                                                            {
                                                                VarSet(VAR_TV_MECHABOT_ULTROR_EPISODE_INDEX, 47);
                                                            }
                                                            else
                                                            {
                                                                VarSet(VAR_TV_MECHABOT_ULTROR_EPISODE_INDEX, VarGet(VAR_TV_MECHABOT_ULTROR_EPISODE_INDEX) - 1);
                                                            }
                                                            var_3 = FALSE;
                                                            break;
                                                        case PROMPT_CHOICE_OPTION_3:
                                                            var_3 = TRUE;
                                                            break;
                                                        case PROMPT_CHOICE_OPTION_4:
                                                            EndTelevisionProgram();
                                                            CloseTalkWindow();
                                                            return;
                                                        script_dead_jump:
                                                    }
                                                }
                                                while (var_3 == FALSE);
                                            }
                                        }
                                        SetTelevisionProgram(TELEVISION_PROGRAM_MECHABOT_ULTROR);
                                        JumpToScript(EventScript_1117_TV_MechabotUltror);
                                        break;
                                    case DAY_OF_WEEK_SATURDAY:
                                        JumpToScript(EventScript_1122_TV_Shopping_ProductBroadcasts);
                                        break;
                                }
                            }
                        }
                        break;
                }
            }
        }
    }
    EndTelevisionProgram();
    CloseTalkWindow();
    switch (var_1)
    {
        case TELEVISION_INPUT_UP_WEATHER:
        case TELEVISION_INPUT_DOWN_FARM_PROGRAM:
        case TELEVISION_INPUT_RIGHT_NEWS:
        case TELEVISION_INPUT_LEFT_VARIETY:
            VarSet(VAR_SHARED_CALLED_SCRIPT_ARGUMENT, var_1);
            JumpToScript(EventScript_0549_TV_EntertainmentChannel);
            break;
        case TELEVISION_INPUT_ADVANCE_TEXT:
        case TELEVISION_INPUT_TURN_OFF:
            break;
        script_dead_jump:
    }
}
