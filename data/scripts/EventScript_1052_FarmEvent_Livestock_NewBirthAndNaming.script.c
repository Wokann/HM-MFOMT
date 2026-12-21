#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1052_FarmEvent_Livestock_NewBirthAndNaming.h"

void EventScript_1052_FarmEvent_Livestock_NewBirthAndNaming(void)
{
    int var_0, var_1, var_2, var_3, var_4;
    var_2 = FALSE;
    for (var_0 = 0; var_0 < GetIncubatorCapacity(); ++var_0)
    {
        if (IsEggReadyToHatch(var_0))
        {
            var_2 = TRUE;
        }
    }
    for (var_0 = 0; var_0 < GetPregnancyStallCapacity(); ++var_0)
    {
        if (IsBarnAnimalReadyToGiveBirth(var_0))
        {
            var_2 = TRUE;
        }
    }
    if (var_2 != FALSE)
    {
        OpenTalkWindow();
        ShowTalkMessage(gText_FarmEvent_Livestock_NewBirthAndNaming_BirthExpectedSoon);
        CloseTalkWindow();
        for (var_0 = 0; var_0 < GetIncubatorCapacity(); ++var_0)
        {
            if (IsEggReadyToHatch(var_0))
            {
                var_1 = TryHatchEgg(var_0);
                ChangeMap(MAP_CHICKEN_COOP, X(59), Y(153));
                var_3 = GetEntityX(ENTITY_ANIMAL_CHICKEN_SLOT_1 + var_1);
                var_4 = GetEntityY(ENTITY_ANIMAL_CHICKEN_SLOT_1 + var_1);
                MoveEntityOffMap(ENTITY_ANIMAL_CHICKEN_SLOT_1 + var_1);
                SetEntityPosition(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0, X(var_3), Y(var_4), FACING_RIGHT);
                SetEntityAnimation(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0, ANIMATION_CHICK_IDLE);
                SetEntityPosition(ENTITY_PLAYER, X(var_3 + 17), Y(var_4), FACING_LEFT);
                if (IsPlayerHoldingNothing() == TRUE)
                {
                    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
                }
                else
                {
                    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
                }
                FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                OpenTalkWindow();
                ShowTalkMessage(gText_FarmEvent_Livestock_NewBirthAndNaming_PromptNameNewChick);
                CloseTalkWindow();
                FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                OpenNameEntry(NAME_ENTRY_CHICKEN, var_1);
                MoveEntityOffMap(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0);
                SetEntityPosition(ENTITY_ANIMAL_CHICKEN_SLOT_1 + var_1, X(var_3), Y(var_4), FACING_RIGHT);
            }
        }
        for (var_0 = 0; var_0 < GetPregnancyStallCapacity(); ++var_0)
        {
            if (IsBarnAnimalReadyToGiveBirth(var_0))
            {
                var_1 = TryDeliverBarnAnimal(var_0);
                var_3 = GetEntityX(ENTITY_BARN_ANIMAL_SLOT_1 + var_1);
                var_4 = GetEntityY(ENTITY_BARN_ANIMAL_SLOT_1 + var_1);
                ChangeMap(MAP_BARN, X(var_3 + 26), Y(var_4));
                SetEntityPosition(ENTITY_PLAYER, X(var_3 + 26), Y(var_4), FACING_LEFT);
                if (IsPlayerHoldingNothing() == TRUE)
                {
                    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
                }
                else
                {
                    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
                }
                FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                if (IsCowAtBarnSlot(var_1))
                {
                    OpenTalkWindow();
                    ShowTalkMessage(gText_FarmEvent_Livestock_NewBirthAndNaming_PromptNameNewCalf);
                    CloseTalkWindow();
                    FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                    OpenNameEntry(NAME_ENTRY_COW, var_1);
                }
                else
                {
                    OpenTalkWindow();
                    ShowTalkMessage(gText_FarmEvent_Livestock_NewBirthAndNaming_PromptNameNewLamb);
                    CloseTalkWindow();
                    OpenNameEntry(NAME_ENTRY_SHEEP, var_1);
                }
            }
        }
        FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
        OpenTalkWindow();
        ShowTalkMessage(gText_FarmEvent_Livestock_NewBirthAndNaming_PlayerWelcomesNewAnimal);
        CloseTalkWindow();
        FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    }
    JumpToScript(EventScript_1053_FarmEvent_Livestock_DeathConsequences);
}
