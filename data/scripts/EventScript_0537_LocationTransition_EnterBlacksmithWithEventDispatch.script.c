#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0537_LocationTransition_EnterBlacksmithWithEventDispatch.h"

void EventScript_0537_LocationTransition_EnterBlacksmithWithEventDispatch(void)
{
    int var_0, var_1, var_2, var_3, var_4;
    if (GetEntityFacing(ENTITY_PLAYER) == FACING_UP)
    {
        var_0 = FALSE;
        var_1 = VarGet(VAR_SEASON);
        var_2 = VarGet(VAR_DAY);
        var_3 = VarGet(VAR_HOUR);
        var_4 = VarGet(VAR_DAY_OF_WEEK);
        if (var_1 == SEASON_SPRING && var_2 == DAY_01 || var_1 == SEASON_SPRING && var_2 == DAY_18 || var_1 == SEASON_SPRING && var_2 == DAY_22 || var_1 == SEASON_SUMMER && var_2 == DAY_01 || var_1 == SEASON_SUMMER && var_2 == DAY_07 || var_1 == SEASON_SUMMER && var_2 == DAY_24 || var_1 == SEASON_SUMMER && var_2 == DAY_20 || var_1 == SEASON_FALL && var_2 == DAY_03 || var_1 == SEASON_FALL && var_2 == DAY_09 || var_1 == SEASON_FALL && var_2 == DAY_13 || var_1 == SEASON_FALL && var_2 == DAY_18 || var_1 == SEASON_FALL && var_2 == DAY_21 || var_1 == SEASON_WINTER && var_2 == DAY_30)
        {
            var_0 = FALSE;
        }
        else
        {
            if (var_1 == SEASON_WINTER && var_2 == DAY_24)
            {
                if (VarGet(VAR_FESTIVAL_STARRY_NIGHT_HOST_INDEX) == STARRY_NIGHT_HOST_GRAY)
                {
                    if (var_3 >= 18)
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
                if (VarGet(VAR_MARY_AND_GRAY_RIVAL_WEDDING_ROUTING_STATE) == TRUE || VarGet(VAR_MARY_GRAY_WEDDING_MISSED) == TRUE)
                {
                    var_0 = FALSE;
                }
                else
                {
                    if (GetEntityMapId(ENTITY_SAIBARA) == MAP_BLACKSMITH)
                    {
                        if (GetNpcFriendship(ENTITY_SAIBARA) <= 100)
                        {
                            if (var_3 >= 10 && var_3 < 19)
                            {
                                if (GetBlacksmithOrderId() == BLACKSMITH_ORDER_NONE)
                                {
                                    var_0 = TRUE;
                                }
                                else
                                {
                                    if (IsBlacksmithOrderReady())
                                    {
                                        var_0 = TRUE;
                                    }
                                    else
                                    {
                                        var_0 = FALSE;
                                    }
                                }
                            }
                        }
                        else
                        {
                            if (GetNpcFriendship(ENTITY_SAIBARA) > 100)
                            {
                                if (var_3 >= 8 && var_3 < 20)
                                {
                                    if (GetBlacksmithOrderId() == BLACKSMITH_ORDER_NONE)
                                    {
                                        var_0 = TRUE;
                                    }
                                    else
                                    {
                                        if (IsBlacksmithOrderReady())
                                        {
                                            var_0 = TRUE;
                                        }
                                        else
                                        {
                                            var_0 = FALSE;
                                        }
                                    }
                                }
                                if (GetNpcFriendship(ENTITY_SAIBARA) > 200)
                                {
                                    if (var_3 >= 6 && var_3 < 22)
                                    {
                                        if (GetBlacksmithOrderId() == BLACKSMITH_ORDER_NONE)
                                        {
                                            var_0 = TRUE;
                                        }
                                        else
                                        {
                                            if (IsBlacksmithOrderReady())
                                            {
                                                var_0 = TRUE;
                                            }
                                            else
                                            {
                                                var_0 = FALSE;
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
            ChangeMap(MAP_BLACKSMITH, X(120), Y(208));
            SetEntityPosition(ENTITY_PLAYER, X(120), Y(208), FACING_UP);
            if (var_1 == SEASON_WINTER && var_2 == DAY_24 && var_3 >= 18)
            {
                if (VarGet(VAR_FESTIVAL_STARRY_NIGHT_HOST_INDEX) == STARRY_NIGHT_HOST_GRAY)
                {
                    JumpToScript(EventScript_1391_FestivalEvent_StarryNight_WithGray);
                }
            }
            if (VarGet(VAR_GRAY_BLACK_HEART_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && (var_4 == DAY_OF_WEEK_SUNDAY || var_4 == DAY_OF_WEEK_TUESDAY || var_4 == DAY_OF_WEEK_FRIDAY || var_4 == DAY_OF_WEEK_SATURDAY) && (var_3 >= 10 && var_3 < 13) && IsPlayerHoldingNothing() == TRUE && GetEntityMapId(ENTITY_GRAY) == MAP_BLACKSMITH && GetEntityMapId(ENTITY_SAIBARA) == MAP_BLACKSMITH)
            {
                VarSet(VAR_GRAY_BLACK_HEART_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                JumpToScript(EventScript_0049_LoveEvent_Gray_01_BlackHeart_EncourageBlacksmithTraining);
            }
            else
            {
                if (VarGet(VAR_GRAY_BLUE_HEART_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED && VarGet(VAR_GRAY_YELLOW_HEART_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && var_4 == DAY_OF_WEEK_MONDAY && (var_3 >= 10 && var_3 < 13) && GetMarriageCandidateLove(ENTITY_GRAY) >= LOVE_HEART_YELLOW_MIN && IsPlayerHoldingNothing() == TRUE && VarGet(VAR_RICK_PROPOSAL_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_KAI_PROPOSAL_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_CLIFF_PROPOSAL_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_GRAY_PROPOSAL_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_DOCTOR_PROPOSAL_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_KAPPA_PROPOSAL_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_WON_PROPOSAL_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_GOURMET_PROPOSAL_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_MARY_GRAY_RIVAL_EVENT_4_STATE) == EVENT_LIFECYCLE_NOT_STARTED && GetEntityMapId(ENTITY_GRAY) == MAP_BLACKSMITH && GetEntityMapId(ENTITY_SAIBARA) == MAP_BLACKSMITH)
                {
                    VarSet(VAR_GRAY_YELLOW_HEART_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                    JumpToScript(EventScript_0055_LoveEvent_Gray_04_YellowHeart_PromiseToStayInTown);
                }
                else
                {
                    if (VarGet(VAR_MARY_GRAY_RIVAL_EVENT_1_STATE) == EVENT_LIFECYCLE_NOT_STARTED && var_4 != DAY_OF_WEEK_MONDAY && (var_3 >= 10 && var_3 < 13) && VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && VarGet(VAR_MARY_GRAY_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_MARY_GRAY_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && VarGet(VAR_GRAY_PROPOSAL_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && GetMarriageCandidateLove(ENTITY_GRAY) < LOVE_HEART_PURPLE_MIN && GetEntityMapId(ENTITY_GRAY) == MAP_BLACKSMITH && HasMetNpc(ENTITY_MARY) == TRUE && HasMetNpc(ENTITY_GRAY) == TRUE && GetEntityMapId(ENTITY_SAIBARA) == MAP_BLACKSMITH)
                    {
                        VarSet(VAR_MARY_GRAY_RIVAL_EVENT_1_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                        JumpToScript(EventScript_0994_RivalEvent_MaryAndGray_01_BlackHeart_BlacksmithHandInjury);
                    }
                }
            }
            FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
        }
        else
        {
            OpenTalkWindow();
            ShowTalkMessage(gText_LocationTransition_EnterBlacksmithWithEventDispatch_DoorIsLocked);
            CloseTalkWindow();
        }
    }
}
