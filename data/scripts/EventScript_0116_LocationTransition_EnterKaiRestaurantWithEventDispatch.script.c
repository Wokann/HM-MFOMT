#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0116_LocationTransition_EnterKaiRestaurantWithEventDispatch.h"

void EventScript_0116_LocationTransition_EnterKaiRestaurantWithEventDispatch(void)
{
    int var_0, var_1, var_2, var_3, var_4, var_5;
    if (GetEntityFacing(ENTITY_PLAYER) == FACING_UP)
    {
        var_0 = FALSE;
        var_1 = VarGet(VAR_SEASON);
        var_2 = VarGet(VAR_DAY);
        var_3 = VarGet(VAR_HOUR);
        var_4 = VarGet(VAR_DAY_OF_WEEK);
        var_5 = VarGet(VAR_WEATHER_TODAY);
        if (var_1 == SEASON_SPRING && var_2 == DAY_01 || var_1 == SEASON_SPRING && var_2 == DAY_18 || var_1 == SEASON_SPRING && var_2 == DAY_22 || var_1 == SEASON_SUMMER && var_2 == DAY_01 || var_1 == SEASON_SUMMER && var_2 == DAY_07 || var_1 == SEASON_SUMMER && var_2 == DAY_24 || var_1 == SEASON_SUMMER && var_2 == DAY_20 || var_1 == SEASON_FALL && var_2 == DAY_03 || var_1 == SEASON_FALL && var_2 == DAY_09 || var_1 == SEASON_FALL && var_2 == DAY_13 || var_1 == SEASON_FALL && var_2 == DAY_18 || var_1 == SEASON_FALL && var_2 == DAY_21 || var_1 == SEASON_WINTER && var_2 == DAY_24 || var_1 == SEASON_WINTER && var_2 == DAY_30)
        {
            var_0 = FALSE;
        }
        else
        {
            if (VarGet(VAR_POPURI_KAI_RIVAL_EVENT_1_STATE) == EVENT_LIFECYCLE_IN_PROGRESS || VarGet(VAR_POPURI_KAI_RIVAL_EVENT_2_STATE) == EVENT_LIFECYCLE_IN_PROGRESS || VarGet(VAR_POPURI_KAI_RIVAL_EVENT_3_STATE) == EVENT_LIFECYCLE_IN_PROGRESS || VarGet(VAR_ELLI_DOCTOR_RIVAL_EVENT_4_STATE) == EVENT_LIFECYCLE_IN_PROGRESS)
            {
                var_0 = FALSE;
            }
            else
            {
                if (GetEntityMapId(ENTITY_KAI) == MAP_KAI_RESTAURANT)
                {
                    if (var_3 >= 11 && var_3 < 13 || var_3 >= 17 && var_3 < 19)
                    {
                        var_0 = TRUE;
                    }
                }
            }
        }
        if (var_0 == TRUE)
        {
            PlaySoundSequence(AUDIO_START, AUDIO_SFX_OPEN_DOOR);
            FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
            ChangeMap(MAP_KAI_RESTAURANT, X(120), Y(208));
            SetEntityPosition(ENTITY_PLAYER, X(120), Y(208), FACING_UP);
            if (VarGet(VAR_KAI_BLACK_HEART_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED && VarGet(VAR_KAI_PURPLE_HEART_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && var_5 == WEATHER_SUNNY && var_1 == SEASON_SUMMER && (var_4 == DAY_OF_WEEK_MONDAY || var_4 == DAY_OF_WEEK_WEDNESDAY || var_4 == DAY_OF_WEEK_FRIDAY) && (var_3 >= 11 && var_3 < 13 || var_3 >= 17 && var_3 < 19) && IsPlayerHoldingNothing() == TRUE && GetMarriageCandidateLove(ENTITY_KAI) >= LOVE_HEART_PURPLE_MIN)
            {
                VarSet(VAR_KAI_PURPLE_HEART_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                JumpToScript(EventScript_0033_LoveEvent_Kai_02_PurpleHeart_DiscussCropsAndPineapples);
            }
            else
            {
                if (VarGet(VAR_POPURI_ASKS_KAI_FOR_NECKLACE_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && var_1 == SEASON_SUMMER && var_5 == WEATHER_SUNNY && (var_3 >= 17 && var_3 < 19) && (VarGet(VAR_POPURI_KAI_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_POPURI_KAI_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED))
                {
                    VarSet(VAR_POPURI_ASKS_KAI_FOR_NECKLACE_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                    JumpToScript(EventScript_0716_NPCEvent_Popuri_AsksKaiForNecklace);
                }
                else
                {
                    if (VarGet(VAR_GRAY_AND_KAI_FRIENDSHIP_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && var_1 == SEASON_SUMMER && (var_3 >= 11 && var_3 < 13) && GetNpcFriendship(ENTITY_GRAY) >= 100 && GetNpcFriendship(ENTITY_KAI) >= 100 && VarGet(VAR_KAI_MARRIAGE_STATE) != MARRIAGE_STATE_MARRIED && VarGet(VAR_GRAY_MARRIAGE_STATE) != MARRIAGE_STATE_MARRIED && HasMetNpc(ENTITY_GRAY) == TRUE && HasMetNpc(ENTITY_KAI) == TRUE)
                    {
                        VarSet(VAR_GRAY_AND_KAI_FRIENDSHIP_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                        JumpToScript(EventScript_0723_NPCEvent_GrayAndKai_KaiCooksForGray);
                    }
                    else
                    {
                        if (VarGet(VAR_POPURI_BRINGS_CUSTOMERS_TO_KAIS_BEACH_CAFE_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && var_1 == SEASON_SUMMER && var_5 == WEATHER_SUNNY && (var_3 >= 17 && var_3 < 19) && GetNpcFriendship(ENTITY_KAI) >= 100 && (VarGet(VAR_KAI_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && VarGet(VAR_POPURI_KAI_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_POPURI_KAI_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE) && HasMetNpc(ENTITY_POPURI) == TRUE && HasMetNpc(ENTITY_KAI) == TRUE)
                        {
                            VarSet(VAR_POPURI_BRINGS_CUSTOMERS_TO_KAIS_BEACH_CAFE_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                            JumpToScript(EventScript_0804_NPCEvent_Popuri_BringsCustomersToKaiBeachCafe);
                        }
                    }
                }
            }
            FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
        }
        else
        {
            OpenTalkWindow();
            ShowTalkMessage(gText_LocationTransition_EnterKaiRestaurantWithEventDispatch_DoorIsLocked);
            CloseTalkWindow();
        }
    }
}
