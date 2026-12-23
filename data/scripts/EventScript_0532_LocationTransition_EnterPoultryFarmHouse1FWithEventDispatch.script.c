#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0532_LocationTransition_EnterPoultryFarmHouse1FWithEventDispatch.h"

void EventScript_0532_LocationTransition_EnterPoultryFarmHouse1FWithEventDispatch(void)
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
            if (VarGet(VAR_RICK_AND_POPURI_SICK_LILLIA_FOLLOWUP_STATE) == TRUE)
            {
                var_0 = FALSE;
            }
            else
            {
                if (var_1 == SEASON_WINTER && var_2 == DAY_24)
                {
                    if (VarGet(VAR_FESTIVAL_STARRY_NIGHT_HOST_INDEX) == STARRY_NIGHT_HOST_POPURI_HOUSEHOLD || VarGet(VAR_FESTIVAL_STARRY_NIGHT_HOST_INDEX) == STARRY_NIGHT_HOST_RICK)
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
                    if (VarGet(VAR_POPURI_KAI_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_POPURI_KAI_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
                    {
                        if (GetEntityMapId(ENTITY_LILLIA) == MAP_POULTRY_FARM_HOUSE_1F)
                        {
                            if (GetNpcFriendship(ENTITY_LILLIA) <= 100)
                            {
                                if (var_4 >= 11 && var_4 < 19)
                                {
                                    var_0 = TRUE;
                                }
                            }
                            else
                            {
                                if (GetNpcFriendship(ENTITY_LILLIA) > 100)
                                {
                                    if (var_4 >= 8 && var_4 < 20)
                                    {
                                        var_0 = TRUE;
                                    }
                                    if (GetNpcFriendship(ENTITY_LILLIA) > 200)
                                    {
                                        if (var_4 >= 6 && var_4 < 22)
                                        {
                                            var_0 = TRUE;
                                        }
                                    }
                                }
                            }
                        }
                    }
                    else
                    {
                        if (VarGet(VAR_POPURI_AND_KAI_RIVAL_WEDDING_ROUTING_STATE) == TRUE || VarGet(VAR_POPURI_KAI_WEDDING_MISSED) == TRUE || (VarGet(VAR_RICK_AND_KAREN_RIVAL_WEDDING_ROUTING_STATE) == TRUE || VarGet(VAR_RICK_KAREN_WEDDING_MISSED) == TRUE))
                        {
                            var_0 = FALSE;
                        }
                        else
                        {
                            if (VarGet(VAR_DAY_OF_WEEK) == DAY_OF_WEEK_SUNDAY)
                            {
                                if (GetEntityMapId(ENTITY_RICK) == MAP_POULTRY_FARM_HOUSE_1F)
                                {
                                    if (GetNpcFriendship(ENTITY_RICK) <= 100)
                                    {
                                        if (var_4 >= 11 && var_4 < 19)
                                        {
                                            var_0 = TRUE;
                                        }
                                    }
                                    else
                                    {
                                        if (GetNpcFriendship(ENTITY_RICK) > 100)
                                        {
                                            if (var_4 >= 8 && var_4 < 20)
                                            {
                                                var_0 = TRUE;
                                            }
                                            if (GetNpcFriendship(ENTITY_RICK) > 200)
                                            {
                                                if (var_4 >= 6 && var_4 < 22)
                                                {
                                                    var_0 = TRUE;
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                            else
                            {
                                if (GetEntityMapId(ENTITY_POPURI) == MAP_POULTRY_FARM_HOUSE_1F)
                                {
                                    if (GetNpcFriendship(ENTITY_POPURI) <= 100)
                                    {
                                        if (var_4 >= 11 && var_4 < 19)
                                        {
                                            var_0 = TRUE;
                                        }
                                    }
                                    else
                                    {
                                        if (GetNpcFriendship(ENTITY_POPURI) > 100)
                                        {
                                            if (var_4 >= 8 && var_4 < 20)
                                            {
                                                var_0 = TRUE;
                                            }
                                            if (GetNpcFriendship(ENTITY_POPURI) > 200)
                                            {
                                                if (var_4 >= 6 && var_4 < 22)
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
            }
        }
        if (var_0 == TRUE)
        {
            PlaySoundSequence(AUDIO_START, AUDIO_SFX_OPEN_DOOR);
            FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
            ChangeMap(MAP_POULTRY_FARM_HOUSE_1F, X(120), Y(208));
            SetEntityPosition(ENTITY_PLAYER, X(120), Y(208), FACING_UP);
            if (var_1 == SEASON_WINTER && var_2 == DAY_24 && var_4 >= 18)
            {
                if (VarGet(VAR_FESTIVAL_STARRY_NIGHT_HOST_INDEX) == STARRY_NIGHT_HOST_POPURI_HOUSEHOLD)
                {
                    JumpToScript(EventScript_1382_FestivalEvent_StarryNight_WithPopuriFamily);
                }
                if (VarGet(VAR_FESTIVAL_STARRY_NIGHT_HOST_INDEX) == STARRY_NIGHT_HOST_RICK)
                {
                    JumpToScript(EventScript_1388_FestivalEvent_StarryNight_WithRickFamily);
                }
            }
            else
            {
                if (VarGet(VAR_RICK_BLACK_HEART_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && var_5 == WEATHER_SUNNY && (var_3 == DAY_OF_WEEK_MONDAY || var_3 == DAY_OF_WEEK_WEDNESDAY || var_3 == DAY_OF_WEEK_FRIDAY) && (var_4 >= 11 && var_4 < 13) && GetEntityMapId(ENTITY_LILLIA) == MAP_POULTRY_FARM_HOUSE_1F && GetEntityMapId(ENTITY_RICK) == MAP_POULTRY_FARM_HOUSE_1F && IsPlayerHoldingNothing() == TRUE)
                {
                    VarSet(VAR_RICK_BLACK_HEART_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                    JumpToScript(EventScript_0016_LoveEvent_Rick_01_BlackHeart_ReceiveSpaBoiledEgg);
                }
                else
                {
                    if (VarGet(VAR_RICK_BLACK_HEART_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED && VarGet(VAR_RICK_PURPLE_HEART_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && var_5 == WEATHER_SUNNY && (var_3 == DAY_OF_WEEK_TUESDAY || var_3 == DAY_OF_WEEK_THURSDAY || var_3 == DAY_OF_WEEK_SATURDAY) && (var_4 >= 11 && var_4 < 13) && GetEntityMapId(ENTITY_LILLIA) == MAP_POULTRY_FARM_HOUSE_1F && GetEntityMapId(ENTITY_RICK) == MAP_POULTRY_FARM_HOUSE_1F && GetMarriageCandidateLove(ENTITY_RICK) >= LOVE_HEART_PURPLE_MIN && IsPlayerHoldingNothing() == TRUE)
                    {
                        VarSet(VAR_RICK_PURPLE_HEART_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                        JumpToScript(EventScript_0020_LoveEvent_Rick_02_PurpleHeart_AnswerEggHatchingQuiz);
                    }
                    else
                    {
                        if (VarGet(VAR_RICK_PURPLE_HEART_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED && VarGet(VAR_RICK_BLUE_HEART_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && var_5 == WEATHER_SUNNY && (var_3 == DAY_OF_WEEK_MONDAY || var_3 == DAY_OF_WEEK_WEDNESDAY || var_3 == DAY_OF_WEEK_FRIDAY || var_3 == DAY_OF_WEEK_SATURDAY) && (var_4 >= 11 && var_4 < 13) && GetEntityMapId(ENTITY_LILLIA) == MAP_POULTRY_FARM_HOUSE_1F && GetEntityMapId(ENTITY_RICK) == MAP_POULTRY_FARM_HOUSE_1F && IsPlayerHoldingNothing() == TRUE && GetMarriageCandidateLove(ENTITY_RICK) >= LOVE_HEART_BLUE_MIN && (VarGet(VAR_PLAYER_RUCKSACK_UPGRADE_LEVEL) == RUCKSACK_UPGRADE_LARGE || VarGet(VAR_FARMHOUSE_HAS_SHELF) == TRUE) && VarGet(VAR_RICK_PROPOSAL_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_KAI_PROPOSAL_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_CLIFF_PROPOSAL_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_GRAY_PROPOSAL_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_DOCTOR_PROPOSAL_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_KAPPA_PROPOSAL_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_WON_PROPOSAL_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_GOURMET_PROPOSAL_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_RICK_KAREN_RIVAL_EVENT_4_STATE) == EVENT_LIFECYCLE_NOT_STARTED)
                        {
                            VarSet(VAR_RICK_BLUE_HEART_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                            JumpToScript(EventScript_0024_LoveEvent_Rick_03_BlueHeart_DiscussFatherAndReceiveWatch);
                        }
                        else
                        {
                            if (VarGet(VAR_POPURI_KAI_RIVAL_EVENT_3_STATE) == EVENT_LIFECYCLE_COMPLETED && VarGet(VAR_POPURI_KAI_RIVAL_EVENT_4_STATE) == EVENT_LIFECYCLE_NOT_STARTED && var_6 >= 4 && var_1 == SEASON_SUMMER && (var_3 == DAY_OF_WEEK_TUESDAY || var_3 == DAY_OF_WEEK_THURSDAY || var_3 == DAY_OF_WEEK_SATURDAY) && var_5 == WEATHER_SUNNY && (var_4 >= 9 && var_4 < 19) && VarGet(VAR_KAI_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && VarGet(VAR_POPURI_KAI_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_POPURI_KAI_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && VarGet(VAR_KAI_PROPOSAL_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && GetMarriageCandidateLove(ENTITY_KAI) < LOVE_HEART_RED_MIN && GetEntityMapId(ENTITY_LILLIA) == MAP_POULTRY_FARM_HOUSE_1F && GetEntityMapId(ENTITY_RICK) == MAP_POULTRY_FARM_HOUSE_1F && GetEntityMapId(ENTITY_POPURI) == MAP_POULTRY_FARM_HOUSE_1F)
                            {
                                VarSet(VAR_POPURI_KAI_RIVAL_EVENT_4_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                                JumpToScript(EventScript_0962_RivalEvent_PopuriAndKai_04_OrangeHeart_LilliasApproval);
                            }
                            else
                            {
                                if (VarGet(VAR_RICK_AND_POPURI_RUSH_TO_SICK_LILLIA_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && var_1 == SEASON_SUMMER && (var_4 >= 10 && var_4 < 13) && VarGet(VAR_POPURI_KAI_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_POPURI_KAI_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && VarGet(VAR_RICK_KAREN_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_RICK_KAREN_WEDDING_POPURI_INTRO_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_RICK_KAREN_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && VarGet(VAR_RICK_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && GetNpcFriendship(ENTITY_LILLIA) >= 100 && GetEntityMapId(ENTITY_LILLIA) == MAP_POULTRY_FARM_HOUSE_1F && GetEntityMapId(ENTITY_RICK) == MAP_POULTRY_FARM_HOUSE_1F && GetEntityMapId(ENTITY_POPURI) == MAP_POULTRY_FARM_HOUSE_1F && HasMetNpc(ENTITY_LILLIA) == TRUE)
                                {
                                    VarSet(VAR_RICK_AND_POPURI_RUSH_TO_SICK_LILLIA_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                                    JumpToScript(EventScript_0704_NPCEvent_RickAndPopuri_RushToSickLillia);
                                }
                                else
                                {
                                    if (VarGet(VAR_LILLIA_READS_RODS_LETTER_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && var_6 >= 3 && var_1 == SEASON_SUMMER && !(var_3 == DAY_OF_WEEK_SUNDAY || var_3 == DAY_OF_WEEK_TUESDAY) && (var_4 >= 10 && var_4 < 13) && VarGet(VAR_POPURI_KAI_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_POPURI_KAI_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && VarGet(VAR_RICK_KAREN_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_RICK_KAREN_WEDDING_POPURI_INTRO_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_RICK_KAREN_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && VarGet(VAR_RICK_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && GetNpcFriendship(ENTITY_LILLIA) >= 200 && GetEntityMapId(ENTITY_LILLIA) == MAP_POULTRY_FARM_HOUSE_1F && (GetEntityMapId(ENTITY_RICK) == MAP_POULTRY_FARM_HOUSE_1F || GetEntityMapId(ENTITY_RICK) == MAP_POULTRY_FARM_HOUSE_2F) && GetEntityMapId(ENTITY_POPURI) == MAP_POULTRY_FARM_HOUSE_1F && HasMetNpc(ENTITY_LILLIA) == TRUE)
                                    {
                                        VarSet(VAR_LILLIA_READS_RODS_LETTER_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                                        JumpToScript(EventScript_0708_NPCEvent_Lillia_ReadsRodsLetter);
                                    }
                                    else
                                    {
                                        if (VarGet(VAR_KAREN_COMFORTS_LONELY_RICK_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && var_1 != SEASON_SUMMER && (var_4 >= 16 && var_4 < 19) && (VarGet(VAR_POPURI_KAI_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_POPURI_KAI_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED) && (VarGet(VAR_RICK_KAREN_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_RICK_KAREN_WEDDING_POPURI_INTRO_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_RICK_KAREN_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED) && GetEntityMapId(ENTITY_RICK) == MAP_POULTRY_FARM_HOUSE_1F && GetEntityMapId(ENTITY_KAREN) == MAP_POULTRY_FARM_HOUSE_1F)
                                        {
                                            VarSet(VAR_KAREN_COMFORTS_LONELY_RICK_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                                            JumpToScript(EventScript_0713_NPCEvent_Karen_ComfortsLonelyRick);
                                        }
                                        else
                                        {
                                            if (VarGet(VAR_ZACK_VISITS_SICK_LILLIA_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && var_6 >= 4 && var_5 == WEATHER_SUNNY && var_1 == SEASON_SUMMER && var_3 == DAY_OF_WEEK_SUNDAY && (var_4 >= 11 && var_4 < 13) && HasMetNpc(ENTITY_ZACK) == TRUE)
                                            {
                                                VarSet(VAR_ZACK_VISITS_SICK_LILLIA_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                                                JumpToScript(EventScript_0813_NPCEvent_Zack_VisitsSickLillia);
                                            }
                                            else
                                            {
                                                if (VarGet(VAR_LILLIA_AND_SASHA_REMINISCE_ABOUT_JEFFS_MARRIAGE_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && var_3 == DAY_OF_WEEK_TUESDAY && (var_4 >= 10 && var_4 < 13) && GetNpcFriendship(ENTITY_SASHA) >= 170 && GetEntityMapId(ENTITY_SASHA) == MAP_POULTRY_FARM_HOUSE_1F && HasMetNpc(ENTITY_LILLIA) == TRUE && HasMetNpc(ENTITY_SASHA) == TRUE)
                                                {
                                                    VarSet(VAR_LILLIA_AND_SASHA_REMINISCE_ABOUT_JEFFS_MARRIAGE_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                                                    JumpToScript(EventScript_0769_NPCEvent_LilliaAndSasha_ReminisceAboutJeffsMarriage);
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
            FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
        }
        else
        {
            OpenTalkWindow();
            ShowTalkMessage(gText_LocationTransition_EnterPoultryFarmHouse1FWithEventDispatch_DoorIsLocked);
            CloseTalkWindow();
        }
    }
}
