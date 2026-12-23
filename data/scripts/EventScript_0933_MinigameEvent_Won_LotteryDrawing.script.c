#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0933_MinigameEvent_Won_LotteryDrawing.h"

void EventScript_0933_MinigameEvent_Won_LotteryDrawing(void)
{
    int var_0, var_1, var_2, var_3, var_4, unused_5, var_6, var_7;
    SetEntityFacing(ENTITY_PLAYER, FACING_DOWN);
    var_3 = WON_LOTTERY_DRAW_STAGE_ALL_DIGITS_SPINNING;
    OpenTalkWindow();
    do
    {
        if (var_3 == WON_LOTTERY_DRAW_STAGE_ALL_DIGITS_SPINNING)
        {
            var_0 = RandomIntInclusive(0, 9);
            SetTextVariableToNumber(TEXT_VARIABLE_1, var_0);
            var_1 = RandomIntInclusive(0, 9);
            SetTextVariableToNumber(TEXT_VARIABLE_2, var_1);
            var_2 = RandomIntInclusive(0, 9);
            SetTextVariableToNumber(TEXT_VARIABLE_3, var_2);
            ShowInstantTalkMessage(gText_MinigameEvent_Won_LotteryDrawing_DisplayInitial);
            CloseTalkWindow();
            ShowEntityEmote(ENTITY_PLAYER, ENTITY_EMOTE_EXCLAMATION, FALSE);
            PlaySoundSequence(AUDIO_START, AUDIO_SFX_ATTENTION_CHIME);
            SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_HAMMER_CHARGE_STAGE_2);
            WaitFrames(2);
            SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_HAMMER_CHARGED_SWING);
            WaitFrames(20);
            FadeOutScreen(SCREEN_FADE_STYLE_WHITE, SCREEN_FADE_SPEED_FAST);
            OpenTalkWindow();
            var_4 = RandomIntInclusive(0, 20);
            do
            {
                var_0 = RandomIntInclusive(0, 9);
                SetTextVariableToNumber(TEXT_VARIABLE_1, var_0);
                var_1 = RandomIntInclusive(0, 9);
                SetTextVariableToNumber(TEXT_VARIABLE_2, var_1);
                var_2 = RandomIntInclusive(0, 9);
                SetTextVariableToNumber(TEXT_VARIABLE_3, var_2);
                switch (var_4 % 4)
                {
                    case 0:
                        ShowInstantTalkMessage(gText_MinigameEvent_Won_LotteryDrawing_AllDigitsSpinning_FrameA);
                        break;
                    case 1:
                        ShowInstantTalkMessage(gText_MinigameEvent_Won_LotteryDrawing_AllDigitsSpinning_FrameB);
                        break;
                    case 2:
                        ShowInstantTalkMessage(gText_MinigameEvent_Won_LotteryDrawing_AllDigitsSpinning_FrameC);
                        break;
                    case 3:
                        ShowInstantTalkMessage(gText_MinigameEvent_Won_LotteryDrawing_AllDigitsSpinning_FrameD);
                        break;
                }
                WaitFrames(1);
                var_4 = var_4 + 1;
            }
            while (var_4 < 50);
            CloseTalkWindow();
            SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
            FadeInScreen(SCREEN_FADE_STYLE_WHITE, SCREEN_FADE_SPEED_FAST);
        }
        else
        {
            if (var_3 == WON_LOTTERY_DRAW_STAGE_FIRST_DIGIT_LOCKED)
            {
                ShowEntityEmote(ENTITY_PLAYER, ENTITY_EMOTE_EXCLAMATION, FALSE);
                PlaySoundSequence(AUDIO_START, AUDIO_SFX_ATTENTION_CHIME);
                SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_HAMMER_CHARGE_STAGE_2);
                WaitFrames(2);
                SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_HAMMER_CHARGED_SWING);
                WaitFrames(20);
                FadeOutScreen(SCREEN_FADE_STYLE_WHITE, SCREEN_FADE_SPEED_FAST);
                OpenTalkWindow();
                var_4 = RandomIntInclusive(0, 20);
                do
                {
                    var_1 = RandomIntInclusive(0, 9);
                    SetTextVariableToNumber(TEXT_VARIABLE_2, var_1);
                    var_2 = RandomIntInclusive(0, 9);
                    SetTextVariableToNumber(TEXT_VARIABLE_3, var_2);
                    switch (var_4 % 4)
                    {
                        case 0:
                            ShowInstantTalkMessage(gText_MinigameEvent_Won_LotteryDrawing_FirstDigitLocked_FrameA);
                            break;
                        case 1:
                            ShowInstantTalkMessage(gText_MinigameEvent_Won_LotteryDrawing_FirstDigitLocked_FrameB);
                            break;
                        case 2:
                            ShowInstantTalkMessage(gText_MinigameEvent_Won_LotteryDrawing_FirstDigitLocked_FrameC);
                            break;
                        case 3:
                            ShowInstantTalkMessage(gText_MinigameEvent_Won_LotteryDrawing_FirstDigitLocked_FrameD);
                            break;
                    }
                    WaitFrames(1);
                    var_4 = var_4 + 1;
                }
                while (var_4 < 50);
                CloseTalkWindow();
                SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
                FadeInScreen(SCREEN_FADE_STYLE_WHITE, SCREEN_FADE_SPEED_FAST);
            }
            else
            {
                ShowEntityEmote(ENTITY_PLAYER, ENTITY_EMOTE_EXCLAMATION, FALSE);
                PlaySoundSequence(AUDIO_START, AUDIO_SFX_ATTENTION_CHIME);
                SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_HAMMER_CHARGE_STAGE_2);
                WaitFrames(2);
                SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_HAMMER_CHARGED_SWING);
                WaitFrames(20);
                FadeOutScreen(SCREEN_FADE_STYLE_WHITE, SCREEN_FADE_SPEED_FAST);
                OpenTalkWindow();
                var_4 = RandomIntInclusive(0, 20);
                do
                {
                    var_2 = RandomIntInclusive(0, 9);
                    SetTextVariableToNumber(TEXT_VARIABLE_3, var_2);
                    if (var_0 == var_1 || var_0 == var_1 - 1 && var_0 != 8 || var_0 == var_1 + 1 && var_0 != 1)
                    {
                        switch (var_4 % 4)
                        {
                            case 0:
                                ShowInstantTalkMessage(gText_MinigameEvent_Won_LotteryDrawing_ThirdDigitSpinningPotentialWin_FrameA);
                                break;
                            case 1:
                                ShowInstantTalkMessage(gText_MinigameEvent_Won_LotteryDrawing_ThirdDigitSpinningPotentialWin_FrameB);
                                break;
                            case 2:
                                ShowInstantTalkMessage(gText_MinigameEvent_Won_LotteryDrawing_ThirdDigitSpinningPotentialWin_FrameC);
                                break;
                            case 3:
                                ShowInstantTalkMessage(gText_MinigameEvent_Won_LotteryDrawing_ThirdDigitSpinningPotentialWin_FrameD);
                                break;
                        }
                    }
                    else
                    {
                        switch (var_4 % 4)
                        {
                            case 0:
                                ShowInstantTalkMessage(gText_MinigameEvent_Won_LotteryDrawing_ThirdDigitSpinningNoPotentialWin_FrameA);
                                break;
                            case 1:
                                ShowInstantTalkMessage(gText_MinigameEvent_Won_LotteryDrawing_ThirdDigitSpinningNoPotentialWin_FrameB);
                                break;
                            case 2:
                                ShowInstantTalkMessage(gText_MinigameEvent_Won_LotteryDrawing_ThirdDigitSpinningNoPotentialWin_FrameC);
                                break;
                            case 3:
                                ShowInstantTalkMessage(gText_MinigameEvent_Won_LotteryDrawing_ThirdDigitSpinningNoPotentialWin_FrameD);
                                break;
                        }
                    }
                    WaitFrames(1);
                    var_4 = var_4 + 1;
                }
                while (var_4 < 50);
                CloseTalkWindow();
                SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
                FadeInScreen(SCREEN_FADE_STYLE_WHITE, SCREEN_FADE_SPEED_FAST);
            }
        }
        var_3 = var_3 + 1;
    }
    while (var_3 < WON_LOTTERY_DRAW_STAGE_ALL_DIGITS_LOCKED);
    OpenTalkWindow();
    if (var_0 == var_1 && var_0 == var_2)
    {
        ShowInstantTalkMessage(gText_MinigameEvent_Won_LotteryDrawing_ResultThreeMatchingOrSequentialDigits);
        var_6 = WON_LOTTERY_RESULT_THREE_MATCHING_DIGITS;
    }
    else
    {
        if (var_0 == var_1 + 1 && var_0 == var_2 + 2 || var_0 == var_1 - 1 && var_0 == var_2 - 2)
        {
            ShowInstantTalkMessage(gText_MinigameEvent_Won_LotteryDrawing_ResultThreeMatchingOrSequentialDigits);
            var_6 = WON_LOTTERY_RESULT_SEQUENTIAL_DIGITS;
        }
        else
        {
            if (var_0 == var_1)
            {
                ShowInstantTalkMessage(gText_MinigameEvent_Won_LotteryDrawing_ResultFirstAndSecondDigitsMatch);
                var_6 = WON_LOTTERY_RESULT_FIRST_AND_SECOND_MATCH;
            }
            else
            {
                if (var_0 == var_2)
                {
                    ShowInstantTalkMessage(gText_MinigameEvent_Won_LotteryDrawing_ResultFirstAndThirdDigitsMatch);
                    var_6 = WON_LOTTERY_RESULT_FIRST_AND_THIRD_MATCH;
                }
                else
                {
                    if (var_2 == var_1)
                    {
                        ShowInstantTalkMessage(gText_MinigameEvent_Won_LotteryDrawing_ResultSecondAndThirdDigitsMatch);
                        var_6 = WON_LOTTERY_RESULT_SECOND_AND_THIRD_MATCH;
                    }
                    else
                    {
                        ShowInstantTalkMessage(gText_MinigameEvent_Won_LotteryDrawing_ResultNoMatch);
                        var_6 = WON_LOTTERY_RESULT_NO_MATCH;
                    }
                }
            }
        }
    }
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkNameplateCharacter(ENTITY_WON);
    if (var_6 == WON_LOTTERY_RESULT_SECOND_AND_THIRD_MATCH || var_6 == WON_LOTTERY_RESULT_FIRST_AND_THIRD_MATCH || var_6 == WON_LOTTERY_RESULT_FIRST_AND_SECOND_MATCH)
    {
        SetTalkPortrait(TALK_PORTRAIT_WON_HAPPY);
        ShowTalkMessage(gText_MinigameEvent_Won_LotteryDrawing_RewardTwoMatchingDigits);
        CloseTalkWindow();
        if (var_6 == WON_LOTTERY_RESULT_SECOND_AND_THIRD_MATCH)
        {
            switch (RandomIntInclusive(0, 3))
            {
                case 0:
                    var_7 = ITEM_TOOL_SEEDS_MOON_DROP;
                    break;
                case 1:
                    var_7 = ITEM_TOOL_SEEDS_PINK_CAT;
                    break;
                case 2:
                    var_7 = ITEM_TOOL_SEEDS_MAGIC;
                    break;
                case 3:
                    var_7 = ITEM_TOOL_SEEDS_TOY_FLOWER;
                    break;
            }
        }
        if (var_6 == WON_LOTTERY_RESULT_FIRST_AND_THIRD_MATCH)
        {
            switch (RandomIntInclusive(0, 6))
            {
                case 0:
                    var_7 = ITEM_TOOL_SEEDS_MOON_DROP;
                    break;
                case 1:
                    var_7 = ITEM_TOOL_SEEDS_PINK_CAT;
                    break;
                case 2:
                    var_7 = ITEM_TOOL_SEEDS_MAGIC;
                    break;
                case 3:
                    var_7 = ITEM_TOOL_SEEDS_TOY_FLOWER;
                    break;
                case 4:
                    var_7 = ITEM_TOOL_SEEDS_CABBAGE;
                    break;
                case 5:
                    var_7 = ITEM_TOOL_SEEDS_PINEAPPLE;
                    break;
                case 6:
                    var_7 = ITEM_TOOL_SEEDS_GREEN_PEPPER;
                    break;
            }
        }
        if (var_6 == WON_LOTTERY_RESULT_FIRST_AND_SECOND_MATCH)
        {
            switch (RandomIntInclusive(0, 2))
            {
                case 0:
                    var_7 = ITEM_TOOL_SEEDS_CABBAGE;
                    break;
                case 1:
                    var_7 = ITEM_TOOL_SEEDS_PINEAPPLE;
                    break;
                case 2:
                    var_7 = ITEM_TOOL_SEEDS_GREEN_PEPPER;
                    break;
            }
        }
        AddToolToRucksack(var_7, RandomIntInclusive(1, 5));
        ShowPlayerHoldingTool(var_7);
        AddMarriageCandidateLove(ENTITY_WON, 10);
        OpenTalkWindow();
        SetTalkNameplateCharacter(ENTITY_WON);
        SetTalkPortrait(TALK_PORTRAIT_WON_HAPPY);
        ShowTalkMessage(gText_MinigameEvent_Won_LotteryDrawing_RewardDeniedRucksackFull);
    }
    else
    {
        if (var_6 == WON_LOTTERY_RESULT_SEQUENTIAL_DIGITS || var_6 == WON_LOTTERY_RESULT_THREE_MATCHING_DIGITS)
        {
            SetTalkPortrait(TALK_PORTRAIT_WON_HAPPY);
            if (var_6 == WON_LOTTERY_RESULT_SEQUENTIAL_DIGITS)
            {
                ShowTalkMessage(gText_MinigameEvent_Won_LotteryDrawing_RewardSequentialDigits);
            }
            if (var_6 == WON_LOTTERY_RESULT_THREE_MATCHING_DIGITS)
            {
                ShowTalkMessage(gText_MinigameEvent_Won_LotteryDrawing_RewardThreeMatchingDigits);
            }
            CloseTalkWindow();
            SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_PREPARE_TO_HOLD_ITEM);
            PlaySoundSequence(AUDIO_START, AUDIO_SFX_PICK_UP_ITEM);
            AddMarriageCandidateLove(ENTITY_WON, 1000);
            if (var_6 == WON_LOTTERY_RESULT_SEQUENTIAL_DIGITS)
            {
                switch (RandomIntInclusive(0, 5))
                {
                    case 0:
                        SetPlayerHeldArticle(ITEM_ARTICLE_NEW_RECORD_3);
                        break;
                    case 1:
                    case 2:
                        SetPlayerHeldArticle(ITEM_ARTICLE_NEW_RECORD_2);
                        break;
                    case 3:
                    case 4:
                    case 5:
                        SetPlayerHeldArticle(ITEM_ARTICLE_NEW_RECORD_1);
                        break;
                }
            }
            if (var_6 == WON_LOTTERY_RESULT_THREE_MATCHING_DIGITS)
            {
                switch (RandomIntInclusive(0, 5))
                {
                    case 0:
                        SetPlayerHeldArticle(ITEM_ARTICLE_NEW_RECORD_4);
                        break;
                    case 1:
                    case 2:
                    case 3:
                    case 4:
                    case 5:
                        SetPlayerHeldArticle(ITEM_ARTICLE_NEW_RECORD_5);
                        break;
                }
            }
            SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
            WaitFrames(60);
            if (VarGet(VAR_FARMHOUSE_HAS_RECORD_PLAYER) == FALSE)
            {
                OpenTalkWindow();
                SetTalkNameplateCharacter(ENTITY_WON);
                SetTalkPortrait(TALK_PORTRAIT_WON_ANGRY);
                if (VarGet(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
                {
                    ShowTalkMessage(gText_MinigameEvent_Won_LotteryDrawing_RecordPlayerRequiredAfterMarriageNickname);
                }
                else
                {
                    ShowTalkMessage(gText_MinigameEvent_Won_LotteryDrawing_RecordPlayerRequiredDefaultPlayerName);
                }
            }
        }
        else
        {
            SetTalkPortrait(TALK_PORTRAIT_WON_ANGRY);
            ShowTalkMessage(gText_MinigameEvent_Won_LotteryDrawing_FailureAllDigitsDifferent);
        }
    }
    CloseTalkWindow();
    MarkNpcSpokenTo(ENTITY_WON);
}
