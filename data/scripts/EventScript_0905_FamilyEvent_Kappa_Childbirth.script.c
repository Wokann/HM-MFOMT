#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0905_FamilyEvent_Kappa_Childbirth.h"

void EventScript_0905_FamilyEvent_Kappa_Childbirth(void)
{
    ChangeMap(MAP_FARMHOUSE, X(336), Y(116));
    PlayBGM(AUDIO_START_WEAK, AUDIO_BGM_LOVE_EVENT);
    PlaySoundSequence(AUDIO_START, AUDIO_SFX_BABY_CRY);
    WaitFrames(60);
    PlaySoundSequence(AUDIO_START, AUDIO_SFX_BABY_CRY);
    WaitFrames(60);
    CreatePlayerChildEntity();
    SetEntityPosition(ENTITY_PLAYER, X(336), Y(118), FACING_LEFT);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    SetEntityPosition(ENTITY_CHILD, X(416), Y(NEG(48)), FACING_DOWN);
    SetEntityAnimation(ENTITY_CHILD, ANIMATION_CHILD_NEWBORN);
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    WaitFrames(60);
    FadeInScreenWithoutSceneHook(SCREEN_FADE_STYLE_BLACK, SCREEN_FADE_SPEED_FAST);
    FadeInScreenWithoutSceneHook(SCREEN_FADE_STYLE_BLACK, SCREEN_FADE_SPEED_FAST);
    FadeOutScreen(SCREEN_FADE_STYLE_BLACK, SCREEN_FADE_SPEED_NORMAL);
    SetEntityPosition(ENTITY_KAPPA, X(260), Y(118), FACING_RIGHT);
    SetEntityAnimation(ENTITY_KAPPA, ANIMATION_KAPPA_IDLE);
    FadeInScreen(SCREEN_FADE_STYLE_BLACK, SCREEN_FADE_SPEED_NORMAL);
    WaitFrames(60);
    ShowEntityEmote(ENTITY_PLAYER, ENTITY_EMOTE_EXCLAMATION, FALSE);
    PlaySoundSequence(AUDIO_START, AUDIO_SFX_ATTENTION_CHIME);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_KAPPA_NORMAL);
    SetTalkNameplateCharacter(ENTITY_KAPPA);
    ShowTalkMessage(gText_FamilyEvent_Kappa_Childbirth_KappaAnnouncesChildBorn);
    CloseTalkWindow();
    ShowEntityEmote(ENTITY_PLAYER, ENTITY_EMOTE_QUESTION, FALSE);
    PlaySoundSequence(AUDIO_START, AUDIO_SFX_QUESTION_EMOTE);
    WaitFrames(60);
    WaitFrames(30);
    SetEntityFacing(ENTITY_PLAYER, FACING_RIGHT);
    WaitFrames(30);
    ShowEntityEmote(ENTITY_PLAYER, ENTITY_EMOTE_EXCLAMATION, FALSE);
    PlaySoundSequence(AUDIO_START, AUDIO_SFX_ATTENTION_CHIME);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_KAPPA_NORMAL);
    SetTalkNameplateCharacter(ENTITY_KAPPA);
    ShowTalkMessage(gText_FamilyEvent_Kappa_Childbirth_KappaRequestsChildName);
    CloseTalkWindow();
    FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    OpenNameEntry(NAME_ENTRY_CHILD, NAME_ENTRY_SINGLETON_SLOT);
    FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_KAPPA_NORMAL);
    SetTalkNameplateCharacter(ENTITY_KAPPA);
    ShowTalkMessage(gText_FamilyEvent_Kappa_Childbirth_KappaSilentlyAcknowledgesChildName);
    CloseTalkWindow();
    FadeInScreenWithoutSceneHook(SCREEN_FADE_STYLE_BLACK, SCREEN_FADE_SPEED_FAST);
    FadeInScreenWithoutSceneHook(SCREEN_FADE_STYLE_BLACK, SCREEN_FADE_SPEED_FAST);
    FadeOutScreen(SCREEN_FADE_STYLE_BLACK, SCREEN_FADE_SPEED_NORMAL);
    MoveEntityOffMap(ENTITY_KAPPA);
    WaitFrames(30);
    FadeInScreen(SCREEN_FADE_STYLE_BLACK, SCREEN_FADE_SPEED_NORMAL);
    WaitFrames(60);
    FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    OpenTalkWindow();
    ShowTalkMessage(gText_FamilyEvent_Kappa_Childbirth_PlayerCelebratesMotherhoodAndThanksChild);
    CloseTalkWindow();
    MarkNpcSpokenTo(ENTITY_KAPPA);
    AddMarriageCandidateLove(ENTITY_KAPPA, 3000);
    VarSet(VAR_KAPPA_CHILDBIRTH_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
    JumpToScript(EventScript_1056_SystemEvent_PreserveLocationAndAdvanceToNextDay);
}
