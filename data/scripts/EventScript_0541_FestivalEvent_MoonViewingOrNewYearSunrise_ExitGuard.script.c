#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0541_FestivalEvent_MoonViewingOrNewYearSunrise_ExitGuard.h"

void EventScript_0541_FestivalEvent_MoonViewingOrNewYearSunrise_ExitGuard(void)
{
    int var_0, var_1;
    script_nodisc(var_1 = 1);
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
    if (GetEntityFacing(ENTITY_PLAYER) == FACING_DOWN)
    {
        if (VarGet(VAR_NEW_YEAR_SUNRISE_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS)
        {
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_SAIBARA_NORMAL);
            SetTalkNameplateCharacter(ENTITY_SAIBARA);
            ShowTalkMessage(gText_FestivalEvent_MoonViewingOrNewYearSunrise_ExitGuard_Warning);
            CloseTalkWindow();
            var_1 = 0;
        }
        else
        {
            if (VarGet(VAR_MOON_VIEWING_FESTIVAL_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS)
            {
                VarSet(VAR_MOON_VIEWING_FESTIVAL_EVENT_STATE, EVENT_LIFECYCLE_NOT_STARTED);
                ClearEntityEventScript(var_0);
                DisableScriptedNpcControl();
            }
            else
            {
                if (VarGet(VAR_MARY_AND_GRAY_BOOK_AND_HEALTH_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS)
                {
                    VarSet(VAR_MARY_AND_GRAY_BOOK_AND_HEALTH_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
                    ClearEntityEventScript(ENTITY_MARY);
                    ClearEntityEventScript(ENTITY_GRAY);
                    DisableScriptedNpcControl();
                }
                else
                {
                    if (VarGet(VAR_ANN_MOTHERS_DEATH_ANNIVERSARY_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS)
                    {
                        VarSet(VAR_ANN_MOTHERS_DEATH_ANNIVERSARY_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
                        ClearEntityEventScript(ENTITY_DOUG);
                        DisableScriptedNpcControl();
                    }
                }
            }
        }
        if (var_1)
        {
            FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
            ChangeMap(MAP_MOTHERS_HILL_MIDDLE, X(500), Y(20));
            SetEntityPosition(ENTITY_PLAYER, X(500), Y(20), FACING_DOWN);
            FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
        }
        else
        {
            SetEntityFacing(ENTITY_PLAYER, FACING_UP);
            MoveEntityYTo(ENTITY_PLAYER, Y(438), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
            WaitForEntityMovement(ENTITY_PLAYER);
        }
    }
}
