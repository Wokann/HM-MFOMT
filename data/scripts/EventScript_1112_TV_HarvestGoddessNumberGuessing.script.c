#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1112_TV_HarvestGoddessNumberGuessing.h"

void EventScript_1112_TV_HarvestGoddessNumberGuessing(void)
{
    int var_0, var_1, var_2, var_3, var_4, var_5, var_6, var_7;
    var_6 = FALSE;
    var_2 = HARVEST_GODDESS_GAME_ROUND_WIN;
    var_3 = 0;
    OpenTalkWindow();
    SetTalkNameplateCharacter(ENTITY_HARVEST_GODDESS);
    if (VarGet(VAR_TV_HARVEST_GODDESS_NUMBER_GAME_PROGRESS) >= 5)
    {
        SetTalkPortrait(TALK_PORTRAIT_HARVEST_GODDESS_NORMAL);
        var_7 = ShowTelevisionMessage(gText_TV_HarvestGoddessNumberGuessing_DailySessionEnded);
        EndTelevisionProgram();
        CloseTalkWindow();
        switch (var_7)
        {
            case TELEVISION_INPUT_UP_WEATHER:
            case TELEVISION_INPUT_DOWN_FARM_PROGRAM:
            case TELEVISION_INPUT_RIGHT_NEWS:
            case TELEVISION_INPUT_LEFT_VARIETY:
                VarSet(VAR_SHARED_CALLED_SCRIPT_ARGUMENT, var_7);
                JumpToScript(EventScript_0365_TV_MainMenuAndProgramDispatcher);
                break;
            case TELEVISION_INPUT_TURN_OFF:
                break;
            script_dead_jump:
        }
    }
    else
    {
        SetTalkPortrait(TALK_PORTRAIT_HARVEST_GODDESS_HAPPY);
        var_7 = ShowTelevisionMessage(gText_TV_HarvestGoddessNumberGuessing_Instructions);
        CloseTalkWindow();
        switch (var_7)
        {
            case TELEVISION_INPUT_UP_WEATHER:
            case TELEVISION_INPUT_DOWN_FARM_PROGRAM:
            case TELEVISION_INPUT_RIGHT_NEWS:
            case TELEVISION_INPUT_LEFT_VARIETY:
                VarSet(VAR_SHARED_CALLED_SCRIPT_ARGUMENT, var_7);
                JumpToScript(EventScript_0365_TV_MainMenuAndProgramDispatcher);
                break;
            case TELEVISION_INPUT_TURN_OFF:
                break;
            script_dead_jump:
        }
        do
        {
            if (var_6 == FALSE)
            {
                OpenTalkWindow();
                var_4 = RandomIntInclusive(0, 9);
                SetTextVariableToNumber(TEXT_VARIABLE_2, var_4);
                ShowInstantTalkMessage(gText_TV_HarvestGoddessNumberGuessing_NumberDisplay);
                var_0 = ShowTalkPromptWith2Choices(gText_TV_HarvestGoddessNumberGuessing_InitialOrSharedComparisonPrompt, gText_TV_HarvestGoddessNumberGuessing_ChoiceHigher, gText_TV_HarvestGoddessNumberGuessing_ChoiceLower);
                var_6 = TRUE;
            }
            else
            {
                OpenTalkWindow();
                SetTalkNameplateCharacter(ENTITY_HARVEST_GODDESS);
                SetTalkPortrait(TALK_PORTRAIT_HARVEST_GODDESS_HAPPY);
                var_4 = var_1;
                SetTextVariableToNumber(TEXT_VARIABLE_2, var_4);
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
                var_0 = ShowTalkPromptWith2Choices(gText_TV_HarvestGoddessNumberGuessing_SubsequentComparisonPrompt, gText_TV_HarvestGoddessNumberGuessing_ChoiceHigher, gText_TV_HarvestGoddessNumberGuessing_ChoiceLower);
#elif defined(REGION_US)
                var_0 = ShowTalkPromptWith2Choices(gText_TV_HarvestGoddessNumberGuessing_InitialOrSharedComparisonPrompt, gText_TV_HarvestGoddessNumberGuessing_ChoiceHigher, gText_TV_HarvestGoddessNumberGuessing_ChoiceLower);
#endif
            }
            switch (var_0)
            {
                case PROMPT_CHOICE_OPTION_1:
                    var_5 = TRUE;
                    break;
                case PROMPT_CHOICE_OPTION_2:
                    var_5 = FALSE;
                    break;
            }
            OpenTalkWindow();
            var_1 = RandomIntInclusive(0, 9);
            SetTextVariableToNumber(TEXT_VARIABLE_1, var_1);
            SetTextVariableToNumber(TEXT_VARIABLE_2, var_4);
            ShowInstantTalkMessage(gText_TV_HarvestGoddessNumberGuessing_NextNumberDisplay);
            if (var_5 == TRUE)
            {
                OpenTalkWindow();
                SetTalkNameplateCharacter(ENTITY_HARVEST_GODDESS);
                SetTalkPortrait(TALK_PORTRAIT_HARVEST_GODDESS_HAPPY);
                ShowTalkMessage(gText_TV_HarvestGoddessNumberGuessing_CorrectHigherResult);
                switch (var_1)
                {
                    case 0:
                        switch (var_4)
                        {
                            case 0:
                                var_2 = HARVEST_GODDESS_GAME_ROUND_DRAW;
                                break;
                            case 1:
                            case 2:
                            case 3:
                            case 4:
                            case 5:
                            case 6:
                            case 7:
                            case 8:
                            case 9:
                                var_2 = HARVEST_GODDESS_GAME_ROUND_LOSS;
                                break;
                        }
                        break;
                    case 1:
                        switch (var_4)
                        {
                            case 0:
                                var_2 = HARVEST_GODDESS_GAME_ROUND_WIN;
                                break;
                            case 1:
                                var_2 = HARVEST_GODDESS_GAME_ROUND_DRAW;
                                break;
                            case 2:
                            case 3:
                            case 4:
                            case 5:
                            case 6:
                            case 7:
                            case 8:
                            case 9:
                                var_2 = HARVEST_GODDESS_GAME_ROUND_LOSS;
                                break;
                        }
                        break;
                    case 2:
                        switch (var_4)
                        {
                            case 0:
                            case 1:
                                var_2 = HARVEST_GODDESS_GAME_ROUND_WIN;
                                break;
                            case 2:
                                var_2 = HARVEST_GODDESS_GAME_ROUND_DRAW;
                                break;
                            case 3:
                            case 4:
                            case 5:
                            case 6:
                            case 7:
                            case 8:
                            case 9:
                                var_2 = HARVEST_GODDESS_GAME_ROUND_LOSS;
                                break;
                        }
                        break;
                    case 3:
                        switch (var_4)
                        {
                            case 0:
                            case 1:
                            case 2:
                                var_2 = HARVEST_GODDESS_GAME_ROUND_WIN;
                                break;
                            case 3:
                                var_2 = HARVEST_GODDESS_GAME_ROUND_DRAW;
                                break;
                            case 4:
                            case 5:
                            case 6:
                            case 7:
                            case 8:
                            case 9:
                                var_2 = HARVEST_GODDESS_GAME_ROUND_LOSS;
                                break;
                        }
                        break;
                    case 4:
                        switch (var_4)
                        {
                            case 0:
                            case 1:
                            case 2:
                            case 3:
                                var_2 = HARVEST_GODDESS_GAME_ROUND_WIN;
                                break;
                            case 4:
                                var_2 = HARVEST_GODDESS_GAME_ROUND_DRAW;
                                break;
                            case 5:
                            case 6:
                            case 7:
                            case 8:
                            case 9:
                                var_2 = HARVEST_GODDESS_GAME_ROUND_LOSS;
                                break;
                        }
                        break;
                    case 5:
                        switch (var_4)
                        {
                            case 0:
                            case 1:
                            case 2:
                            case 3:
                            case 4:
                                var_2 = HARVEST_GODDESS_GAME_ROUND_WIN;
                                break;
                            case 5:
                                var_2 = HARVEST_GODDESS_GAME_ROUND_DRAW;
                                break;
                            case 6:
                            case 7:
                            case 8:
                            case 9:
                                var_2 = HARVEST_GODDESS_GAME_ROUND_LOSS;
                                break;
                        }
                        break;
                    case 6:
                        switch (var_4)
                        {
                            case 0:
                            case 1:
                            case 2:
                            case 3:
                            case 4:
                            case 5:
                                var_2 = HARVEST_GODDESS_GAME_ROUND_WIN;
                                break;
                            case 6:
                                var_2 = HARVEST_GODDESS_GAME_ROUND_DRAW;
                                break;
                            case 7:
                            case 8:
                            case 9:
                                var_2 = HARVEST_GODDESS_GAME_ROUND_LOSS;
                                break;
                        }
                        break;
                    case 7:
                        switch (var_4)
                        {
                            case 0:
                            case 1:
                            case 2:
                            case 3:
                            case 4:
                            case 5:
                            case 6:
                                var_2 = HARVEST_GODDESS_GAME_ROUND_WIN;
                                break;
                            case 7:
                                var_2 = HARVEST_GODDESS_GAME_ROUND_DRAW;
                                break;
                            case 8:
                            case 9:
                                var_2 = HARVEST_GODDESS_GAME_ROUND_LOSS;
                                break;
                        }
                        break;
                    case 8:
                        switch (var_4)
                        {
                            case 0:
                            case 1:
                            case 2:
                            case 3:
                            case 4:
                            case 5:
                            case 6:
                            case 7:
                                var_2 = HARVEST_GODDESS_GAME_ROUND_WIN;
                                break;
                            case 8:
                                var_2 = HARVEST_GODDESS_GAME_ROUND_DRAW;
                                break;
                            case 9:
                                var_2 = HARVEST_GODDESS_GAME_ROUND_LOSS;
                                break;
                        }
                        break;
                    case 9:
                        switch (var_4)
                        {
                            case 0:
                            case 1:
                            case 2:
                            case 3:
                            case 4:
                            case 5:
                            case 6:
                            case 7:
                            case 8:
                                var_2 = HARVEST_GODDESS_GAME_ROUND_WIN;
                                break;
                            case 9:
                                var_2 = HARVEST_GODDESS_GAME_ROUND_DRAW;
                                break;
                        }
                        break;
                }
            }
            else
            {
                OpenTalkWindow();
                SetTalkNameplateCharacter(ENTITY_HARVEST_GODDESS);
                SetTalkPortrait(TALK_PORTRAIT_HARVEST_GODDESS_HAPPY);
                ShowTalkMessage(gText_TV_HarvestGoddessNumberGuessing_CorrectLowerResult);
                switch (var_1)
                {
                    case 0:
                        switch (var_4)
                        {
                            case 0:
                                var_2 = HARVEST_GODDESS_GAME_ROUND_DRAW;
                                break;
                            case 1:
                            case 2:
                            case 3:
                            case 4:
                            case 5:
                            case 6:
                            case 7:
                            case 8:
                            case 9:
                                var_2 = HARVEST_GODDESS_GAME_ROUND_WIN;
                                break;
                        }
                        break;
                    case 1:
                        switch (var_4)
                        {
                            case 0:
                                var_2 = HARVEST_GODDESS_GAME_ROUND_LOSS;
                                break;
                            case 1:
                                var_2 = HARVEST_GODDESS_GAME_ROUND_DRAW;
                                break;
                            case 2:
                            case 3:
                            case 4:
                            case 5:
                            case 6:
                            case 7:
                            case 8:
                            case 9:
                                var_2 = HARVEST_GODDESS_GAME_ROUND_WIN;
                                break;
                        }
                        break;
                    case 2:
                        switch (var_4)
                        {
                            case 0:
                            case 1:
                                var_2 = HARVEST_GODDESS_GAME_ROUND_LOSS;
                                break;
                            case 2:
                                var_2 = HARVEST_GODDESS_GAME_ROUND_DRAW;
                                break;
                            case 3:
                            case 4:
                            case 5:
                            case 6:
                            case 7:
                            case 8:
                            case 9:
                                var_2 = HARVEST_GODDESS_GAME_ROUND_WIN;
                                break;
                        }
                        break;
                    case 3:
                        switch (var_4)
                        {
                            case 0:
                            case 1:
                            case 2:
                                var_2 = HARVEST_GODDESS_GAME_ROUND_LOSS;
                                break;
                            case 3:
                                var_2 = HARVEST_GODDESS_GAME_ROUND_DRAW;
                                break;
                            case 4:
                            case 5:
                            case 6:
                            case 7:
                            case 8:
                            case 9:
                                var_2 = HARVEST_GODDESS_GAME_ROUND_WIN;
                                break;
                        }
                        break;
                    case 4:
                        switch (var_4)
                        {
                            case 0:
                            case 1:
                            case 2:
                            case 3:
                                var_2 = HARVEST_GODDESS_GAME_ROUND_LOSS;
                                break;
                            case 4:
                                var_2 = HARVEST_GODDESS_GAME_ROUND_DRAW;
                                break;
                            case 5:
                            case 6:
                            case 7:
                            case 8:
                            case 9:
                                var_2 = HARVEST_GODDESS_GAME_ROUND_WIN;
                                break;
                        }
                        break;
                    case 5:
                        switch (var_4)
                        {
                            case 0:
                            case 1:
                            case 2:
                            case 3:
                            case 4:
                                var_2 = HARVEST_GODDESS_GAME_ROUND_LOSS;
                                break;
                            case 5:
                                var_2 = HARVEST_GODDESS_GAME_ROUND_DRAW;
                                break;
                            case 6:
                            case 7:
                            case 8:
                            case 9:
                                var_2 = HARVEST_GODDESS_GAME_ROUND_WIN;
                                break;
                        }
                        break;
                    case 6:
                        switch (var_4)
                        {
                            case 0:
                            case 1:
                            case 2:
                            case 3:
                            case 4:
                            case 5:
                                var_2 = HARVEST_GODDESS_GAME_ROUND_LOSS;
                                break;
                            case 6:
                                var_2 = HARVEST_GODDESS_GAME_ROUND_DRAW;
                                break;
                            case 7:
                            case 8:
                            case 9:
                                var_2 = HARVEST_GODDESS_GAME_ROUND_WIN;
                                break;
                        }
                        break;
                    case 7:
                        switch (var_4)
                        {
                            case 0:
                            case 1:
                            case 2:
                            case 3:
                            case 4:
                            case 5:
                            case 6:
                                var_2 = HARVEST_GODDESS_GAME_ROUND_LOSS;
                                break;
                            case 7:
                                var_2 = HARVEST_GODDESS_GAME_ROUND_DRAW;
                                break;
                            case 8:
                            case 9:
                                var_2 = HARVEST_GODDESS_GAME_ROUND_WIN;
                                break;
                        }
                        break;
                    case 8:
                        switch (var_4)
                        {
                            case 0:
                            case 1:
                            case 2:
                            case 3:
                            case 4:
                            case 5:
                            case 6:
                            case 7:
                                var_2 = HARVEST_GODDESS_GAME_ROUND_LOSS;
                                break;
                            case 8:
                                var_2 = HARVEST_GODDESS_GAME_ROUND_DRAW;
                                break;
                            case 9:
                                var_2 = HARVEST_GODDESS_GAME_ROUND_WIN;
                                break;
                        }
                        break;
                    case 9:
                        switch (var_4)
                        {
                            case 0:
                            case 1:
                            case 2:
                            case 3:
                            case 4:
                            case 5:
                            case 6:
                            case 7:
                            case 8:
                                var_2 = HARVEST_GODDESS_GAME_ROUND_LOSS;
                                break;
                            case 9:
                                var_2 = HARVEST_GODDESS_GAME_ROUND_DRAW;
                                break;
                        }
                        break;
                }
            }
            switch (var_2)
            {
                case HARVEST_GODDESS_GAME_ROUND_WIN:
                    PlaySoundSequence(AUDIO_START, AUDIO_SFX_ATTENTION_CHIME);
                    SetTalkPortrait(TALK_PORTRAIT_HARVEST_GODDESS_HAPPY);
                    ShowTalkMessage(gText_TV_HarvestGoddessNumberGuessing_CorrectContinuePrompt);
                    if (var_3 != 100)
                    {
                        var_3 = var_3 + 1;
                    }
                    break;
                case HARVEST_GODDESS_GAME_ROUND_DRAW:
                    SetTalkPortrait(TALK_PORTRAIT_HARVEST_GODDESS_NORMAL);
                    ShowTalkMessage(gText_TV_HarvestGoddessNumberGuessing_EqualContinuePrompt);
                    break;
                case HARVEST_GODDESS_GAME_ROUND_LOSS:
                    PlaySoundSequence(AUDIO_START, AUDIO_SFX_ERROR);
                    SetTalkPortrait(TALK_PORTRAIT_HARVEST_GODDESS_ANGRY);
                    ShowTalkMessage(gText_TV_HarvestGoddessNumberGuessing_IncorrectGameOver);
                    break;
            }
        }
        while (var_2 == HARVEST_GODDESS_GAME_ROUND_WIN || var_2 == HARVEST_GODDESS_GAME_ROUND_DRAW);
        if (var_3 == 0)
        {
            ShowTalkMessage(gText_TV_HarvestGoddessNumberGuessing_SessionEnded);
        }
        else
        {
            if (var_3 == 1)
            {
                SetTalkPortrait(TALK_PORTRAIT_HARVEST_GODDESS_NORMAL);
                ShowTalkMessage(gText_TV_HarvestGoddessNumberGuessing_SingleWinSessionEnded);
            }
            else
            {
                if (var_3 == 100)
                {
                    SetTalkPortrait(TALK_PORTRAIT_HARVEST_GODDESS_HAPPY);
                    ShowTalkMessage(gText_TV_HarvestGoddessNumberGuessing_TenWinsAnnouncement);
                    VarSet(VAR_HARVEST_GODDESS_NUMBER_GUESSING_100_WIN_ACHIEVEMENT_RECORDED, TRUE);
                }
                else
                {
                    SetTalkPortrait(TALK_PORTRAIT_HARVEST_GODDESS_HAPPY);
                    SetTextVariableToNumber(TEXT_VARIABLE_1, var_3);
                    ShowTalkMessage(gText_TV_HarvestGoddessNumberGuessing_WinningStreakAnnouncement);
                }
                if (IsPlayerHoldingNothing() == TRUE)
                {
                    SetTalkPortrait(TALK_PORTRAIT_HARVEST_GODDESS_HAPPY);
                    ShowTalkMessage(gText_TV_HarvestGoddessNumberGuessing_RewardGranted);
                    CloseTalkWindow();
                    if (var_3 == 100)
                    {
                        PlaySoundSequence(AUDIO_START, AUDIO_SFX_CEREMONIAL_CHIME);
                        SetPlayerHeldArticle(ITEM_ARTICLE_NEXT_NUMBER);
                        WaitFrames(330);
                    }
                    else
                    {
                        if (var_3 >= 90)
                        {
                            PlaySoundSequence(AUDIO_START, AUDIO_SFX_SUCCESS);
                            SetPlayerHeldArticle(ITEM_ARTICLE_LITHOGRAPH);
                            WaitFrames(240);
                        }
                        else
                        {
                            if (var_3 >= 80)
                            {
                                PlaySoundSequence(AUDIO_START, AUDIO_SFX_SUCCESS);
                                SetPlayerHeldArticle(ITEM_ARTICLE_MESSAGE_IN_A_BOTTLE);
                                WaitFrames(240);
                            }
                            else
                            {
                                if (var_3 >= 70)
                                {
                                    PlaySoundSequence(AUDIO_START, AUDIO_SFX_ITEM_OBTAINED);
                                    SetPlayerHeldArticle(ITEM_ARTICLE_PIRATE_TREASURE);
                                    WaitFrames(120);
                                }
                                else
                                {
                                    if (var_3 >= 60)
                                    {
                                        PlaySoundSequence(AUDIO_START, AUDIO_SFX_ITEM_OBTAINED);
                                        SetPlayerHeldArticle(ITEM_ARTICLE_FOSSIL_OF_FISH);
                                        WaitFrames(120);
                                    }
                                    else
                                    {
                                        if (var_3 >= 50)
                                        {
                                            PlaySoundSequence(AUDIO_START, AUDIO_SFX_ITEM_OBTAINED);
                                            SetPlayerHeldArticle(ITEM_ARTICLE_GOLDEN_LUMBER);
                                            WaitFrames(120);
                                        }
                                        else
                                        {
                                            if (var_3 >= 40)
                                            {
                                                PlaySoundSequence(AUDIO_START, AUDIO_SFX_ITEM_OBTAINED);
                                                SetPlayerHeldArticle(ITEM_ARTICLE_DRESS);
                                                WaitFrames(120);
                                            }
                                            else
                                            {
                                                if (var_3 >= 30)
                                                {
                                                    PlaySoundSequence(AUDIO_START, AUDIO_SFX_ITEM_OBTAINED);
                                                    SetPlayerHeldArticle(ITEM_ARTICLE_PERFUME);
                                                    WaitFrames(120);
                                                }
                                                else
                                                {
                                                    if (var_3 >= 25)
                                                    {
                                                        PlaySoundSequence(AUDIO_START, AUDIO_SFX_ITEM_OBTAINED);
                                                        SetPlayerHeldArticle(ITEM_ARTICLE_FACIAL_PACK);
                                                        WaitFrames(120);
                                                    }
                                                    else
                                                    {
                                                        if (var_3 >= 20)
                                                        {
                                                            PlaySoundSequence(AUDIO_START, AUDIO_SFX_ITEM_OBTAINED);
                                                            SetPlayerHeldArticle(ITEM_ARTICLE_SKIN_LOTION);
                                                            WaitFrames(120);
                                                        }
                                                        else
                                                        {
                                                            if (var_3 >= 15)
                                                            {
                                                                PlaySoundSequence(AUDIO_START, AUDIO_SFX_ITEM_OBTAINED);
                                                                SetPlayerHeldArticle(ITEM_ARTICLE_SUNBLOCK);
                                                                WaitFrames(120);
                                                            }
                                                            else
                                                            {
                                                                if (var_3 >= 10)
                                                                {
                                                                    PlaySoundSequence(AUDIO_START, AUDIO_SFX_ITEM_OBTAINED);
                                                                    SetPlayerHeldFood(ITEM_FOOD_RELAX_TEA_LEAVES);
                                                                    WaitFrames(120);
                                                                }
                                                                else
                                                                {
                                                                    if (var_3 >= 3)
                                                                    {
                                                                        PlaySoundSequence(AUDIO_START, AUDIO_SFX_STAR_SPARKLE);
                                                                        var_1 = RandomIntInclusive(0, 1);
                                                                        switch (var_1)
                                                                        {
                                                                            case 0:
                                                                                SetPlayerHeldFood(ITEM_FOOD_RICE_CAKE);
                                                                                break;
                                                                            case 1:
                                                                                SetPlayerHeldFood(ITEM_FOOD_BUCKWHEAT_FLOUR);
                                                                                break;
                                                                        }
                                                                        WaitFrames(60);
                                                                    }
                                                                    else
                                                                    {
                                                                        PlaySoundSequence(AUDIO_START, AUDIO_SFX_STAR_SPARKLE);
                                                                        var_1 = RandomIntInclusive(0, 8);
                                                                        switch (var_1)
                                                                        {
                                                                            case 0:
                                                                                SetPlayerHeldFood(ITEM_FOOD_BLUE_GRASS);
                                                                                break;
                                                                            case 1:
                                                                                SetPlayerHeldFood(ITEM_FOOD_GREEN_GRASS);
                                                                                break;
                                                                            case 2:
                                                                                SetPlayerHeldFood(ITEM_FOOD_RED_GRASS);
                                                                                break;
                                                                            case 3:
                                                                                SetPlayerHeldFood(ITEM_FOOD_YELLOW_GRASS);
                                                                                break;
                                                                            case 4:
                                                                                SetPlayerHeldFood(ITEM_FOOD_ORANGE_GRASS);
                                                                                break;
                                                                            case 5:
                                                                                SetPlayerHeldFood(ITEM_FOOD_PURPLE_GRASS);
                                                                                break;
                                                                            case 6:
                                                                                SetPlayerHeldFood(ITEM_FOOD_INDIGO_GRASS);
                                                                                break;
                                                                            case 7:
                                                                                SetPlayerHeldFood(ITEM_FOOD_BLACK_GRASS);
                                                                                break;
                                                                            case 8:
                                                                                SetPlayerHeldFood(ITEM_FOOD_WHITE_GRASS);
                                                                                break;
                                                                        }
                                                                        WaitFrames(60);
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
                else
                {
                    SetTalkPortrait(TALK_PORTRAIT_HARVEST_GODDESS_NORMAL);
                    ShowTalkMessage(gText_TV_HarvestGoddessNumberGuessing_RewardPostponedInventoryFull);
                }
                OpenTalkWindow();
                SetTalkNameplateCharacter(ENTITY_HARVEST_GODDESS);
                SetTalkPortrait(TALK_PORTRAIT_HARVEST_GODDESS_HAPPY);
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
                ShowTalkMessage(gText_TV_HarvestGoddessNumberGuessing_SessionEndedAfterReward);
#elif defined(REGION_US)
                ShowTalkMessage(gText_TV_HarvestGoddessNumberGuessing_SessionEnded);
#endif
            }
        }
        VarSet(VAR_TV_HARVEST_GODDESS_NUMBER_GAME_PROGRESS, VarGet(VAR_TV_HARVEST_GODDESS_NUMBER_GAME_PROGRESS) + 1);
    }
    EndTelevisionProgram();
    CloseTalkWindow();
}
