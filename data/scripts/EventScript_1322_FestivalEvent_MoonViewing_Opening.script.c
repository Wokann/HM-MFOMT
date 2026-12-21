#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

void EventScript_1322_FestivalEvent_MoonViewing_Opening(void)
{
    int var_0, var_1;
    VarSet(VAR_MOON_VIEWING_FESTIVAL_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
    switch (VarGet(VAR_FESTIVAL_MOON_VIEWING_PARTNER_INDEX))
    {
        case FESTIVAL_MOON_VIEWING_PARTNER_RICK:
            var_0 = ENTITY_RICK;
            break;
        case FESTIVAL_MOON_VIEWING_PARTNER_CLIFF:
            var_0 = ENTITY_CLIFF;
            break;
        case FESTIVAL_MOON_VIEWING_PARTNER_KAI:
            var_0 = ENTITY_KAI;
            break;
        case FESTIVAL_MOON_VIEWING_PARTNER_GRAY:
            var_0 = ENTITY_GRAY;
            break;
        case FESTIVAL_MOON_VIEWING_PARTNER_DOCTOR:
            var_0 = ENTITY_DOCTOR;
            break;
    }
    switch (var_0)
    {
        case ENTITY_RICK:
            var_1 = ANIMATION_RICK_IDLE;
            break;
        case ENTITY_CLIFF:
            var_1 = ANIMATION_CLIFF_IDLE;
            break;
        case ENTITY_KAI:
            var_1 = ANIMATION_KAI_IDLE;
            break;
        case ENTITY_GRAY:
            var_1 = ANIMATION_GRAY_IDLE;
            break;
        case ENTITY_DOCTOR:
            var_1 = ANIMATION_DOCTOR_IDLE;
            break;
    }
    ChangeMap(MAP_MOTHERS_HILL_SUMMIT, X(236), Y(255));
    PlayBGM(AUDIO_START_WEAK, AUDIO_AMBIENCE_NIGHT);
    SetEntityPosition(ENTITY_PLAYER, X(236), Y(428), FACING_UP);
    if (IsPlayerHoldingNothing())
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    SetEntityPosition(var_0, X(254), Y(244), FACING_UP);
    SetEntityAnimation(var_0, var_1);
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    PanCameraTo(X(236), Y(428), CAMERA_MOVE_SPEED_NOMINAL_1_PIXEL_PER_UPDATE);
    WaitForCameraMovement();
    EnableScriptedNpcControl();
    SetEntityEventScript(var_0, EventScript_1324_FestivalEvent_MoonViewing_WithSelectedPartner);
}
