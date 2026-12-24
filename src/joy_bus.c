#include "joy_bus.h"

#include "gbaio.h"
#include <string.h>

JoyBusCommand * gCurrentJoyBusCommand;
JoyBusContext * gJoyBusContext;

void InitializeJoyBusContext(JoyBusContext * context)
{
    gJoyBusContext = context;
    context->state = 0;
    ResetJoyBusCommandQueue();
    gJoyBusContext->local_code = 0;
    gJoyBusContext->remote_code = 0;
}

void ResetJoyBusLinkRegisters(void)
{
    REG_SIOCNT = SIO_MULTI_MODE | SIO_INTR_ENABLE;
    REG_RCNT = 0;
}

void StartJoyBusCommunication(void)
{
    JoyBusContext * context = gJoyBusContext;
    JoyBusCommand command;
    if (context->state == 0) {
        context->state = 1;
        context->active_operation = JOY_BUS_OPERATION_IDLE;
        context->completed_result = JOY_BUS_RESULT_OK;
        context->reported_halfwords = 0;
        context->total_halfwords = 1;
        context->result = JOY_BUS_RESULT_OK;
        context->transferred_halfwords = 0;
        context->handling_suspended = 0;
        context->register_retry_ticks = 0;
        context->command_timeout_ticks = 0;
        // The native initializer sets only kind; do not zero the payload.
        command.kind = JOY_BUS_COMMAND_IDLE;
        EnqueueJoyBusCommand(&command);
        ConfigureJoyBusRegisters(0, 0);
        EnableJoyBusInterrupt();
    }
}

void StopJoyBusCommunication(void)
{
    JoyBusContext * context = gJoyBusContext;
    if (context->state != 0) {
        context->state = 0;
        DisableJoyBusInterrupt();
    }
}

void UpdateJoyBusCommunication(void)
{
    if (gJoyBusContext->state != 0) {
        gJoyBusContext->reported_halfwords = gJoyBusContext->transferred_halfwords;
        if (gCurrentJoyBusCommand->kind == JOY_BUS_COMMAND_IDLE) {
            if (!IsJoyBusCommandQueueEmpty() && gJoyBusContext->result == JOY_BUS_RESULT_OK) {
                AdvanceJoyBusCommandQueue();
                gJoyBusContext->command_timeout_ticks = 0;
            } else if (gJoyBusContext->active_operation != JOY_BUS_OPERATION_IDLE) {
                gJoyBusContext->active_operation = JOY_BUS_OPERATION_IDLE;
                gJoyBusContext->completed_result = gJoyBusContext->result;
                gJoyBusContext->result = JOY_BUS_RESULT_OK;
                ClearJoyBusCommandQueue();
            }
        }
        ++gJoyBusContext->register_retry_ticks;
        if (gJoyBusContext->register_retry_ticks > JOY_BUS_REGISTER_RETRY_TICKS) {
            gJoyBusContext->register_retry_ticks = 0;
            if (gCurrentJoyBusCommand->kind != JOY_BUS_COMMAND_IDLE) {
                if (gCurrentJoyBusCommand->kind == JOY_BUS_COMMAND_HANDSHAKE)
                    ConfigureJoyBusRegisters(1, 0);
                else
                    ConfigureJoyBusRegisters(1, 1);
            }
        }
        ++gJoyBusContext->command_timeout_ticks;
        if (gCurrentJoyBusCommand->kind > JOY_BUS_COMMAND_HANDSHAKE
            && gJoyBusContext->command_timeout_ticks > JOY_BUS_COMMAND_TIMEOUT_TICKS) {
            InterruptJoyBusCommand(JOY_BUS_RESULT_CANCELLED);
            gJoyBusContext->active_operation = JOY_BUS_OPERATION_IDLE;
            gJoyBusContext->completed_result = JOY_BUS_RESULT_TIMEOUT;
            gJoyBusContext->result = JOY_BUS_RESULT_OK;
            ClearJoyBusCommandQueue();
        }
    }
}



