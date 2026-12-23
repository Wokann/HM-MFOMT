#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0549_TV_EntertainmentChannel.h"

void EventScript_0549_TV_EntertainmentChannel(void)
{
    int var_0, var_1, var_2;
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
            SetTelevisionProgram(TELEVISION_PROGRAM_NO_SIGNAL);
            var_1 = ShowTelevisionMessage(gText_TV_EntertainmentChannel_SilentPause);
        }
        else
        {
            if (VarGet(VAR_HOUR) < 6)
            {
                SetTelevisionProgram(TELEVISION_PROGRAM_LATE_NIGHT);
                var_1 = ShowTelevisionMessage(gText_TV_EntertainmentChannel_LateNightOffAirDashPattern);
            }
            else
            {
                script_switch_compact (VarGet(VAR_SHARED_CALLED_SCRIPT_ARGUMENT))
                {
                    case 0:
                        JumpToScript(EventScript_1129_TV_EntertainmentChannelWeatherForecast);
                        break;
                    case 3:
                        JumpToScript(EventScript_1113_TV_HarvestTheater);
                        break;
                    case 1:
                        SetTelevisionProgram(TELEVISION_PROGRAM_F314M_GRAND_PRIX);
                        JumpToScript(EventScript_1110_TV_F314MGrandPrix);
                        break;
                    case 2:
                        if (VarGet(VAR_SEASON) == SEASON_SPRING && (VarGet(VAR_DAY) == DAY_01 || VarGet(VAR_DAY) == DAY_02 || VarGet(VAR_DAY) == DAY_03 || VarGet(VAR_DAY) == DAY_04 || VarGet(VAR_DAY) == DAY_05) || VarGet(VAR_SEASON) == SEASON_WINTER && (VarGet(VAR_DAY) == DAY_29 || VarGet(VAR_DAY) == DAY_30))
                        {
                            JumpToScript(EventScript_1124_TV_DailyProgramDispatcher);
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
                                                SetTextVariableToNumber(TEXT_VARIABLE_1, VarGet(VAR_TV_MINE_RESEARCH_GROUP_EPISODE_INDEX) + 1);
                                                var_0 = ShowTalkPromptWith4Choices(gText_TV_EntertainmentChannel_PlayerScoreHeading, gText_TV_EntertainmentChannel_Plus1, gText_TV_EntertainmentChannel_Minus1, gText_TV_EntertainmentChannel_WatchTV, gText_TV_EntertainmentChannel_TurnOffTV);
                                                switch (var_0)
                                                {
                                                    case PROMPT_CHOICE_OPTION_1:
                                                        if (VarGet(VAR_TV_MINE_RESEARCH_GROUP_EPISODE_INDEX) == 12)
                                                        {
                                                            VarSet(VAR_TV_MINE_RESEARCH_GROUP_EPISODE_INDEX, 0);
                                                        }
                                                        else
                                                        {
                                                            VarSet(VAR_TV_MINE_RESEARCH_GROUP_EPISODE_INDEX, VarGet(VAR_TV_MINE_RESEARCH_GROUP_EPISODE_INDEX) + 1);
                                                        }
                                                        var_2 = FALSE;
                                                        break;
                                                    case PROMPT_CHOICE_OPTION_2:
                                                        if (VarGet(VAR_TV_MINE_RESEARCH_GROUP_EPISODE_INDEX) == 0)
                                                        {
                                                            VarSet(VAR_TV_MINE_RESEARCH_GROUP_EPISODE_INDEX, 12);
                                                        }
                                                        else
                                                        {
                                                            VarSet(VAR_TV_MINE_RESEARCH_GROUP_EPISODE_INDEX, VarGet(VAR_TV_MINE_RESEARCH_GROUP_EPISODE_INDEX) - 1);
                                                        }
                                                        var_2 = FALSE;
                                                        break;
                                                    case PROMPT_CHOICE_OPTION_3:
                                                        var_2 = TRUE;
                                                        break;
                                                    case PROMPT_CHOICE_OPTION_4:
                                                        EndTelevisionProgram();
                                                        CloseTalkWindow();
                                                        return;
                                                    script_dead_jump:
                                                }
                                            }
                                            while (var_2 == FALSE);
                                        }
                                    }
                                    SetTelevisionProgram(TELEVISION_PROGRAM_MINE_RESEARCH_GROUP);
                                    JumpToScript(EventScript_1127_TV_MineResearchGroup);
                                    break;
                                case DAY_OF_WEEK_MONDAY:
                                    if (GetPlayerHeldItemKind() == HELD_ITEM_KIND_ARTICLE)
                                    {
                                        if (GetPlayerHeldArticleId() == ITEM_ARTICLE_TV_CHANGER)
                                        {
                                            do
                                            {
                                                SetTextVariableToNumber(TEXT_VARIABLE_1, VarGet(VAR_TV_FAIRY_AND_ME_HIS_STORY_EPISODE_INDEX));
                                                if (VarGet(VAR_TV_FAIRY_AND_ME_HIS_STORY_EPISODE_INDEX) == 37)
                                                {
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
                                                    var_0 = ShowTalkPromptWith4Choices(gText_TV_EntertainmentChannel_FairyAndMeFinalEpisodeTitle, gText_TV_EntertainmentChannel_Plus1, gText_TV_EntertainmentChannel_Minus1, gText_TV_EntertainmentChannel_WatchTV, gText_TV_EntertainmentChannel_TurnOffTV);
#elif defined(REGION_US)
                                                    var_0 = ShowTalkPromptWith4Choices(gText_TV_EntertainmentChannel_FairyAndMeFinalEpisodeTitle, gText_TV_EntertainmentChannel_JapaneseIncrementEpisode, gText_TV_EntertainmentChannel_JapaneseDecrementEpisode, gText_TV_EntertainmentChannel_JapaneseWatchTelevision, gText_TV_EntertainmentChannel_JapaneseTurnOffTelevision);
#endif
                                                }
                                                else
                                                {
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
                                                    var_0 = ShowTalkPromptWith4Choices(gText_TV_EntertainmentChannel_FairyAndMeEpisodeTitle, gText_TV_EntertainmentChannel_Plus1, gText_TV_EntertainmentChannel_Minus1, gText_TV_EntertainmentChannel_WatchTV, gText_TV_EntertainmentChannel_TurnOffTV);
#elif defined(REGION_US)
                                                    var_0 = ShowTalkPromptWith4Choices(gText_TV_EntertainmentChannel_FairyAndMeEpisodeTitle, gText_TV_EntertainmentChannel_JapaneseIncrementEpisode, gText_TV_EntertainmentChannel_JapaneseDecrementEpisode, gText_TV_EntertainmentChannel_JapaneseWatchTelevision, gText_TV_EntertainmentChannel_JapaneseTurnOffTelevision);
#endif
                                                }
                                                switch (var_0)
                                                {
                                                    case PROMPT_CHOICE_OPTION_1:
                                                        if (VarGet(VAR_TV_FAIRY_AND_ME_HIS_STORY_EPISODE_INDEX) == 37)
                                                        {
                                                            VarSet(VAR_TV_FAIRY_AND_ME_HIS_STORY_EPISODE_INDEX, 0);
                                                        }
                                                        else
                                                        {
                                                            VarSet(VAR_TV_FAIRY_AND_ME_HIS_STORY_EPISODE_INDEX, VarGet(VAR_TV_FAIRY_AND_ME_HIS_STORY_EPISODE_INDEX) + 1);
                                                        }
                                                        var_2 = FALSE;
                                                        break;
                                                    case PROMPT_CHOICE_OPTION_2:
                                                        if (VarGet(VAR_TV_FAIRY_AND_ME_HIS_STORY_EPISODE_INDEX) == 0)
                                                        {
                                                            VarSet(VAR_TV_FAIRY_AND_ME_HIS_STORY_EPISODE_INDEX, 37);
                                                        }
                                                        else
                                                        {
                                                            VarSet(VAR_TV_FAIRY_AND_ME_HIS_STORY_EPISODE_INDEX, VarGet(VAR_TV_FAIRY_AND_ME_HIS_STORY_EPISODE_INDEX) - 1);
                                                        }
                                                        var_2 = FALSE;
                                                        break;
                                                    case PROMPT_CHOICE_OPTION_3:
                                                        var_2 = TRUE;
                                                        break;
                                                    case PROMPT_CHOICE_OPTION_4:
                                                        EndTelevisionProgram();
                                                        CloseTalkWindow();
                                                        return;
                                                    script_dead_jump:
                                                }
                                            }
                                            while (var_2 == FALSE);
                                        }
                                    }
                                    SetTelevisionProgram(TELEVISION_PROGRAM_HARVEST_THEATER);
                                    JumpToScript(EventScript_1107_TV_FairyAndMeHisStory);
                                    break;
                                case DAY_OF_WEEK_TUESDAY:
                                    if (GetPlayerHeldItemKind() == HELD_ITEM_KIND_ARTICLE)
                                    {
                                        if (GetPlayerHeldArticleId() == ITEM_ARTICLE_TV_CHANGER)
                                        {
                                            do
                                            {
                                                SetTextVariableToNumber(TEXT_VARIABLE_1, VarGet(VAR_TV_FAIRY_AND_ME_HER_STORY_EPISODE_INDEX));
                                                if (VarGet(VAR_TV_FAIRY_AND_ME_HER_STORY_EPISODE_INDEX) == 37)
                                                {
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
                                                    var_0 = ShowTalkPromptWith4Choices(gText_TV_EntertainmentChannel_FairyAndMeFinalEpisodeTitle, gText_TV_EntertainmentChannel_Plus1, gText_TV_EntertainmentChannel_Minus1, gText_TV_EntertainmentChannel_WatchTV, gText_TV_EntertainmentChannel_TurnOffTV);
#elif defined(REGION_US)
                                                    var_0 = ShowTalkPromptWith4Choices(gText_TV_EntertainmentChannel_FairyAndMeFinalEpisodeTitle, gText_TV_EntertainmentChannel_JapaneseIncrementEpisode, gText_TV_EntertainmentChannel_JapaneseDecrementEpisode, gText_TV_EntertainmentChannel_JapaneseWatchTelevision, gText_TV_EntertainmentChannel_JapaneseTurnOffTelevision);
#endif
                                                }
                                                else
                                                {
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
                                                    var_0 = ShowTalkPromptWith4Choices(gText_TV_EntertainmentChannel_FairyAndMeEpisodeTitle, gText_TV_EntertainmentChannel_Plus1, gText_TV_EntertainmentChannel_Minus1, gText_TV_EntertainmentChannel_WatchTV, gText_TV_EntertainmentChannel_TurnOffTV);
#elif defined(REGION_US)
                                                    var_0 = ShowTalkPromptWith4Choices(gText_TV_EntertainmentChannel_FairyAndMeEpisodeTitle, gText_TV_EntertainmentChannel_JapaneseIncrementEpisode, gText_TV_EntertainmentChannel_JapaneseDecrementEpisode, gText_TV_EntertainmentChannel_JapaneseWatchTelevision, gText_TV_EntertainmentChannel_JapaneseTurnOffTelevision);
#endif
                                                }
                                                switch (var_0)
                                                {
                                                    case PROMPT_CHOICE_OPTION_1:
                                                        if (VarGet(VAR_TV_FAIRY_AND_ME_HER_STORY_EPISODE_INDEX) == 37)
                                                        {
                                                            VarSet(VAR_TV_FAIRY_AND_ME_HER_STORY_EPISODE_INDEX, 0);
                                                        }
                                                        else
                                                        {
                                                            VarSet(VAR_TV_FAIRY_AND_ME_HER_STORY_EPISODE_INDEX, VarGet(VAR_TV_FAIRY_AND_ME_HER_STORY_EPISODE_INDEX) + 1);
                                                        }
                                                        var_2 = FALSE;
                                                        break;
                                                    case PROMPT_CHOICE_OPTION_2:
                                                        if (VarGet(VAR_TV_FAIRY_AND_ME_HER_STORY_EPISODE_INDEX) == 0)
                                                        {
                                                            VarSet(VAR_TV_FAIRY_AND_ME_HER_STORY_EPISODE_INDEX, 37);
                                                        }
                                                        else
                                                        {
                                                            VarSet(VAR_TV_FAIRY_AND_ME_HER_STORY_EPISODE_INDEX, VarGet(VAR_TV_FAIRY_AND_ME_HER_STORY_EPISODE_INDEX) - 1);
                                                        }
                                                        var_2 = FALSE;
                                                        break;
                                                    case PROMPT_CHOICE_OPTION_3:
                                                        var_2 = TRUE;
                                                        break;
                                                    case PROMPT_CHOICE_OPTION_4:
                                                        EndTelevisionProgram();
                                                        CloseTalkWindow();
                                                        return;
                                                    script_dead_jump:
                                                }
                                            }
                                            while (var_2 == FALSE);
                                        }
                                    }
                                    SetTelevisionProgram(TELEVISION_PROGRAM_HARVEST_THEATER);
                                    JumpToScript(EventScript_1108_TV_FairyAndMeHerStory);
                                    break;
                                case DAY_OF_WEEK_WEDNESDAY:
                                    if (GetPlayerHeldItemKind() == HELD_ITEM_KIND_ARTICLE)
                                    {
                                        if (GetPlayerHeldArticleId() == ITEM_ARTICLE_TV_CHANGER)
                                        {
                                            do
                                            {
                                                switch (VarGet(VAR_TV_MINERAL_TOWN_FRIENDS_PROFILE_INDEX))
                                                {
                                                    case 0:
                                                        SetTextVariableToString(TEXT_VARIABLE_1, gText_TV_EntertainmentChannel_Rick);
                                                        break;
                                                    case 1:
                                                        SetTextVariableToString(TEXT_VARIABLE_1, gText_TV_EntertainmentChannel_Popuri);
                                                        break;
                                                    case 2:
                                                        SetTextVariableToString(TEXT_VARIABLE_1, gText_TV_EntertainmentChannel_Lillia);
                                                        break;
                                                    case 3:
                                                        SetTextVariableToString(TEXT_VARIABLE_1, gText_TV_EntertainmentChannel_Cliff);
                                                        break;
                                                    case 4:
                                                        SetTextVariableToString(TEXT_VARIABLE_1, gText_TV_EntertainmentChannel_Zack);
                                                        break;
                                                    case 5:
                                                        SetTextVariableToString(TEXT_VARIABLE_1, gText_TV_EntertainmentChannel_Doctor);
                                                        break;
                                                    case 6:
                                                        SetTextVariableToString(TEXT_VARIABLE_1, gText_TV_EntertainmentChannel_Staid);
                                                        break;
                                                    case 7:
                                                        SetTextVariableToString(TEXT_VARIABLE_1, gText_TV_EntertainmentChannel_Nappy);
                                                        break;
                                                    case 8:
                                                        SetTextVariableToString(TEXT_VARIABLE_1, gText_TV_EntertainmentChannel_Bold);
                                                        break;
                                                    case 9:
                                                        SetTextVariableToString(TEXT_VARIABLE_1, gText_TV_EntertainmentChannel_Chef);
                                                        break;
                                                    case 10:
                                                        SetTextVariableToString(TEXT_VARIABLE_1, gText_TV_EntertainmentChannel_Aqua);
                                                        break;
                                                    case 11:
                                                        SetTextVariableToString(TEXT_VARIABLE_1, gText_TV_EntertainmentChannel_Hoggy);
                                                        break;
                                                    case 12:
                                                        SetTextVariableToString(TEXT_VARIABLE_1, gText_TV_EntertainmentChannel_Timid);
                                                        break;
                                                    case 13:
                                                        SetTextVariableToString(TEXT_VARIABLE_1, gText_TV_EntertainmentChannel_HarvestGoddessCardCategory);
                                                        break;
                                                    case 14:
                                                        SetTextVariableToString(TEXT_VARIABLE_1, gText_TV_EntertainmentChannel_Gourmet);
                                                        break;
                                                    case 15:
                                                        SetTextVariableToString(TEXT_VARIABLE_1, gText_TV_EntertainmentChannel_Ellen);
                                                        break;
                                                    case 16:
                                                        SetTextVariableToString(TEXT_VARIABLE_1, gText_TV_EntertainmentChannel_Elli);
                                                        break;
                                                    case 17:
                                                        SetTextVariableToString(TEXT_VARIABLE_1, gText_TV_EntertainmentChannel_Stu);
                                                        break;
                                                    case 18:
                                                        SetTextVariableToString(TEXT_VARIABLE_1, gText_TV_EntertainmentChannel_Jeff);
                                                        break;
                                                    case 19:
                                                        SetTextVariableToString(TEXT_VARIABLE_1, gText_TV_EntertainmentChannel_Karen);
                                                        break;
                                                    case 20:
                                                        SetTextVariableToString(TEXT_VARIABLE_1, gText_TV_EntertainmentChannel_Sasha);
                                                        break;
                                                    case 21:
                                                        SetTextVariableToString(TEXT_VARIABLE_1, gText_TV_EntertainmentChannel_Doug);
                                                        break;
                                                    case 22:
                                                        SetTextVariableToString(TEXT_VARIABLE_1, gText_TV_EntertainmentChannel_Ann);
                                                        break;
                                                    case 23:
                                                        SetTextVariableToString(TEXT_VARIABLE_1, gText_TV_EntertainmentChannel_Kappa);
                                                        break;
                                                    case 24:
                                                        SetTextVariableToString(TEXT_VARIABLE_1, gText_TV_EntertainmentChannel_Basil);
                                                        break;
                                                    case 25:
                                                        SetTextVariableToString(TEXT_VARIABLE_1, gText_TV_EntertainmentChannel_Mary);
                                                        break;
                                                    case 26:
                                                        SetTextVariableToString(TEXT_VARIABLE_1, gText_TV_EntertainmentChannel_Anna);
                                                        break;
                                                    case 27:
                                                        SetTextVariableToString(TEXT_VARIABLE_1, gText_TV_EntertainmentChannel_Won);
                                                        break;
                                                    case 28:
                                                        SetTextVariableToString(TEXT_VARIABLE_1, gText_TV_EntertainmentChannel_Thomas);
                                                        break;
                                                    case 29:
                                                        SetTextVariableToString(TEXT_VARIABLE_1, gText_TV_EntertainmentChannel_Harris);
                                                        break;
                                                    case 30:
                                                        SetTextVariableToString(TEXT_VARIABLE_1, gText_TV_EntertainmentChannel_Duke);
                                                        break;
                                                    case 31:
                                                        SetTextVariableToString(TEXT_VARIABLE_1, gText_TV_EntertainmentChannel_Manna);
                                                        break;
                                                    case 32:
                                                        SetTextVariableToString(TEXT_VARIABLE_1, gText_TV_EntertainmentChannel_CarterCardCategory);
                                                        break;
                                                    case 33:
                                                        SetTextVariableToString(TEXT_VARIABLE_1, gText_TV_EntertainmentChannel_Kai);
                                                        break;
                                                    case 34:
                                                        SetTextVariableToString(TEXT_VARIABLE_1, gText_TV_EntertainmentChannel_Gray);
                                                        break;
                                                    case 35:
                                                        SetTextVariableToString(TEXT_VARIABLE_1, gText_TV_EntertainmentChannel_Saibara);
                                                        break;
                                                    case 36:
                                                        SetTextVariableToString(TEXT_VARIABLE_1, gText_TV_EntertainmentChannel_Gotz);
                                                        break;
                                                    case 37:
                                                        SetTextVariableToString(TEXT_VARIABLE_1, gText_TV_EntertainmentChannel_May);
                                                        break;
                                                    case 38:
                                                        SetTextVariableToString(TEXT_VARIABLE_1, gText_TV_EntertainmentChannel_Barley);
                                                        break;
                                                    case 39:
                                                        SetTextVariableToString(TEXT_VARIABLE_1, gText_TV_EntertainmentChannel_Other);
                                                        break;
                                                }
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
                                                var_0 = ShowTalkPromptWith4Choices(gText_TV_EntertainmentChannel_MineralTownFriendsProfileSelector, gText_TV_EntertainmentChannel_Plus1, gText_TV_EntertainmentChannel_Minus1, gText_TV_EntertainmentChannel_WatchTV, gText_TV_EntertainmentChannel_TurnOffTV);
#elif defined(REGION_US)
                                                var_0 = ShowTalkPromptWith4Choices(gText_TV_EntertainmentChannel_MineralTownFriendsProfileSelector, gText_TV_EntertainmentChannel_JapaneseIncrementEpisode, gText_TV_EntertainmentChannel_JapaneseDecrementEpisode, gText_TV_EntertainmentChannel_JapaneseWatchTelevision, gText_TV_EntertainmentChannel_JapaneseTurnOffTelevision);
#endif
                                                switch (var_0)
                                                {
                                                    case PROMPT_CHOICE_OPTION_1:
                                                        if (VarGet(VAR_TV_MINERAL_TOWN_FRIENDS_PROFILE_INDEX) == 39)
                                                        {
                                                            VarSet(VAR_TV_MINERAL_TOWN_FRIENDS_PROFILE_INDEX, 0);
                                                        }
                                                        else
                                                        {
                                                            VarSet(VAR_TV_MINERAL_TOWN_FRIENDS_PROFILE_INDEX, VarGet(VAR_TV_MINERAL_TOWN_FRIENDS_PROFILE_INDEX) + 1);
                                                        }
                                                        var_2 = FALSE;
                                                        break;
                                                    case PROMPT_CHOICE_OPTION_2:
                                                        if (VarGet(VAR_TV_MINERAL_TOWN_FRIENDS_PROFILE_INDEX) == 0)
                                                        {
                                                            VarSet(VAR_TV_MINERAL_TOWN_FRIENDS_PROFILE_INDEX, 39);
                                                        }
                                                        else
                                                        {
                                                            VarSet(VAR_TV_MINERAL_TOWN_FRIENDS_PROFILE_INDEX, VarGet(VAR_TV_MINERAL_TOWN_FRIENDS_PROFILE_INDEX) - 1);
                                                        }
                                                        var_2 = FALSE;
                                                        break;
                                                    case PROMPT_CHOICE_OPTION_3:
                                                        var_2 = TRUE;
                                                        break;
                                                    case PROMPT_CHOICE_OPTION_4:
                                                        EndTelevisionProgram();
                                                        CloseTalkWindow();
                                                        return;
                                                    script_dead_jump:
                                                }
                                            }
                                            while (var_2 == FALSE);
                                        }
                                    }
                                    SetTelevisionProgram(TELEVISION_PROGRAM_MINERAL_TOWN_FRIENDS);
                                    JumpToScript(EventScript_1119_TV_MineralTownFriends_CharacterProfiles);
                                    break;
                                case DAY_OF_WEEK_THURSDAY:
                                    if (GetPlayerHeldItemKind() == HELD_ITEM_KIND_ARTICLE)
                                    {
                                        if (GetPlayerHeldArticleId() == ITEM_ARTICLE_TV_CHANGER)
                                        {
                                            do
                                            {
                                                SetTextVariableToNumber(TEXT_VARIABLE_1, VarGet(VAR_TV_CARD_COLLECTOR_CHISATO_EPISODE_INDEX) + 1);
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
                                                var_0 = ShowTalkPromptWith4Choices(gText_TV_EntertainmentChannel_CardCollectorChisatoEpisodeSelector, gText_TV_EntertainmentChannel_Plus1, gText_TV_EntertainmentChannel_Minus1, gText_TV_EntertainmentChannel_WatchTV, gText_TV_EntertainmentChannel_TurnOffTV);
#elif defined(REGION_US)
                                                var_0 = ShowTalkPromptWith4Choices(gText_TV_EntertainmentChannel_CardCollectorChisatoEpisodeSelector, gText_TV_EntertainmentChannel_JapaneseIncrementEpisode, gText_TV_EntertainmentChannel_JapaneseDecrementEpisode, gText_TV_EntertainmentChannel_JapaneseWatchTelevision, gText_TV_EntertainmentChannel_JapaneseTurnOffTelevision);
#endif
                                                switch (var_0)
                                                {
                                                    case PROMPT_CHOICE_OPTION_1:
                                                        if (VarGet(VAR_TV_CARD_COLLECTOR_CHISATO_EPISODE_INDEX) == 11)
                                                        {
                                                            VarSet(VAR_TV_CARD_COLLECTOR_CHISATO_EPISODE_INDEX, 0);
                                                        }
                                                        else
                                                        {
                                                            VarSet(VAR_TV_CARD_COLLECTOR_CHISATO_EPISODE_INDEX, VarGet(VAR_TV_CARD_COLLECTOR_CHISATO_EPISODE_INDEX) + 1);
                                                        }
                                                        var_2 = FALSE;
                                                        break;
                                                    case PROMPT_CHOICE_OPTION_2:
                                                        if (VarGet(VAR_TV_CARD_COLLECTOR_CHISATO_EPISODE_INDEX) == 0)
                                                        {
                                                            VarSet(VAR_TV_CARD_COLLECTOR_CHISATO_EPISODE_INDEX, 11);
                                                        }
                                                        else
                                                        {
                                                            VarSet(VAR_TV_CARD_COLLECTOR_CHISATO_EPISODE_INDEX, VarGet(VAR_TV_CARD_COLLECTOR_CHISATO_EPISODE_INDEX) - 1);
                                                        }
                                                        var_2 = FALSE;
                                                        break;
                                                    case PROMPT_CHOICE_OPTION_3:
                                                        var_2 = TRUE;
                                                        break;
                                                    case PROMPT_CHOICE_OPTION_4:
                                                        EndTelevisionProgram();
                                                        CloseTalkWindow();
                                                        return;
                                                    script_dead_jump:
                                                }
                                            }
                                            while (var_2 == FALSE);
                                        }
                                    }
                                    SetTelevisionProgram(TELEVISION_PROGRAM_CARD_COLLECTOR_CHISATO);
                                    JumpToScript(EventScript_1104_TV_CardCollectorChisato);
                                    break;
                                case DAY_OF_WEEK_FRIDAY:
                                    if (GetPlayerHeldItemKind() == HELD_ITEM_KIND_ARTICLE)
                                    {
                                        if (GetPlayerHeldArticleId() == ITEM_ARTICLE_TV_CHANGER)
                                        {
                                            do
                                            {
                                                SetTextVariableToNumber(TEXT_VARIABLE_1, VarGet(VAR_TV_MECHABOT_ULTROR_ZERO_EPISODE_INDEX) + 1);
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
                                                var_0 = ShowTalkPromptWith4Choices(gText_TV_EntertainmentChannel_MechabotUltrorEpisodeSelector, gText_TV_EntertainmentChannel_Plus1, gText_TV_EntertainmentChannel_Minus1, gText_TV_EntertainmentChannel_WatchTV, gText_TV_EntertainmentChannel_TurnOffTV);
#elif defined(REGION_US)
                                                var_0 = ShowTalkPromptWith4Choices(gText_TV_EntertainmentChannel_MechabotUltrorEpisodeSelector, gText_TV_EntertainmentChannel_JapaneseIncrementEpisode, gText_TV_EntertainmentChannel_JapaneseDecrementEpisode, gText_TV_EntertainmentChannel_JapaneseWatchTelevision, gText_TV_EntertainmentChannel_JapaneseTurnOffTelevision);
#endif
                                                switch (var_0)
                                                {
                                                    case PROMPT_CHOICE_OPTION_1:
                                                        if (VarGet(VAR_TV_MECHABOT_ULTROR_ZERO_EPISODE_INDEX) == 19)
                                                        {
                                                            VarSet(VAR_TV_MECHABOT_ULTROR_ZERO_EPISODE_INDEX, 0);
                                                        }
                                                        else
                                                        {
                                                            VarSet(VAR_TV_MECHABOT_ULTROR_ZERO_EPISODE_INDEX, VarGet(VAR_TV_MECHABOT_ULTROR_ZERO_EPISODE_INDEX) + 1);
                                                        }
                                                        var_2 = FALSE;
                                                        break;
                                                    case PROMPT_CHOICE_OPTION_2:
                                                        if (VarGet(VAR_TV_MECHABOT_ULTROR_ZERO_EPISODE_INDEX) == 0)
                                                        {
                                                            VarSet(VAR_TV_MECHABOT_ULTROR_ZERO_EPISODE_INDEX, 19);
                                                        }
                                                        else
                                                        {
                                                            VarSet(VAR_TV_MECHABOT_ULTROR_ZERO_EPISODE_INDEX, VarGet(VAR_TV_MECHABOT_ULTROR_ZERO_EPISODE_INDEX) - 1);
                                                        }
                                                        var_2 = FALSE;
                                                        break;
                                                    case PROMPT_CHOICE_OPTION_3:
                                                        var_2 = TRUE;
                                                        break;
                                                    case PROMPT_CHOICE_OPTION_4:
                                                        EndTelevisionProgram();
                                                        CloseTalkWindow();
                                                        return;
                                                    script_dead_jump:
                                                }
                                            }
                                            while (var_2 == FALSE);
                                        }
                                    }
                                    SetTelevisionProgram(TELEVISION_PROGRAM_MECHABOT_ZERO);
                                    JumpToScript(EventScript_1118_TV_MechabotGenesis);
                                    break;
                                case DAY_OF_WEEK_SATURDAY:
                                    SetTelevisionProgram(TELEVISION_PROGRAM_HARVEST_GODDESS_GAME);
                                    JumpToScript(EventScript_1111_TV_HarvestGoddessRockPaperScissors);
                                    break;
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
