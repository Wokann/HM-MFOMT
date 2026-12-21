#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0165_FarmEvent_FishPond_DepositOrWithdrawFish.h"

void EventScript_0165_FarmEvent_FishPond_DepositOrWithdrawFish(void)
{
    int var_0, var_1, var_2;
    if (IsPlayerRidingHorse() == TRUE)
    {
        return;
    }
    if (IsPlayerHoldingNothing() == TRUE)
    {
        if (VarGet(VAR_FISH_POND_LARGE_FISH_COUNT) == 0 && VarGet(VAR_FISH_POND_SMALL_FISH_COUNT) == 0 && VarGet(VAR_FISH_POND_MEDIUM_FISH_COUNT) == 0)
        {
            return;
        }
        else
        {
            SetTextVariableToFixedWidthNumber(TEXT_VARIABLE_1, VarGet(VAR_FISH_POND_LARGE_FISH_COUNT), 3);
            SetTextVariableToFixedWidthNumber(TEXT_VARIABLE_2, VarGet(VAR_FISH_POND_MEDIUM_FISH_COUNT), 3);
            SetTextVariableToFixedWidthNumber(TEXT_VARIABLE_3, VarGet(VAR_FISH_POND_SMALL_FISH_COUNT), 3);
            OpenTalkWindow();
            var_0 = ShowTalkPromptWith4Choices(gText_FarmEvent_FishPond_DepositOrWithdrawFish_WhichFishPrompt, gText_FarmEvent_FishPond_DepositOrWithdrawFish_SmallFishCount, gText_FarmEvent_FishPond_DepositOrWithdrawFish_MediumFishCount, gText_FarmEvent_FishPond_DepositOrWithdrawFish_LargeFishCount, gText_FarmEvent_FishPond_DepositOrWithdrawFish_Quit);
            CloseTalkWindow();
            switch (var_0)
            {
                case PROMPT_CHOICE_OPTION_1:
                    var_1 = VAR_FISH_POND_LARGE_FISH_COUNT;
                    var_2 = ITEM_FOOD_LARGE_FISH;
                    break;
                case PROMPT_CHOICE_OPTION_2:
                    var_1 = VAR_FISH_POND_MEDIUM_FISH_COUNT;
                    var_2 = ITEM_FOOD_MEDIUM_FISH;
                    break;
                case PROMPT_CHOICE_OPTION_3:
                    var_1 = VAR_FISH_POND_SMALL_FISH_COUNT;
                    var_2 = ITEM_FOOD_SMALL_FISH;
                    break;
                case PROMPT_CHOICE_OPTION_4:
                    return;
                script_dead_jump:
            }
            if (VarGet(var_1) == 0)
            {
                OpenTalkWindow();
                ShowTalkMessage(gText_FarmEvent_FishPond_DepositOrWithdrawFish_NoFishAvailable);
                CloseTalkWindow();
                JumpToScript(EventScript_0165_FarmEvent_FishPond_DepositOrWithdrawFish);
            }
            else
            {
                SetPlayerHeldFood(var_2);
                VarSet(var_1, VarGet(var_1) - 1);
            }
        }
    }
    else
    {
        if (GetPlayerHeldItemKind() == HELD_ITEM_KIND_FOOD)
        {
            if ((GetPlayerHeldFoodId() == ITEM_FOOD_LARGE_FISH || GetPlayerHeldFoodId() == ITEM_FOOD_MEDIUM_FISH || GetPlayerHeldFoodId() == ITEM_FOOD_SMALL_FISH) && VarGet(VAR_FISH_POND_LARGE_FISH_COUNT) + VarGet(VAR_FISH_POND_MEDIUM_FISH_COUNT) + VarGet(VAR_FISH_POND_SMALL_FISH_COUNT) >= 100)
            {
                OpenTalkWindow();
                ShowTalkMessage(gText_FarmEvent_FishPond_DepositOrWithdrawFish_PondIsFull);
                CloseTalkWindow();
                return;
            }
            if (GetPlayerHeldFoodId() == ITEM_FOOD_LARGE_FISH)
            {
                VarSet(VAR_FISH_POND_LARGE_FISH_COUNT, VarGet(VAR_FISH_POND_LARGE_FISH_COUNT) + 1);
            }
            if (GetPlayerHeldFoodId() == ITEM_FOOD_MEDIUM_FISH)
            {
                VarSet(VAR_FISH_POND_MEDIUM_FISH_COUNT, VarGet(VAR_FISH_POND_MEDIUM_FISH_COUNT) + 1);
            }
            if (GetPlayerHeldFoodId() == ITEM_FOOD_SMALL_FISH)
            {
                VarSet(VAR_FISH_POND_SMALL_FISH_COUNT, VarGet(VAR_FISH_POND_SMALL_FISH_COUNT) + 1);
            }
            PlaySoundSequence(AUDIO_START, AUDIO_SFX_THROW_ITEM);
            ThrowPlayerHeldItem();
            PlaySoundSequence(AUDIO_START, AUDIO_SFX_THROWN_ITEM_LANDS);
        }
        else
        {
            if (GetPlayerHeldItemKind() == HELD_ITEM_KIND_ARTICLE)
            {
                if (GetPlayerHeldArticleId() == ITEM_ARTICLE_RICKS_WATCH || GetPlayerHeldArticleId() == ITEM_ARTICLE_KAIS_LUCKY_CHARM || GetPlayerHeldArticleId() == ITEM_ARTICLE_CLIFFS_NECKLACE || GetPlayerHeldArticleId() == ITEM_ARTICLE_GRAYS_BROOCH || GetPlayerHeldArticleId() == ITEM_ARTICLE_DOCTORS_GOODIES || GetPlayerHeldArticleId() == ITEM_ARTICLE_HARVEST_GODDESS_JEWEL || GetPlayerHeldArticleId() == ITEM_ARTICLE_KAPPA_JEWEL || GetPlayerHeldArticleId() == ITEM_ARTICLE_JEWEL_OF_TRUTH)
                {
                    return;
                }
                else
                {
                    PlaySoundSequence(AUDIO_START, AUDIO_SFX_THROW_ITEM);
                    ThrowPlayerHeldItem();
                    PlaySoundSequence(AUDIO_START, AUDIO_SFX_THROWN_ITEM_LANDS);
                }
            }
        }
    }
}