void SetJoyBusGameCodes(u32 local_code, u32 remote_code)
{
    gJoyBusContext->local_code = local_code;
    gJoyBusContext->remote_code = remote_code;
}

void BeginJoyBusHandshake(u32 mode)
{
    JoyBusCommand command;

    gJoyBusContext->active_operation = JOY_BUS_OPERATION_HANDSHAKE;
    command.kind = JOY_BUS_COMMAND_HANDSHAKE;
    EnqueueJoyBusCommand(&command);

    command.kind = JOY_BUS_COMMAND_RECEIVE;
    command.buffer = &gJoyBusContext->handshake_word;
    command.halfword_count = JOY_BUS_WORD_HALFWORDS;
    command.checksum = 0;
    EnqueueJoyBusCommand(&command);
}

void QueueJoyBusSend(void const * buffer, u32 size)
{
    JoyBusCommand command;
    gJoyBusContext->active_operation = JOY_BUS_OPERATION_SEND;
    command.kind = JOY_BUS_COMMAND_SEND_HANDSHAKE_WORD;
    command.buffer = &gJoyBusContext->handshake_word;
    command.halfword_count = JOY_BUS_WORD_HALFWORDS;
    command.checksum = 0;
    EnqueueJoyBusCommand(&command);
    command.kind = JOY_BUS_COMMAND_SEND;
    command.buffer = buffer;
    size += 1;
    size >>= 1;
    command.halfword_count = size;
    command.checksum = 0;
    EnqueueJoyBusCommand(&command);
    gJoyBusContext->reported_halfwords = 0;
    gJoyBusContext->total_halfwords = size;
    gJoyBusContext->transferred_halfwords = 0;
}

void QueueJoyBusReceive(void * buffer, u32 size)
{
    JoyBusCommand command;
    gJoyBusContext->active_operation = JOY_BUS_OPERATION_RECEIVE;
    command.kind = JOY_BUS_COMMAND_SEND_HANDSHAKE_WORD;
    command.buffer = &gJoyBusContext->handshake_word;
    command.halfword_count = JOY_BUS_WORD_HALFWORDS;
    command.checksum = 0;
    EnqueueJoyBusCommand(&command);
    command.kind = JOY_BUS_COMMAND_RECEIVE;
    command.buffer = buffer;
    size += 1;
    size >>= 1;
    command.halfword_count = size;
    command.checksum = 0;
    EnqueueJoyBusCommand(&command);
    gJoyBusContext->reported_halfwords = 0;
    gJoyBusContext->total_halfwords = size;
    gJoyBusContext->transferred_halfwords = 0;
}



void QueueJoyBusTransfer(void const * outgoing, u32 outgoing_size,
    void * incoming, u32 incoming_size)
{
    JoyBusCommand command;
    gJoyBusContext->active_operation = JOY_BUS_OPERATION_TRANSFER;
    command.kind = JOY_BUS_COMMAND_SEND_HANDSHAKE_WORD;
    command.buffer = &gJoyBusContext->handshake_word;
    command.halfword_count = JOY_BUS_WORD_HALFWORDS;
    command.checksum = 0;
    EnqueueJoyBusCommand(&command);
    command.kind = JOY_BUS_COMMAND_RECEIVE;
    command.buffer = incoming;
    incoming_size += 1;
    incoming_size >>= 1;
    command.halfword_count = incoming_size;
    command.checksum = 0;
    EnqueueJoyBusCommand(&command);
    command.kind = JOY_BUS_COMMAND_SEND;
    command.buffer = outgoing;
    outgoing_size += 1;
    outgoing_size >>= 1;
    command.halfword_count = outgoing_size;
    command.checksum = 0;
    EnqueueJoyBusCommand(&command);
    gJoyBusContext->reported_halfwords = 0;
    gJoyBusContext->total_halfwords = outgoing_size + incoming_size;
    gJoyBusContext->transferred_halfwords = 0;
}

#if defined(ROM_REGION_JP)

