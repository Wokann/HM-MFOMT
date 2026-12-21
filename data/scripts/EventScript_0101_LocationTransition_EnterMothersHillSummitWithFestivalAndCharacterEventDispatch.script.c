#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

void EventScript_0101_LocationTransition_EnterMothersHillSummitWithFestivalAndCharacterEventDispatch(void)
{
    int var_0, var_1, var_2, var_3, var_4, var_5;
    if (GetEntityFacing(ENTITY_PLAYER) == FACING_UP)
    {
        FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
        if (VarGet(VAR_DOCTOR_REFLECTS_ON_PARENTS_AND_MEDICAL_CALLING_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS)
        {
            DisableScriptedNpcControl();
            ClearEntityEventScript(ENTITY_DOCTOR);
            AddNpcFriendship(ENTITY_DOCTOR, 20);
            VarSet(VAR_DOCTOR_REFLECTS_ON_PARENTS_AND_MEDICAL_CALLING_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
        }
        ChangeMap(MAP_MOTHERS_HILL_SUMMIT, X(236), Y(464));
        SetEntityPosition(ENTITY_PLAYER, X(236), Y(464), FACING_UP);
        var_0 = VarGet(VAR_SEASON);
        var_1 = VarGet(VAR_DAY);
        var_3 = VarGet(VAR_HOUR);
        var_2 = VarGet(VAR_DAY_OF_WEEK);
        var_4 = VarGet(VAR_WEATHER_TODAY);
        var_5 = VarGet(VAR_YEAR);
        if (VarGet(VAR_MOON_VIEWING_FESTIVAL_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && var_0 == SEASON_FALL && var_1 == DAY_13)
        {
            if (var_3 >= 18)
            {
                if (!(VarGet(VAR_RICK_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && VarGet(VAR_KAI_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && VarGet(VAR_CLIFF_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && VarGet(VAR_DOCTOR_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && VarGet(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_GOURMET_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && ((VarGet(VAR_RICK_KAREN_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_RICK_KAREN_WEDDING_POPURI_INTRO_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_RICK_KAREN_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED) && (VarGet(VAR_POPURI_KAI_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_POPURI_KAI_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED) && (VarGet(VAR_ANN_CLIFF_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_ANN_CLIFF_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED) && (VarGet(VAR_MARY_GRAY_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_MARY_GRAY_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED) && (VarGet(VAR_ELLI_DOCTOR_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_ELLI_DOCTOR_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED))))
                {
                    if (VarGet(VAR_RICK_KAREN_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_RICK_KAREN_WEDDING_POPURI_INTRO_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_RICK_KAREN_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && GetMarriageCandidateLove(ENTITY_RICK) >= LOVE_HEART_GREEN_MIN || VarGet(VAR_RICK_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || (VarGet(VAR_POPURI_KAI_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_POPURI_KAI_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && GetMarriageCandidateLove(ENTITY_KAI) >= LOVE_HEART_GREEN_MIN || VarGet(VAR_KAI_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED) || (VarGet(VAR_ANN_CLIFF_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_ANN_CLIFF_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && GetMarriageCandidateLove(ENTITY_CLIFF) >= LOVE_HEART_GREEN_MIN || VarGet(VAR_CLIFF_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED) || (VarGet(VAR_MARY_GRAY_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_MARY_GRAY_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && GetMarriageCandidateLove(ENTITY_GRAY) >= LOVE_HEART_GREEN_MIN || VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED) || (VarGet(VAR_ELLI_DOCTOR_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_ELLI_DOCTOR_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && GetMarriageCandidateLove(ENTITY_DOCTOR) >= LOVE_HEART_GREEN_MIN || VarGet(VAR_DOCTOR_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED))
                    {
                        VarSet(VAR_MOON_VIEWING_FESTIVAL_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                        JumpToScript(EventScript_1322_FestivalEvent_MoonViewing_Opening);
                    }
                }
            }
        }
        else
        {
            if (VarGet(VAR_NEW_YEAR_SUNRISE_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && var_0 == SEASON_SPRING && var_1 == DAY_01)
            {
                if (var_3 >= 0 && var_3 < 6)
                {
                    VarSet(VAR_NEW_YEAR_SUNRISE_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                    JumpToScript(EventScript_1404_FestivalEvent_NewYearSunrise_Opening);
                }
            }
            else
            {
                if (VarGet(VAR_MARY_GRAY_RIVAL_EVENT_2_STATE) == EVENT_LIFECYCLE_COMPLETED && VarGet(VAR_MARY_GRAY_RIVAL_EVENT_3_STATE) == EVENT_LIFECYCLE_NOT_STARTED && !(var_0 == SEASON_SPRING && var_1 == DAY_01 || var_0 == SEASON_SPRING && var_1 == DAY_18 || var_0 == SEASON_SPRING && var_1 == DAY_22 || var_0 == SEASON_SUMMER && var_1 == DAY_01 || var_0 == SEASON_SUMMER && var_1 == DAY_07 || var_0 == SEASON_SUMMER && var_1 == DAY_24 || var_0 == SEASON_SUMMER && var_1 == DAY_20 || var_0 == SEASON_FALL && var_1 == DAY_03 || var_0 == SEASON_FALL && var_1 == DAY_09 || var_0 == SEASON_FALL && var_1 == DAY_13 || var_0 == SEASON_FALL && var_1 == DAY_18 || var_0 == SEASON_FALL && var_1 == DAY_21 || var_0 == SEASON_WINTER && var_1 == DAY_24 || var_0 == SEASON_WINTER && var_1 == DAY_30) && (var_2 == DAY_OF_WEEK_SUNDAY || var_2 == DAY_OF_WEEK_TUESDAY || var_2 == DAY_OF_WEEK_FRIDAY) && var_5 >= 2 && var_4 == WEATHER_SUNNY && (var_3 >= 7 && var_3 < 10) && VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && VarGet(VAR_MARY_GRAY_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_MARY_GRAY_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && VarGet(VAR_GRAY_PROPOSAL_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && GetMarriageCandidateLove(ENTITY_GRAY) < LOVE_HEART_YELLOW_MIN && GetEntityMapId(ENTITY_DOUG) != MAP_MOTHERS_HILL_SUMMIT)
                {
                    VarSet(VAR_MARY_GRAY_RIVAL_EVENT_3_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                    JumpToScript(EventScript_1000_RivalEvent_MaryAndGray_03_GreenHeart_SummitEncouragement);
                }
                else
                {
                    if (VarGet(VAR_ANN_MOTHERS_DEATH_ANNIVERSARY_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && (var_0 == SEASON_FALL && var_1 == DAY_05) && (var_3 >= 6 && var_3 < 17) && HasMetNpc(ENTITY_DOUG) == TRUE)
                    {
                        VarSet(VAR_ANN_MOTHERS_DEATH_ANNIVERSARY_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                        JumpToScript(EventScript_0793_FamilyEvent_Ann_MothersDeathAnniversary);
                    }
                    else
                    {
                        if (VarGet(VAR_MARY_AND_GRAY_BOOK_AND_HEALTH_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && !(var_0 == SEASON_SPRING && var_1 == DAY_01 || var_0 == SEASON_SPRING && var_1 == DAY_18 || var_0 == SEASON_SPRING && var_1 == DAY_22 || var_0 == SEASON_SUMMER && var_1 == DAY_01 || var_0 == SEASON_SUMMER && var_1 == DAY_07 || var_0 == SEASON_SUMMER && var_1 == DAY_24 || var_0 == SEASON_SUMMER && var_1 == DAY_20 || var_0 == SEASON_FALL && var_1 == DAY_03 || var_0 == SEASON_FALL && var_1 == DAY_09 || var_0 == SEASON_FALL && var_1 == DAY_13 || var_0 == SEASON_FALL && var_1 == DAY_18 || var_0 == SEASON_FALL && var_1 == DAY_21 || var_0 == SEASON_WINTER && var_1 == DAY_24 || var_0 == SEASON_WINTER && var_1 == DAY_30) && var_2 == DAY_OF_WEEK_THURSDAY && var_4 == WEATHER_SUNNY && (var_3 >= 13 && var_3 < 16) && (VarGet(VAR_MARY_GRAY_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_MARY_GRAY_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED) && GetEntityMapId(ENTITY_MARY) == MAP_MOTHERS_HILL_SUMMIT && GetEntityMapId(ENTITY_GRAY) == MAP_MOTHERS_HILL_SUMMIT && GetEntityMapId(ENTITY_DOUG) != MAP_MOTHERS_HILL_SUMMIT)
                        {
                            VarSet(VAR_MARY_AND_GRAY_BOOK_AND_HEALTH_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                            JumpToScript(EventScript_0742_RivalMarriageEvent_MaryAndGray_06_BookSuccessAndHealthConcern);
                        }
                        else
                        {
                            if (VarGet(VAR_ELLEN_WHITE_FLOWER_LEGEND_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED && VarGet(VAR_ELLEN_WHITE_FLOWER_DISCOVERY_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && !(var_0 == SEASON_SPRING && var_1 == DAY_01 || var_0 == SEASON_SPRING && var_1 == DAY_18 || var_0 == SEASON_SPRING && var_1 == DAY_22 || var_0 == SEASON_SUMMER && var_1 == DAY_01 || var_0 == SEASON_SUMMER && var_1 == DAY_07 || var_0 == SEASON_SUMMER && var_1 == DAY_24 || var_0 == SEASON_SUMMER && var_1 == DAY_20 || var_0 == SEASON_FALL && var_1 == DAY_03 || var_0 == SEASON_FALL && var_1 == DAY_09 || var_0 == SEASON_FALL && var_1 == DAY_13 || var_0 == SEASON_FALL && var_1 == DAY_18 || var_0 == SEASON_FALL && var_1 == DAY_21 || var_0 == SEASON_WINTER && var_1 == DAY_24 || var_0 == SEASON_WINTER && var_1 == DAY_30) && var_0 == SEASON_SUMMER && var_4 == WEATHER_SUNNY && (var_3 >= 21 && var_3 <= 23))
                            {
                                VarSet(VAR_ELLEN_WHITE_FLOWER_DISCOVERY_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                                JumpToScript(EventScript_0753_NPCEvent_Ellen_WhiteFlowerDiscovery);
                            }
                            else
                            {
                                if (var_5 >= 5 && var_4 == WEATHER_SUNNY && (var_0 == SEASON_FALL && var_1 == DAY_10 && (var_3 >= 18 && var_3 <= 23) || var_0 == SEASON_FALL && var_1 == DAY_11 && (var_3 >= 0 && var_3 < 6)))
                                {
                                    switch (VarGet(VAR_YEAR) % 5)
                                    {
                                        case 0:
                                            JumpToScript(EventScript_0830_FestivalEvent_ShootingStar_WishChoice);
                                            break;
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
}
