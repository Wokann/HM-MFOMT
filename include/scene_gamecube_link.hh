#ifndef SCENE_GAMECUBE_LINK_HH
#define SCENE_GAMECUBE_LINK_HH

#include "scene.hh"
#include "smart_ptr.hh"

struct GameStateSaveImage;
#include "joy_bus.h"
#include "gamecube_link_save.hh"
#include "ui_state.hh"
#include "hardware_context.hh"
#include "hardware_input.hh"

enum LinkProtocolInput {
    LINK_INPUT_NONE,
    LINK_INPUT_CANCEL,
    LINK_INPUT_YES,
    LINK_INPUT_NO,
};

// Both protocols use the same virtual interface before their state methods.
// Its data-free base owns the vptr at +0; each protocol's state starts at +4.
struct LinkProtocol {
    enum Result {
        TRANSFER_SUCCESS = 0,
        TRANSFER_CANCELED_OR_FAILED = 1,
        TRANSFER_CANCELED_BY_PARTNER = 2,
        TRANSFER_RECORD_REJECTED = 3,
    };

    virtual void Initialize(u32 local_code, u32 remote_code, GameCubeLinkSaveIds * save_ids, void const * outgoing, u32 outgoing_size, void * incoming, u32 incoming_size) = 0;
    virtual void Update() = 0;
    virtual void DispatchStateAction() = 0;
    virtual bool IsFinished() = 0;
    virtual i32 GetResult() = 0;
    virtual u32 GetReceivedSaveId() = 0;
    virtual void ConfigureGameCodes(u32 local_code, u32 remote_code) = 0;
    virtual void UpdateTransport() = 0;
    virtual void StartTransport() = 0;
    virtual void StopTransport() = 0;
    virtual void BeginHandshake() = 0;
    virtual void ExchangeBuffers(void const * outgoing, u32 outgoing_size, void * incoming, u32 incoming_size) = 0;
    virtual void ExchangeWord(u32 value, u8 mode) = 0;
    virtual void CancelTransfer() = 0;
    virtual bool IsTransferComplete() = 0;
    virtual bool WasTransferCanceled() = 0;
    virtual bool HasTransferError() = 0;
    virtual u32 GetReceivedWord() = 0;
    virtual bool AcceptLocalRecordCheck() = 0;
    virtual bool DidPartnerAcceptRecord() = 0;
    virtual bool NeedsPartnerChangeConfirmation() = 0;
    virtual bool DidPartnerAcceptTransfer() = 0;
};

struct GameCubeLinkUiCore;

#pragma interface "scene_gamecube_link.hh"

// These two native protocols differ in how they exchange their initial
// record: one word at a time, or an eight-byte block. Each state holds
// five real member-function pointers; GCC supplies their ABI encoding.

struct LinkWordProtocol;

struct LinkWordProtocolState {
    void (LinkWordProtocol::*start)();
    void (LinkWordProtocol::*update)(u32 input);
    void (LinkWordProtocol::*enter)();
    u32 (LinkWordProtocol::*poll)();
    void (LinkWordProtocol::*action)();
};

struct LinkWordProtocol : LinkProtocol {
    LinkWordProtocol();
    virtual void Initialize(u32 local_code, u32 remote_code, GameCubeLinkSaveIds * save_ids, void const * outgoing, u32 outgoing_size, void * incoming, u32 incoming_size);
    virtual void Update();
    virtual void DispatchStateAction();
    virtual bool IsFinished();
    virtual i32 GetResult();
    virtual u32 GetReceivedSaveId();
    virtual void ConfigureGameCodes(u32 local_code, u32 remote_code) = 0;
    virtual void UpdateTransport() = 0;
    virtual void StartTransport() = 0;
    virtual void StopTransport() = 0;
    virtual void BeginHandshake() = 0;
    virtual void ExchangeBuffers(void const * outgoing, u32 outgoing_size, void * incoming, u32 incoming_size) = 0;
    virtual void ExchangeWord(u32 value, u8 mode) = 0;
    virtual void CancelTransfer() = 0;
    virtual bool IsTransferComplete() = 0;
    virtual bool WasTransferCanceled() = 0;
    virtual bool HasTransferError() = 0;
    virtual u32 GetReceivedWord() = 0;
    virtual bool AcceptLocalRecordCheck() = 0;
    virtual bool DidPartnerAcceptRecord() = 0;
    virtual bool NeedsPartnerChangeConfirmation() = 0;
    virtual bool DidPartnerAcceptTransfer() = 0;
    virtual ~LinkWordProtocol();

