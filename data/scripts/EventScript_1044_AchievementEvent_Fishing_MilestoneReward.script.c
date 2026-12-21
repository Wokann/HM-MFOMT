#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1044_AchievementEvent_Fishing_MilestoneReward.h"

void EventScript_1044_AchievementEvent_Fishing_MilestoneReward(void)
{
    int var_0, var_1, var_2;
    var_0 = GetCaughtFishSizeInCentimeters();
    var_1 = var_0 / 100;
    var_2 = var_0 % 100;
    SetTextVariableToCaughtFishName(TEXT_VARIABLE_1);
    OpenTalkWindow();
    if (var_0 == 0)
    {
        ShowInstantTalkMessage(gText_AchievementEvent_Fishing_MilestoneReward_CaughtFishWithoutSize);
    }
    else
    {
        if (var_1 == 0)
        {
            SetTextVariableToNumber(TEXT_VARIABLE_2, var_2);
            ShowInstantTalkMessage(gText_AchievementEvent_Fishing_MilestoneReward_CaughtFishSizeInCentimeters);
        }
        else
        {
            if (var_2 == 0)
            {
                SetTextVariableToNumber(TEXT_VARIABLE_2, var_1);
                ShowInstantTalkMessage(gText_AchievementEvent_Fishing_MilestoneReward_CaughtFishSizeInMeters);
            }
            else
            {
                SetTextVariableToNumber(TEXT_VARIABLE_2, var_1);
                SetTextVariableToNumber(TEXT_VARIABLE_3, var_2);
                ShowInstantTalkMessage(gText_AchievementEvent_Fishing_MilestoneReward_CaughtFishSizeInMetersAndCentimeters);
            }
        }
    }
    if (IsKingFishCatch())
    {
        PlaySoundSequence(AUDIO_START, AUDIO_SFX_SUCCESS);
        ShowInstantTalkMessage(gText_AchievementEvent_Fishing_MilestoneReward_CaughtKingFish);
    }
    else
    {
        if (IsCaughtFishAtMaximumSize())
        {
            ShowInstantTalkMessage(gText_AchievementEvent_Fishing_MilestoneReward_CaughtMaximumSizeFish);
        }
    }
    CloseTalkWindow();
    if (IsKingFishCatch())
    {
        UsePlayerHeldItem();
    }
    if (VarGet(VAR_ACHIEVEMENT_CAUGHT_10000_FISH_STATE) == ACHIEVEMENT_EVENT_NOT_REACHED && GetTotalFishCaught() >= 10000 && var_0 != 0)
    {
        VarSet(VAR_ACHIEVEMENT_CAUGHT_10000_FISH_STATE, ACHIEVEMENT_EVENT_PRESENTING);
        FadeInScreenWithoutSceneHook(SCREEN_FADE_STYLE_WHITE, SCREEN_FADE_SPEED_FAST);
        FadeInScreenWithoutSceneHook(SCREEN_FADE_STYLE_WHITE, SCREEN_FADE_SPEED_FAST);
        FadeOutScreen(SCREEN_FADE_STYLE_WHITE, SCREEN_FADE_SPEED_NORMAL);
        PlaySoundSequence(AUDIO_START, AUDIO_SFX_HARVEST_GODDESS_APPEARS);
        OpenTalkWindow();
        SetTalkNameplateCharacter(ENTITY_HARVEST_GODDESS);
        SetTalkPortrait(TALK_PORTRAIT_HARVEST_GODDESS_HAPPY);
        ShowTalkMessage(gText_AchievementEvent_Fishing_MilestoneReward_Caught10000FishMilestone);
        CloseTalkWindow();
        MarkNpcSpokenTo(ENTITY_HARVEST_GODDESS);
        AddNpcFriendship(ENTITY_HARVEST_GODDESS, 20);
        VarSet(VAR_ACHIEVEMENT_CAUGHT_10000_FISH_STATE, ACHIEVEMENT_EVENT_COMPLETED);
        FadeInScreen(SCREEN_FADE_STYLE_WHITE, SCREEN_FADE_SPEED_NORMAL);
    }
    if (VarGet(VAR_ACHIEVEMENT_CAUGHT_100000_FISH_STATE) == ACHIEVEMENT_EVENT_NOT_REACHED && GetTotalFishCaught() >= 100000 && var_0 != 0)
    {
        VarSet(VAR_ACHIEVEMENT_CAUGHT_100000_FISH_STATE, ACHIEVEMENT_EVENT_PRESENTING);
        FadeInScreenWithoutSceneHook(SCREEN_FADE_STYLE_WHITE, SCREEN_FADE_SPEED_FAST);
        FadeInScreenWithoutSceneHook(SCREEN_FADE_STYLE_WHITE, SCREEN_FADE_SPEED_FAST);
        FadeOutScreen(SCREEN_FADE_STYLE_WHITE, SCREEN_FADE_SPEED_NORMAL);
        PlaySoundSequence(AUDIO_START, AUDIO_SFX_HARVEST_GODDESS_APPEARS);
        OpenTalkWindow();
        SetTalkNameplateCharacter(ENTITY_HARVEST_GODDESS);
        SetTalkPortrait(TALK_PORTRAIT_HARVEST_GODDESS_HAPPY);
        ShowTalkMessage(gText_AchievementEvent_Fishing_MilestoneReward_Caught100000FishMilestone);
        CloseTalkWindow();
        MarkNpcSpokenTo(ENTITY_HARVEST_GODDESS);
        AddNpcFriendship(ENTITY_HARVEST_GODDESS, 20);
        VarSet(VAR_ACHIEVEMENT_CAUGHT_100000_FISH_STATE, ACHIEVEMENT_EVENT_COMPLETED);
        FadeInScreen(SCREEN_FADE_STYLE_WHITE, SCREEN_FADE_SPEED_NORMAL);
    }
    if (VarGet(VAR_ACHIEVEMENT_CAUGHT_1000000_FISH_STATE) == ACHIEVEMENT_EVENT_NOT_REACHED && GetTotalFishCaught() >= 1000000 && var_0 != 0)
    {
        VarSet(VAR_ACHIEVEMENT_CAUGHT_1000000_FISH_STATE, ACHIEVEMENT_EVENT_PRESENTING);
        FadeInScreenWithoutSceneHook(SCREEN_FADE_STYLE_WHITE, SCREEN_FADE_SPEED_FAST);
        FadeInScreenWithoutSceneHook(SCREEN_FADE_STYLE_WHITE, SCREEN_FADE_SPEED_FAST);
        FadeOutScreen(SCREEN_FADE_STYLE_WHITE, SCREEN_FADE_SPEED_NORMAL);
        PlaySoundSequence(AUDIO_START, AUDIO_SFX_HARVEST_GODDESS_APPEARS);
        OpenTalkWindow();
        SetTalkNameplateCharacter(ENTITY_HARVEST_GODDESS);
        SetTalkPortrait(TALK_PORTRAIT_HARVEST_GODDESS_HAPPY);
        ShowTalkMessage(gText_AchievementEvent_Fishing_MilestoneReward_Caught1000000FishMilestone);
        CloseTalkWindow();
        MarkNpcSpokenTo(ENTITY_HARVEST_GODDESS);
        AddNpcFriendship(ENTITY_HARVEST_GODDESS, 20);
        VarSet(VAR_ACHIEVEMENT_CAUGHT_1000000_FISH_STATE, ACHIEVEMENT_EVENT_COMPLETED);
        FadeInScreen(SCREEN_FADE_STYLE_WHITE, SCREEN_FADE_SPEED_NORMAL);
    }
    if (VarGet(VAR_ACHIEVEMENT_CAUGHT_10000000_FISH_STATE) == ACHIEVEMENT_EVENT_NOT_REACHED && GetTotalFishCaught() >= 10000000 && var_0 != 0)
    {
        VarSet(VAR_ACHIEVEMENT_CAUGHT_10000000_FISH_STATE, ACHIEVEMENT_EVENT_PRESENTING);
        FadeInScreenWithoutSceneHook(SCREEN_FADE_STYLE_WHITE, SCREEN_FADE_SPEED_FAST);
        FadeInScreenWithoutSceneHook(SCREEN_FADE_STYLE_WHITE, SCREEN_FADE_SPEED_FAST);
        FadeOutScreen(SCREEN_FADE_STYLE_WHITE, SCREEN_FADE_SPEED_NORMAL);
        PlaySoundSequence(AUDIO_START, AUDIO_SFX_HARVEST_GODDESS_APPEARS);
        OpenTalkWindow();
        SetTalkNameplateCharacter(ENTITY_HARVEST_GODDESS);
        SetTalkPortrait(TALK_PORTRAIT_HARVEST_GODDESS_HAPPY);
        ShowTalkMessage(gText_AchievementEvent_Fishing_MilestoneReward_Caught10000000FishMilestone);
        CloseTalkWindow();
        MarkNpcSpokenTo(ENTITY_HARVEST_GODDESS);
        AddNpcFriendship(ENTITY_HARVEST_GODDESS, 20);
        VarSet(VAR_ACHIEVEMENT_CAUGHT_10000000_FISH_STATE, ACHIEVEMENT_EVENT_COMPLETED);
        FadeInScreen(SCREEN_FADE_STYLE_WHITE, SCREEN_FADE_SPEED_NORMAL);
    }
    if (VarGet(VAR_ACHIEVEMENT_CAUGHT_100000000_FISH_STATE) == ACHIEVEMENT_EVENT_NOT_REACHED && GetTotalFishCaught() >= 100000000 && var_0 != 0)
    {
        VarSet(VAR_ACHIEVEMENT_CAUGHT_100000000_FISH_STATE, ACHIEVEMENT_EVENT_PRESENTING);
        FadeInScreenWithoutSceneHook(SCREEN_FADE_STYLE_WHITE, SCREEN_FADE_SPEED_FAST);
        FadeInScreenWithoutSceneHook(SCREEN_FADE_STYLE_WHITE, SCREEN_FADE_SPEED_FAST);
        FadeOutScreen(SCREEN_FADE_STYLE_WHITE, SCREEN_FADE_SPEED_NORMAL);
        PlaySoundSequence(AUDIO_START, AUDIO_SFX_HARVEST_GODDESS_APPEARS);
        OpenTalkWindow();
        SetTalkNameplateCharacter(ENTITY_HARVEST_GODDESS);
        SetTalkPortrait(TALK_PORTRAIT_HARVEST_GODDESS_HAPPY);
        ShowTalkMessage(gText_AchievementEvent_Fishing_MilestoneReward_Caught100000000FishMilestone);
        CloseTalkWindow();
        MarkNpcSpokenTo(ENTITY_HARVEST_GODDESS);
        AddNpcFriendship(ENTITY_HARVEST_GODDESS, 20);
        VarSet(VAR_ACHIEVEMENT_CAUGHT_100000000_FISH_STATE, ACHIEVEMENT_EVENT_COMPLETED);
        FadeInScreen(SCREEN_FADE_STYLE_WHITE, SCREEN_FADE_SPEED_NORMAL);
    }
    if (VarGet(VAR_ACHIEVEMENT_CAUGHT_1000000000_FISH_STATE) == ACHIEVEMENT_EVENT_NOT_REACHED && GetTotalFishCaught() >= 1000000000 && var_0 != 0)
    {
        VarSet(VAR_ACHIEVEMENT_CAUGHT_1000000000_FISH_STATE, ACHIEVEMENT_EVENT_PRESENTING);
        FadeInScreenWithoutSceneHook(SCREEN_FADE_STYLE_WHITE, SCREEN_FADE_SPEED_FAST);
        FadeInScreenWithoutSceneHook(SCREEN_FADE_STYLE_WHITE, SCREEN_FADE_SPEED_FAST);
        FadeOutScreen(SCREEN_FADE_STYLE_WHITE, SCREEN_FADE_SPEED_NORMAL);
        PlaySoundSequence(AUDIO_START, AUDIO_SFX_HARVEST_GODDESS_APPEARS);
        OpenTalkWindow();
        SetTalkNameplateCharacter(ENTITY_HARVEST_GODDESS);
        SetTalkPortrait(TALK_PORTRAIT_HARVEST_GODDESS_HAPPY);
        ShowTalkMessage(gText_AchievementEvent_Fishing_MilestoneReward_Caught1000000000FishMilestone);
        CloseTalkWindow();
        MarkNpcSpokenTo(ENTITY_HARVEST_GODDESS);
        AddNpcFriendship(ENTITY_HARVEST_GODDESS, 20);
        VarSet(VAR_ACHIEVEMENT_CAUGHT_1000000000_FISH_STATE, ACHIEVEMENT_EVENT_COMPLETED);
        FadeInScreen(SCREEN_FADE_STYLE_WHITE, SCREEN_FADE_SPEED_NORMAL);
    }
    if (VarGet(VAR_ACHIEVEMENT_CAUGHT_EVERY_FISH_SPECIES_STATE) == ACHIEVEMENT_EVENT_NOT_REACHED && HasCaughtEveryFishSpecies())
    {
        VarSet(VAR_ACHIEVEMENT_CAUGHT_EVERY_FISH_SPECIES_STATE, ACHIEVEMENT_EVENT_PRESENTING);
        FadeInScreenWithoutSceneHook(SCREEN_FADE_STYLE_WHITE, SCREEN_FADE_SPEED_FAST);
        FadeInScreenWithoutSceneHook(SCREEN_FADE_STYLE_WHITE, SCREEN_FADE_SPEED_FAST);
        FadeOutScreen(SCREEN_FADE_STYLE_WHITE, SCREEN_FADE_SPEED_NORMAL);
        PlaySoundSequence(AUDIO_START, AUDIO_SFX_HARVEST_GODDESS_APPEARS);
        OpenTalkWindow();
        SetTalkNameplateCharacter(ENTITY_HARVEST_GODDESS);
        SetTalkPortrait(TALK_PORTRAIT_HARVEST_GODDESS_HAPPY);
        ShowTalkMessage(gText_AchievementEvent_Fishing_MilestoneReward_CaughtEveryFishSpeciesMilestone);
        CloseTalkWindow();
        MarkNpcSpokenTo(ENTITY_HARVEST_GODDESS);
        AddNpcFriendship(ENTITY_HARVEST_GODDESS, 20);
        VarSet(VAR_ACHIEVEMENT_CAUGHT_EVERY_FISH_SPECIES_STATE, ACHIEVEMENT_EVENT_COMPLETED);
        FadeInScreen(SCREEN_FADE_STYLE_WHITE, SCREEN_FADE_SPEED_NORMAL);
    }
}
