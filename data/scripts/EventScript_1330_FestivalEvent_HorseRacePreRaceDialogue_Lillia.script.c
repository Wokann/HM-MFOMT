#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1330_FestivalEvent_HorseRacePreRaceDialogue_Lillia.h"

void EventScript_1330_FestivalEvent_HorseRacePreRaceDialogue_Lillia(void)
{
    if (HasMetNpc(ENTITY_LILLIA) == FALSE)
    {
        MarkNpcSpokenTo(ENTITY_LILLIA);
    }
    SetEntityFacing(ENTITY_LILLIA, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    if (VarGet(VAR_FALL_FESTIVAL_HORSE_RACE_PLAYER_ENTRY_SELECTED) == FESTIVAL_PLAYER_ENTRY_NOT_SELECTED)
    {
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_LILLIA_HAPPY);
        SetTalkNameplateCharacter(ENTITY_LILLIA);
        ShowTalkMessage(gText_FestivalEvent_HorseRacePreRaceDialogue_Lillia_ItsAPerfectDayForHorse);
    }
    else
    {
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_LILLIA_NORMAL);
        SetTalkNameplateCharacter(ENTITY_LILLIA);
        ShowTalkMessage(gText_FestivalEvent_HorseRacePreRaceDialogue_Lillia_AreYouRacingIHopeYou);
    }
    CloseTalkWindow();
    if (WasNpcSpokenToToday(ENTITY_LILLIA) == FALSE)
    {
        AddNpcFriendship(ENTITY_LILLIA, 5);
    }
    MarkNpcSpokenTo(ENTITY_LILLIA);
    SetEntityFacing(ENTITY_LILLIA, FACING_LEFT);
}