    virtual void StartConnect();
    virtual void UpdateConnect(u32 input);
    virtual void EnterConnect();
    virtual u32 PollConnect();
    virtual void ActConnect();

    virtual void StartMetadata();
    virtual void UpdateMetadata(u32 input);
    virtual void EnterMetadata();
    virtual u32 PollMetadata();
    virtual void ActMetadata();

    virtual void StartRecordCheck();
    virtual void UpdateRecordCheck(u32 input);
    virtual void EnterRecordCheck();
    virtual u32 PollRecordCheck();
    virtual void ActRecordCheck();

    virtual void StartConfirmation();
    virtual void UpdateConfirmation(u32 input);
    virtual void EnterConfirmation();
    virtual u32 PollConfirmation();
    virtual void ActConfirmation();

    virtual void StartDecision();
    virtual void UpdateDecision(u32 input);
    virtual void EnterDecision();
    virtual u32 PollDecision();
    virtual void ActDecision();

    virtual void StartPayload();
    virtual void UpdatePayload(u32 input);
    virtual void EnterPayload();
    virtual u32 PollPayload();
    virtual void ActPayload();

    virtual void StartFinished();
    virtual void UpdateFinished(u32 input);
    virtual void EnterFinished();
    virtual u32 PollFinished();
    virtual void ActFinished();

    virtual void StartRetry();
    virtual void UpdateRetry(u32 input);
    virtual void EnterRetry();
    virtual u32 PollRetry();
    virtual void ActRetry();

    LinkWordProtocolState const * current_state;
    LinkWordProtocolState const * next_state;
    bool accepted;
    bool finished;
    u32 result;
    GameCubeLinkSaveIds * save_ids;
    void const * outgoing;
    u32 outgoing_size;
    void * incoming;
    u32 incoming_size;
};

struct LinkBlockProtocol;

struct LinkBlockProtocolState {
    void (LinkBlockProtocol::*start)();
    void (LinkBlockProtocol::*update)(u32 input);
    void (LinkBlockProtocol::*enter)();
    u32 (LinkBlockProtocol::*poll)();
    void (LinkBlockProtocol::*action)();
};

struct LinkBlockProtocol : LinkProtocol {
    LinkBlockProtocol();
    virtual void Initialize(u32 local_code, u32 remote_code, GameCubeLinkSaveIds * save_ids, void const * outgoing, u32 outgoing_size, void * incoming, u32 incoming_size);
    virtual void Update();
    virtual void DispatchStateAction();
    virtual bool IsFinished();
    virtual i32 GetResult();
    virtual u32 GetReceivedSaveId();
    virtual void ConfigureGameCodes(u32 local_code, u32 remote_code) = 0;
    virtual void UpdateTransport() = 0;
    virtual void StartTransport() = 0;
    virtual void StopTransport() = 0;
    virtual void BeginHandshake() = 0;
    virtual void ExchangeBuffers(void const * outgoing, u32 outgoing_size, void * incoming, u32 incoming_size) = 0;
    virtual void ExchangeWord(u32 value, u8 mode) = 0;
    virtual void CancelTransfer() = 0;
    virtual bool IsTransferComplete() = 0;
    virtual bool WasTransferCanceled() = 0;
    virtual bool HasTransferError() = 0;
    virtual u32 GetReceivedWord() = 0;
    virtual bool AcceptLocalRecordCheck() = 0;
    virtual bool DidPartnerAcceptRecord() = 0;
    virtual bool NeedsPartnerChangeConfirmation() = 0;
    virtual bool DidPartnerAcceptTransfer() = 0;
    virtual ~LinkBlockProtocol();

    virtual void StartConnect();
    virtual void UpdateConnect(u32 input);
    virtual void EnterConnect();
    virtual u32 PollConnect();
    virtual void ActConnect();

    virtual void StartMetadata();
    virtual void UpdateMetadata(u32 input);
    virtual void EnterMetadata();
    virtual u32 PollMetadata();
    virtual void ActMetadata();

    virtual void StartRecordCheck();
    virtual void UpdateRecordCheck(u32 input);
    virtual void EnterRecordCheck();
    virtual u32 PollRecordCheck();
    virtual void ActRecordCheck();

