#ifndef SCENE_GAMECUBE_LINK_CALLBACKS_HH
#define SCENE_GAMECUBE_LINK_CALLBACKS_HH

#include "scene_gamecube_link.hh"

#pragma interface "scene_gamecube_link_callbacks.hh"

inline JoyBusLinkProtocol::JoyBusLinkProtocol()
{
    InitializeJoyBusContext(&context);
    SetMode(0);
}

inline void GameCubeLinkUiCore::SetPhase(u32 next)
{
    phase = next;
    phase_changed = true;
}

inline void GameCubeLinkUiCore::ActRetry()
{
}

inline u32 GameCubeLinkUiCore::PollRetry()
{
    u32 result = 0;
    switch (dialogue_phase) {
    case 0:
        if (ui_state == 3) {
            dialogue_phase = 1;
            SetUiWindowChoices(&ui, gText_LinkCommunication_Yes,
                gText_LinkCommunication_No, nullptr, nullptr, nullptr, nullptr, nullptr);
        }
        break;
    case 1:
        if (ui_state == 3) {
            switch (ui.GetChoiceResult()) {
            case 1: result = 2; break;
            case 2: result = 3; break;
            }
        }
        break;
    }
    return result;
}

inline void GameCubeLinkUiCore::EnterRetry()
{
    dialogue_reset_word = 0;
    dialogue_phase = 0;
    SetUiWindowText(&ui, gText_LinkCommunication_DataExchangeFailed);
    ui.ShowPortrait(0x3A);
    // PollRetry runs before Run refreshes this cached window state.
    ui_state = 4;
}

inline void GameCubeLinkUiCore::ActPayload()
{
}

inline void GameCubeLinkUiCore::EnterPayload()
{
    SetUiWindowText(&ui, gText_LinkCommunication_NowSendingData);
    ui.ShowPortrait(0x38);
}

inline u32 GameCubeLinkUiCore::PollDecision()
{
    u8 const pressed = ::GetHardwarePressedKeys(&this->state) & 2;
    return pressed != 0;
}

inline void GameCubeLinkUiCore::EnterDecision()
{
    SetUiWindowTextAtSpeedWithVariables(&ui,
        gText_LinkCommunication_WaitingForOtherPlayer, 0, nullptr);
    ui.ShowPortrait(0x38);
}

inline void GameCubeLinkUiCore::ActConfirmation()
{
}

inline u32 GameCubeLinkUiCore::PollConfirmation()
{
    u32 result = 0;
    switch (dialogue_phase) {
    case 0:
        if (ui.GetState() == UI_WINDOW_READY) {
            dialogue_phase = 1;
            SetUiWindowPromptChoices(&ui, gText_LinkCommunication_ProceedQuestion,
                gText_LinkCommunication_Yes, gText_LinkCommunication_No,
                nullptr, nullptr, nullptr);
        }
        break;
    case 1:
        if (ui.GetState() == UI_WINDOW_READY) {
            switch (ui.GetChoiceResult()) {
            case 1: result = 2; break;
            case 2: result = 3; break;
            }
        }
        break;
    }
    return result;
}

inline void GameCubeLinkUiCore::EnterConfirmation()
{
    dialogue_reset_word = 0;
    dialogue_phase = 0;
    SetUiWindowTextAtSpeedWithVariables(&ui,
        gText_LinkCommunication_CannotResendPreviousData, 0, nullptr);
    ui.ShowPortrait(0x3A);
}

inline void GameCubeLinkUiCore::EnterRecordCheck()
{
    SetUiWindowTextAtSpeedWithVariables(&ui,
        gText_LinkCommunication_TestingConnection, 0, nullptr);
    ui.ShowPortrait(0x38);
}

inline void GameCubeLinkUiCore::EnterMetadata()
{
    SetUiWindowTextAtSpeedWithVariables(&ui,
        gText_LinkCommunication_SendingGameData, 0, nullptr);
    ui.ShowPortrait(0x38);
}

inline u32 GameCubeLinkUiCore::PollConnect()
{
    u8 const pressed = ::GetHardwarePressedKeys(&this->state) & 2;
    return pressed != 0;
}

inline void GameCubeLinkUiCore::EnterConnect()
{
    SetUiWindowTextAtSpeedWithVariables(&ui,
        gText_LinkCommunication_Waiting, 0, nullptr);
    ui.ShowPortrait(0x39);
}

inline u32 GameCubeLinkUiCore::GetPressedKeys()
{
    return ::GetHardwarePressedKeys(&this->state);
}

inline u32 GameCubeLinkUiCore::GetHeldKeys()
{
    return ::GetHardwareHeldKeys(&this->state);
}

#endif // SCENE_GAMECUBE_LINK_CALLBACKS_HH
