#ifndef JOY_BUS_HH
#define JOY_BUS_HH

#include "prelude.h"

enum { JOY_BUS_COMMAND_SLOT_COUNT = 10 };

enum JoyBusCommandKind {
    JOY_BUS_COMMAND_IDLE,
    JOY_BUS_COMMAND_HANDSHAKE,
    JOY_BUS_COMMAND_SEND,
    JOY_BUS_COMMAND_RECEIVE,
    JOY_BUS_COMMAND_SEND_HANDSHAKE_WORD,
};

enum JoyBusOperation {
    JOY_BUS_OPERATION_IDLE,
    JOY_BUS_OPERATION_HANDSHAKE,
    JOY_BUS_OPERATION_SEND,
    JOY_BUS_OPERATION_RECEIVE,
    JOY_BUS_OPERATION_TRANSFER,
    JOY_BUS_OPERATION_EXCHANGE_WORD,
};

typedef struct JoyBusCommand JoyBusCommand;
typedef struct JoyBusContext JoyBusContext;

struct JoyBusCommand {
    u32 kind;
    u32 phase;
    u32 halfword_index;
    u32 unk_0C;
    void const * buffer;
    u32 unk_14;
    u32 halfword_count;
    u16 checksum;
    u16 unk_1E;
};

// Verified SDK view through +0x184, not a declaration of the enclosing scene.
// Undecoded protocol fields keep their offsets rather than guessed meanings.
struct JoyBusContext {
    u32 state;
    u32 local_code;
    u32 remote_code;
    volatile u32 register_retry_ticks;
    volatile u32 command_timeout_ticks;
    u32 active_operation;
    u32 completed_result;
    u32 reported_halfwords; // Main-loop snapshot of transferred_halfwords.
    u32 total_halfwords;
    u32 handshake_word;
    u8 outgoing_word[4];
    u8 incoming_word[4];
    u32 handshake_before_exchange;
    u32 read_index;
    u32 write_index;
    JoyBusCommand commands[JOY_BUS_COMMAND_SLOT_COUNT];
    u32 handling_suspended;
    u32 result;
    u32 transferred_halfwords;
};

EXTERN_C

extern JoyBusCommand * gCurrentJoyBusCommand;
extern JoyBusContext * gJoyBusContext;

void InitializeJoyBusContext(JoyBusContext * context);
void StartJoyBusCommunication(void);
void StopJoyBusCommunication(void);
void FinishJoyBusCommand(u32 result);
void ResetJoyBusCommandResult(void);
void EnableJoyBusInterrupt(void);
void DisableJoyBusInterrupt(void);
void ResetJoyBusCommandQueue(void);

// The native ring has ten slots, but does not test for a full queue here.
// Enqueue also clears phase/halfword_index in the caller's command before copying it.
void EnqueueJoyBusCommand(JoyBusCommand * command);
void AdvanceJoyBusCommandQueue(void);
u32 IsJoyBusCommandQueueEmpty(void);
void ClearJoyBusCommandQueue(void);

void ResetJoyBusLinkRegisters(void);
void HandleJoyBusResetSignal(void);
void UpdateJoyBusCommunication(void);
void InterruptJoyBusCommand(u32 result);
void ConfigureJoyBusRegisters(u32 reset_serial, u32 set_status_flags);

// Native transport entry points used by the protocol adapter.
void SetJoyBusGameCodes(u32 local_code, u32 remote_code);
void BeginJoyBusHandshake(u32 mode);
void QueueJoyBusSend(void const * buffer, u32 size);
void QueueJoyBusReceive(void * buffer, u32 size);
void QueueJoyBusTransfer(void const * outgoing, u32 outgoing_size, void * incoming, u32 incoming_size);
void ExchangeJoyBusWord(u32 value, u32 mode);
u32 GetJoyBusReceivedWord(void);
void CancelJoyBusTransfer(void);
u32 IsJoyBusIdle(void);
u32 GetJoyBusTransferResult(void);
void HandleJoyBusInterrupt(void);
u32 HandleJoyBusReceivedPacket(u32 const * received);
u32 HandleJoyBusSend(void);

EXTERN_C_END

#endif // JOY_BUS_HH
