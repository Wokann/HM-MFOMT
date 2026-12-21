#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1249_FestivalEvent_CowFestival_PreJudgingDialogue_Basil.h"

void EventScript_1249_FestivalEvent_CowFestival_PreJudgingDialogue_Basil(void)
{
    if (HasMetNpc(ENTITY_BASIL) == FALSE)
    {
        MarkNpcSpokenTo(ENTITY_BASIL);
    }
    SetEntityFacing(ENTITY_BASIL, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    if (VarGet(VAR_COW_FESTIVAL_PLAYER_ENTRY_SELECTED) == FESTIVAL_PLAYER_ENTRY_NOT_SELECTED)
    {
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_BASIL_HAPPY);
        SetTalkNameplateCharacter(ENTITY_BASIL);
        ShowTalkMessage(gText_FestivalEvent_CowFestival_PreJudgingDialogue_Basil_GoodGirlILoveAnimalsEspecially);
    }
    else
    {
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_BASIL_HAPPY);
        SetTalkNameplateCharacter(ENTITY_BASIL);
        ShowTalkMessage(gText_FestivalEvent_CowFestival_PreJudgingDialogue_Basil_IThinkYourCowHasA);
    }
    CloseTalkWindow();
    if (WasNpcSpokenToToday(ENTITY_BASIL) == FALSE)
    {
        AddNpcFriendship(ENTITY_BASIL, 5);
    }
    MarkNpcSpokenTo(ENTITY_BASIL);
    SetEntityFacing(ENTITY_BASIL, FACING_UP);
}
