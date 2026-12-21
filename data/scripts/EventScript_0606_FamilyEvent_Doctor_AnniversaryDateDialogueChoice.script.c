#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0606_FamilyEvent_Doctor_AnniversaryDateDialogueChoice.h"

void EventScript_0606_FamilyEvent_Doctor_AnniversaryDateDialogueChoice(void)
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
    SetEntityPosition(ENTITY_DOCTOR, X(265), Y(114), FACING_DOWN);
    SetEntityAnimation(ENTITY_DOCTOR, ANIMATION_DOCTOR_IDLE);
    if (VarGet(VAR_DOCTOR_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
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
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_DOCTOR_HAPPY);
    SetTalkNameplateCharacter(ENTITY_DOCTOR);
    ShowTalkHeartIndicator(ENTITY_DOCTOR);
    ShowTalkMessage(gText_FamilyEvent_Doctor_AnniversaryDateDialogueChoice_OpeningQuestion);
    CloseTalkWindow();
    OpenTalkWindow();
    var_0 = Show3TalkChoices(gText_FamilyEvent_Doctor_AnniversaryDateDialogueChoice_SpouseBirthdayChoice, gText_FamilyEvent_Doctor_AnniversaryDateDialogueChoice_WeddingAnniversaryChoice, gText_FamilyEvent_Doctor_AnniversaryDateDialogueChoice_PlayerBirthdayChoice);
    switch (var_0)
    {
        case CHOICE_OPTION_1:
            CloseTalkWindow();
            AddMarriageCandidateLove(ENTITY_DOCTOR, NEG(2000));
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_DOCTOR_ANGRY);
            SetTalkNameplateCharacter(ENTITY_DOCTOR);
            ShowTalkHeartIndicator(ENTITY_DOCTOR);
            ShowTalkMessage(gText_FamilyEvent_Doctor_AnniversaryDateDialogueChoice_IncorrectSpouseBirthdayResponse);
            CloseTalkWindow();
            break;
        case CHOICE_OPTION_2:
            CloseTalkWindow();
            AddMarriageCandidateLove(ENTITY_DOCTOR, 3000);
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_DOCTOR_HAPPY);
            SetTalkNameplateCharacter(ENTITY_DOCTOR);
            ShowTalkHeartIndicator(ENTITY_DOCTOR);
            ShowTalkMessage(gText_FamilyEvent_Doctor_AnniversaryDateDialogueChoice_CorrectAnniversaryResponse);
            if (IsPlayerHoldingNothing())
            {
                SetTalkPortrait(TALK_PORTRAIT_DOCTOR_HAPPY);
                ShowTalkMessage(gText_FamilyEvent_Doctor_AnniversaryDateDialogueChoice_AnniversaryGiftDelivery);
                CloseTalkWindow();
                SetEntityAnimation(ENTITY_DOCTOR, ANIMATION_DOCTOR_GESTURE);
                WaitFrames(30);
                if (VarGet(VAR_WEDDING_ANNIVERSARIES_ELAPSED) >= 10 && VarGet(VAR_ANNIVERSARY_RING_OBTAINED) == FALSE)
                {
                    OpenTalkWindow();
                    ShowTalkMessage(gText_FamilyEvent_Doctor_AnniversaryDateDialogueChoice_RingObtained);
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
                        ShowTalkMessage(gText_FamilyEvent_Doctor_AnniversaryDateDialogueChoice_AllSevenRingsCompletionAnnouncement);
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
                    SetPlayerHeldArticle(GetRandomSpouseGiftArticleId());
                    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
                }
                SetEntityAnimation(ENTITY_DOCTOR, ANIMATION_DOCTOR_IDLE);
                WaitFrames(60);
            }
            else
            {
                SetTalkPortrait(TALK_PORTRAIT_DOCTOR_NORMAL);
                ShowTalkMessage(gText_FamilyEvent_Doctor_AnniversaryDateDialogueChoice_HandsOccupiedDeferredGiftPrompt);
                CloseTalkWindow();
                EnableScriptedNpcControl();
                SetEntityEventScript(ENTITY_DOCTOR, EventScript_0608_FamilyEvent_Doctor_AnniversaryDeferredGiftDelivery);
                if (VarGet(VAR_DOCTOR_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
                {
                    SetEntityEventScript(ENTITY_CHILD, EventScript_0607_FamilyEvent_Doctor_AnniversaryChildReaction);
                }
                VarSet(VAR_DOCTOR_ANNIVERSARY_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                return;
            }
            break;
        case CHOICE_OPTION_3:
            CloseTalkWindow();
            AddMarriageCandidateLove(ENTITY_DOCTOR, NEG(2000));
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_DOCTOR_ANGRY);
            SetTalkNameplateCharacter(ENTITY_DOCTOR);
            ShowTalkHeartIndicator(ENTITY_DOCTOR);
            ShowTalkMessage(gText_FamilyEvent_Doctor_AnniversaryDateDialogueChoice_IncorrectPlayerBirthdayResponse);
            CloseTalkWindow();
            break;
    }
    FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    ChangeMap(MAP_FARMHOUSE, X(327), Y(112));
    SetEntityPosition(ENTITY_PLAYER, X(327), Y(112), FACING_LEFT);
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    MarkNpcSpokenTo(ENTITY_DOCTOR);
    VarSet(VAR_DOCTOR_ANNIVERSARY_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
}