void QueueJoyBusWordExchange(void)
{
    JoyBusCommand command;
    gJoyBusContext->active_operation = JOY_BUS_OPERATION_EXCHANGE_WORD;
    if (gJoyBusContext->handshake_before_exchange != 0)
    {
        command.kind = JOY_BUS_COMMAND_HANDSHAKE;
        EnqueueJoyBusCommand(&command);
    }
    command.kind = JOY_BUS_COMMAND_SEND_HANDSHAKE_WORD;
    command.buffer = &gJoyBusContext->handshake_word;
    command.halfword_count = JOY_BUS_WORD_HALFWORDS;
    command.checksum = 0;
    EnqueueJoyBusCommand(&command);
    command.kind = JOY_BUS_COMMAND_RECEIVE;
    command.buffer = &gJoyBusContext->incoming_word;
    command.halfword_count = JOY_BUS_WORD_HALFWORDS;
    command.checksum = 0;
    EnqueueJoyBusCommand(&command);
    command.kind = JOY_BUS_COMMAND_SEND;
    command.buffer = &gJoyBusContext->outgoing_word;
    command.halfword_count = JOY_BUS_WORD_HALFWORDS;
    command.checksum = 0;
    EnqueueJoyBusCommand(&command);
}

void ExchangeJoyBusWord(u32 value, u32 mode)
{
    gJoyBusContext->outgoing_word[0] = value & 0xFF;
    gJoyBusContext->outgoing_word[1] = (value >> 8) & 0xFF;
    gJoyBusContext->outgoing_word[2] = (value >> 16) & 0xFF;
    gJoyBusContext->outgoing_word[3] = (value >> 24) & 0xFF;
    gJoyBusContext->handshake_before_exchange = mode;
    QueueJoyBusWordExchange();
}

u32 GetJoyBusReceivedWord(void)
{
    return (u32)gJoyBusContext->incoming_word[0]
        | ((u32)gJoyBusContext->incoming_word[1] << 8)
        | ((u32)gJoyBusContext->incoming_word[2] << 16)
        | ((u32)gJoyBusContext->incoming_word[3] << 24);
}

void CancelJoyBusTransfer(void)
{
    InterruptJoyBusCommand(JOY_BUS_RESULT_CANCELLED);
}

u32 IsJoyBusIdle(void)
{
    return gJoyBusContext->active_operation == JOY_BUS_OPERATION_IDLE;
}

u32 GetJoyBusTransferResult(void)
{
    return gJoyBusContext->completed_result;
}

static u32 GetJoyBusTransferPercent(void)
{
    if (gJoyBusContext->total_halfwords == 0)
        return 0;
    return gJoyBusContext->reported_halfwords * 100 / gJoyBusContext->total_halfwords;
}

#elif defined(ROM_REGION_US)

void QueueJoyBusWordExchange(void)
{
    JoyBusCommand command;
    gJoyBusContext->active_operation = JOY_BUS_OPERATION_EXCHANGE_WORD;
    if (gJoyBusContext->handshake_before_exchange != 0)
    {
        command.kind = JOY_BUS_COMMAND_HANDSHAKE;
        EnqueueJoyBusCommand(&command);
    }
    command.kind = JOY_BUS_COMMAND_SEND_HANDSHAKE_WORD;
    command.buffer = &gJoyBusContext->handshake_word;
    command.halfword_count = JOY_BUS_WORD_HALFWORDS;
    command.checksum = 0;
    EnqueueJoyBusCommand(&command);
    command.kind = JOY_BUS_COMMAND_RECEIVE;
    command.buffer = &gJoyBusContext->incoming_word;
    command.halfword_count = JOY_BUS_WORD_HALFWORDS;
    command.checksum = 0;
    EnqueueJoyBusCommand(&command);
    command.kind = JOY_BUS_COMMAND_SEND;
    command.buffer = &gJoyBusContext->outgoing_word;
    command.halfword_count = JOY_BUS_WORD_HALFWORDS;
    command.checksum = 0;
    EnqueueJoyBusCommand(&command);
}

