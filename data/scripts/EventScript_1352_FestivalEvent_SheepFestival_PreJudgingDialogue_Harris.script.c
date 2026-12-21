#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1352_FestivalEvent_SheepFestival_PreJudgingDialogue_Harris.h"

void EventScript_1352_FestivalEvent_SheepFestival_PreJudgingDialogue_Harris(void)
{
    if (HasMetNpc(ENTITY_HARRIS) == FALSE)
    {
        MarkNpcSpokenTo(ENTITY_HARRIS);
    }
    SetEntityFacing(ENTITY_HARRIS, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    if (VarGet(VAR_SHEEP_FESTIVAL_PLAYER_ENTRY_SELECTED) == FESTIVAL_PLAYER_ENTRY_NOT_SELECTED)
    {
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_HARRIS_NORMAL);
        SetTalkNameplateCharacter(ENTITY_HARRIS);
        ShowTalkMessage(gText_FestivalEvent_SheepFestival_PreJudgingDialogue_Harris_LookingAtTheseSheepJustPuts);
    }
    else
    {
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_HARRIS_HAPPY);
        SetTalkNameplateCharacter(ENTITY_HARRIS);
        ShowTalkMessage(gText_FestivalEvent_SheepFestival_PreJudgingDialogue_Harris_IllBePrayingForYourSheep);
    }
    CloseTalkWindow();
    if (WasNpcSpokenToToday(ENTITY_HARRIS) == FALSE)
    {
        AddNpcFriendship(ENTITY_HARRIS, 5);
    }
    MarkNpcSpokenTo(ENTITY_HARRIS);
    SetEntityFacing(ENTITY_HARRIS, FACING_DOWN);
}
