#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

void EventScript_1045_LocationTransition_ReturnToMothersHillWithRivalEventDispatch(void)
{
    int var_0, var_1, var_2, var_3, var_4, var_5, var_6;
    var_0 = VarGet(VAR_SEASON);
    var_1 = VarGet(VAR_DAY);
    var_3 = VarGet(VAR_HOUR);
    var_2 = VarGet(VAR_DAY_OF_WEEK);
    var_4 = VarGet(VAR_WEATHER_TODAY);
    var_5 = VarGet(VAR_YEAR);
    var_6 = GetEntityMapId(ENTITY_PLAYER);
    FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    if (MAP_SPRING_MINE_FLOOR_0 <= var_6 && var_6 < MAP_SPRING_MINE_FLOOR_0 + 256)
    {
        ChangeMap(MAP_MOTHERS_HILL_MIDDLE, X(900), Y(350));
        SetEntityPosition(ENTITY_PLAYER, X(900), Y(350), FACING_DOWN);
        if (VarGet(VAR_RICK_KAREN_RIVAL_EVENT_1_STATE) == EVENT_LIFECYCLE_NOT_STARTED && !(var_0 == SEASON_SPRING && var_1 == DAY_01 || var_0 == SEASON_SPRING && var_1 == DAY_18 || var_0 == SEASON_SPRING && var_1 == DAY_22 || var_0 == SEASON_SUMMER && var_1 == DAY_01 || var_0 == SEASON_SUMMER && var_1 == DAY_07 || var_0 == SEASON_SUMMER && var_1 == DAY_24 || var_0 == SEASON_SUMMER && var_1 == DAY_20 || var_0 == SEASON_FALL && var_1 == DAY_03 || var_0 == SEASON_FALL && var_1 == DAY_09 || var_0 == SEASON_FALL && var_1 == DAY_13 || var_0 == SEASON_FALL && var_1 == DAY_18 || var_0 == SEASON_FALL && var_1 == DAY_21 || var_0 == SEASON_WINTER && var_1 == DAY_24 || var_0 == SEASON_WINTER && var_1 == DAY_30) && !(var_2 == DAY_OF_WEEK_SUNDAY || var_2 == DAY_OF_WEEK_MONDAY || var_2 == DAY_OF_WEEK_TUESDAY) && var_4 == WEATHER_SUNNY && (var_3 >= 11 && var_3 < 18) && VarGet(VAR_RICK_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && VarGet(VAR_RICK_KAREN_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_RICK_KAREN_WEDDING_POPURI_INTRO_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_RICK_KAREN_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && VarGet(VAR_RICK_PROPOSAL_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && GetEntityMapId(ENTITY_POPURI) != MAP_MOTHERS_HILL_MIDDLE && GetEntityMapId(ENTITY_ANN) != MAP_MOTHERS_HILL_MIDDLE && GetEntityMapId(ENTITY_BARLEY) != MAP_MOTHERS_HILL_MIDDLE && GetEntityMapId(ENTITY_MAY) != MAP_MOTHERS_HILL_MIDDLE && GetMarriageCandidateLove(ENTITY_RICK) < LOVE_HEART_PURPLE_MIN && HasMetNpc(ENTITY_KAREN) == TRUE && HasMetNpc(ENTITY_RICK) == TRUE)
        {
            VarSet(VAR_RICK_KAREN_RIVAL_EVENT_1_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
            JumpToScript(EventScript_0941_RivalEvent_RickAndKaren_01_BlackHeart_RodsDepartureDiscussion);
        }
        else
        {
            if (VarGet(VAR_RICK_KAREN_RIVAL_EVENT_2_STATE) == EVENT_LIFECYCLE_COMPLETED && VarGet(VAR_RICK_KAREN_RIVAL_EVENT_3_STATE) == EVENT_LIFECYCLE_NOT_STARTED && (!(var_0 == SEASON_SPRING && var_1 == DAY_01) || var_0 == SEASON_SPRING && var_1 == DAY_18 || var_0 == SEASON_SPRING && var_1 == DAY_22 || var_0 == SEASON_SUMMER && var_1 == DAY_01 || var_0 == SEASON_SUMMER && var_1 == DAY_07 || var_0 == SEASON_SUMMER && var_1 == DAY_20 || var_0 == SEASON_FALL && var_1 == DAY_03 || var_0 == SEASON_FALL && var_1 == DAY_09 || var_0 == SEASON_FALL && var_1 == DAY_18 || var_0 == SEASON_FALL && var_1 == DAY_21 || var_0 == SEASON_WINTER && var_1 == DAY_24 || var_0 == SEASON_WINTER && var_1 == DAY_30) && var_5 >= 2 && var_4 == WEATHER_SUNNY && (var_2 == DAY_OF_WEEK_WEDNESDAY || var_2 == DAY_OF_WEEK_FRIDAY) && (var_3 >= 11 && var_3 < 18) && VarGet(VAR_RICK_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && VarGet(VAR_RICK_KAREN_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_RICK_KAREN_WEDDING_POPURI_INTRO_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_RICK_KAREN_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && VarGet(VAR_RICK_PROPOSAL_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && GetEntityMapId(ENTITY_POPURI) != MAP_MOTHERS_HILL_MIDDLE && GetEntityMapId(ENTITY_ANN) != MAP_MOTHERS_HILL_MIDDLE && GetEntityMapId(ENTITY_BARLEY) != MAP_MOTHERS_HILL_MIDDLE && GetEntityMapId(ENTITY_MAY) != MAP_MOTHERS_HILL_MIDDLE && GetMarriageCandidateLove(ENTITY_RICK) < LOVE_HEART_YELLOW_MIN)
            {
                VarSet(VAR_RICK_KAREN_RIVAL_EVENT_3_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                JumpToScript(EventScript_0943_RivalEvent_RickAndKaren_03_GreenHeart_DogBiteRescue);
            }
        }
    }
    else
    {
        if (MAP_LAKE_MINE_FLOOR_0 <= var_6 && var_6 < MAP_LAKE_MINE_FLOOR_0 + 256)
        {
            ChangeMap(MAP_MOTHERS_HILL_MIDDLE, X(424), Y(448));
            SetEntityPosition(ENTITY_PLAYER, X(424), Y(448), FACING_DOWN);
        }
    }
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
}
