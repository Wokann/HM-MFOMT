#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0248_LocationInteraction_ClinicDoctorRoomLocked.h"

void EventScript_0248_LocationInteraction_ClinicDoctorRoomLocked(void)
{
    int var_0;
    var_0 = FALSE;
    if (VarGet(VAR_DOCTOR_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
    {
        var_0 = TRUE;
    }
    else
    {
        if (VarGet(VAR_RICK_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && VarGet(VAR_KAI_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && VarGet(VAR_CLIFF_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && VarGet(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_GOURMET_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_DOCTOR_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && VarGet(VAR_ELLI_DOCTOR_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_ELLI_DOCTOR_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE)
        {
            if (GetMarriageCandidateLove(ENTITY_DOCTOR) <= LOVE_HEART_PURPLE_MIN)
            {
                var_0 = FALSE;
            }
            else
            {
                if (GetMarriageCandidateLove(ENTITY_DOCTOR) > LOVE_HEART_PURPLE_MIN)
                {
                    var_0 = FALSE;
                    if (GetMarriageCandidateLove(ENTITY_DOCTOR) > LOVE_HEART_GREEN_MIN)
                    {
                        var_0 = TRUE;
                    }
                }
            }
        }
        else
        {
            if (GetNpcFriendship(ENTITY_DOCTOR) <= 100)
            {
                var_0 = FALSE;
            }
            else
            {
                var_0 = TRUE;
            }
        }
    }
    if (var_0 == TRUE)
    {
        PlaySoundSequence(AUDIO_START, AUDIO_SFX_OPEN_DOOR);
        OpenDoor(DOOR_CLINIC_DOCTOR_ROOM);
    }
    else
    {
        OpenTalkWindow();
        ShowTalkMessage(gText_LocationInteraction_ClinicDoctorRoomLocked);
        CloseTalkWindow();
    }
}
