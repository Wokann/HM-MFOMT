#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0065_LoveEvent_Doctor_02_PurpleHeart_TestStrongMedicine_FollowupElliDialogue.h"

void EventScript_0065_LoveEvent_Doctor_02_PurpleHeart_TestStrongMedicine_FollowupElliDialogue(void)
{
    SetEntityFacing(ENTITY_ELLI, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_ELLI_NORMAL);
    SetTalkNameplateCharacter(ENTITY_ELLI);
    ShowTalkMessage(gText_LoveEvent_Doctor_02_PurpleHeart_TestStrongMedicine_FollowupElliDialogue);
    CloseTalkWindow();
    MarkNpcSpokenTo(ENTITY_ELLI);
    SetEntityFacing(ENTITY_ELLI, FACING_LEFT);
}
