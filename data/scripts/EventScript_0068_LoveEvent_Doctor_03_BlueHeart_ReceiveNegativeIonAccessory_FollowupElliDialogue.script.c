#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0068_LoveEvent_Doctor_03_BlueHeart_ReceiveNegativeIonAccessory_FollowupElliDialogue.h"

void EventScript_0068_LoveEvent_Doctor_03_BlueHeart_ReceiveNegativeIonAccessory_FollowupElliDialogue(void)
{
    SetEntityFacing(ENTITY_ELLI, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_ELLI_HAPPY);
    SetTalkNameplateCharacter(ENTITY_ELLI);
    ShowTalkMessage(gText_LoveEvent_Doctor_03_BlueHeart_ReceiveNegativeIonAccessory_FollowupElliDialogue);
    CloseTalkWindow();
    MarkNpcSpokenTo(ENTITY_ELLI);
    SetEntityFacing(ENTITY_ELLI, FACING_DOWN);
}
