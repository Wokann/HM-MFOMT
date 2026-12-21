#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

void EventScript_0538_LocationTransition_EnterTownCottage(void)
{
    if (GetEntityFacing(ENTITY_PLAYER) == FACING_UP)
    {
        PlaySoundSequence(AUDIO_START, AUDIO_SFX_OPEN_DOOR);
        FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
        ChangeMap(MAP_TOWN_COTTAGE, X(120), Y(208));
        SetEntityPosition(ENTITY_PLAYER, X(120), Y(208), FACING_UP);
        if (IsFireplaceLitOnMap(MAP_TOWN_COTTAGE))
        {
            switch (VarGet(VAR_SEASON))
            {
                case SEASON_SPRING:
                    ChangePlayerStaminaAndFatigue(0, 1);
                    break;
                case SEASON_SUMMER:
                    ChangePlayerStaminaAndFatigue(0, 2);
                    break;
                case SEASON_FALL:
                    ChangePlayerStaminaAndFatigue(0, 1);
                    break;
                case SEASON_WINTER:
                    ChangePlayerStaminaAndFatigue(0, NEG(1));
                    break;
            }
        }
        FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    }
}
