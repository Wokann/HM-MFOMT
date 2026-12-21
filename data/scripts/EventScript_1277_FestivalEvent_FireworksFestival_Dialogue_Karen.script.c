#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1277_FestivalEvent_FireworksFestival_Dialogue_Karen.h"

void EventScript_1277_FestivalEvent_FireworksFestival_Dialogue_Karen(void)
{
    if (HasMetNpc(ENTITY_KAREN) == FALSE)
    {
        MarkNpcSpokenTo(ENTITY_KAREN);
    }
    SetEntityFacing(ENTITY_KAREN, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    if (WasNpcSpokenToJustNow(ENTITY_KAREN) == FALSE)
    {
        AddNpcFriendship(ENTITY_KAREN, 5);
    }
    MarkNpcSpokenTo(ENTITY_KAREN);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_KAREN_HAPPY);
    SetTalkNameplateCharacter(ENTITY_KAREN);
    ShowTalkMessage(gText_FestivalEvent_FireworksFestival_Dialogue_Karen);
    CloseTalkWindow();
    if (WasNpcSpokenToJustNow(ENTITY_RICK) && WasNpcSpokenToJustNow(ENTITY_GRAY) && WasNpcSpokenToJustNow(ENTITY_DOCTOR) && (VarGet(VAR_YEAR) == 1 && WasNpcSpokenToJustNow(ENTITY_CLIFF) || VarGet(VAR_YEAR) != 1 && (WasNpcSpokenToJustNow(ENTITY_CLIFF) || VarGet(VAR_TOLD_CLIFF_ABOUT_GRAPE_HARVEST_JOB) == FALSE)) && WasNpcSpokenToJustNow(ENTITY_KAI) && WasNpcSpokenToJustNow(ENTITY_KAREN) && WasNpcSpokenToJustNow(ENTITY_ELLI) && WasNpcSpokenToJustNow(ENTITY_ANN) && WasNpcSpokenToJustNow(ENTITY_POPURI) && WasNpcSpokenToJustNow(ENTITY_MARY))
    {
        VarSet(VAR_FIREWORKS_FESTIVAL_PARTNER, FESTIVAL_FIREWORKS_PARTNER_NONE);
        FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
        JumpToScript(EventScript_1272_FestivalEvent_FireworksFestival_PartnerDialogueAndClosing);
    }
    SetEntityFacing(ENTITY_KAREN, FACING_RIGHT);
}
