#ifndef SCENE_GAMECUBE_LINK_CALLBACKS_HH
#define SCENE_GAMECUBE_LINK_CALLBACKS_HH

#include "constants/portraits.h"
#include "scene_gamecube_link.hh"

#pragma interface "scene_gamecube_link_callbacks.hh"

inline JoyBusLinkProtocol::JoyBusLinkProtocol()
{
    InitializeJoyBusContext(&context);
    SetResponseMode(USE_PARTNER_RESPONSES);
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
    u32 result = LINK_INPUT_NONE;
    switch (dialogue_phase) {
    case LINK_DIALOGUE_WAIT_FOR_MESSAGE:
        if (ui_state == UI_WINDOW_READY) {
            dialogue_phase = LINK_DIALOGUE_WAIT_FOR_CHOICE;
            SetUiWindowChoices(&ui, gText_LinkCommunication_Yes,
                gText_LinkCommunication_No, nullptr, nullptr, nullptr, nullptr, nullptr);
        }
        break;
    case LINK_DIALOGUE_WAIT_FOR_CHOICE:
        if (ui_state == UI_WINDOW_READY) {
            switch (ui.GetChoiceResult()) {
            case LINK_CHOICE_YES: result = LINK_INPUT_YES; break;
            case LINK_CHOICE_NO: result = LINK_INPUT_NO; break;
            }
        }
        break;
    }
    return result;
}

inline void GameCubeLinkUiCore::EnterRetry()
{
    dialogue_reset_word = 0;
    dialogue_phase = LINK_DIALOGUE_WAIT_FOR_MESSAGE;
    SetUiWindowText(&ui, gText_LinkCommunication_DataExchangeFailed);
    ui.ShowPortrait(TALK_PORTRAIT_HARVEST_GODDESS_ANGRY);
    // PollRetry runs before Run refreshes this cached window state.
    ui_state = 4;
}

inline void GameCubeLinkUiCore::ActPayload()
{
}

inline void GameCubeLinkUiCore::EnterPayload()
{
    SetUiWindowText(&ui, gText_LinkCommunication_NowSendingData);
    ui.ShowPortrait(TALK_PORTRAIT_HARVEST_GODDESS_NORMAL);
}

inline u32 GameCubeLinkUiCore::PollDecision()
{
    u8 const pressed = ::GetHardwarePressedKeys(&this->state) & B_BUTTON;
    return pressed != 0;
}

inline void GameCubeLinkUiCore::EnterDecision()
{
    SetUiWindowTextAtSpeedWithVariables(&ui,
        gText_LinkCommunication_WaitingForOtherPlayer, 0, nullptr);
    ui.ShowPortrait(TALK_PORTRAIT_HARVEST_GODDESS_NORMAL);
}

inline void GameCubeLinkUiCore::ActConfirmation()
{
}

inline u32 GameCubeLinkUiCore::PollConfirmation()
{
    u32 result = LINK_INPUT_NONE;
    switch (dialogue_phase) {
    case LINK_DIALOGUE_WAIT_FOR_MESSAGE:
        if (ui.GetState() == UI_WINDOW_READY) {
            dialogue_phase = LINK_DIALOGUE_WAIT_FOR_CHOICE;
            SetUiWindowPromptChoices(&ui, gText_LinkCommunication_ProceedQuestion,
                gText_LinkCommunication_Yes, gText_LinkCommunication_No,
                nullptr, nullptr, nullptr);
        }
        break;
    case LINK_DIALOGUE_WAIT_FOR_CHOICE:
        if (ui.GetState() == UI_WINDOW_READY) {
            switch (ui.GetChoiceResult()) {
            case LINK_CHOICE_YES: result = LINK_INPUT_YES; break;
            case LINK_CHOICE_NO: result = LINK_INPUT_NO; break;
            }
        }
        break;
    }
    return result;
}

inline void GameCubeLinkUiCore::EnterConfirmation()
{
    dialogue_reset_word = 0;
    dialogue_phase = LINK_DIALOGUE_WAIT_FOR_MESSAGE;
    SetUiWindowTextAtSpeedWithVariables(&ui,
        gText_LinkCommunication_CannotResendPreviousData, 0, nullptr);
    ui.ShowPortrait(TALK_PORTRAIT_HARVEST_GODDESS_ANGRY);
}

inline void GameCubeLinkUiCore::EnterRecordCheck()
{
    SetUiWindowTextAtSpeedWithVariables(&ui,
        gText_LinkCommunication_TestingConnection, 0, nullptr);
    ui.ShowPortrait(TALK_PORTRAIT_HARVEST_GODDESS_NORMAL);
}

inline void GameCubeLinkUiCore::EnterMetadata()
{
    SetUiWindowTextAtSpeedWithVariables(&ui,
        gText_LinkCommunication_SendingGameData, 0, nullptr);
    ui.ShowPortrait(TALK_PORTRAIT_HARVEST_GODDESS_NORMAL);
}

inline u32 GameCubeLinkUiCore::PollConnect()
{
    u8 const pressed = ::GetHardwarePressedKeys(&this->state) & B_BUTTON;
    return pressed != 0;
}

inline void GameCubeLinkUiCore::EnterConnect()
{
    SetUiWindowTextAtSpeedWithVariables(&ui,
        gText_LinkCommunication_Waiting, 0, nullptr);
    ui.ShowPortrait(TALK_PORTRAIT_HARVEST_GODDESS_HAPPY);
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