void ExchangeJoyBusWord(u32 value, u32 mode)
{
    gJoyBusContext->outgoing_word[0] = value & 0xFF;
    gJoyBusContext->outgoing_word[1] = (value >> 8) & 0xFF;
    gJoyBusContext->outgoing_word[2] = (value >> 16) & 0xFF;
    gJoyBusContext->outgoing_word[3] = (value >> 24) & 0xFF;
    gJoyBusContext->handshake_before_exchange = mode;
    QueueJoyBusWordExchange();
}

u32 GetJoyBusReceivedWord(void)
{
    return (u32)gJoyBusContext->incoming_word[0]
        | ((u32)gJoyBusContext->incoming_word[1] << 8)
        | ((u32)gJoyBusContext->incoming_word[2] << 16)
        | ((u32)gJoyBusContext->incoming_word[3] << 24);
}

void CancelJoyBusTransfer(void)
{
    InterruptJoyBusCommand(JOY_BUS_RESULT_CANCELLED);
}

u32 IsJoyBusIdle(void)
{
    return gJoyBusContext->active_operation == JOY_BUS_OPERATION_IDLE;
}

u32 GetJoyBusTransferResult(void)
{
    return gJoyBusContext->completed_result;
}

static u32 GetJoyBusTransferPercent(void)
{
    if (gJoyBusContext->total_halfwords == 0)
        return 0;
    return gJoyBusContext->reported_halfwords * 100 / gJoyBusContext->total_halfwords;
}

#endif

void HandleJoyBusInterrupt(void)
{
    u32 result = JOY_BUS_RESULT_OK;
    u32 events = REG_JOYCNT;
    if (gJoyBusContext->handling_suspended == 0) {
        if (events & JOY_BUS_RECEIVE_EVENT) {
            u32 received = REG_JOY_RECV;
            result = HandleJoyBusReceivedPacket(&received);
        }
        if (result == JOY_BUS_RESULT_OK && (events & JOY_BUS_SEND_EVENT))
            result = HandleJoyBusSend();
        if (events & JOY_BUS_RESET_EVENT)
            HandleJoyBusResetSignal();
    }
    if (result != JOY_BUS_RESULT_OK) {
        REG_JOYSTAT = JOY_BUS_STATUS_IDLE;
        FinishJoyBusCommand(result);
    }
    REG_JOYCNT = events;
    gJoyBusContext->register_retry_ticks = 0;
    gJoyBusContext->command_timeout_ticks = 0;
}

// The receive handler reserves eight bytes and sends the first four.
typedef struct {
    u8 bytes[8];
} ALIGN(4) JoyBusAcknowledgment;

static inline void SendJoyBusAcknowledgment(JoyBusCommand * command, JoyBusAcknowledgment * packet, u8 acknowledgment)
{
    u8 zero = 0;
    u32 word;
    packet->bytes[0] = acknowledgment;
    packet->bytes[1] = zero;
    packet->bytes[2] = zero;
    packet->bytes[3] = zero;
    {
        volatile u32 * transmit = &REG_JOY_TRANS;
        memcpy(&word, packet->bytes, sizeof(word));
        *transmit = word;
    }
    ++command->phase;
}

