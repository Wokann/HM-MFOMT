#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

void EventScript_0528_LocationTransition_ExitBlacksmithWithEventStateCleanupAndDispatch(void)
{
    int var_0, var_1, var_2, var_3, var_4;
    if (GetEntityFacing(ENTITY_PLAYER) == FACING_DOWN)
    {
        if (VarGet(VAR_MARY_GRAY_RIVAL_EVENT_1_STATE) == EVENT_LIFECYCLE_IN_PROGRESS)
        {
            VarSet(VAR_MARY_GRAY_RIVAL_EVENT_1_STATE, EVENT_LIFECYCLE_COMPLETED);
            ClearEntityEventScript(ENTITY_GRAY);
            ClearEntityEventScript(ENTITY_SAIBARA);
            DisableScriptedNpcControl();
        }
        if (VarGet(VAR_GRAY_BLACK_HEART_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS)
        {
            VarSet(VAR_GRAY_BLACK_HEART_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
            ClearEntityEventScript(ENTITY_GRAY);
            DisableScriptedNpcControl();
        }
        if (VarGet(VAR_GRAY_YELLOW_HEART_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS)
        {
            VarSet(VAR_GRAY_YELLOW_HEART_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
            ClearEntityEventScript(ENTITY_GRAY);
            DisableScriptedNpcControl();
        }
        FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
        ChangeMap(MAP_SOUTH_SIDE_TOWN, X(296), Y(120));
        SetEntityPosition(ENTITY_PLAYER, X(296), Y(120), FACING_DOWN);
        PlaySoundSequence(AUDIO_START, AUDIO_SFX_CLOSE_DOOR);
        var_0 = VarGet(VAR_SEASON);
        var_1 = VarGet(VAR_DAY);
        var_3 = VarGet(VAR_HOUR);
        var_2 = VarGet(VAR_DAY_OF_WEEK);
        var_4 = VarGet(VAR_WEATHER_TODAY);
        if (VarGet(VAR_POPURI_INTRODUCTION_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && !(var_0 == SEASON_SPRING && var_1 == DAY_01 || var_0 == SEASON_SPRING && var_1 == DAY_18 || var_0 == SEASON_SPRING && var_1 == DAY_22 || var_0 == SEASON_SUMMER && var_1 == DAY_01 || var_0 == SEASON_SUMMER && var_1 == DAY_07 || var_0 == SEASON_SUMMER && var_1 == DAY_24 || var_0 == SEASON_SUMMER && var_1 == DAY_20 || var_0 == SEASON_FALL && var_1 == DAY_03 || var_0 == SEASON_FALL && var_1 == DAY_09 || var_0 == SEASON_FALL && var_1 == DAY_13 || var_0 == SEASON_FALL && var_1 == DAY_18 || var_0 == SEASON_FALL && var_1 == DAY_21 || var_0 == SEASON_WINTER && var_1 == DAY_30) && (var_2 == DAY_OF_WEEK_WEDNESDAY || var_2 == DAY_OF_WEEK_FRIDAY) && var_4 == WEATHER_SUNNY && (var_3 >= 10 && var_3 < 18) && VarGet(VAR_POPURI_KAI_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_POPURI_KAI_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && GetEntityMapId(ENTITY_POPURI) == MAP_POULTRY_FARM_HOUSE_1F && GetEntityMapId(ENTITY_LILLIA) != MAP_SOUTH_SIDE_TOWN && GetEntityMapId(ENTITY_RICK) != MAP_SOUTH_SIDE_TOWN && GetEntityMapId(ENTITY_BARLEY) != MAP_SOUTH_SIDE_TOWN && GetEntityMapId(ENTITY_GRAY) != MAP_SOUTH_SIDE_TOWN && GetEntityMapId(ENTITY_MARY) != MAP_SOUTH_SIDE_TOWN && GetEntityMapId(ENTITY_SASHA) != MAP_SOUTH_SIDE_TOWN && IsPlayerHoldingNothing() == TRUE)
        {
            VarSet(VAR_POPURI_INTRODUCTION_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
            JumpToScript(EventScript_0075_NPCEvent_Popuri_IntroductionReturnChickenChoice);
        }
        FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    }
}
