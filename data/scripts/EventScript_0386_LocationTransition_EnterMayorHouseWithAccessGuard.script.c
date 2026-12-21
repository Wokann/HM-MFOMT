#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0386_LocationTransition_EnterMayorHouseWithAccessGuard.h"

void EventScript_0386_LocationTransition_EnterMayorHouseWithAccessGuard(void)
{
    int var_0, var_1, var_2, var_3;
    if (GetEntityFacing(ENTITY_PLAYER) == FACING_UP)
    {
        var_0 = FALSE;
        var_1 = VarGet(VAR_HOUR);
        var_2 = VarGet(VAR_SEASON);
        var_3 = VarGet(VAR_DAY);
        if (var_2 == SEASON_SPRING && var_3 == DAY_01 || var_2 == SEASON_SPRING && var_3 == DAY_18 || var_2 == SEASON_SPRING && var_3 == DAY_22 || var_2 == SEASON_SUMMER && var_3 == DAY_01 || var_2 == SEASON_SUMMER && var_3 == DAY_07 || var_2 == SEASON_SUMMER && var_3 == DAY_24 || var_2 == SEASON_SUMMER && var_3 == DAY_20 || var_2 == SEASON_FALL && var_3 == DAY_03 || var_2 == SEASON_FALL && var_3 == DAY_09 || var_2 == SEASON_FALL && var_3 == DAY_13 || var_2 == SEASON_FALL && var_3 == DAY_18 || var_2 == SEASON_FALL && var_3 == DAY_21 || var_2 == SEASON_WINTER && var_3 == DAY_24 || var_2 == SEASON_WINTER && var_3 == DAY_30)
        {
            var_0 = FALSE;
        }
        else
        {
            if (GetEntityMapId(ENTITY_THOMAS) == MAP_MAYOR_HOUSE)
            {
                if (GetNpcFriendship(ENTITY_THOMAS) <= 100)
                {
                    if (var_1 >= 10 && var_1 < 19)
                    {
                        var_0 = TRUE;
                    }
                }
                else
                {
                    if (GetNpcFriendship(ENTITY_THOMAS) > 100)
                    {
                        if (var_1 >= 8 && var_1 < 20)
                        {
                            var_0 = TRUE;
                        }
                        if (GetNpcFriendship(ENTITY_THOMAS) > 200)
                        {
                            if (var_1 >= 6 && var_1 < 22)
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
            ChangeMap(MAP_MAYOR_HOUSE, X(120), Y(208));
            SetEntityPosition(ENTITY_PLAYER, X(120), Y(208), FACING_UP);
            FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
        }
        else
        {
            OpenTalkWindow();
            ShowTalkMessage(gText_LocationTransition_EnterMayorHouseWithAccessGuard_DoorIsLocked);
            CloseTalkWindow();
        }
    }
}
