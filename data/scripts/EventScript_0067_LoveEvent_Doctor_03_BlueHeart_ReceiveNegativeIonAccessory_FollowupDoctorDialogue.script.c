#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0067_LoveEvent_Doctor_03_BlueHeart_ReceiveNegativeIonAccessory_FollowupDoctorDialogue.h"

void EventScript_0067_LoveEvent_Doctor_03_BlueHeart_ReceiveNegativeIonAccessory_FollowupDoctorDialogue(void)
{
    SetEntityFacing(ENTITY_DOCTOR, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_DOCTOR_HAPPY);
    SetTalkNameplateCharacter(ENTITY_DOCTOR);
    ShowTalkHeartIndicator(ENTITY_DOCTOR);
    ShowTalkMessage(gText_LoveEvent_Doctor_03_BlueHeart_ReceiveNegativeIonAccessory_FollowupDoctorDialogue);
    CloseTalkWindow();
    MarkNpcSpokenTo(ENTITY_DOCTOR);
    SetEntityFacing(ENTITY_DOCTOR, FACING_DOWN);
}