u32 HandleJoyBusReceivedPacket(u32 const * received)
{
    u8 const * packet = (u8 const *)received;
    JoyBusAcknowledgment acknowledgment;
    JoyBusCommand * command;
    JoyBusCommand * active = gCurrentJoyBusCommand;

    switch (READ_JOY_BUS_COMMAND_WORD(active->kind)) {
    case JOY_BUS_COMMAND_IDLE:
        break;
    case JOY_BUS_COMMAND_HANDSHAKE:
        switch (gCurrentJoyBusCommand->phase) {
        case JOY_BUS_WAIT_RESET:
        case JOY_BUS_SEND_LOCAL_CODE:
            break;
        case JOY_BUS_WAIT_REMOTE_CODE:
            if (*(u32 const *)(void const *)packet != gJoyBusContext->remote_code)
                return JOY_BUS_RESULT_GAME_CODE_MISMATCH;
            REG_JOYSTAT = JOY_BUS_STATUS_READY;
            ResetJoyBusCommandResult();
            break;
        }
        break;
    case JOY_BUS_COMMAND_SEND:
    case JOY_BUS_COMMAND_SEND_HANDSHAKE_WORD:
        command = gCurrentJoyBusCommand;
        switch (command->phase) {
        case JOY_BUS_WAIT_HEADER:
            if (packet[0] == JOY_BUS_RECEIVE_HEADER) {
                u32 size = packet[2] | (packet[3] << 8);
                if (size != command->halfword_count)
                    return JOY_BUS_RESULT_SIZE_MISMATCH;
                SendJoyBusAcknowledgment(command, &acknowledgment, JOY_BUS_HEADER_ACK);
            } else if (packet[0] == JOY_BUS_SEND_HEADER)
                return JOY_BUS_RESULT_BOTH_SENDING;
            break;
        case JOY_BUS_TRANSFER_PAYLOAD:
            return JOY_BUS_RESULT_UNEXPECTED_ACK;
        case JOY_BUS_WAIT_CHECKSUM_ACK:
            if (packet[0] != JOY_BUS_CHECKSUM_ACK)
                return JOY_BUS_RESULT_UNEXPECTED_ACK;
            ResetJoyBusCommandResult();
            break;
        }
        break;
    case JOY_BUS_COMMAND_RECEIVE:
        command = gCurrentJoyBusCommand;
        switch (command->phase) {
        case JOY_BUS_WAIT_HEADER:
            if (packet[0] == JOY_BUS_SEND_HEADER) {
                u32 size = packet[2] | (packet[3] << 8);
                if (size != command->halfword_count)
                    return JOY_BUS_RESULT_SIZE_MISMATCH;
                SendJoyBusAcknowledgment(command, &acknowledgment, JOY_BUS_HEADER_ACK);
            } else if (packet[0] == JOY_BUS_RECEIVE_HEADER)
                return JOY_BUS_RESULT_BOTH_RECEIVING;
            break;
        case JOY_BUS_TRANSFER_PAYLOAD:
            if (READ_JOY_BUS_COMMAND_WORD(command->halfword_index) < command->halfword_count) {
                u8 * destination;
                if (packet[0] != JOY_BUS_DATA_PACKET ||
                    packet[1] != (READ_JOY_BUS_COMMAND_WORD(command->halfword_index) & 0xff))
                    goto invalid_data;
                destination = (u8 *)(2 * READ_JOY_BUS_COMMAND_WORD(command->halfword_index) + (u32)command->buffer);
                destination[0] = packet[2];
                destination[1] = packet[3];
                {
                    u8 const * payload;
                    active = gCurrentJoyBusCommand;
                    payload = (u8 const *)(2 * READ_JOY_BUS_COMMAND_WORD(active->halfword_index) + (u32)active->buffer);
                    active->checksum += payload[0] | (payload[1] << 8);
                    active->halfword_index = READ_JOY_BUS_COMMAND_WORD(active->halfword_index) + 1;
                }
                ++gJoyBusContext->transferred_halfwords;
            } else {
                u32 checksum;
                if (packet[0] != JOY_BUS_CHECKSUM_PACKET)
                    goto invalid_data;
                checksum = packet[2] | (packet[3] << 8);
                if (command->checksum != checksum)
                    return JOY_BUS_RESULT_CHECKSUM_MISMATCH;
                SendJoyBusAcknowledgment(command, &acknowledgment, JOY_BUS_CHECKSUM_ACK);
            }
            break;
        case JOY_BUS_WAIT_CHECKSUM_ACK:
        invalid_data:
            return JOY_BUS_RESULT_INVALID_DATA;
        }
        break;
    default:
        return JOY_BUS_RESULT_INVALID_COMMAND;
    }
    return JOY_BUS_RESULT_OK;
}

