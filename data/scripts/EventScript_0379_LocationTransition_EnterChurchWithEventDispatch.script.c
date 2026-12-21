#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0379_LocationTransition_EnterChurchWithEventDispatch.h"

void EventScript_0379_LocationTransition_EnterChurchWithEventDispatch(void)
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
        if (var_1 == SEASON_SPRING && var_2 == DAY_01 || var_1 == SEASON_SPRING && var_2 == DAY_18 || var_1 == SEASON_SPRING && var_2 == DAY_22 || var_1 == SEASON_SUMMER && var_2 == DAY_01 || var_1 == SEASON_SUMMER && var_2 == DAY_07 || var_1 == SEASON_SUMMER && var_2 == DAY_24 || var_1 == SEASON_SUMMER && var_2 == DAY_20 || var_1 == SEASON_FALL && var_2 == DAY_03 || var_1 == SEASON_FALL && var_2 == DAY_09 || var_1 == SEASON_FALL && var_2 == DAY_13 || var_1 == SEASON_FALL && var_2 == DAY_18 || var_1 == SEASON_FALL && var_2 == DAY_21 || var_1 == SEASON_WINTER && var_2 == DAY_24 || var_1 == SEASON_WINTER && var_2 == DAY_30)
        {
            var_0 = FALSE;
        }
        else
        {
            if (VarGet(VAR_RICK_AND_KAREN_RIVAL_WEDDING_ROUTING_STATE) == TRUE || VarGet(VAR_RICK_KAREN_WEDDING_MISSED) == TRUE || (VarGet(VAR_POPURI_AND_KAI_RIVAL_WEDDING_ROUTING_STATE) == TRUE || VarGet(VAR_POPURI_KAI_WEDDING_MISSED) == TRUE) || (VarGet(VAR_ANN_AND_CLIFF_RIVAL_WEDDING_ROUTING_STATE) == TRUE || VarGet(VAR_ANN_CLIFF_WEDDING_MISSED) == TRUE) || (VarGet(VAR_MARY_AND_GRAY_RIVAL_WEDDING_ROUTING_STATE) == TRUE || VarGet(VAR_MARY_GRAY_WEDDING_MISSED) == TRUE) || (VarGet(VAR_ELLI_AND_DOCTOR_RIVAL_WEDDING_ROUTING_STATE) == TRUE || VarGet(VAR_ELLI_DOCTOR_WEDDING_MISSED) == TRUE))
            {
                var_0 = TRUE;
            }
            else
            {
                if (GetNpcFriendship(ENTITY_CARTER) <= 100)
                {
                    if (var_4 >= 10 && var_4 < 19)
                    {
                        var_0 = TRUE;
                    }
                }
                else
                {
                    if (GetNpcFriendship(ENTITY_CARTER) > 100)
                    {
                        if (var_4 >= 8 && var_4 < 20)
                        {
                            var_0 = TRUE;
                        }
                        if (GetNpcFriendship(ENTITY_CARTER) > 200)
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
        if (var_0 == TRUE)
        {
            PlaySoundSequence(AUDIO_START, AUDIO_SFX_OPEN_DOOR);
            FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
            ChangeMap(MAP_CHURCH, X(184), Y(320));
            SetEntityPosition(ENTITY_PLAYER, X(184), Y(320), FACING_UP);
            if (VarGet(VAR_RICK_AND_KAREN_RIVAL_WEDDING_ROUTING_STATE) == TRUE || VarGet(VAR_RICK_KAREN_WEDDING_MISSED) == TRUE)
            {
                JumpToScript(EventScript_0947_RivalMarriageEvent_RickAndKaren_05_Wedding_AttendanceChoice);
            }
            else
            {
                if (VarGet(VAR_POPURI_AND_KAI_RIVAL_WEDDING_ROUTING_STATE) == TRUE || VarGet(VAR_POPURI_KAI_WEDDING_MISSED) == TRUE)
                {
                    JumpToScript(EventScript_0967_RivalMarriageEvent_PopuriAndKai_05_Wedding_AttendanceChoice);
                }
                else
                {
                    if (VarGet(VAR_ANN_AND_CLIFF_RIVAL_WEDDING_ROUTING_STATE) == TRUE || VarGet(VAR_ANN_CLIFF_WEDDING_MISSED) == TRUE)
                    {
                        JumpToScript(EventScript_0987_RivalMarriageEvent_AnnAndCliff_05_Wedding_AttendanceChoice);
                    }
                    else
                    {
                        if (VarGet(VAR_MARY_AND_GRAY_RIVAL_WEDDING_ROUTING_STATE) == TRUE || VarGet(VAR_MARY_GRAY_WEDDING_MISSED) == TRUE)
                        {
                            JumpToScript(EventScript_1005_RivalMarriageEvent_MaryAndGray_05_Wedding_AttendanceChoice);
                        }
                        else
                        {
                            if (VarGet(VAR_ELLI_AND_DOCTOR_RIVAL_WEDDING_ROUTING_STATE) == TRUE || VarGet(VAR_ELLI_DOCTOR_WEDDING_MISSED) == TRUE)
                            {
                                JumpToScript(EventScript_1025_RivalMarriageEvent_ElliAndDoctor_05_Wedding_AttendanceChoice);
                            }
                            else
                            {
                                if (VarGet(VAR_CLIFF_BLACK_HEART_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && (var_3 == DAY_OF_WEEK_TUESDAY || var_3 == DAY_OF_WEEK_THURSDAY) && IsPlayerHoldingNothing() == TRUE && GetEntityMapId(ENTITY_CLIFF) == MAP_CHURCH && GetEntityMapId(ENTITY_CARTER) == MAP_CHURCH)
                                {
                                    VarSet(VAR_CLIFF_BLACK_HEART_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                                    JumpToScript(EventScript_0041_LoveEvent_Cliff_01_BlackHeart_CarterIntroducesCliff);
                                }
                                else
                                {
                                    if (VarGet(VAR_CLIFF_BLACK_HEART_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED && VarGet(VAR_CLIFF_PURPLE_HEART_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && (var_3 == DAY_OF_WEEK_SUNDAY || var_3 == DAY_OF_WEEK_MONDAY || var_3 == DAY_OF_WEEK_WEDNESDAY || var_3 == DAY_OF_WEEK_FRIDAY) && (var_4 >= 15 && var_4 < 19) && GetMarriageCandidateLove(ENTITY_CLIFF) >= LOVE_HEART_PURPLE_MIN && IsPlayerHoldingNothing() == TRUE && GetEntityMapId(ENTITY_CLIFF) == MAP_CHURCH && GetEntityMapId(ENTITY_CARTER) == MAP_CHURCH)
                                    {
                                        VarSet(VAR_CLIFF_PURPLE_HEART_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                                        JumpToScript(EventScript_0042_LoveEvent_Cliff_02_PurpleHeart_HelpPrepareChurchDinner);
                                    }
                                    else
                                    {
                                        if (VarGet(VAR_ANN_CLIFF_RIVAL_EVENT_1_STATE) == EVENT_LIFECYCLE_COMPLETED && VarGet(VAR_ANN_CLIFF_RIVAL_EVENT_2_STATE) == EVENT_LIFECYCLE_NOT_STARTED && !(var_1 == SEASON_FALL) && !(var_3 == DAY_OF_WEEK_SATURDAY) && (var_4 >= 11 && var_4 < 16) && VarGet(VAR_CLIFF_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && VarGet(VAR_ANN_CLIFF_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_ANN_CLIFF_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && VarGet(VAR_CLIFF_PROPOSAL_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && GetMarriageCandidateLove(ENTITY_CLIFF) < LOVE_HEART_GREEN_MIN && GetEntityMapId(ENTITY_CLIFF) == MAP_CHURCH)
                                        {
                                            VarSet(VAR_ANN_CLIFF_RIVAL_EVENT_2_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                                            JumpToScript(EventScript_0976_RivalEvent_AnnAndCliff_02_BlueHeart_ChurchFriendshipRequest);
                                        }
                                        else
                                        {
                                            if (VarGet(VAR_CARTER_CONFESSIONAL_DREAM_PREDICTS_GOOD_FORTUNE_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && var_3 == DAY_OF_WEEK_WEDNESDAY && (var_4 >= 16 && var_4 < 22) && HasMetNpc(ENTITY_CARTER) == TRUE && GetNpcFriendship(ENTITY_CARTER) >= 100)
                                            {
                                                VarSet(VAR_CARTER_CONFESSIONAL_DREAM_PREDICTS_GOOD_FORTUNE_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                                                JumpToScript(EventScript_0786_NPCEvent_Carter_ConfessionalDreamPredictsGoodFortune);
                                            }
                                            else
                                            {
                                                if (VarGet(VAR_CARTER_CHURCH_BACK_DOOR_MUSHROOM_SECRET_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && var_1 == SEASON_FALL && (var_3 == DAY_OF_WEEK_MONDAY || var_3 == DAY_OF_WEEK_WEDNESDAY) && (var_4 >= 16 && var_4 < 22) && HasMetNpc(ENTITY_CARTER) == TRUE && GetNpcFriendship(ENTITY_CARTER) >= 200)
                                                {
                                                    VarSet(VAR_CARTER_CHURCH_BACK_DOOR_MUSHROOM_SECRET_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                                                    JumpToScript(EventScript_0788_NPCEvent_Carter_ChurchBackDoorMushroomSecretChoice);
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
            ShowTalkMessage(gText_LocationTransition_EnterChurchWithEventDispatch_DoorIsLocked);
            CloseTalkWindow();
        }
    }
}