    virtual void StartConfirmation();
    virtual void UpdateConfirmation(u32 input);
    virtual void EnterConfirmation();
    virtual u32 PollConfirmation();
    virtual void ActConfirmation();

    virtual void StartDecision();
    virtual void UpdateDecision(u32 input);
    virtual void EnterDecision();
    virtual u32 PollDecision();
    virtual void ActDecision();

    virtual void StartPayload();
    virtual void UpdatePayload(u32 input);
    virtual void EnterPayload();
    virtual u32 PollPayload();
    virtual void ActPayload();

    virtual void StartFinished();
    virtual void UpdateFinished(u32 input);
    virtual void EnterFinished();
    virtual u32 PollFinished();
    virtual void ActFinished();

    virtual void StartRetry();
    virtual void UpdateRetry(u32 input);
    virtual void EnterRetry();
    virtual u32 PollRetry();
    virtual void ActRetry();

    LinkBlockProtocolState const * current_state;
    LinkBlockProtocolState const * next_state;
    bool accepted;
    bool finished;
    u32 result;
    GameCubeLinkSaveIds * save_ids;
    u32 received_record[2];
    void const * outgoing;
    u32 outgoing_size;
    void * incoming;
    u32 incoming_size;
};

// Native JoyBus transport used by the GameCube link scene. The protocol
// owns its SDK context; the four mode flags follow that exact context.

struct GameCubeLinkUiScene : AScene {
    GameCubeLinkUiScene(SceneTransitionOwner next, GameStateSaveImage * image);
    virtual ~GameCubeLinkUiScene();
    i32 GetResult();
    virtual SceneTransitionOwner Run();

    SmartPtr<GameCubeLinkUiCore> core;
    SceneTransitionOwner continuation;
};

struct JoyBusLinkProtocol : LinkBlockProtocol {
    enum ResponseMode {
        USE_PARTNER_RESPONSES,
        REJECT_RECORD,
        CONFIRM_PARTNER_CHANGE,
        REJECT_TRANSFER,
        ACCEPT_TRANSFER,
    };

    JoyBusLinkProtocol();
    virtual inline ~JoyBusLinkProtocol();
    virtual inline void ConfigureGameCodes(u32 local_code, u32 remote_code);
    virtual inline void UpdateTransport();
    virtual inline void StartTransport();
    virtual inline void StopTransport();
    virtual inline void BeginHandshake();
    virtual inline void ExchangeBuffers(void const * outgoing, u32 outgoing_size, void * incoming, u32 incoming_size);
    virtual inline void ExchangeWord(u32 value, u8 mode);
    virtual inline void CancelTransfer();
    virtual inline bool IsTransferComplete();
    virtual inline bool WasTransferCanceled();
    virtual inline bool HasTransferError();
    virtual inline u32 GetReceivedWord();
    virtual inline bool AcceptLocalRecordCheck();
    virtual inline bool DidPartnerAcceptRecord();
    virtual inline bool NeedsPartnerChangeConfirmation();
    virtual inline bool DidPartnerAcceptTransfer();
    virtual u32 GetHeldKeys() = 0;
    virtual u32 GetPressedKeys() = 0;
    inline void SetResponseMode(u32 mode);

    JoyBusContext context;
    bool override_partner_responses;
    bool record_accepted_override;
    bool confirm_partner_change_override;
    bool transfer_rejected_override;
};

// HardwareContext is the primary base; the JoyBus interface starts at +8.
// Its second vtable and adjusting entries come from real multiple inheritance.
enum GameCubeLinkUiPhase {
    LINK_PHASE_SHOW_RESTRICTION,
    LINK_PHASE_WAIT_FOR_RESTRICTION,
    LINK_PHASE_ASK_TO_EXCHANGE,
    LINK_PHASE_WAIT_FOR_CHOICE,
    LINK_PHASE_START_TRANSFER,
    LINK_PHASE_WAIT_FOR_TRANSFER,
    LINK_PHASE_WAIT_FOR_ERROR,
    LINK_PHASE_WAIT_FOR_MESSAGE,
    LINK_PHASE_FADE_OUT,
};

enum GameCubeLinkChoice {
    LINK_CHOICE_YES = 1,
    LINK_CHOICE_NO = 2,
};