u32 HandleJoyBusSend(void)
{
    u8 packet[4] ALIGN(4);

    switch (READ_JOY_BUS_COMMAND_WORD(gCurrentJoyBusCommand->kind)) {
    case JOY_BUS_COMMAND_IDLE:
        break;
    case JOY_BUS_COMMAND_HANDSHAKE:
        {
            JoyBusCommand * command = gCurrentJoyBusCommand;
            if (READ_JOY_BUS_COMMAND_WORD(command->phase) == JOY_BUS_SEND_LOCAL_CODE)
                command->phase = READ_JOY_BUS_COMMAND_WORD(command->phase) + 1;
        }
        break;
    case JOY_BUS_COMMAND_SEND:
    case JOY_BUS_COMMAND_SEND_HANDSHAKE_WORD:
        {
            JoyBusCommand * command = gCurrentJoyBusCommand;
            if (READ_JOY_BUS_COMMAND_WORD(command->phase) == JOY_BUS_TRANSFER_PAYLOAD) {
                if (READ_JOY_BUS_COMMAND_WORD(command->halfword_index) < command->halfword_count) {
                    u32 payload_index = READ_JOY_BUS_COMMAND_WORD(command->halfword_index);
                    u8 * output = packet;
                    u32 opcode = JOY_BUS_DATA_PACKET;
                    u32 sequence = READ_JOY_BUS_COMMAND_WORD(command->halfword_index);
                    u8 const * source = (u8 const *)(payload_index * 2 + (u32)command->buffer);
                    output[0] = opcode;
                    output[1] = sequence;
                    output[2] = source[0];
                    output[3] = source[1];

                    {
                        u32 checksum_index = READ_JOY_BUS_COMMAND_WORD(command->halfword_index);
                        u8 const * checksum_source = (u8 const *)(checksum_index * 2 + (u32)command->buffer);
                        command->checksum += checksum_source[0] | (checksum_source[1] << 8);
                    }
                    {
                        u32 word;
                        volatile u32 * transmit = &REG_JOY_TRANS;
                        memcpy(&word, packet, sizeof(word));
                        *transmit = word;
                    }
                    command->halfword_index = READ_JOY_BUS_COMMAND_WORD(command->halfword_index) + 1;
                    if (READ_JOY_BUS_COMMAND_WORD(command->kind) != JOY_BUS_COMMAND_SEND_HANDSHAKE_WORD)
                        ++gJoyBusContext->transferred_halfwords;
                } else {
                    u16 checksum = command->checksum;
                    u8 * output = packet;
                    output[0] = JOY_BUS_CHECKSUM_PACKET;
                    output[1] = 0;
                    output[2] = checksum;
                    checksum >>= 8;
                    output[3] = checksum;
                    {
                        u32 word;
                        volatile u32 * transmit = &REG_JOY_TRANS;
                        memcpy(&word, packet, sizeof(word));
                        *transmit = word;
                    }
                    command->phase = READ_JOY_BUS_COMMAND_WORD(command->phase) + 1;
                }
            }
        }
        break;
    case JOY_BUS_COMMAND_RECEIVE:
        {
            u32 phase = READ_JOY_BUS_COMMAND_WORD(gCurrentJoyBusCommand->phase);
            if (phase > JOY_BUS_TRANSFER_PAYLOAD) {
                if (phase == JOY_BUS_WAIT_CHECKSUM_ACK)
                    ResetJoyBusCommandResult();
            }
        }
        break;
    default:
        return JOY_BUS_RESULT_INVALID_COMMAND;
    }
    return JOY_BUS_RESULT_OK;
}

void HandleJoyBusResetSignal(void)
{
    JoyBusCommand * command = gCurrentJoyBusCommand;
    if (command->kind == JOY_BUS_COMMAND_HANDSHAKE && command->phase <= JOY_BUS_WAIT_REMOTE_CODE) {
        (void)REG_JOY_RECV;
        REG_JOY_TRANS = gJoyBusContext->local_code;
        REG_JOYSTAT = JOY_BUS_STATUS_LOCAL_CODE_SENT;
        ++command->phase;
    }
}

