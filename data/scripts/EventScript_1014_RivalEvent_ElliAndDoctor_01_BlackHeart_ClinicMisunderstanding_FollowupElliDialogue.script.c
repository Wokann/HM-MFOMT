#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1014_RivalEvent_ElliAndDoctor_01_BlackHeart_ClinicMisunderstanding_FollowupElliDialogue.h"

void EventScript_1014_RivalEvent_ElliAndDoctor_01_BlackHeart_ClinicMisunderstanding_FollowupElliDialogue(void)
{
    SetEntityFacing(ENTITY_ELLI, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_ELLI_AFRAID);
    SetTalkNameplateCharacter(ENTITY_ELLI);
    ShowTalkMessage(gText_RivalEvent_ElliAndDoctor_01_BlackHeart_ClinicMisunderstanding_FollowupElliDialogue_ElliSighsInDisappointment);
    CloseTalkWindow();
    SetEntityFacing(ENTITY_ELLI, FACING_RIGHT);
    MarkNpcSpokenTo(ENTITY_ELLI);
}
