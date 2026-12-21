#ifndef SCENE_GAMECUBE_LINK_HH
#define SCENE_GAMECUBE_LINK_HH

#include "prelude.h"

struct GameCubeLinkSaveIds;

// Both protocols use the same virtual interface before their state methods.
// Its data-free base owns the vptr at +0; each protocol's state starts at +4.
struct LinkProtocol {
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
    virtual bool Unk_40() = 0;
    virtual bool Unk_44() = 0;
    virtual bool Unk_48() = 0;
    virtual u32 GetReceivedWord() = 0;
    virtual bool Unk_50() = 0;
    virtual bool Unk_54() = 0;
    virtual bool Unk_58() = 0;
    virtual bool Unk_5C() = 0;
};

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
    virtual bool Unk_40() = 0;
    virtual bool Unk_44() = 0;
    virtual bool Unk_48() = 0;
    virtual u32 GetReceivedWord() = 0;
    virtual bool Unk_50() = 0;
    virtual bool Unk_54() = 0;
    virtual bool Unk_58() = 0;
    virtual bool Unk_5C() = 0;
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
    virtual bool Unk_40() = 0;
    virtual bool Unk_44() = 0;
    virtual bool Unk_48() = 0;
    virtual u32 GetReceivedWord() = 0;
    virtual bool Unk_50() = 0;
    virtual bool Unk_54() = 0;
    virtual bool Unk_58() = 0;
    virtual bool Unk_5C() = 0;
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

#endif // SCENE_GAMECUBE_LINK_HH
