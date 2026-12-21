#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1412_FestivalEvent_NewYearSunrise_FestivalDialogue_Saibara.h"

void EventScript_1412_FestivalEvent_NewYearSunrise_FestivalDialogue_Saibara(void)
{
    if (HasMetNpc(ENTITY_SAIBARA) == FALSE)
    {
        MarkNpcSpokenTo(ENTITY_SAIBARA);
    }
    SetEntityFacing(ENTITY_SAIBARA, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_SAIBARA_NORMAL);
    SetTalkNameplateCharacter(ENTITY_SAIBARA);
    ShowTalkMessage(gText_FestivalEvent_NewYearSunrise_FestivalDialogue_Saibara);
    CloseTalkWindow();
    if (WasNpcSpokenToJustNow(ENTITY_SAIBARA) == FALSE)
    {
        AddNpcFriendship(ENTITY_SAIBARA, 5);
    }
    MarkNpcSpokenTo(ENTITY_SAIBARA);
    if ((VarGet(VAR_TOLD_CLIFF_ABOUT_GRAPE_HARVEST_JOB) == FALSE || WasNpcSpokenToJustNow(ENTITY_CLIFF)) && WasNpcSpokenToJustNow(ENTITY_DOUG) && WasNpcSpokenToJustNow(ENTITY_ANNA) && WasNpcSpokenToJustNow(ENTITY_BASIL) && WasNpcSpokenToJustNow(ENTITY_MARY) && WasNpcSpokenToJustNow(ENTITY_SAIBARA) && WasNpcSpokenToJustNow(ENTITY_GRAY))
    {
        FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
        JumpToScript(EventScript_1405_FestivalEvent_NewYearSunrise_FestivalOpening_Doug);
    }
    SetEntityFacing(ENTITY_SAIBARA, FACING_UP);
}
