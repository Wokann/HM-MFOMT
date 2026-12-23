#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0910_FamilyEvent_Kappa_ChildFirstSteps.h"

void EventScript_0910_FamilyEvent_Kappa_ChildFirstSteps(void)
{
    ChangeMap(MAP_FARMHOUSE, X(332), Y(124));
    PlayBGM(AUDIO_START_WEAK, AUDIO_BGM_LOVE_EVENT);
    SetEntityPosition(ENTITY_PLAYER, X(332), Y(124), FACING_RIGHT);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    SetEntityPosition(ENTITY_CHILD, X(180), Y(124), FACING_RIGHT);
    SetEntityAnimation(ENTITY_CHILD, ANIMATION_CHILD_WALKING_IDLE);
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    WaitFrames(60);
    FadeInScreenWithoutSceneHook(SCREEN_FADE_STYLE_BLACK, SCREEN_FADE_SPEED_FAST);
    FadeInScreenWithoutSceneHook(SCREEN_FADE_STYLE_BLACK, SCREEN_FADE_SPEED_FAST);
    FadeOutScreen(SCREEN_FADE_STYLE_BLACK, SCREEN_FADE_SPEED_NORMAL);
    SetEntityPosition(ENTITY_KAPPA, X(260), Y(118), FACING_DOWN);
    SetEntityAnimation(ENTITY_KAPPA, ANIMATION_KAPPA_IDLE);
    FadeInScreen(SCREEN_FADE_STYLE_BLACK, SCREEN_FADE_SPEED_NORMAL);
    WaitFrames(60);
    ShowEntityEmote(ENTITY_PLAYER, ENTITY_EMOTE_EXCLAMATION, FALSE);
    PlaySoundSequence(AUDIO_START, AUDIO_SFX_ATTENTION_CHIME);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_KAPPA_NORMAL);
    SetTalkNameplateCharacter(ENTITY_KAPPA);
    ShowTalkMessage(gText_FamilyEvent_Kappa_ChildFirstSteps_KappaAsksPlayerToWatchChild);
    CloseTalkWindow();
    ShowEntityEmote(ENTITY_PLAYER, ENTITY_EMOTE_QUESTION, FALSE);
    PlaySoundSequence(AUDIO_START, AUDIO_SFX_QUESTION_EMOTE);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_CHILD_HAPPY);
    SetTalkNameplateCharacter(ENTITY_CHILD);
    ShowTalkMessage(gText_FamilyEvent_Kappa_ChildFirstSteps_ChildCallsPlayerMama);
    CloseTalkWindow();
    SetEntityFacing(ENTITY_PLAYER, FACING_LEFT);
    WaitFrames(60);
    SetEntityAnimation(ENTITY_CHILD, ANIMATION_CHILD_FIRST_STEPS_WALK);
    MoveEntityXTo(ENTITY_CHILD, X(245), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    ShowEntityEmote(ENTITY_PLAYER, ENTITY_EMOTE_EXCLAMATION, FALSE);
    PlaySoundSequence(AUDIO_START, AUDIO_SFX_ATTENTION_CHIME);
    WaitForEntityMovement(ENTITY_CHILD);
    SetEntityAnimation(ENTITY_CHILD, ANIMATION_CHILD_WALKING_IDLE);
    WaitFrames(30);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_KAPPA_NORMAL);
    SetTalkNameplateCharacter(ENTITY_KAPPA);
    ShowTalkMessage(gText_FamilyEvent_Kappa_ChildFirstSteps_KappaSilentlyReactsToFirstSteps);
    CloseTalkWindow();
    FadeInScreenWithoutSceneHook(SCREEN_FADE_STYLE_BLACK, SCREEN_FADE_SPEED_FAST);
    FadeInScreenWithoutSceneHook(SCREEN_FADE_STYLE_BLACK, SCREEN_FADE_SPEED_FAST);
    FadeOutScreen(SCREEN_FADE_STYLE_BLACK, SCREEN_FADE_SPEED_NORMAL);
    MoveEntityOffMap(ENTITY_KAPPA);
    WaitFrames(30);
    FadeInScreen(SCREEN_FADE_STYLE_BLACK, SCREEN_FADE_SPEED_NORMAL);
    WaitFrames(60);
    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_LOWER_HEAD);
    WaitFrames(60);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    AddMarriageCandidateLove(ENTITY_KAPPA, 3000);
    AddNpcFriendship(ENTITY_CHILD, 20);
    MarkNpcSpokenTo(ENTITY_KAPPA);
    MarkNpcSpokenTo(ENTITY_CHILD);
    VarSet(VAR_CHILD_CAN_WALK, CHILD_WALKING_CAN_WALK);
    EnableScriptedNpcControl();
    SetEntityEventScript(ENTITY_CHILD, EventScript_0911_FamilyEvent_Kappa_ChildFirstSteps_FollowupChildDialogue);
    VarSet(VAR_KAPPA_CHILD_FIRST_STEPS_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
}
