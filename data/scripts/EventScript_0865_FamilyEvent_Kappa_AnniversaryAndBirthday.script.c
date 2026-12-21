#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0865_FamilyEvent_Kappa_AnniversaryAndBirthday.h"

void EventScript_0865_FamilyEvent_Kappa_AnniversaryAndBirthday(void)
{
    int var_0;
    ChangeMap(MAP_FARMHOUSE, X(265), Y(138));
    PlayBGM(AUDIO_START_WEAK, AUDIO_BGM_LOVE_EVENT);
    SetEntityPosition(ENTITY_PLAYER, X(265), Y(138), FACING_UP);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    if (VarGet(VAR_KAPPA_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
    {
        if (VarGet(VAR_CHILD_AGE_DAYS) >= CHILD_AGE_DAYS_FAMILY_SCENE_AND_INJURY_EVENT_START)
        {
            SetEntityPosition(ENTITY_CHILD, X(292), Y(84), FACING_DOWN);
            if (VarGet(VAR_CHILD_CAN_WALK) == CHILD_WALKING_CAN_WALK)
            {
                SetEntityAnimation(ENTITY_CHILD, ANIMATION_CHILD_WALKING_IDLE);
            }
            else
            {
                SetEntityAnimation(ENTITY_CHILD, ANIMATION_CHILD_PRE_WALKING_IDLE);
            }
        }
        else
        {
            SetEntityPosition(ENTITY_CHILD, X(416), Y(NEG(48)), FACING_DOWN);
            SetEntityAnimation(ENTITY_CHILD, ANIMATION_CHILD_INFANT_SLEEPING);
        }
    }
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    WaitFrames(60);
    FadeInScreenWithoutSceneHook(SCREEN_FADE_STYLE_BLACK, SCREEN_FADE_SPEED_FAST);
    FadeInScreenWithoutSceneHook(SCREEN_FADE_STYLE_BLACK, SCREEN_FADE_SPEED_FAST);
    FadeOutScreen(SCREEN_FADE_STYLE_BLACK, SCREEN_FADE_SPEED_NORMAL);
    SetEntityPosition(ENTITY_KAPPA, X(265), Y(114), FACING_DOWN);
    SetEntityAnimation(ENTITY_KAPPA, ANIMATION_KAPPA_IDLE);
    FadeInScreen(SCREEN_FADE_STYLE_BLACK, SCREEN_FADE_SPEED_NORMAL);
    WaitFrames(60);
    ShowEntityEmote(ENTITY_PLAYER, ENTITY_EMOTE_EXCLAMATION, FALSE);
    PlaySoundSequence(AUDIO_START, AUDIO_SFX_ATTENTION_CHIME);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_KAPPA_NORMAL);
    SetTalkNameplateCharacter(ENTITY_KAPPA);
    ShowTalkMessage(gText_FamilyEvent_Kappa_AnniversaryAndBirthday_WhatsToday);
    CloseTalkWindow();
    OpenTalkWindow();
    var_0 = Show3TalkChoices(gText_FamilyEvent_Kappa_AnniversaryAndBirthday_KappasBirthday, gText_FamilyEvent_Kappa_AnniversaryAndBirthday_Anniversary, gText_FamilyEvent_Kappa_AnniversaryAndBirthday_MyBirthday);
    switch (var_0)
    {
        case CHOICE_OPTION_1:
            CloseTalkWindow();
            AddMarriageCandidateLove(ENTITY_KAPPA, NEG(2000));
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_KAPPA_NORMAL);
            SetTalkNameplateCharacter(ENTITY_KAPPA);
            ShowTalkMessage(gText_FamilyEvent_Kappa_AnniversaryAndBirthday_NoDontComeBack);
            CloseTalkWindow();
            break;
        case CHOICE_OPTION_2:
            CloseTalkWindow();
            AddMarriageCandidateLove(ENTITY_KAPPA, 3000);
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_KAPPA_NORMAL);
            SetTalkNameplateCharacter(ENTITY_KAPPA);
            ShowTalkMessage(gText_FamilyEvent_Kappa_AnniversaryAndBirthday_Yes);
            if (IsPlayerHoldingNothing())
            {
                SetTalkPortrait(TALK_PORTRAIT_KAPPA_NORMAL);
                ShowTalkMessage(gText_FamilyEvent_Kappa_AnniversaryAndBirthday_Here);
                CloseTalkWindow();
                WaitFrames(30);
                if (VarGet(VAR_WEDDING_ANNIVERSARIES_ELAPSED) >= 10 && VarGet(VAR_ANNIVERSARY_RING_OBTAINED) == FALSE)
                {
                    OpenTalkWindow();
                    ShowTalkMessage(gText_FamilyEvent_Kappa_AnniversaryAndBirthday_RingObtained);
                    CloseTalkWindow();
                    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_RAISE_ARMS);
                    WaitFrames(60);
                    RestorePlayerAfterScriptedAnimation();
                    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
                    VarSet(VAR_ANNIVERSARY_RING_OBTAINED, TRUE);
                    if (VarGet(VAR_ANNIVERSARY_RING_OBTAINED) == TRUE && VarGet(VAR_TEN_MILLION_STEPS_RING_OBTAINED) == TRUE && VarGet(VAR_BIRTHDAY_RING_OBTAINED) == TRUE && VarGet(VAR_WEDDING_RING_OBTAINED) == TRUE && VarGet(VAR_MAILBOX_RING_OBTAINED) == TRUE && VarGet(VAR_STARRY_NIGHT_RING_OBTAINED) == TRUE && VarGet(VAR_WINTER_THANKSGIVING_RING_OBTAINED) == TRUE && VarGet(VAR_ALL_SEVEN_RINGS_COMPLETION_STATE) != TRUE)
                    {
                        FadeInScreenWithoutSceneHook(SCREEN_FADE_STYLE_WHITE, SCREEN_FADE_SPEED_FAST);
                        FadeInScreenWithoutSceneHook(SCREEN_FADE_STYLE_WHITE, SCREEN_FADE_SPEED_FAST);
                        FadeOutScreen(SCREEN_FADE_STYLE_WHITE, SCREEN_FADE_SPEED_NORMAL);
                        PlaySoundSequence(AUDIO_START, AUDIO_SFX_HARVEST_GODDESS_APPEARS);
                        OpenTalkWindow();
                        SetTalkNameplateCharacter(ENTITY_HARVEST_GODDESS);
                        SetTalkPortrait(TALK_PORTRAIT_HARVEST_GODDESS_HAPPY);
                        ShowTalkMessage(gText_FamilyEvent_Kappa_AnniversaryAndBirthday_AllSevenRingsCompletionAnnouncement);
                        CloseTalkWindow();
                        MarkNpcSpokenTo(ENTITY_HARVEST_GODDESS);
                        VarSet(VAR_ALL_SEVEN_RINGS_COMPLETION_STATE, TRUE);
                        FadeInScreen(SCREEN_FADE_STYLE_WHITE, SCREEN_FADE_SPEED_NORMAL);
                    }
                }
                else
                {
                    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_PREPARE_TO_HOLD_ITEM);
                    PlaySoundSequence(AUDIO_START, AUDIO_SFX_PICK_UP_ITEM);
                    SetPlayerHeldFood(ITEM_FOOD_CUCUMBER);
                    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
                }
            }
            else
            {
                SetTalkPortrait(TALK_PORTRAIT_KAPPA_NORMAL);
                ShowTalkMessage(gText_FamilyEvent_Kappa_AnniversaryAndBirthday_SilentPause);
                CloseTalkWindow();
                EnableScriptedNpcControl();
                SetEntityEventScript(ENTITY_KAPPA, EventScript_0867_FamilyEvent_Kappa_AnniversaryDeferredCucumberGiftDelivery);
                if (VarGet(VAR_KAPPA_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
                {
                    SetEntityEventScript(ENTITY_CHILD, EventScript_0866_FamilyEvent_Kappa_AnniversaryChildReaction);
                }
                VarSet(VAR_KAPPA_ANNIVERSARY_AND_BIRTHDAY_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                return;
            }
            break;
        case CHOICE_OPTION_3:
            CloseTalkWindow();
            AddMarriageCandidateLove(ENTITY_KAPPA, NEG(2000));
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_KAPPA_NORMAL);
            SetTalkNameplateCharacter(ENTITY_KAPPA);
            ShowTalkMessage(gText_FamilyEvent_Kappa_AnniversaryAndBirthday_NoDontComeBack);
            CloseTalkWindow();
            break;
    }
    FadeInScreenWithoutSceneHook(SCREEN_FADE_STYLE_BLACK, SCREEN_FADE_SPEED_FAST);
    FadeInScreenWithoutSceneHook(SCREEN_FADE_STYLE_BLACK, SCREEN_FADE_SPEED_FAST);
    FadeOutScreen(SCREEN_FADE_STYLE_BLACK, SCREEN_FADE_SPEED_NORMAL);
    MoveEntityOffMap(ENTITY_KAPPA);
    WaitFrames(30);
    FadeInScreen(SCREEN_FADE_STYLE_BLACK, SCREEN_FADE_SPEED_NORMAL);
    WaitFrames(60);
    FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    ChangeMap(MAP_FARMHOUSE, X(327), Y(112));
    SetEntityPosition(ENTITY_PLAYER, X(327), Y(112), FACING_LEFT);
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    MarkNpcSpokenTo(ENTITY_KAPPA);
    VarSet(VAR_KAPPA_ANNIVERSARY_AND_BIRTHDAY_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
}
