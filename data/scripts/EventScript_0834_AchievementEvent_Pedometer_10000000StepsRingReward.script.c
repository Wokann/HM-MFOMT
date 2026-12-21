#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0834_AchievementEvent_Pedometer_10000000StepsRingReward.h"

void EventScript_0834_AchievementEvent_Pedometer_10000000StepsRingReward(void)
{
    VarSet(VAR_ACHIEVEMENT_WALKED_10000000_STEPS_STATE, ACHIEVEMENT_EVENT_PRESENTING);
    SetPlayerActorUpdateSuspended(TRUE);
    FadeInScreenWithoutSceneHook(SCREEN_FADE_STYLE_WHITE, SCREEN_FADE_SPEED_FAST);
    FadeInScreenWithoutSceneHook(SCREEN_FADE_STYLE_WHITE, SCREEN_FADE_SPEED_FAST);
    FadeOutScreen(SCREEN_FADE_STYLE_WHITE, SCREEN_FADE_SPEED_NORMAL);
    PlaySoundSequence(AUDIO_START, AUDIO_SFX_HARVEST_GODDESS_APPEARS);
    OpenTalkWindow();
    SetTalkNameplateCharacter(ENTITY_HARVEST_GODDESS);
    SetTalkPortrait(TALK_PORTRAIT_HARVEST_GODDESS_HAPPY);
    ShowTalkMessage(gText_AchievementEvent_Pedometer_10000000StepsRingReward_HarvestGoddessAnnouncement);
    CloseTalkWindow();
    MarkNpcSpokenTo(ENTITY_HARVEST_GODDESS);
    VarSet(VAR_TEN_MILLION_STEPS_RING_OBTAINED, TRUE);
    if (VarGet(VAR_ANNIVERSARY_RING_OBTAINED) == TRUE && VarGet(VAR_TEN_MILLION_STEPS_RING_OBTAINED) == TRUE && VarGet(VAR_BIRTHDAY_RING_OBTAINED) == TRUE && VarGet(VAR_WEDDING_RING_OBTAINED) == TRUE && VarGet(VAR_MAILBOX_RING_OBTAINED) == TRUE && VarGet(VAR_STARRY_NIGHT_RING_OBTAINED) == TRUE && VarGet(VAR_WINTER_THANKSGIVING_RING_OBTAINED) == TRUE && VarGet(VAR_ALL_SEVEN_RINGS_COMPLETION_STATE) != TRUE)
    {
        PlaySoundSequence(AUDIO_START, AUDIO_SFX_HARVEST_GODDESS_APPEARS);
        OpenTalkWindow();
        SetTalkNameplateCharacter(ENTITY_HARVEST_GODDESS);
        SetTalkPortrait(TALK_PORTRAIT_HARVEST_GODDESS_HAPPY);
        ShowTalkMessage(gText_AchievementEvent_Pedometer_10000000StepsRingReward_RingRewardAnnouncement);
        CloseTalkWindow();
        MarkNpcSpokenTo(ENTITY_HARVEST_GODDESS);
        VarSet(VAR_ALL_SEVEN_RINGS_COMPLETION_STATE, TRUE);
    }
    AddNpcFriendship(ENTITY_HARVEST_GODDESS, 20);
    VarSet(VAR_ACHIEVEMENT_WALKED_10000000_STEPS_STATE, ACHIEVEMENT_EVENT_COMPLETED);
    FadeInScreen(SCREEN_FADE_STYLE_WHITE, SCREEN_FADE_SPEED_NORMAL);
    SetPlayerActorUpdateSuspended(FALSE);
}
