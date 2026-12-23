#ifndef JOY_BUS_H
#define JOY_BUS_H

#include "prelude.h"

enum {
    JOY_BUS_COMMAND_SLOT_COUNT = 10,
    JOY_BUS_WORD_HALFWORDS = sizeof(u32) / sizeof(u16),
};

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

enum {
    JOY_BUS_REGISTER_RETRY_TICKS = 10,
    JOY_BUS_COMMAND_TIMEOUT_TICKS = 180,
};

enum {
    JOY_BUS_RCNT_MODE = 0xC000,
    JOY_BUS_STATUS_IDLE = 0,
    JOY_BUS_STATUS_LOCAL_CODE_SENT = 0x20,
    JOY_BUS_STATUS_READY = 0x30,
};

enum JoyBusControl {
    JOY_BUS_RESET_EVENT = 1,
    JOY_BUS_RECEIVE_EVENT = 2,
    JOY_BUS_SEND_EVENT = 4,
    JOY_BUS_INTERRUPT_ENABLE = 0x40,
};

enum JoyBusHandshakePhase {
    JOY_BUS_WAIT_RESET,
    JOY_BUS_SEND_LOCAL_CODE,
    JOY_BUS_WAIT_REMOTE_CODE,
};

enum JoyBusTransferPhase {
    JOY_BUS_WAIT_HEADER,
    JOY_BUS_TRANSFER_PAYLOAD,
    JOY_BUS_WAIT_CHECKSUM_ACK,
};

enum JoyBusResult {
    JOY_BUS_RESULT_OK = 0,
    JOY_BUS_RESULT_GAME_CODE_MISMATCH = 1,
    JOY_BUS_RESULT_CHECKSUM_MISMATCH = 3,
    JOY_BUS_RESULT_SIZE_MISMATCH = 4,
    JOY_BUS_RESULT_BOTH_SENDING = 5,
    JOY_BUS_RESULT_BOTH_RECEIVING = 6,
    JOY_BUS_RESULT_UNEXPECTED_ACK = 7,
    JOY_BUS_RESULT_INVALID_DATA = 8,
    JOY_BUS_RESULT_INVALID_COMMAND = 9,
    JOY_BUS_RESULT_TIMEOUT = 10,
    JOY_BUS_RESULT_CANCELLED = 11,
};

enum JoyBusPacketType {
    JOY_BUS_SEND_HEADER = 'A',
    JOY_BUS_RECEIVE_HEADER = 'B',
    JOY_BUS_HEADER_ACK = 'C',
    JOY_BUS_DATA_PACKET = 'D',
    JOY_BUS_CHECKSUM_PACKET = 'E',
    JOY_BUS_CHECKSUM_ACK = 'F',
};

// Take separate snapshots of command fields shared with the interrupt handler.
#define READ_JOY_BUS_COMMAND_WORD(field) (*(u32 const volatile *)&(field))

typedef struct JoyBusCommand JoyBusCommand;
typedef struct JoyBusContext JoyBusContext;

struct JoyBusCommand {
    u32 kind;
    u32 phase;
    u32 halfword_index;
    u32 command_unknown_4; // +0x0C
    void const * buffer;
    u32 command_unknown_6; // +0x14
    u32 halfword_count;
    u16 checksum;
};

// Verified SDK view through +0x184, not a declaration of the enclosing scene.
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
    u8 outgoing_word[sizeof(u32)];
    u8 incoming_word[sizeof(u32)];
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

#endif // JOY_BUS_H
