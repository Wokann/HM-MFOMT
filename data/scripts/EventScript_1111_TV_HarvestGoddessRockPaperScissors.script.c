#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1111_TV_HarvestGoddessRockPaperScissors.h"

void EventScript_1111_TV_HarvestGoddessRockPaperScissors(void)
{
    int var_0, var_1, var_2, var_3, var_4;
    var_2 = HARVEST_GODDESS_GAME_ROUND_WIN;
    var_3 = 0;
    OpenTalkWindow();
    SetTalkNameplateCharacter(ENTITY_HARVEST_GODDESS);
    SetTalkPortrait(TALK_PORTRAIT_HARVEST_GODDESS_HAPPY);
    if (WasNpcSpokenToToday(ENTITY_HARVEST_GODDESS) == TRUE)
    {
        var_4 = ShowTelevisionMessage(gText_TV_HarvestGoddessRockPaperScissors_UnavailableIntroduction);
        EndTelevisionProgram();
        CloseTalkWindow();
        switch (var_4)
        {
            case TELEVISION_INPUT_UP_WEATHER:
            case TELEVISION_INPUT_DOWN_FARM_PROGRAM:
            case TELEVISION_INPUT_RIGHT_NEWS:
            case TELEVISION_INPUT_LEFT_VARIETY:
                VarSet(VAR_SHARED_CALLED_SCRIPT_ARGUMENT, var_4);
                JumpToScript(EventScript_0549_TV_EntertainmentChannel);
                break;
            case TELEVISION_INPUT_ADVANCE_TEXT:
            case TELEVISION_INPUT_TURN_OFF:
                break;
            script_dead_jump:
        }
        return;
    }
    else
    {
        var_4 = ShowTelevisionMessage(gText_TV_HarvestGoddessRockPaperScissors_Instructions);
        CloseTalkWindow();
        switch (var_4)
        {
            case TELEVISION_INPUT_UP_WEATHER:
            case TELEVISION_INPUT_DOWN_FARM_PROGRAM:
            case TELEVISION_INPUT_RIGHT_NEWS:
            case TELEVISION_INPUT_LEFT_VARIETY:
                VarSet(VAR_SHARED_CALLED_SCRIPT_ARGUMENT, var_4);
                JumpToScript(EventScript_0549_TV_EntertainmentChannel);
                break;
            case TELEVISION_INPUT_TURN_OFF:
                break;
            script_dead_jump:
        }
        OpenTalkWindow();
        do
        {
            switch (var_2)
            {
                case HARVEST_GODDESS_GAME_ROUND_WIN:
                    SetTalkPortrait(TALK_PORTRAIT_HARVEST_GODDESS_HAPPY);
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
                    ShowTalkMessage(gText_TV_HarvestGoddessRockPaperScissors_NewRoundCountdown);
#elif defined(REGION_US)
                    ShowTalkMessage(gText_TV_HarvestGoddessRockPaperScissors_DrawReplayCountdown);
#endif
                    break;
                case HARVEST_GODDESS_GAME_ROUND_DRAW:
                    SetTalkPortrait(TALK_PORTRAIT_HARVEST_GODDESS_HAPPY);
                    ShowTalkMessage(gText_TV_HarvestGoddessRockPaperScissors_DrawReplayCountdown);
                    break;
            }
            var_0 = Show3TalkChoices(gText_TV_HarvestGoddessRockPaperScissors_ChoiceRock, gText_TV_HarvestGoddessRockPaperScissors_ChoiceScissors, gText_TV_HarvestGoddessRockPaperScissors_ChoicePaper);
            switch (var_0)
            {
                case CHOICE_OPTION_1:
                    var_1 = RandomIntInclusive(0, 2);
                    switch (var_1)
                    {
                        case 0:
                            OpenTalkWindow();
                            ShowInstantTalkMessage(gText_TV_HarvestGoddessRockPaperScissors_PlayerRockGoddessRockDraw);
                            var_2 = HARVEST_GODDESS_GAME_ROUND_DRAW;
                            break;
                        case 1:
                            OpenTalkWindow();
                            ShowInstantTalkMessage(gText_TV_HarvestGoddessRockPaperScissors_PlayerRockGoddessScissorsWin);
                            var_2 = HARVEST_GODDESS_GAME_ROUND_WIN;
                            break;
                        case 2:
                            OpenTalkWindow();
                            ShowInstantTalkMessage(gText_TV_HarvestGoddessRockPaperScissors_PlayerRockGoddessPaperLoss);
                            var_2 = HARVEST_GODDESS_GAME_ROUND_LOSS;
                            break;
                    }
                    break;
                case CHOICE_OPTION_2:
                    var_1 = RandomIntInclusive(0, 2);
                    switch (var_1)
                    {
                        case 0:
                            OpenTalkWindow();
                            ShowInstantTalkMessage(gText_TV_HarvestGoddessRockPaperScissors_PlayerScissorsGoddessRockLoss);
                            var_2 = HARVEST_GODDESS_GAME_ROUND_LOSS;
                            break;
                        case 1:
                            OpenTalkWindow();
                            ShowInstantTalkMessage(gText_TV_HarvestGoddessRockPaperScissors_PlayerScissorsGoddessScissorsDraw);
                            var_2 = HARVEST_GODDESS_GAME_ROUND_DRAW;
                            break;
                        case 2:
                            OpenTalkWindow();
                            ShowInstantTalkMessage(gText_TV_HarvestGoddessRockPaperScissors_PlayerScissorsGoddessPaperWin);
                            var_2 = HARVEST_GODDESS_GAME_ROUND_WIN;
                            break;
                    }
                    break;
                case CHOICE_OPTION_3:
                    var_1 = RandomIntInclusive(0, 2);
                    switch (var_1)
                    {
                        case 0:
                            OpenTalkWindow();
                            ShowInstantTalkMessage(gText_TV_HarvestGoddessRockPaperScissors_PlayerPaperGoddessRockWin);
                            var_2 = HARVEST_GODDESS_GAME_ROUND_WIN;
                            break;
                        case 1:
                            OpenTalkWindow();
                            ShowInstantTalkMessage(gText_TV_HarvestGoddessRockPaperScissors_PlayerPaperGoddessScissorsLoss);
                            var_2 = HARVEST_GODDESS_GAME_ROUND_LOSS;
                            break;
                        case 2:
                            OpenTalkWindow();
                            ShowInstantTalkMessage(gText_TV_HarvestGoddessRockPaperScissors_PlayerPaperGoddessPaperDraw);
                            var_2 = HARVEST_GODDESS_GAME_ROUND_DRAW;
                            break;
                    }
                    break;
            }
            switch (var_2)
            {
                case HARVEST_GODDESS_GAME_ROUND_WIN:
                    PlaySoundSequence(AUDIO_START, AUDIO_SFX_ATTENTION_CHIME);
                    WaitFrames(30);
                    SetTalkNameplateCharacter(ENTITY_HARVEST_GODDESS);
                    SetTalkPortrait(TALK_PORTRAIT_HARVEST_GODDESS_ANGRY);
                    ShowTalkMessage(gText_TV_HarvestGoddessRockPaperScissors_RoundWin);
                    if (var_3 != 100)
                    {
                        var_3 = var_3 + 1;
                    }
                    break;
                case HARVEST_GODDESS_GAME_ROUND_DRAW:
                    SetTalkNameplateCharacter(ENTITY_HARVEST_GODDESS);
                    SetTalkPortrait(TALK_PORTRAIT_HARVEST_GODDESS_NORMAL);
                    ShowTalkMessage(gText_TV_HarvestGoddessRockPaperScissors_PlayAgainPrompt);
                    break;
                case HARVEST_GODDESS_GAME_ROUND_LOSS:
                    PlaySoundSequence(AUDIO_START, AUDIO_SFX_ERROR);
                    WaitFrames(30);
                    SetTalkNameplateCharacter(ENTITY_HARVEST_GODDESS);
                    SetTalkPortrait(TALK_PORTRAIT_HARVEST_GODDESS_HAPPY);
                    ShowTalkMessage(gText_TV_HarvestGoddessRockPaperScissors_RoundLoss);
                    break;
            }
        }
        while (var_2 == HARVEST_GODDESS_GAME_ROUND_WIN || var_2 == HARVEST_GODDESS_GAME_ROUND_DRAW);
        if (var_3 == 0)
        {
            ShowTalkMessage(gText_TV_HarvestGoddessRockPaperScissors_SessionEnded);
        }
        else
        {
            if (var_3 == 1)
            {
                SetTalkPortrait(TALK_PORTRAIT_HARVEST_GODDESS_NORMAL);
                ShowTalkMessage(gText_TV_HarvestGoddessRockPaperScissors_SeriesTied);
            }
            else
            {
                if (var_3 == 100)
                {
                    SetTalkPortrait(TALK_PORTRAIT_HARVEST_GODDESS_ANGRY);
                    ShowTalkMessage(gText_TV_HarvestGoddessRockPaperScissors_GoddessLosesSeries);
                    VarSet(VAR_HARVEST_GODDESS_ROCK_PAPER_SCISSORS_100_WIN_ACHIEVEMENT_RECORDED, TRUE);
                }
                else
                {
                    SetTalkPortrait(TALK_PORTRAIT_HARVEST_GODDESS_ANGRY);
                    SetTextVariableToNumber(TEXT_VARIABLE_1, var_3);
                    ShowTalkMessage(gText_TV_HarvestGoddessRockPaperScissors_WinningStreakAnnouncement);
                }
                if (IsPlayerHoldingNothing() == TRUE)
                {
                    SetTalkPortrait(TALK_PORTRAIT_HARVEST_GODDESS_HAPPY);
                    ShowTalkMessage(gText_TV_HarvestGoddessRockPaperScissors_RewardGranted);
                    CloseTalkWindow();
                    if (var_3 == 100)
                    {
                        PlaySoundSequence(AUDIO_START, AUDIO_SFX_CEREMONIAL_CHIME);
                        SetPlayerHeldArticle(ITEM_ARTICLE_RPS_MASTER_QUALIFICATION);
                        WaitFrames(330);
                    }
                    else
                    {
                        if (var_3 >= 90)
                        {
                            PlaySoundSequence(AUDIO_START, AUDIO_SFX_SUCCESS);
                            SetPlayerHeldArticle(ITEM_ARTICLE_RPS_PRIZE_90_WINS);
                            WaitFrames(240);
                        }
                        else
                        {
                            if (var_3 >= 80)
                            {
                                PlaySoundSequence(AUDIO_START, AUDIO_SFX_SUCCESS);
                                SetPlayerHeldArticle(ITEM_ARTICLE_RPS_PRIZE_80_WINS);
                                WaitFrames(240);
                            }
                            else
                            {
                                if (var_3 >= 70)
                                {
                                    PlaySoundSequence(AUDIO_START, AUDIO_SFX_SUCCESS);
                                    SetPlayerHeldArticle(ITEM_ARTICLE_RPS_PRIZE_70_WINS);
                                    WaitFrames(240);
                                }
                                else
                                {
                                    if (var_3 >= 60)
                                    {
                                        PlaySoundSequence(AUDIO_START, AUDIO_SFX_SUCCESS);
                                        SetPlayerHeldArticle(ITEM_ARTICLE_RPS_PRIZE_60_WINS);
                                        WaitFrames(240);
                                    }
                                    else
                                    {
                                        if (var_3 >= 50)
                                        {
                                            PlaySoundSequence(AUDIO_START, AUDIO_SFX_SUCCESS);
                                            SetPlayerHeldArticle(ITEM_ARTICLE_INVITATION);
                                            WaitFrames(240);
                                        }
                                        else
                                        {
                                            if (var_3 >= 40)
                                            {
                                                PlaySoundSequence(AUDIO_START, AUDIO_SFX_ITEM_OBTAINED);
                                                SetPlayerHeldArticle(ITEM_ARTICLE_MYTHIC_STONE);
                                                WaitFrames(120);
                                            }
                                            else
                                            {
                                                if (var_3 >= 30)
                                                {
                                                    PlaySoundSequence(AUDIO_START, AUDIO_SFX_ITEM_OBTAINED);
                                                    SetPlayerHeldArticle(ITEM_ARTICLE_PINK_DIAMOND);
                                                    WaitFrames(120);
                                                }
                                                else
                                                {
                                                    if (var_3 >= 20)
                                                    {
                                                        PlaySoundSequence(AUDIO_START, AUDIO_SFX_ITEM_OBTAINED);
                                                        SetPlayerHeldArticle(ITEM_ARTICLE_ALEXANDRITE);
                                                        WaitFrames(120);
                                                    }
                                                    else
                                                    {
                                                        if (var_3 >= 10)
                                                        {
                                                            PlaySoundSequence(AUDIO_START, AUDIO_SFX_ITEM_OBTAINED);
                                                            SetPlayerHeldFood(ITEM_FOOD_ELLI_LEAVES);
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
                                                                SetPlayerHeldFood(ITEM_FOOD_WHITE_GRASS);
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
                else
                {
                    SetTalkPortrait(TALK_PORTRAIT_HARVEST_GODDESS_NORMAL);
                    ShowTalkMessage(gText_TV_HarvestGoddessRockPaperScissors_RewardPostponedInventoryFull);
                }
                OpenTalkWindow();
                SetTalkNameplateCharacter(ENTITY_HARVEST_GODDESS);
                SetTalkPortrait(TALK_PORTRAIT_HARVEST_GODDESS_HAPPY);
                ShowTalkMessage(gText_TV_HarvestGoddessRockPaperScissors_SessionEndedAfterReward);
            }
        }
    }
    MarkNpcSpokenTo(ENTITY_HARVEST_GODDESS);
    EndTelevisionProgram();
    CloseTalkWindow();
}