void FinishJoyBusCommand(u32 result)
{
    gCurrentJoyBusCommand->kind = JOY_BUS_COMMAND_IDLE;
    gJoyBusContext->result = result;
}

void ResetJoyBusCommandResult(void)
{
    gCurrentJoyBusCommand->kind = JOY_BUS_COMMAND_IDLE;
    gJoyBusContext->result = JOY_BUS_RESULT_OK;
}

#if defined(ROM_REGION_JP)

void InterruptJoyBusCommand(u32 result)
{
    gJoyBusContext->handling_suspended = 1;
    FinishJoyBusCommand(result);
    gJoyBusContext->handling_suspended = 0;
}

#elif defined(ROM_REGION_US)

void InterruptJoyBusCommand(u32 result)
{
    gJoyBusContext->handling_suspended = 1;
    FinishJoyBusCommand(result);
    gJoyBusContext->handling_suspended = 0;
}

#endif

void EnableJoyBusInterrupt(void)
{
    u16 enabled = REG_IME;
    REG_IME = 0;
    REG_IE |= INTR_FLAG_SERIAL;
    REG_IME = enabled;
}

void DisableJoyBusInterrupt(void)
{
    u16 enabled = REG_IME;
    REG_IME = 0;
    REG_IE &= (u16)~INTR_FLAG_SERIAL;
    REG_IF = INTR_FLAG_SERIAL;
    REG_IME = enabled;
}

void ConfigureJoyBusRegisters(u32 reset_serial, u32 set_status_flags)
{
    u16 enabled = REG_IME;
    REG_IME = 0;
    if (reset_serial) {
        REG_SIOCNT = SIO_MULTI_MODE | SIO_INTR_ENABLE;
        REG_RCNT = 0;
    }
    REG_RCNT = JOY_BUS_RCNT_MODE;
    if (set_status_flags == 0)
        REG_JOYSTAT = JOY_BUS_STATUS_IDLE;
    else
        REG_JOYSTAT = JOY_BUS_STATUS_READY;
    (void)REG_JOY_RECV;
    REG_JOY_TRANS = 0;
    REG_JOYCNT = JOY_BUS_INTERRUPT_ENABLE | JOY_BUS_RESET_EVENT | JOY_BUS_RECEIVE_EVENT | JOY_BUS_SEND_EVENT;
    REG_IF = INTR_FLAG_SERIAL;
    REG_IME = enabled;
}

void ResetJoyBusCommandQueue(void)
{
    JoyBusContext * context = gJoyBusContext;
    context->read_index = 0;
    context->write_index = 0;
    gCurrentJoyBusCommand = &context->commands[0];
    context->commands[0].kind = JOY_BUS_COMMAND_IDLE;
}

void EnqueueJoyBusCommand(JoyBusCommand * command)
{
    JoyBusContext * context = gJoyBusContext;
    context->write_index = (context->write_index + 1) % JOY_BUS_COMMAND_SLOT_COUNT;
    command->phase = 0;
    command->halfword_index = 0;
    context->commands[context->write_index] = *command;
}

void AdvanceJoyBusCommandQueue(void)
{
    JoyBusContext * context = gJoyBusContext;
    if (context->read_index != context->write_index) {
        context->read_index = (context->read_index + 1) % JOY_BUS_COMMAND_SLOT_COUNT;
        gCurrentJoyBusCommand = &context->commands[context->read_index];
    }
}

u32 IsJoyBusCommandQueueEmpty(void)
{
    return gJoyBusContext->read_index == gJoyBusContext->write_index;
}

void ClearJoyBusCommandQueue(void)
{
    JoyBusContext * context = gJoyBusContext;
    context->write_index = (context->read_index + 1) % JOY_BUS_COMMAND_SLOT_COUNT;
    context->commands[context->write_index].kind = JOY_BUS_COMMAND_IDLE;
    context->read_index = context->write_index;
    gCurrentJoyBusCommand = &context->commands[context->read_index];
}
