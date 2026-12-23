#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0238_LocationInteraction_InspectClinicBedDuringCliffRecovery.h"

void EventScript_0238_LocationInteraction_InspectClinicBedDuringCliffRecovery(void)
{
    if (VarGet(VAR_CLIFF_COLLAPSES_IN_SNOW_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED && VarGet(VAR_CLIFF_COLLAPSE_FOLLOWUP_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS && GetPlayerHeldArticleId() == ITEM_ARTICLE_PHOTO)
    {
        UsePlayerHeldItem();
        SetEntityAnimation(ENTITY_CLIFF, ANIMATION_CLIFF_HOSPITAL_BED_REACT);
        WaitFrames(60);
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_CLIFF_COLLAPSED);
        ShowTalkHeartIndicator(ENTITY_CLIFF);
        SetTalkNameplateCharacter(ENTITY_CLIFF);
        ShowTalkMessage(gText_LocationInteraction_InspectClinicBedDuringCliffRecovery_CliffRecognizesFamilyPhoto);
        SetTalkPortrait(TALK_PORTRAIT_CLIFF_NORMAL);
        ShowTalkMessage(gText_LocationInteraction_InspectClinicBedDuringCliffRecovery_CliffLearnsPlayerReturnedPhotoThroughAnn);
        SetTalkPortrait(TALK_PORTRAIT_CLIFF_AFRAID);
        ShowTalkMessage(gText_LocationInteraction_InspectClinicBedDuringCliffRecovery_CliffExplainsLeavingFamilyAndRegret);
        SetTalkPortrait(TALK_PORTRAIT_CLIFF_NORMAL);
        ShowTalkMessage(gText_LocationInteraction_InspectClinicBedDuringCliffRecovery_CliffApologizesAndThanksPlayerForPhoto);
        CloseTalkWindow();
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_SHAKE_HEAD_NO);
        WaitFrames(60);
        SetEntityAnimation(ENTITY_CLIFF, ANIMATION_CLIFF_HOSPITAL_BED_IDLE);
        WaitFrames(60);
        AddNpcFriendship(ENTITY_CLIFF, 20);
        MarkNpcSpokenTo(ENTITY_CLIFF);
    }
    else
    {
        if (VarGet(VAR_CLIFF_COLLAPSE_FOLLOWUP_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS)
        {
            OpenTalkWindow();
            ShowInstantTalkMessage(gText_LocationInteraction_InspectClinicBedDuringCliffRecovery_CliffIsSleepingWell);
            CloseTalkWindow();
        }
        else
        {
            OpenTalkWindow();
            ShowInstantTalkMessage(gText_LocationInteraction_InspectClinicBedDuringCliffRecovery_Bed);
            CloseTalkWindow();
        }
    }
}
