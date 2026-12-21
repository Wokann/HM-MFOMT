#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0539_LocationTransition_EnterYodelRanchHouse1FWithAccessGuard.h"

void EventScript_0539_LocationTransition_EnterYodelRanchHouse1FWithAccessGuard(void)
{
    int var_0, var_1, var_2, var_3;
    if (GetEntityFacing(ENTITY_PLAYER) == FACING_UP)
    {
        var_0 = FALSE;
        var_1 = VarGet(VAR_SEASON);
        var_2 = VarGet(VAR_DAY);
        var_3 = VarGet(VAR_HOUR);
        if (var_1 == SEASON_SPRING && var_2 == DAY_01 || var_1 == SEASON_SPRING && var_2 == DAY_18 || var_1 == SEASON_SPRING && var_2 == DAY_22 || var_1 == SEASON_SUMMER && var_2 == DAY_01 || var_1 == SEASON_SUMMER && var_2 == DAY_07 || var_1 == SEASON_SUMMER && var_2 == DAY_24 || var_1 == SEASON_SUMMER && var_2 == DAY_20 || var_1 == SEASON_FALL && var_2 == DAY_03 || var_1 == SEASON_FALL && var_2 == DAY_09 || var_1 == SEASON_FALL && var_2 == DAY_13 || var_1 == SEASON_FALL && var_2 == DAY_18 || var_1 == SEASON_FALL && var_2 == DAY_21 || var_1 == SEASON_WINTER && var_2 == DAY_24 || var_1 == SEASON_WINTER && var_2 == DAY_30)
        {
            var_0 = FALSE;
        }
        else
        {
            if (GetEntityMapId(ENTITY_BARLEY) == MAP_YODEL_RANCH_HOUSE_1F)
            {
                if (GetNpcFriendship(ENTITY_BARLEY) <= 100)
                {
                    if (var_3 >= 10 && var_3 < 19)
                    {
                        var_0 = TRUE;
                    }
                }
                else
                {
                    if (GetNpcFriendship(ENTITY_BARLEY) > 100)
                    {
                        if (var_3 >= 8 && var_3 < 20)
                        {
                            var_0 = TRUE;
                        }
                        if (GetNpcFriendship(ENTITY_BARLEY) > 200)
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
        if (var_0 == TRUE)
        {
            PlaySoundSequence(AUDIO_START, AUDIO_SFX_OPEN_DOOR);
            FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
            ChangeMap(MAP_YODEL_RANCH_HOUSE_1F, X(168), Y(208));
            SetEntityPosition(ENTITY_PLAYER, X(168), Y(208), FACING_UP);
            FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
        }
        else
        {
            OpenTalkWindow();
            ShowTalkMessage(gText_LocationTransition_EnterYodelRanchHouse1FWithAccessGuard_DoorIsLocked);
            CloseTalkWindow();
        }
    }
}
