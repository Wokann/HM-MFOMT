#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0071_LoveEvent_Doctor_04_YellowHeart_DiscussPatientCare_FollowupElliDialogue.h"

void EventScript_0071_LoveEvent_Doctor_04_YellowHeart_DiscussPatientCare_FollowupElliDialogue(void)
{
    SetEntityFacing(ENTITY_ELLI, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    if (VarGet(VAR_DOCTOR_YELLOW_HEART_EVENT_CHOICE) == DOCTOR_YELLOW_HEART_RESPONSE_OPEN_YOUR_HEART)
    {
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_ELLI_SURPRISED);
        SetTalkNameplateCharacter(ENTITY_ELLI);
        ShowTalkMessage(gText_LoveEvent_Doctor_04_YellowHeart_OpenHeartResponse_FollowupElliNoticesChange);
        CloseTalkWindow();
    }
    else
    {
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_ELLI_AFRAID);
        SetTalkNameplateCharacter(ENTITY_ELLI);
        ShowTalkMessage(gText_LoveEvent_Doctor_04_YellowHeart_FineResponse_FollowupElliStillWorried);
        CloseTalkWindow();
    }
    MarkNpcSpokenTo(ENTITY_ELLI);
    SetEntityFacing(ENTITY_ELLI, FACING_DOWN);
}