enum GameCubeLinkDialoguePhase {
    LINK_DIALOGUE_WAIT_FOR_MESSAGE,
    LINK_DIALOGUE_WAIT_FOR_CHOICE,
};

struct GameCubeLinkUiCore : HardwareContext, JoyBusLinkProtocol {
    GameCubeLinkUiCore(GameStateSaveImage * image);
    virtual ~GameCubeLinkUiCore();
    void Run();
    inline void SetPhase(u32 next);
    virtual inline void ActRetry();
    virtual inline u32 PollRetry();
    virtual inline void EnterRetry();
    virtual inline void ActPayload();
    virtual inline void EnterPayload();
    virtual inline u32 PollDecision();
    virtual inline void EnterDecision();
    virtual inline void ActConfirmation();
    virtual inline u32 PollConfirmation();
    virtual inline void EnterConfirmation();
    virtual inline void EnterRecordCheck();
    virtual inline void EnterMetadata();
    virtual inline u32 PollConnect();
    virtual inline void EnterConnect();
    virtual inline u32 GetPressedKeys();
    virtual inline u32 GetHeldKeys();
    i32 GetUiResult() const;

    i32 result;
    SmartPtr<GameCubeLinkSaveData> data;
    GameStateSaveImage * save; // Borrowed.
    UiStateOwner ui;
    HardwareMusicPlayerSlot music;
    i32 previous_ui_state;
    i32 ui_state;
    u8 link_ui_initial_byte;
    // Unclassified RAM, not ROM padding or a recovered text buffer.
    u8 link_ui_unknown_bytes[0x1FF];
    u32 dialogue_reset_word;
    u32 dialogue_phase;
    u32 phase;
    bool phase_changed;
};

#include "gamecube_link_scene.hh"

#pragma interface "scene_gamecube_link.hh"

extern "C" {

extern LinkWordProtocolState const gLinkWordProtocolConnect;
extern LinkWordProtocolState const gLinkWordProtocolMetadata;
extern LinkWordProtocolState const gLinkWordProtocolRecordCheck;
extern LinkWordProtocolState const gLinkWordProtocolConfirmation;
extern LinkWordProtocolState const gLinkWordProtocolDecision;
extern LinkWordProtocolState const gLinkWordProtocolPayload;
extern LinkWordProtocolState const gLinkWordProtocolFinished;
extern LinkWordProtocolState const gLinkWordProtocolRetry;
extern LinkBlockProtocolState const gLinkBlockProtocolConnect;
extern LinkBlockProtocolState const gLinkBlockProtocolMetadata;
extern LinkBlockProtocolState const gLinkBlockProtocolRecordCheck;
extern LinkBlockProtocolState const gLinkBlockProtocolConfirmation;
extern LinkBlockProtocolState const gLinkBlockProtocolDecision;
extern LinkBlockProtocolState const gLinkBlockProtocolPayload;
extern LinkBlockProtocolState const gLinkBlockProtocolFinished;
extern LinkBlockProtocolState const gLinkBlockProtocolRetry;

}

extern char const gText_LinkCommunication_Waiting[];
extern char const gText_LinkCommunication_SendingGameData[];
extern char const gText_LinkCommunication_TestingConnection[];
extern char const gText_LinkCommunication_CannotResendPreviousData[];
extern char const gText_LinkCommunication_ProceedQuestion[];
extern char const gText_LinkCommunication_Yes[];
extern char const gText_LinkCommunication_No[];
extern char const gText_LinkCommunication_WaitingForOtherPlayer[];
extern char const gText_LinkCommunication_NowSendingData[];
extern char const gText_LinkCommunication_DataExchangeFailed[];
extern char const gText_LinkCommunication_QuitCommunication[];
extern char const gText_LinkCommunication_OtherPlayerCanceled[];
extern char const gText_LinkCommunication_IncompatibleGameData[];
extern char const gText_LinkCommunication_ExchangeRestriction[];
extern char const gText_LinkCommunication_ActionQuestion[];
extern char const gText_LinkCommunication_Declined[];
extern char const gText_LinkCommunication_Complete[];

#include "scene_gamecube_link_callbacks.hh"

#pragma interface "scene_gamecube_link.hh"

inline JoyBusLinkProtocol::~JoyBusLinkProtocol()
{
    ResetJoyBusLinkRegisters();
}

