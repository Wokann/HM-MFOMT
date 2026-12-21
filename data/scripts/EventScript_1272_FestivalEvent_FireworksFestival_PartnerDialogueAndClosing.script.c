#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1272_FestivalEvent_FireworksFestival_PartnerDialogueAndClosing.h"

void EventScript_1272_FestivalEvent_FireworksFestival_PartnerDialogueAndClosing(void)
{
    ChangeMap(MAP_MINERAL_BEACH, X(385), Y(124));
    PlayBGM(AUDIO_START_WEAK, AUDIO_AMBIENCE_BEACH);
    SetEntityPosition(ENTITY_PLAYER, X(385), Y(124), FACING_RIGHT);
    if (VarGet(VAR_FIREWORKS_FESTIVAL_PARTNER) == FESTIVAL_FIREWORKS_PARTNER_RICK)
    {
        SetEntityPosition(ENTITY_RICK, X(385), Y(142), FACING_RIGHT);
        SetEntityAnimation(ENTITY_RICK, ANIMATION_RICK_IDLE);
    }
    else
    {
        if (VarGet(VAR_FIREWORKS_FESTIVAL_PARTNER) == FESTIVAL_FIREWORKS_PARTNER_KAI)
        {
            SetEntityPosition(ENTITY_KAI, X(385), Y(142), FACING_RIGHT);
            SetEntityAnimation(ENTITY_KAI, ANIMATION_KAI_IDLE);
        }
        else
        {
            if (VarGet(VAR_FIREWORKS_FESTIVAL_PARTNER) == FESTIVAL_FIREWORKS_PARTNER_CLIFF)
            {
                SetEntityPosition(ENTITY_CLIFF, X(385), Y(142), FACING_RIGHT);
                SetEntityAnimation(ENTITY_CLIFF, ANIMATION_CLIFF_IDLE);
            }
            else
            {
                if (VarGet(VAR_FIREWORKS_FESTIVAL_PARTNER) == FESTIVAL_FIREWORKS_PARTNER_GRAY)
                {
                    SetEntityPosition(ENTITY_GRAY, X(385), Y(142), FACING_RIGHT);
                    SetEntityAnimation(ENTITY_GRAY, ANIMATION_GRAY_IDLE);
                }
                else
                {
                    if (VarGet(VAR_FIREWORKS_FESTIVAL_PARTNER) == FESTIVAL_FIREWORKS_PARTNER_DOCTOR)
                    {
                        SetEntityPosition(ENTITY_DOCTOR, X(385), Y(142), FACING_RIGHT);
                        SetEntityAnimation(ENTITY_DOCTOR, ANIMATION_DOCTOR_IDLE);
                    }
                }
            }
        }
    }
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    PlaySoundSequence(AUDIO_START, AUDIO_SFX_FIREWORK_LAUNCH);
    WaitFrames(60 * 3);
    PlaySoundSequence(AUDIO_START, AUDIO_SFX_FIREWORK_EXPLOSION);
    FlashScreenColor(31, 0, 0);
    PlaySoundSequence(AUDIO_START, AUDIO_SFX_FIREWORK_LAUNCH);
    WaitFrames(60 * 3);
    PlaySoundSequence(AUDIO_START, AUDIO_SFX_FIREWORK_EXPLOSION);
    FlashScreenColor(0, 0, 31);
    PlaySoundSequence(AUDIO_START, AUDIO_SFX_FIREWORK_LAUNCH);
    WaitFrames(60 * 3);
    PlaySoundSequence(AUDIO_START, AUDIO_SFX_FIREWORK_EXPLOSION);
    FlashScreenColor(0, 31, 0);
    if (VarGet(VAR_FIREWORKS_FESTIVAL_PARTNER) == FESTIVAL_FIREWORKS_PARTNER_RICK)
    {
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_RICK_NORMAL);
        SetTalkNameplateCharacter(ENTITY_RICK);
        ShowTalkHeartIndicator(ENTITY_RICK);
        ShowTalkMessage(gText_FestivalEvent_FireworksFestival_PartnerDialogueAndClosing_TheFireworksAreGreatILove);
        CloseTalkWindow();
    }
    else
    {
        if (VarGet(VAR_FIREWORKS_FESTIVAL_PARTNER) == FESTIVAL_FIREWORKS_PARTNER_KAI)
        {
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_KAI_NORMAL);
            SetTalkNameplateCharacter(ENTITY_KAI);
            ShowTalkHeartIndicator(ENTITY_KAI);
            ShowTalkMessage(gText_FestivalEvent_FireworksFestival_PartnerDialogueAndClosing_TheFireworksAreExcitingTheyMake);
            CloseTalkWindow();
        }
        else
        {
            if (VarGet(VAR_FIREWORKS_FESTIVAL_PARTNER) == FESTIVAL_FIREWORKS_PARTNER_CLIFF)
            {
                OpenTalkWindow();
                SetTalkPortrait(TALK_PORTRAIT_CLIFF_NORMAL);
                SetTalkNameplateCharacter(ENTITY_CLIFF);
                ShowTalkHeartIndicator(ENTITY_CLIFF);
                ShowTalkMessage(gText_FestivalEvent_FireworksFestival_PartnerDialogueAndClosing_DoYouFeelTheSoundOf);
                CloseTalkWindow();
            }
            else
            {
                if (VarGet(VAR_FIREWORKS_FESTIVAL_PARTNER) == FESTIVAL_FIREWORKS_PARTNER_GRAY)
                {
                    OpenTalkWindow();
                    SetTalkPortrait(TALK_PORTRAIT_GRAY_BLUSHING);
                    SetTalkNameplateCharacter(ENTITY_GRAY);
                    ShowTalkHeartIndicator(ENTITY_GRAY);
                    ShowTalkMessage(gText_FestivalEvent_FireworksFestival_PartnerDialogueAndClosing_CoolIWonderWhatTheyDo);
                    CloseTalkWindow();
                }
                else
                {
                    if (VarGet(VAR_FIREWORKS_FESTIVAL_PARTNER) == FESTIVAL_FIREWORKS_PARTNER_DOCTOR)
                    {
                        OpenTalkWindow();
                        SetTalkPortrait(TALK_PORTRAIT_DOCTOR_NORMAL);
                        SetTalkNameplateCharacter(ENTITY_DOCTOR);
                        ShowTalkHeartIndicator(ENTITY_DOCTOR);
                        ShowTalkMessage(gText_FestivalEvent_FireworksFestival_PartnerDialogueAndClosing_IForgetAboutEverythingWhileIm);
                        CloseTalkWindow();
                    }
                }
            }
        }
    }
    PlaySoundSequence(AUDIO_START, AUDIO_SFX_FIREWORK_LAUNCH);
    WaitFrames(60 * 3);
    PlaySoundSequence(AUDIO_START, AUDIO_SFX_FIREWORK_EXPLOSION);
    FlashScreenColor(31, 0, 0);
    PlaySoundSequence(AUDIO_START, AUDIO_SFX_FIREWORK_LAUNCH);
    WaitFrames(60 * 3);
    PlaySoundSequence(AUDIO_START, AUDIO_SFX_FIREWORK_EXPLOSION);
    FlashScreenColor(0, 0, 31);
    PlaySoundSequence(AUDIO_START, AUDIO_SFX_FIREWORK_LAUNCH);
    WaitFrames(60 * 3);
    PlaySoundSequence(AUDIO_START, AUDIO_SFX_FIREWORK_EXPLOSION);
    FlashScreenColor(0, 31, 0);
    if (VarGet(VAR_RICK_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
    {
        SetEntityFacing(ENTITY_RICK, FACING_UP);
        SetEntityFacing(ENTITY_PLAYER, FACING_DOWN);
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_RICK_HAPPY);
        SetTalkNameplateCharacter(ENTITY_RICK);
        ShowTalkHeartIndicator(ENTITY_RICK);
        ShowTalkMessage(gText_FestivalEvent_FireworksFestival_PartnerDialogueAndClosing_ItWasFunLetsDoIt);
        CloseTalkWindow();
    }
    if (VarGet(VAR_KAI_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
    {
        SetEntityFacing(ENTITY_KAI, FACING_UP);
        SetEntityFacing(ENTITY_PLAYER, FACING_DOWN);
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_KAI_SURPRISED);
        SetTalkNameplateCharacter(ENTITY_KAI);
        ShowTalkHeartIndicator(ENTITY_KAI);
        ShowTalkMessage(gText_FestivalEvent_FireworksFestival_PartnerDialogueAndClosing_PartnerNoticesFestivalEnded);
        SetTalkPortrait(TALK_PORTRAIT_KAI_NORMAL);
        ShowTalkMessage(gText_FestivalEvent_FireworksFestival_PartnerDialogueAndClosing_ItWasGreatICantWait);
        CloseTalkWindow();
    }
    if (VarGet(VAR_CLIFF_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
    {
        SetEntityFacing(ENTITY_CLIFF, FACING_UP);
        SetEntityFacing(ENTITY_PLAYER, FACING_DOWN);
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_CLIFF_NORMAL);
        SetTalkNameplateCharacter(ENTITY_CLIFF);
        ShowTalkHeartIndicator(ENTITY_CLIFF);
        ShowTalkMessage(gText_FestivalEvent_FireworksFestival_PartnerDialogueAndClosing_ItsOverWasntItBeautiful);
        CloseTalkWindow();
    }
    if (VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
    {
        SetEntityFacing(ENTITY_GRAY, FACING_UP);
        SetEntityFacing(ENTITY_PLAYER, FACING_DOWN);
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_GRAY_HAPPY);
        SetTalkNameplateCharacter(ENTITY_GRAY);
        ShowTalkHeartIndicator(ENTITY_GRAY);
        ShowTalkMessage(gText_FestivalEvent_FireworksFestival_PartnerDialogueAndClosing_ItsOverWeHaveToWait);
        CloseTalkWindow();
    }
    if (VarGet(VAR_DOCTOR_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
    {
        SetEntityFacing(ENTITY_DOCTOR, FACING_UP);
        SetEntityFacing(ENTITY_PLAYER, FACING_DOWN);
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_DOCTOR_HAPPY);
        SetTalkNameplateCharacter(ENTITY_DOCTOR);
        ShowTalkHeartIndicator(ENTITY_DOCTOR);
        ShowTalkMessage(gText_FestivalEvent_FireworksFestival_PartnerDialogueAndClosing_ItWasSoSpectacularThatI);
        CloseTalkWindow();
    }
    FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    OpenTalkWindow();
    ShowTalkMessage(gText_FestivalEvent_FireworksFestival_PartnerDialogueAndClosing_TheBeachIsTheBestPlace);
    CloseTalkWindow();
    DisableScriptedNpcControl();
    ClearEntityEventScript(ENTITY_ELLI);
    ClearEntityEventScript(ENTITY_DOCTOR);
    ClearEntityEventScript(ENTITY_GRAY);
    ClearEntityEventScript(ENTITY_ANN);
    ClearEntityEventScript(ENTITY_CLIFF);
    ClearEntityEventScript(ENTITY_KAREN);
    ClearEntityEventScript(ENTITY_KAI);
    ClearEntityEventScript(ENTITY_MARY);
    ClearEntityEventScript(ENTITY_RICK);
    ClearEntityEventScript(ENTITY_POPURI);
    VarSet(VAR_FIREWORKS_FESTIVAL_ACTIVE, FESTIVAL_PHASE_ADVANCED);
    JumpToScript(EventScript_1056_SystemEvent_PreserveLocationAndAdvanceToNextDay);
}
