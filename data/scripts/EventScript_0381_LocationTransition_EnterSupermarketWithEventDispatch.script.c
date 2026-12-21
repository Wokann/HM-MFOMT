#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0381_LocationTransition_EnterSupermarketWithEventDispatch.h"

void EventScript_0381_LocationTransition_EnterSupermarketWithEventDispatch(void)
{
    int var_0, var_1, var_2, var_3, var_4, var_5;
    if (GetEntityFacing(ENTITY_PLAYER) == FACING_UP)
    {
        var_0 = FALSE;
        var_1 = VarGet(VAR_SEASON);
        var_2 = VarGet(VAR_DAY);
        var_4 = VarGet(VAR_HOUR);
        var_3 = VarGet(VAR_DAY_OF_WEEK);
        var_5 = VarGet(VAR_WEATHER_TODAY);
        if (var_1 == SEASON_SPRING && var_2 == DAY_01 || var_1 == SEASON_SPRING && var_2 == DAY_18 || var_1 == SEASON_SPRING && var_2 == DAY_22 || var_1 == SEASON_SUMMER && var_2 == DAY_01 || var_1 == SEASON_SUMMER && var_2 == DAY_07 || var_1 == SEASON_SUMMER && var_2 == DAY_24 || var_1 == SEASON_SUMMER && var_2 == DAY_20 || var_1 == SEASON_FALL && var_2 == DAY_03 || var_1 == SEASON_FALL && var_2 == DAY_09 || var_1 == SEASON_FALL && var_2 == DAY_13 || var_1 == SEASON_FALL && var_2 == DAY_18 || var_1 == SEASON_FALL && var_2 == DAY_21 || var_1 == SEASON_WINTER && var_2 == DAY_30)
        {
            var_0 = FALSE;
        }
        else
        {
            if (var_1 == SEASON_WINTER && var_2 == DAY_24)
            {
                if (VarGet(VAR_FESTIVAL_STARRY_NIGHT_HOST_INDEX) == STARRY_NIGHT_HOST_KAREN_HOUSEHOLD)
                {
                    if (var_4 >= 18)
                    {
                        var_0 = TRUE;
                    }
                }
                else
                {
                    var_0 = FALSE;
                }
            }
            else
            {
                if (VarGet(VAR_RICK_AND_KAREN_RIVAL_WEDDING_ROUTING_STATE) == TRUE || VarGet(VAR_RICK_KAREN_WEDDING_MISSED) == TRUE)
                {
                    var_0 = FALSE;
                }
                else
                {
                    if (var_3 == DAY_OF_WEEK_SUNDAY || var_3 == DAY_OF_WEEK_TUESDAY)
                    {
                        var_0 = FALSE;
                    }
                    else
                    {
                        if (GetEntityMapId(ENTITY_JEFF) == MAP_SUPERMARKET)
                        {
                            if (GetNpcFriendship(ENTITY_JEFF) <= 100)
                            {
                                if (var_4 >= 9 && var_4 < 17)
                                {
                                    var_0 = TRUE;
                                }
                            }
                            else
                            {
                                if (GetNpcFriendship(ENTITY_JEFF) > 100)
                                {
                                    if (var_4 >= 8 && var_4 < 18)
                                    {
                                        var_0 = TRUE;
                                    }
                                    if (GetNpcFriendship(ENTITY_JEFF) > 200)
                                    {
                                        if (var_4 >= 6 && var_4 < 18)
                                        {
                                            var_0 = TRUE;
                                        }
                                    }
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
            ChangeMap(MAP_SUPERMARKET, X(144), Y(320));
            SetEntityPosition(ENTITY_PLAYER, X(144), Y(320), FACING_UP);
            if (var_1 == SEASON_WINTER && var_2 == DAY_24 && VarGet(VAR_FESTIVAL_STARRY_NIGHT_HOST_INDEX) == STARRY_NIGHT_HOST_KAREN_HOUSEHOLD)
            {
                if (var_4 >= 18)
                {
                    JumpToScript(EventScript_1389_FestivalEvent_StarryNight_WithKarenFamily);
                }
            }
            if (VarGet(VAR_MANNA_FLATTERS_JEFF_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_TOLD_CLIFF_ABOUT_GRAPE_HARVEST_JOB) == FALSE && !(var_3 == DAY_OF_WEEK_MONDAY || var_3 == DAY_OF_WEEK_WEDNESDAY || var_3 == DAY_OF_WEEK_SATURDAY) && (var_4 >= 13 && var_4 < 16) && GetEntityMapId(ENTITY_MANNA) == MAP_SUPERMARKET && HasMetNpc(ENTITY_MANNA) == TRUE && GetNpcFriendship(ENTITY_MANNA) >= 100)
            {
                VarSet(VAR_MANNA_FLATTERS_JEFF_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                JumpToScript(EventScript_0730_NPCEvent_Manna_FlattersJeff);
            }
            else
            {
                if (VarGet(VAR_WON_OFFERS_TO_BUY_JEFFS_PAINTING_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && var_3 == DAY_OF_WEEK_MONDAY && (var_4 >= 8 && var_4 < 10) && (VarGet(VAR_RICK_KAREN_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_RICK_KAREN_WEDDING_POPURI_INTRO_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_RICK_KAREN_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED) && GetNpcFriendship(ENTITY_JEFF) >= 200 && GetNpcFriendship(ENTITY_SASHA) >= 200 && HasMetNpc(ENTITY_JEFF) == TRUE && HasMetNpc(ENTITY_SASHA) == TRUE && (GetEntityMapId(ENTITY_JEFF) == MAP_SUPERMARKET || GetEntityMapId(ENTITY_JEFF) == MAP_SUPERMARKET_BACK_ROOM) && (GetEntityMapId(ENTITY_SASHA) == MAP_SUPERMARKET || GetEntityMapId(ENTITY_SASHA) == MAP_SUPERMARKET_BACK_ROOM))
                {
                    VarSet(VAR_WON_OFFERS_TO_BUY_JEFFS_PAINTING_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                    JumpToScript(EventScript_0760_NPCEvent_Jeff_WonOffersToBuyPainting);
                }
                else
                {
                    if (VarGet(VAR_JEFF_AND_SASHA_STORE_CREDIT_LESSON_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && var_5 == WEATHER_RAIN && var_3 == DAY_OF_WEEK_WEDNESDAY && (var_4 >= 13 && var_4 < 16) && (VarGet(VAR_RICK_KAREN_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_RICK_KAREN_WEDDING_POPURI_INTRO_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_RICK_KAREN_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED) && GetNpcFriendship(ENTITY_JEFF) >= 250 && GetNpcFriendship(ENTITY_SASHA) >= 250 && HasMetNpc(ENTITY_JEFF) == TRUE && HasMetNpc(ENTITY_SASHA) == TRUE && (GetEntityMapId(ENTITY_JEFF) == MAP_SUPERMARKET || GetEntityMapId(ENTITY_JEFF) == MAP_SUPERMARKET_BACK_ROOM) && (GetEntityMapId(ENTITY_SASHA) == MAP_SUPERMARKET || GetEntityMapId(ENTITY_SASHA) == MAP_SUPERMARKET_BACK_ROOM))
                    {
                        VarSet(VAR_JEFF_AND_SASHA_STORE_CREDIT_LESSON_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                        JumpToScript(EventScript_0762_NPCEvent_JeffAndSasha_StoreCreditLesson);
                    }
                    else
                    {
                        if (GetFirstFreeRucksackToolSlot() >= RUCKSACK_SLOT_1 || GetPlayerHeldToolId() == NEG(-ITEM_TOOL_NOT_PRESENT))
                        {
                            if (VarGet(VAR_KAREN_INTRODUCTION_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && (var_3 == DAY_OF_WEEK_WEDNESDAY || var_3 == DAY_OF_WEEK_FRIDAY) && (var_4 >= 10 && var_4 < 13) && VarGet(VAR_RICK_KAREN_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_RICK_KAREN_WEDDING_POPURI_INTRO_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_RICK_KAREN_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && (GetEntityMapId(ENTITY_JEFF) == MAP_SUPERMARKET || GetEntityMapId(ENTITY_JEFF) == MAP_SUPERMARKET_BACK_ROOM) && (GetEntityMapId(ENTITY_KAREN) == MAP_SUPERMARKET || GetEntityMapId(ENTITY_KAREN) == MAP_SUPERMARKET_BACK_ROOM) && (GetEntityMapId(ENTITY_SASHA) == MAP_SUPERMARKET || GetEntityMapId(ENTITY_SASHA) == MAP_SUPERMARKET_BACK_ROOM) && IsPlayerHoldingNothing() == TRUE)
                            {
                                VarSet(VAR_KAREN_INTRODUCTION_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                                JumpToScript(EventScript_0076_NPCEvent_Karen_Introduction);
                            }
                        }
                    }
                }
            }
            FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
        }
        else
        {
            OpenTalkWindow();
            ShowTalkMessage(gText_LocationTransition_EnterSupermarketWithEventDispatch_DoorIsLocked);
            CloseTalkWindow();
        }
    }
}