inline void JoyBusLinkProtocol::SetResponseMode(u32 mode)
{
    switch (mode) {
    case USE_PARTNER_RESPONSES:
        override_partner_responses = false;
        break;
    case REJECT_RECORD:
        override_partner_responses = true;
        record_accepted_override = false;
        break;
    case CONFIRM_PARTNER_CHANGE:
        override_partner_responses = true;
        record_accepted_override = true;
        confirm_partner_change_override = true;
        transfer_rejected_override = false;
        break;
    case REJECT_TRANSFER:
        override_partner_responses = true;
        record_accepted_override = true;
        confirm_partner_change_override = false;
        transfer_rejected_override = true;
        break;
    case ACCEPT_TRANSFER:
        override_partner_responses = true;
        record_accepted_override = true;
        confirm_partner_change_override = false;
        transfer_rejected_override = false;
        break;
    }
}

inline void JoyBusLinkProtocol::ConfigureGameCodes(u32 local_code, u32 remote_code)
{
    SetJoyBusGameCodes(local_code, remote_code);
}

inline void JoyBusLinkProtocol::BeginHandshake() { BeginJoyBusHandshake(0); }

inline void JoyBusLinkProtocol::ExchangeBuffers(void const * outgoing, u32 outgoing_size,
    void * incoming, u32 incoming_size)
{
    QueueJoyBusTransfer(outgoing, outgoing_size, incoming, incoming_size);
}

inline void JoyBusLinkProtocol::ExchangeWord(u32 value, u8 mode)
{
    ExchangeJoyBusWord(value, mode);
}

inline u32 JoyBusLinkProtocol::GetReceivedWord() { return GetJoyBusReceivedWord(); }

inline void JoyBusLinkProtocol::CancelTransfer() { CancelJoyBusTransfer(); }

inline bool JoyBusLinkProtocol::IsTransferComplete()
{
    if (override_partner_responses && (HardwareKeySnapshot::ShoulderBits(GetPressedKeys(), R_BUTTON)
        || HardwareKeySnapshot::ShoulderBits(GetPressedKeys(), L_BUTTON)))
        return true;
    return IsJoyBusIdle() != 0;
}

inline bool JoyBusLinkProtocol::WasTransferCanceled()
{
    if (override_partner_responses && (HardwareKeySnapshot::ShoulderBits(GetPressedKeys(), R_BUTTON)
        || HardwareKeySnapshot::ShoulderBits(GetPressedKeys(), L_BUTTON)))
        return false;
    if (GetJoyBusTransferResult() == JOY_BUS_RESULT_CANCELLED)
        return true;
    return false;
}

inline bool JoyBusLinkProtocol::HasTransferError()
{
    if (override_partner_responses) {
        if (HardwareKeySnapshot::ShoulderBits(GetHeldKeys(), R_BUTTON))
            return false;
        if (HardwareKeySnapshot::ShoulderBits(GetHeldKeys(), L_BUTTON))
            return true;
    }
    u32 status = GetJoyBusTransferResult();
    if (status == JOY_BUS_RESULT_OK || status == JOY_BUS_RESULT_CANCELLED)
        return false;
    return true;
}

inline void JoyBusLinkProtocol::UpdateTransport() { UpdateJoyBusCommunication(); }

inline void JoyBusLinkProtocol::StartTransport() { StartJoyBusCommunication(); }

inline void JoyBusLinkProtocol::StopTransport() { StopJoyBusCommunication(); }

inline bool JoyBusLinkProtocol::AcceptLocalRecordCheck()
{
    return true;
}

inline bool JoyBusLinkProtocol::DidPartnerAcceptRecord()
{
    if (override_partner_responses)
        return record_accepted_override;
    if (GetReceivedWord() == 0)
        return true;
    return false;
}

inline bool JoyBusLinkProtocol::NeedsPartnerChangeConfirmation()
{
    if (override_partner_responses)
        return confirm_partner_change_override;
    if (save_ids->last_partner_save_id != 0 && save_ids->last_partner_save_id != received_record[0])
        return true;
    return false;
}

inline bool JoyBusLinkProtocol::DidPartnerAcceptTransfer()
{
    if (override_partner_responses) {
        if (transfer_rejected_override)
            return false;
        return true;
    }
    return GetReceivedWord() == 0;
}

#endif // SCENE_GAMECUBE_LINK_HH
