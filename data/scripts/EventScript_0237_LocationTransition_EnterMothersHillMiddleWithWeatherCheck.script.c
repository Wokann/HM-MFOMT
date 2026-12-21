#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0237_LocationTransition_EnterMothersHillMiddleWithWeatherCheck.h"

void EventScript_0237_LocationTransition_EnterMothersHillMiddleWithWeatherCheck(void)
{
    if (GetEntityFacing(ENTITY_PLAYER) == FACING_DOWN)
    {
        if (VarGet(VAR_WEATHER_TODAY) == WEATHER_TYPHOON)
        {
            OpenTalkWindow();
            ShowTalkMessage(gText_LocationTransition_EnterMothersHillMiddleWithWeatherCheck_TyphoonBlocksOutdoorTravel);
            CloseTalkWindow();
            SetEntityFacing(ENTITY_PLAYER, FACING_UP);
            if (IsPlayerHoldingNothing() == TRUE)
            {
                SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WALK_EMPTY_HANDED);
            }
            else
            {
                SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WALK_HOLDING_ITEM);
            }
            MoveEntityYTo(ENTITY_PLAYER, Y(200), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
            WaitForEntityMovement(ENTITY_PLAYER);
            return;
        }
        if (VarGet(VAR_WEATHER_TODAY) == WEATHER_SNOWSTORM)
        {
            OpenTalkWindow();
            ShowTalkMessage(gText_LocationTransition_EnterMothersHillMiddleWithWeatherCheck_SnowstormBlocksOutdoorTravel);
            CloseTalkWindow();
            SetEntityFacing(ENTITY_PLAYER, FACING_UP);
            if (IsPlayerHoldingNothing() == TRUE)
            {
                SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WALK_EMPTY_HANDED);
            }
            else
            {
                SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WALK_HOLDING_ITEM);
            }
            MoveEntityYTo(ENTITY_PLAYER, Y(200), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
            WaitForEntityMovement(ENTITY_PLAYER);
            return;
        }
        FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
        ChangeMap(MAP_MOTHERS_HILL_MIDDLE, X(360), Y(144));
        SetEntityPosition(ENTITY_PLAYER, X(360), Y(144), FACING_DOWN);
        PlaySoundSequence(AUDIO_START, AUDIO_SFX_CLOSE_DOOR);
        FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    }
}
