#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0179_LocationTransition_EnterFarmhouseOriginalWithHorseRestriction.h"

void EventScript_0179_LocationTransition_EnterFarmhouseOriginalWithHorseRestriction(void)
{
    if (GetEntityFacing(ENTITY_PLAYER) == FACING_UP)
    {
        if (IsPlayerRidingHorse() == TRUE)
        {
            OpenTalkWindow();
            ShowInstantTalkMessage(gText_LocationTransition_EnterFarmhouseOriginalWithHorseRestriction);
            CloseTalkWindow();
            return;
        }
        VarSet(VAR_ENTERED_FARMHOUSE_TODAY, TRUE);
        PlaySoundSequence(AUDIO_START, AUDIO_SFX_OPEN_DOOR);
        FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
        ChangeMap(MAP_FARMHOUSE, X(120), Y(208));
        SetEntityPosition(ENTITY_PLAYER, X(120), Y(208), FACING_UP);
        FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    }
}
