#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

void EventScript_1161_FestivalEvent_SpringHorseRace_Competition(void)
{
    PlayBGM(AUDIO_START_WEAK, AUDIO_BGM_FESTIVAL);
    SetGameTime(18, 1);
    SetEntityPosition(ENTITY_THOMAS, X(85), Y(91), FACING_DOWN);
    SetEntityAnimation(ENTITY_THOMAS, ANIMATION_THOMAS_IDLE);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    if (VarGet(VAR_SPRING_FESTIVAL_HORSE_RACE_RESULT) == FESTIVAL_HORSE_RACE_RESULT_WON)
    {
        FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    }
    else
    {
        FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    }
    SetEntityEventScript(ENTITY_THOMAS, EventScript_1162_FestivalEvent_SpringHorseRace_MedalExchangeAfterClosing);
}
