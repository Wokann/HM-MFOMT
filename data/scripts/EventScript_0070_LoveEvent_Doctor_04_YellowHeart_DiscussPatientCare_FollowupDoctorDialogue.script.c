#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0070_LoveEvent_Doctor_04_YellowHeart_DiscussPatientCare_FollowupDoctorDialogue.h"

void EventScript_0070_LoveEvent_Doctor_04_YellowHeart_DiscussPatientCare_FollowupDoctorDialogue(void)
{
    SetEntityFacing(ENTITY_DOCTOR, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    if (VarGet(VAR_DOCTOR_YELLOW_HEART_EVENT_CHOICE) == DOCTOR_YELLOW_HEART_RESPONSE_OPEN_YOUR_HEART)
    {
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_DOCTOR_HAPPY);
        SetTalkNameplateCharacter(ENTITY_DOCTOR);
        ShowTalkHeartIndicator(ENTITY_DOCTOR);
        ShowTalkMessage(gText_LoveEvent_Doctor_04_YellowHeart_OpenHeartResponse_FollowupDoctorEncouraged);
        CloseTalkWindow();
    }
    else
    {
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_DOCTOR_NORMAL);
        SetTalkNameplateCharacter(ENTITY_DOCTOR);
        ShowTalkHeartIndicator(ENTITY_DOCTOR);
        ShowTalkMessage(gText_LoveEvent_Doctor_04_YellowHeart_FineResponse_FollowupDoctorStrugglesToChange);
        CloseTalkWindow();
    }
    MarkNpcSpokenTo(ENTITY_DOCTOR);
    SetEntityFacing(ENTITY_DOCTOR, FACING_DOWN);
}
