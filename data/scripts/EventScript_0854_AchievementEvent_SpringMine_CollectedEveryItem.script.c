#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0854_AchievementEvent_SpringMine_CollectedEveryItem.h"

void EventScript_0854_AchievementEvent_SpringMine_CollectedEveryItem(void)
{
    VarSet(VAR_ACHIEVEMENT_COLLECTED_EVERY_SPRING_MINE_ITEM_STATE, ACHIEVEMENT_EVENT_PRESENTING);
    FadeInScreenWithoutSceneHook(SCREEN_FADE_STYLE_WHITE, SCREEN_FADE_SPEED_FAST);
    FadeInScreenWithoutSceneHook(SCREEN_FADE_STYLE_WHITE, SCREEN_FADE_SPEED_FAST);
    FadeOutScreen(SCREEN_FADE_STYLE_WHITE, SCREEN_FADE_SPEED_NORMAL);
    PlaySoundSequence(AUDIO_START, AUDIO_SFX_HARVEST_GODDESS_APPEARS);
    OpenTalkWindow();
    SetTalkNameplateCharacter(ENTITY_HARVEST_GODDESS);
    SetTalkPortrait(TALK_PORTRAIT_HARVEST_GODDESS_HAPPY);
    ShowTalkMessage(gText_AchievementEvent_SpringMine_CollectedEveryItem);
    CloseTalkWindow();
    MarkNpcSpokenTo(ENTITY_HARVEST_GODDESS);
    AddNpcFriendship(ENTITY_HARVEST_GODDESS, 20);
    VarSet(VAR_ACHIEVEMENT_COLLECTED_EVERY_SPRING_MINE_ITEM_STATE, ACHIEVEMENT_EVENT_COMPLETED);
    FadeInScreen(SCREEN_FADE_STYLE_WHITE, SCREEN_FADE_SPEED_NORMAL);
}
