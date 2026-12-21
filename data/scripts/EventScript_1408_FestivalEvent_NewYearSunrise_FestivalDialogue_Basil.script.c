#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1408_FestivalEvent_NewYearSunrise_FestivalDialogue_Basil.h"

void EventScript_1408_FestivalEvent_NewYearSunrise_FestivalDialogue_Basil(void)
{
    if (HasMetNpc(ENTITY_BASIL) == FALSE)
    {
        MarkNpcSpokenTo(ENTITY_BASIL);
    }
    SetEntityFacing(ENTITY_BASIL, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_BASIL_HAPPY);
    SetTalkNameplateCharacter(ENTITY_BASIL);
    ShowTalkMessage(gText_FestivalEvent_NewYearSunrise_FestivalDialogue_Basil);
    CloseTalkWindow();
    if (WasNpcSpokenToJustNow(ENTITY_BASIL) == FALSE)
    {
        AddNpcFriendship(ENTITY_BASIL, 5);
    }
    MarkNpcSpokenTo(ENTITY_BASIL);
    if ((VarGet(VAR_TOLD_CLIFF_ABOUT_GRAPE_HARVEST_JOB) == FALSE || WasNpcSpokenToJustNow(ENTITY_CLIFF)) && WasNpcSpokenToJustNow(ENTITY_DOUG) && WasNpcSpokenToJustNow(ENTITY_ANNA) && WasNpcSpokenToJustNow(ENTITY_BASIL) && WasNpcSpokenToJustNow(ENTITY_MARY) && WasNpcSpokenToJustNow(ENTITY_SAIBARA) && WasNpcSpokenToJustNow(ENTITY_GRAY))
    {
        FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
        JumpToScript(EventScript_1405_FestivalEvent_NewYearSunrise_FestivalOpening_Doug);
    }
    SetEntityFacing(ENTITY_BASIL, FACING_UP);
}
