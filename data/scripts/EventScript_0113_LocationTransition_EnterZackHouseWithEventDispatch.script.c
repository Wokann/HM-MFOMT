#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0113_LocationTransition_EnterZackHouseWithEventDispatch.h"

void EventScript_0113_LocationTransition_EnterZackHouseWithEventDispatch(void)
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
                if (GetEntityMapId(ENTITY_ZACK) == MAP_ZACK_HOUSE)
                {
                    if (GetNpcFriendship(ENTITY_ZACK) <= 100)
                    {
                        if (var_3 >= 10 && var_3 < 19)
                        {
                            var_0 = TRUE;
                        }
                    }
                    else
                    {
                        if (GetNpcFriendship(ENTITY_ZACK) > 100)
                        {
                            if (var_3 >= 8 && var_3 < 20)
                            {
                                var_0 = TRUE;
                            }
                            if (GetNpcFriendship(ENTITY_ZACK) > 200)
                            {
                                if (var_3 >= 6 && var_3 < 22)
                                {
                                    var_0 = TRUE;
                                }
                            }
                        }
                    }
                }
            }
        }
        if (var_0 == TRUE)
        {
            PlaySoundSequence(AUDIO_START, AUDIO_SFX_OPEN_DOOR);
            FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
            ChangeMap(MAP_ZACK_HOUSE, X(120), Y(208));
            SetEntityPosition(ENTITY_PLAYER, X(120), Y(208), FACING_UP);
            if (VarGet(VAR_KAI_YELLOW_HEART_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS)
            {
                VarSet(VAR_KAI_YELLOW_HEART_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
                ClearEntityEventScript(ENTITY_KAI);
                DisableScriptedNpcControl();
            }
            if (VarGet(VAR_POPURI_PLANS_LILLIA_BIRTHDAY_GIFT_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && var_1 == SEASON_SPRING && (var_3 >= 10 && var_3 < 15) && (var_2 >= DAY_10 && var_2 <= DAY_17) && VarGet(VAR_POPURI_KAI_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_POPURI_KAI_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && HasMetNpc(ENTITY_POPURI) == TRUE && HasMetNpc(ENTITY_ZACK) == TRUE && HasMetNpc(ENTITY_WON) == TRUE && GetEntityMapId(ENTITY_ZACK) == MAP_ZACK_HOUSE && GetEntityMapId(ENTITY_WON) == MAP_ZACK_HOUSE)
            {
                VarSet(VAR_POPURI_PLANS_LILLIA_BIRTHDAY_GIFT_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                JumpToScript(EventScript_0718_NPCEvent_Popuri_PlansLilliaBirthdayGift);
            }
            else
            {
                if (VarGet(VAR_WON_AND_KAREN_FIRST_MEETING_AT_ZACKS_HOUSE_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && !(var_4 == DAY_OF_WEEK_SUNDAY || var_4 == DAY_OF_WEEK_TUESDAY) && var_5 == WEATHER_SUNNY && VarGet(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_RICK_KAREN_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_RICK_KAREN_WEDDING_POPURI_INTRO_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_RICK_KAREN_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && HasMetNpc(ENTITY_KAREN) == TRUE && HasMetNpc(ENTITY_ZACK) == TRUE && HasMetNpc(ENTITY_WON) == TRUE && GetEntityMapId(ENTITY_ZACK) == MAP_ZACK_HOUSE && GetEntityMapId(ENTITY_WON) == MAP_ZACK_HOUSE)
                {
                    VarSet(VAR_WON_AND_KAREN_FIRST_MEETING_AT_ZACKS_HOUSE_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                    JumpToScript(EventScript_0773_NPCEvent_WonAndKaren_FirstMeetingAtZacksHouse);
                }
                else
                {
                    if (GetFirstFreeRucksackToolSlot() >= RUCKSACK_SLOT_1 || GetPlayerHeldToolId() == NEG(-ITEM_TOOL_NOT_PRESENT))
                    {
                        if (VarGet(VAR_ZACK_GIVES_FISHING_ROD_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && HasMetNpc(ENTITY_ZACK) == TRUE)
                        {
                            VarSet(VAR_ZACK_GIVES_FISHING_ROD_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                            JumpToScript(EventScript_0815_NPCEvent_Zack_GivesFishingRod);
                        }
                    }
                }
            }
            if (VarGet(VAR_WON_PURPLE_HEART_APPLE_MIXUP_EVENT_COMPLETED) == FALSE && IsPlayerHoldingNothing() == TRUE && GetMarriageCandidateLove(ENTITY_WON) >= LOVE_HEART_PURPLE_MIN)
            {
                JumpToScript(EventScript_0931_LoveEvent_Won_01_PurpleHeart_AppleMixupSecret);
            }
            if (VarGet(VAR_WON_ITEM_SELLING_SERVICE_UNLOCKED) == FALSE && (GetMarriageCandidateLove(ENTITY_WON) >= LOVE_HEART_BLUE_MIN || GetNpcFriendship(ENTITY_WON) >= 100))
            {
                JumpToScript(EventScript_0934_ShopEvent_Won_ItemSellingChoice);
            }
            if (VarGet(VAR_WON_APPLE_SHUFFLE_GAME_INTRODUCED) == FALSE && VarGet(VAR_WON_ITEM_SELLING_SERVICE_UNLOCKED) == TRUE && IsPlayerHoldingNothing() == TRUE && (GetMarriageCandidateLove(ENTITY_WON) >= LOVE_HEART_GREEN_MIN || GetNpcFriendship(ENTITY_WON) >= 150))
            {
                JumpToScript(EventScript_0932_MinigameEvent_Won_AppleShuffle);
            }
            FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
        }
        else
        {
            OpenTalkWindow();
            ShowTalkMessage(gText_LocationTransition_EnterZackHouseWithEventDispatch_DoorIsLocked);
            CloseTalkWindow();
        }
    }
}
