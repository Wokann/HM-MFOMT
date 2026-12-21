#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0920_WeatherEvent_TyphoonOrSnowstormFarmhousePowerOutage.h"

void EventScript_0920_WeatherEvent_TyphoonOrSnowstormFarmhousePowerOutage(void)
{
    int var_0;
    OpenTalkWindow();
    ShowTalkMessage(gText_WeatherEvent_TyphoonOrSnowstormFarmhousePowerOutage_PlayerGoesToBed);
    CloseTalkWindow();
    ShowEntityEmote(ENTITY_PLAYER, ENTITY_EMOTE_EXCLAMATION, FALSE);
    FlashScreenColor(16, 16, 16);
    PlaySoundSequence(AUDIO_START, AUDIO_SFX_WATERING_CAN_POUR_VARIANT_5);
    WaitFrames(1);
    PlaySoundSequence(AUDIO_START, AUDIO_SFX_HAMMER_MAX_CHARGED_SWING);
    WaitFrames(1);
    PlaySoundSequence(AUDIO_START, AUDIO_SFX_WATERING_CAN_POUR_VARIANT_5);
    WaitFrames(1);
    PlaySoundSequence(AUDIO_START, AUDIO_SFX_HAMMER_MAX_CHARGED_SWING);
    WaitFrames(1);
    PlaySoundSequence(AUDIO_START, AUDIO_SFX_WATERING_CAN_POUR_VARIANT_5);
    WaitFrames(1);
    PlaySoundSequence(AUDIO_START, AUDIO_SFX_HAMMER_MAX_CHARGED_SWING);
    WaitFrames(1);
    PlaySoundSequence(AUDIO_START, AUDIO_SFX_WATERING_CAN_POUR_VARIANT_5);
    WaitFrames(1);
    PlaySoundSequence(AUDIO_START, AUDIO_SFX_HAMMER_MAX_CHARGED_SWING);
    FadeOutScreen(SCREEN_FADE_STYLE_BLACK, SCREEN_FADE_SPEED_FAST);
    OpenTalkWindow();
    if (GetEntityMapId(ENTITY_RICK) == MAP_FARMHOUSE)
    {
        SetTalkPortrait(TALK_PORTRAIT_RICK_SURPRISED);
        SetTalkNameplateCharacter(ENTITY_RICK);
        ShowTalkHeartIndicator(ENTITY_RICK);
        ShowTalkMessage(gText_WeatherEvent_TyphoonOrSnowstormFarmhousePowerOutage_RickReactsToBlackout);
    }
    else
    {
        if (GetEntityMapId(ENTITY_KAI) == MAP_FARMHOUSE)
        {
            SetTalkPortrait(TALK_PORTRAIT_KAI_SURPRISED);
            SetTalkNameplateCharacter(ENTITY_KAI);
            ShowTalkHeartIndicator(ENTITY_KAI);
            ShowTalkMessage(gText_WeatherEvent_TyphoonOrSnowstormFarmhousePowerOutage_KaiReactsToBlackout);
        }
        else
        {
            if (GetEntityMapId(ENTITY_CLIFF) == MAP_FARMHOUSE)
            {
                SetTalkPortrait(TALK_PORTRAIT_CLIFF_SURPRISED);
                SetTalkNameplateCharacter(ENTITY_CLIFF);
                ShowTalkHeartIndicator(ENTITY_CLIFF);
                ShowTalkMessage(gText_WeatherEvent_TyphoonOrSnowstormFarmhousePowerOutage_CliffReactsToBlackout);
            }
            else
            {
                if (GetEntityMapId(ENTITY_GRAY) == MAP_FARMHOUSE)
                {
                    SetTalkPortrait(TALK_PORTRAIT_GRAY_SURPRISED);
                    SetTalkNameplateCharacter(ENTITY_GRAY);
                    ShowTalkHeartIndicator(ENTITY_GRAY);
                    ShowTalkMessage(gText_WeatherEvent_TyphoonOrSnowstormFarmhousePowerOutage_GrayReactsToBlackout);
                }
                else
                {
                    if (GetEntityMapId(ENTITY_DOCTOR) == MAP_FARMHOUSE)
                    {
                        SetTalkPortrait(TALK_PORTRAIT_DOCTOR_SURPRISED);
                        SetTalkNameplateCharacter(ENTITY_DOCTOR);
                        ShowTalkHeartIndicator(ENTITY_DOCTOR);
                        ShowTalkMessage(gText_WeatherEvent_TyphoonOrSnowstormFarmhousePowerOutage_DoctorReactsToBlackout);
                    }
                    else
                    {
                        if (GetEntityMapId(ENTITY_WON) == MAP_FARMHOUSE)
                        {
                            SetTalkPortrait(TALK_PORTRAIT_WON_ANGRY);
                            SetTalkNameplateCharacter(ENTITY_WON);
                            ShowTalkMessage(gText_WeatherEvent_TyphoonOrSnowstormFarmhousePowerOutage_WonReactsToBlackout);
                        }
                        else
                        {
                            if (GetEntityMapId(ENTITY_GOURMET) == MAP_FARMHOUSE)
                            {
                                SetTalkPortrait(TALK_PORTRAIT_GOURMET_ANGRY);
                                SetTalkNameplateCharacter(ENTITY_GOURMET);
                                ShowTalkMessage(gText_WeatherEvent_TyphoonOrSnowstormFarmhousePowerOutage_GourmetReactsToBlackout);
                            }
                            else
                            {
                                ShowTalkMessage(gText_WeatherEvent_TyphoonOrSnowstormFarmhousePowerOutage_FallbackWithoutVisibleSpouseReactsToBlackout);
                            }
                        }
                    }
                }
            }
        }
    }
    CloseTalkWindow();
    var_0 = RandomIntInclusive(0, 9);
    do
    {
        WaitFrames(45);
        OpenTalkWindow();
        ShowTalkMessage(gText_WeatherEvent_TyphoonOrSnowstormFarmhousePowerOutage_BlackoutDelayEllipsis);
        CloseTalkWindow();
        WaitFrames(45);
        var_0 = var_0 + 1;
    }
    while (var_0 <= 10);
    FadeInScreen(SCREEN_FADE_STYLE_WHITE, SCREEN_FADE_SPEED_FAST);
    OpenTalkWindow();
    if (GetEntityMapId(ENTITY_RICK) == MAP_FARMHOUSE)
    {
        SetTalkPortrait(TALK_PORTRAIT_RICK_SURPRISED);
        SetTalkNameplateCharacter(ENTITY_RICK);
        ShowTalkHeartIndicator(ENTITY_RICK);
        ShowTalkMessage(gText_WeatherEvent_TyphoonOrSnowstormFarmhousePowerOutage_RickReactsToPowerRestored);
    }
    else
    {
        if (GetEntityMapId(ENTITY_KAI) == MAP_FARMHOUSE)
        {
            SetTalkPortrait(TALK_PORTRAIT_KAI_SURPRISED);
            SetTalkNameplateCharacter(ENTITY_KAI);
            ShowTalkHeartIndicator(ENTITY_KAI);
            ShowTalkMessage(gText_WeatherEvent_TyphoonOrSnowstormFarmhousePowerOutage_KaiReactsToPowerRestored);
        }
        else
        {
            if (GetEntityMapId(ENTITY_CLIFF) == MAP_FARMHOUSE)
            {
                SetTalkPortrait(TALK_PORTRAIT_CLIFF_SURPRISED);
                SetTalkNameplateCharacter(ENTITY_CLIFF);
                ShowTalkHeartIndicator(ENTITY_CLIFF);
                ShowTalkMessage(gText_WeatherEvent_TyphoonOrSnowstormFarmhousePowerOutage_CliffReactsToPowerRestored);
            }
            else
            {
                if (GetEntityMapId(ENTITY_GRAY) == MAP_FARMHOUSE)
                {
                    SetTalkPortrait(TALK_PORTRAIT_GRAY_SURPRISED);
                    SetTalkNameplateCharacter(ENTITY_GRAY);
                    ShowTalkHeartIndicator(ENTITY_GRAY);
                    ShowTalkMessage(gText_WeatherEvent_TyphoonOrSnowstormFarmhousePowerOutage_GrayReactsToPowerRestored);
                }
                else
                {
                    if (GetEntityMapId(ENTITY_DOCTOR) == MAP_FARMHOUSE)
                    {
                        SetTalkPortrait(TALK_PORTRAIT_DOCTOR_SURPRISED);
                        SetTalkNameplateCharacter(ENTITY_DOCTOR);
                        ShowTalkHeartIndicator(ENTITY_DOCTOR);
                        ShowTalkMessage(gText_WeatherEvent_TyphoonOrSnowstormFarmhousePowerOutage_DoctorReactsToPowerRestored);
                    }
                    else
                    {
                        if (GetEntityMapId(ENTITY_WON) == MAP_FARMHOUSE)
                        {
                            SetTalkPortrait(TALK_PORTRAIT_WON_ANGRY);
                            SetTalkNameplateCharacter(ENTITY_WON);
                            ShowTalkMessage(gText_WeatherEvent_TyphoonOrSnowstormFarmhousePowerOutage_WonReactsToPowerRestored);
                        }
                        else
                        {
                            if (GetEntityMapId(ENTITY_GOURMET) == MAP_FARMHOUSE)
                            {
                                SetTalkPortrait(TALK_PORTRAIT_GOURMET_ANGRY);
                                SetTalkNameplateCharacter(ENTITY_GOURMET);
                                ShowTalkMessage(gText_WeatherEvent_TyphoonOrSnowstormFarmhousePowerOutage_GourmetReactsToPowerRestored);
                            }
                            else
                            {
                                ShowTalkMessage(gText_WeatherEvent_TyphoonOrSnowstormFarmhousePowerOutage_FallbackWithoutVisibleSpouseReactsToPowerRestored);
                            }
                        }
                    }
                }
            }
        }
    }
    CloseTalkWindow();
    MarkNpcSpokenTo(ENTITY_HARVEST_GODDESS);
}
