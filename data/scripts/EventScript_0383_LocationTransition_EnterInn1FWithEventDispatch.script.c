#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0383_LocationTransition_EnterInn1FWithEventDispatch.h"

void EventScript_0383_LocationTransition_EnterInn1FWithEventDispatch(void)
{
    int var_0, var_1, var_2, var_3, var_4, var_5, var_6;
    if (GetEntityFacing(ENTITY_PLAYER) == FACING_UP)
    {
        var_0 = FALSE;
        var_1 = VarGet(VAR_SEASON);
        var_2 = VarGet(VAR_DAY);
        var_4 = VarGet(VAR_HOUR);
        var_3 = VarGet(VAR_DAY_OF_WEEK);
        var_5 = VarGet(VAR_WEATHER_TODAY);
        var_6 = VarGet(VAR_YEAR);
        if (var_1 == SEASON_SPRING && var_2 == DAY_01 || var_1 == SEASON_SPRING && var_2 == DAY_18 || var_1 == SEASON_SPRING && var_2 == DAY_22 || var_1 == SEASON_SUMMER && var_2 == DAY_01 || var_1 == SEASON_SUMMER && var_2 == DAY_07 || var_1 == SEASON_SUMMER && var_2 == DAY_24 || var_1 == SEASON_SUMMER && var_2 == DAY_20 || var_1 == SEASON_FALL && var_2 == DAY_03 || var_1 == SEASON_FALL && var_2 == DAY_09 || var_1 == SEASON_FALL && var_2 == DAY_13 || var_1 == SEASON_FALL && var_2 == DAY_18 || var_1 == SEASON_FALL && var_2 == DAY_21 || var_1 == SEASON_WINTER && var_2 == DAY_30)
        {
            var_0 = FALSE;
        }
        else
        {
            if (var_1 == SEASON_WINTER && var_2 == DAY_24)
            {
                if (VarGet(VAR_FESTIVAL_STARRY_NIGHT_HOST_INDEX) == STARRY_NIGHT_HOST_ANN_HOUSEHOLD)
                {
                    if (var_4 >= 18)
                    {
                        var_0 = TRUE;
                    }
                }
                else
                {
                    if (VarGet(VAR_FESTIVAL_STARRY_NIGHT_HOST_INDEX) == STARRY_NIGHT_HOST_CLIFF && VarGet(VAR_TOLD_CLIFF_ABOUT_GRAPE_HARVEST_JOB) == FALSE)
                    {
                        var_0 = TRUE;
                    }
                    else
                    {
                        var_0 = FALSE;
                    }
                }
            }
            else
            {
                if (VarGet(VAR_ANN_AND_CLIFF_RIVAL_WEDDING_ROUTING_STATE) == TRUE || VarGet(VAR_ANN_CLIFF_WEDDING_MISSED) == TRUE)
                {
                    var_0 = FALSE;
                }
                else
                {
                    if (GetNpcFriendship(ENTITY_DOUG) <= 200)
                    {
                        if (var_4 >= 8 && var_4 < 21)
                        {
                            var_0 = TRUE;
                        }
                    }
                    else
                    {
                        if (var_4 >= 6 && var_4 < 22)
                        {
                            var_0 = TRUE;
                        }
                    }
                }
            }
        }
        if (var_0 == TRUE)
        {
            PlaySoundSequence(AUDIO_START, AUDIO_SFX_OPEN_DOOR);
            FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
            ChangeMap(MAP_INN_1F, X(184), Y(320));
            SetEntityPosition(ENTITY_PLAYER, X(184), Y(320), FACING_UP);
            if (var_1 == SEASON_WINTER && var_2 == DAY_24 && var_4 >= 18)
            {
                if (VarGet(VAR_FESTIVAL_STARRY_NIGHT_HOST_INDEX) == STARRY_NIGHT_HOST_ANN_HOUSEHOLD)
                {
                    JumpToScript(EventScript_1385_FestivalEvent_StarryNight_WithAnnFamily);
                }
                if (VarGet(VAR_FESTIVAL_STARRY_NIGHT_HOST_INDEX) == STARRY_NIGHT_HOST_CLIFF)
                {
                    JumpToScript(EventScript_1384_FestivalEvent_StarryNight_WithCliff);
                }
            }
            if (VarGet(VAR_ANN_INTRODUCTION_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && !(var_3 == DAY_OF_WEEK_MONDAY || var_3 == DAY_OF_WEEK_SATURDAY) && (var_4 >= 10 && var_4 < 13) && VarGet(VAR_ANN_CLIFF_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_ANN_CLIFF_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && (GetEntityMapId(ENTITY_DOUG) == MAP_INN_1F || GetEntityMapId(ENTITY_DOUG) == MAP_INN_BACK_ROOM || GetEntityMapId(ENTITY_DOUG) == MAP_INN_2F) && (GetEntityMapId(ENTITY_ANN) == MAP_INN_1F || GetEntityMapId(ENTITY_ANN) == MAP_INN_BACK_ROOM || GetEntityMapId(ENTITY_ANN) == MAP_INN_2F) && IsPlayerHoldingNothing() == TRUE)
            {
                VarSet(VAR_ANN_INTRODUCTION_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                JumpToScript(EventScript_0080_NPCEvent_Ann_Introduction);
            }
            else
            {
                if (VarGet(VAR_RICK_BLUE_HEART_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED && VarGet(VAR_RICK_YELLOW_HEART_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && (var_3 == DAY_OF_WEEK_TUESDAY || var_3 == DAY_OF_WEEK_WEDNESDAY || var_3 == DAY_OF_WEEK_FRIDAY) && (var_4 >= 19 && var_4 < 22) && GetEntityMapId(ENTITY_RICK) == MAP_INN_1F && GetEntityMapId(ENTITY_ANN) == MAP_INN_1F && GetMarriageCandidateLove(ENTITY_RICK) >= LOVE_HEART_YELLOW_MIN && IsPlayerHoldingNothing() == TRUE && VarGet(VAR_RICK_PROPOSAL_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_KAI_PROPOSAL_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_CLIFF_PROPOSAL_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_GRAY_PROPOSAL_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_DOCTOR_PROPOSAL_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_KAPPA_PROPOSAL_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_WON_PROPOSAL_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_GOURMET_PROPOSAL_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_RICK_KAREN_RIVAL_EVENT_4_STATE) == EVENT_LIFECYCLE_NOT_STARTED)
                {
                    VarSet(VAR_RICK_YELLOW_HEART_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                    JumpToScript(EventScript_0028_LoveEvent_Rick_04_YellowHeart_ShareDrinkAndEscortHome);
                }
                else
                {
                    if (VarGet(VAR_ANN_CLIFF_RIVAL_EVENT_2_STATE) == EVENT_LIFECYCLE_COMPLETED && VarGet(VAR_ANN_CLIFF_RIVAL_EVENT_3_STATE) == EVENT_LIFECYCLE_NOT_STARTED && var_6 >= 2 && var_3 == DAY_OF_WEEK_SATURDAY && (var_4 >= 10 && var_4 < 13) && VarGet(VAR_CLIFF_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && VarGet(VAR_ANN_CLIFF_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_ANN_CLIFF_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && VarGet(VAR_CLIFF_PROPOSAL_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && GetMarriageCandidateLove(ENTITY_CLIFF) < LOVE_HEART_YELLOW_MIN && (GetEntityMapId(ENTITY_DOUG) == MAP_INN_1F || GetEntityMapId(ENTITY_DOUG) == MAP_INN_BACK_ROOM || GetEntityMapId(ENTITY_DOUG) == MAP_INN_2F) && (GetEntityMapId(ENTITY_CLIFF) == MAP_INN_1F || GetEntityMapId(ENTITY_CLIFF) == MAP_INN_BACK_ROOM || GetEntityMapId(ENTITY_CLIFF) == MAP_INN_2F) && (GetEntityMapId(ENTITY_ANN) == MAP_INN_1F || GetEntityMapId(ENTITY_ANN) == MAP_INN_BACK_ROOM || GetEntityMapId(ENTITY_ANN) == MAP_INN_2F))
                    {
                        VarSet(VAR_ANN_CLIFF_RIVAL_EVENT_3_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                        JumpToScript(EventScript_0979_RivalEvent_AnnAndCliff_03_GreenHeart_InnResidencyInvitation);
                    }
                    else
                    {
                        if (VarGet(VAR_BARLEY_AND_DOUG_DISCUSS_JOANNAS_PHONE_CALL_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && var_6 >= 2 && var_5 == WEATHER_SUNNY && var_3 == DAY_OF_WEEK_FRIDAY && (var_4 >= 16 && var_4 < 19) && GetNpcFriendship(ENTITY_BARLEY) >= 100 && (GetEntityMapId(ENTITY_DOUG) == MAP_INN_1F || GetEntityMapId(ENTITY_DOUG) == MAP_INN_BACK_ROOM))
                        {
                            VarSet(VAR_BARLEY_AND_DOUG_DISCUSS_JOANNAS_PHONE_CALL_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                            JumpToScript(EventScript_0719_NPCEvent_BarleyAndDoug_DiscussJoannasPhoneCall);
                        }
                        else
                        {
                            if (VarGet(VAR_BARLEY_AND_DOUG_DISCUSS_JOANNAS_PHONE_CALL_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED && VarGet(VAR_MAY_PHONE_CALL_WITH_JOANNA_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && var_6 >= 3 && var_5 == WEATHER_SUNNY && var_3 == DAY_OF_WEEK_WEDNESDAY && (var_4 >= 16 && var_4 < 19) && GetNpcFriendship(ENTITY_MAY) >= 200 && (GetEntityMapId(ENTITY_DOUG) == MAP_INN_1F || GetEntityMapId(ENTITY_DOUG) == MAP_INN_BACK_ROOM))
                            {
                                VarSet(VAR_MAY_PHONE_CALL_WITH_JOANNA_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                                JumpToScript(EventScript_0720_NPCEvent_May_PhoneCallWithJoanna);
                            }
                            else
                            {
                                if (VarGet(VAR_KAREN_AND_DUKE_DRINKING_CONTEST_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && var_3 == DAY_OF_WEEK_SUNDAY && (var_4 >= 19 && var_4 < 22) && HasMetNpc(ENTITY_KAREN) == TRUE && VarGet(VAR_RICK_KAREN_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_RICK_KAREN_WEDDING_POPURI_INTRO_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_RICK_KAREN_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && VarGet(VAR_RICK_KAREN_RIVAL_EVENT_4_STATE) == EVENT_LIFECYCLE_NOT_STARTED && GetNpcFriendship(ENTITY_KAREN) >= 100 && GetEntityMapId(ENTITY_DUKE) == MAP_INN_1F && GetEntityMapId(ENTITY_KAREN) == MAP_INN_1F && (GetEntityMapId(ENTITY_DOUG) == MAP_INN_1F || GetEntityMapId(ENTITY_DOUG) == MAP_INN_BACK_ROOM))
                                {
                                    VarSet(VAR_KAREN_AND_DUKE_DRINKING_CONTEST_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                                    JumpToScript(EventScript_0772_NPCEvent_KarenAndDuke_DrinkingContestAndDebtSettlement);
                                }
                                else
                                {
                                    if (VarGet(VAR_DOUG_AND_DUKE_ARGUMENT_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && var_3 == DAY_OF_WEEK_SATURDAY && (var_4 >= 13 && var_4 < 16) && VarGet(VAR_ANN_CLIFF_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_ANN_CLIFF_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && GetNpcFriendship(ENTITY_ANN) >= 100 && HasMetNpc(ENTITY_DUKE) == TRUE && HasMetNpc(ENTITY_ANN) == TRUE && HasMetNpc(ENTITY_HARRIS) == TRUE && HasMetNpc(ENTITY_THOMAS) == TRUE && HasMetNpc(ENTITY_DOUG) == TRUE && GetEntityMapId(ENTITY_DUKE) == MAP_INN_1F && (GetEntityMapId(ENTITY_ANN) == MAP_INN_1F || GetEntityMapId(ENTITY_ANN) == MAP_INN_BACK_ROOM) && GetEntityMapId(ENTITY_HARRIS) == MAP_INN_1F && GetEntityMapId(ENTITY_THOMAS) == MAP_INN_1F && (GetEntityMapId(ENTITY_DOUG) == MAP_INN_1F || GetEntityMapId(ENTITY_DOUG) == MAP_INN_BACK_ROOM))
                                    {
                                        VarSet(VAR_DOUG_AND_DUKE_ARGUMENT_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                                        JumpToScript(EventScript_0795_NPCEvent_DougAndDuke_ArgumentChoice);
                                    }
                                    else
                                    {
                                        if (VarGet(VAR_ANN_AND_CLIFF_SIBLING_COMPARISON_ARGUMENT_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && var_5 == WEATHER_RAIN && (var_4 >= 6 && var_4 < 8) && (VarGet(VAR_ANN_CLIFF_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_ANN_CLIFF_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED))
                                        {
                                            VarSet(VAR_ANN_AND_CLIFF_SIBLING_COMPARISON_ARGUMENT_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                                            JumpToScript(EventScript_0803_RivalMarriageEvent_AnnAndCliff_06_SiblingComparisonArgument);
                                        }
                                    }
                                }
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
            ShowTalkMessage(gText_LocationTransition_EnterInn1FWithEventDispatch_DoorIsLocked);
            CloseTalkWindow();
        }
    }
}
