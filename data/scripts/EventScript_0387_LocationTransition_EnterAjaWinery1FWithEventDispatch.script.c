#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0387_LocationTransition_EnterAjaWinery1FWithEventDispatch.h"

void EventScript_0387_LocationTransition_EnterAjaWinery1FWithEventDispatch(void)
{
    int var_0, var_1, var_2, var_3, var_4, var_5, var_6;
    if (GetEntityFacing(ENTITY_PLAYER) == FACING_UP)
    {
        var_0 = FALSE;
        var_1 = VarGet(VAR_SEASON);
        var_2 = VarGet(VAR_DAY);
        var_3 = VarGet(VAR_HOUR);
        var_4 = VarGet(VAR_DAY_OF_WEEK);
        var_5 = VarGet(VAR_WEATHER_TODAY);
        var_6 = VarGet(VAR_YEAR);
        if (var_1 == SEASON_SPRING && var_2 == DAY_01 || var_1 == SEASON_SPRING && var_2 == DAY_18 || var_1 == SEASON_SPRING && var_2 == DAY_22 || var_1 == SEASON_SUMMER && var_2 == DAY_01 || var_1 == SEASON_SUMMER && var_2 == DAY_07 || var_1 == SEASON_SUMMER && var_2 == DAY_24 || var_1 == SEASON_SUMMER && var_2 == DAY_20 || var_1 == SEASON_FALL && var_2 == DAY_03 || var_1 == SEASON_FALL && var_2 == DAY_09 || var_1 == SEASON_FALL && var_2 == DAY_13 || var_1 == SEASON_FALL && var_2 == DAY_18 || var_1 == SEASON_FALL && var_2 == DAY_21 || var_1 == SEASON_WINTER && var_2 == DAY_24 || var_1 == SEASON_WINTER && var_2 == DAY_30)
        {
            var_0 = FALSE;
        }
        else
        {
            if (VarGet(VAR_ANN_AND_CLIFF_RIVAL_WEDDING_ROUTING_STATE) == TRUE || VarGet(VAR_ANN_CLIFF_WEDDING_MISSED) == TRUE)
            {
                var_0 = FALSE;
            }
            else
            {
                if (GetEntityMapId(ENTITY_MANNA) == MAP_AJA_WINERY_1F)
                {
                    if (GetNpcFriendship(ENTITY_MANNA) <= 100)
                    {
                        if (var_3 >= 10 && var_3 < 19)
                        {
                            var_0 = TRUE;
                        }
                    }
                    else
                    {
                        if (GetNpcFriendship(ENTITY_MANNA) > 100)
                        {
                            if (var_3 >= 8 && var_3 < 20)
                            {
                                var_0 = TRUE;
                            }
                            if (GetNpcFriendship(ENTITY_MANNA) > 200)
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
            ChangeMap(MAP_AJA_WINERY_1F, X(120), Y(208));
            SetEntityPosition(ENTITY_PLAYER, X(120), Y(208), FACING_UP);
            if (var_6 == 1 && VarGet(VAR_DUKE_GRAPE_HARVEST_INVITATION_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED && VarGet(VAR_CLIFF_PERMANENT_WINERY_JOB_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && var_1 == SEASON_FALL && var_2 == DAY_15 && (var_3 >= 10 && var_3 < 15))
            {
                JumpToScript(EventScript_0726_NPCEvent_DukeAndManna_GrapeHarvestJobOffer);
            }
            else
            {
                if (VarGet(VAR_CLIFF_BLUE_HEART_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED && VarGet(VAR_CLIFF_YELLOW_HEART_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && (var_4 == DAY_OF_WEEK_SATURDAY || var_4 == DAY_OF_WEEK_TUESDAY || var_4 == DAY_OF_WEEK_THURSDAY) && (var_3 >= 16 && var_3 < 19) && GetMarriageCandidateLove(ENTITY_CLIFF) >= LOVE_HEART_YELLOW_MIN && GetEntityMapId(ENTITY_DUKE) == MAP_AJA_WINERY_1F && GetEntityMapId(ENTITY_MANNA) == MAP_AJA_WINERY_1F && IsPlayerHoldingNothing() == TRUE && !(var_1 == SEASON_FALL && var_2 == DAY_05) && VarGet(VAR_RICK_PROPOSAL_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_KAI_PROPOSAL_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_CLIFF_PROPOSAL_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_GRAY_PROPOSAL_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_DOCTOR_PROPOSAL_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_KAPPA_PROPOSAL_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_WON_PROPOSAL_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_GOURMET_PROPOSAL_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_ANN_CLIFF_RIVAL_EVENT_4_STATE) == EVENT_LIFECYCLE_NOT_STARTED)
                {
                    VarSet(VAR_CLIFF_YELLOW_HEART_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                    JumpToScript(EventScript_0044_LoveEvent_Cliff_04_YellowHeart_DiscussCliffsFaultsAtWinery);
                }
                else
                {
                    if (VarGet(VAR_DUKE_AND_MANNA_MISSING_JUICE_ARGUMENT_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_TOLD_CLIFF_ABOUT_GRAPE_HARVEST_JOB) == TRUE && var_4 == DAY_OF_WEEK_SATURDAY && (var_3 >= 20 && var_3 < 22) && HasMetNpc(ENTITY_DUKE) == TRUE && HasMetNpc(ENTITY_MANNA) == TRUE && GetNpcFriendship(ENTITY_DUKE) >= 100 && GetNpcFriendship(ENTITY_MANNA) > 200)
                    {
                        VarSet(VAR_DUKE_AND_MANNA_MISSING_JUICE_ARGUMENT_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                        JumpToScript(EventScript_0727_NPCEvent_DukeAndManna_MissingJuiceArgument);
                    }
                }
            }
            FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
        }
        else
        {
            OpenTalkWindow();
            ShowTalkMessage(gText_LocationTransition_EnterAjaWinery1FWithEventDispatch_DoorIsLocked);
            CloseTalkWindow();
        }
    }
}
