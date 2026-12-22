#include "joy_bus.hh"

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
        context->active_operation = 0;
        context->completed_result = 0;
        context->reported_halfwords = 0;
        context->total_halfwords = 1;
        context->result = 0;
        context->transferred_halfwords = 0;
        context->handling_suspended = 0;
        context->register_retry_ticks = 0;
        context->command_timeout_ticks = 0;
        // The native initializer sets only kind; do not zero the payload.
        command.kind = 0;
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
        if (gCurrentJoyBusCommand->kind == 0) {
            if (!IsJoyBusCommandQueueEmpty() && gJoyBusContext->result == 0) {
                AdvanceJoyBusCommandQueue();
                gJoyBusContext->command_timeout_ticks = 0;
            } else if (gJoyBusContext->active_operation != 0) {
                gJoyBusContext->active_operation = 0;
                gJoyBusContext->completed_result = gJoyBusContext->result;
                gJoyBusContext->result = 0;
                ClearJoyBusCommandQueue();
            }
        }
        ++gJoyBusContext->register_retry_ticks;
        if (gJoyBusContext->register_retry_ticks > 10) {
            gJoyBusContext->register_retry_ticks = 0;
            if (gCurrentJoyBusCommand->kind != 0) {
                if (gCurrentJoyBusCommand->kind == 1)
                    ConfigureJoyBusRegisters(1, 0);
                else
                    ConfigureJoyBusRegisters(1, 1);
            }
        }
        ++gJoyBusContext->command_timeout_ticks;
        if (gCurrentJoyBusCommand->kind > 1
            && gJoyBusContext->command_timeout_ticks > 180) {
            func_080D0A94(11);
            gJoyBusContext->active_operation = 0;
            gJoyBusContext->completed_result = 10;
            gJoyBusContext->result = 0;
            ClearJoyBusCommandQueue();
        }
    }
}



void func_080D0444(u32 a, u32 b)
{
    gJoyBusContext->local_code = a;
    gJoyBusContext->remote_code = b;
}

void func_080D0454(u32 mode)
{
    JoyBusCommand command;

    gJoyBusContext->active_operation = 1;
    command.kind = 1;
    EnqueueJoyBusCommand(&command);

    command.kind = 3;
    command.buffer = &gJoyBusContext->unk_24;
    command.halfword_count = 2;
    command.checksum = 0;
    EnqueueJoyBusCommand(&command);
}

void QueueJoyBusSend(void const * buffer, u32 size)
{
    JoyBusCommand command;
    gJoyBusContext->active_operation = 2;
    command.kind = 4;
    command.buffer = &gJoyBusContext->unk_24;
    command.halfword_count = 2;
    command.checksum = 0;
    EnqueueJoyBusCommand(&command);
    command.kind = 2;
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
    gJoyBusContext->active_operation = 3;
    command.kind = 4;
    command.buffer = &gJoyBusContext->unk_24;
    command.halfword_count = 2;
    command.checksum = 0;
    EnqueueJoyBusCommand(&command);
    command.kind = 3;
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
    gJoyBusContext->active_operation = 4;
    command.kind = 4;
    command.buffer = &gJoyBusContext->unk_24;
    command.halfword_count = 2;
    command.checksum = 0;
    EnqueueJoyBusCommand(&command);
    command.kind = 3;
    command.buffer = incoming;
    incoming_size += 1;
    incoming_size >>= 1;
    command.halfword_count = incoming_size;
    command.checksum = 0;
    EnqueueJoyBusCommand(&command);
    command.kind = 2;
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

#if defined(REGION_JP)

void func_080D05DC(void)
{
    JoyBusCommand command;
    gJoyBusContext->active_operation = 5;
    if (gJoyBusContext->unk_30 != 0)
    {
        command.kind = 1;
        EnqueueJoyBusCommand(&command);
    }
    command.kind = 4;
    command.buffer = &gJoyBusContext->unk_24;
    command.halfword_count = 2;
    command.checksum = 0;
    EnqueueJoyBusCommand(&command);
    command.kind = 3;
    command.buffer = &gJoyBusContext->unk_2C;
    command.halfword_count = 2;
    command.checksum = 0;
    EnqueueJoyBusCommand(&command);
    command.kind = 2;
    command.buffer = &gJoyBusContext->unk_28;
    command.halfword_count = 2;
    command.checksum = 0;
    EnqueueJoyBusCommand(&command);
}

void func_080D0644(u32 value, u32 mode)
{
    gJoyBusContext->unk_28[0] = value & 0xFF;
    gJoyBusContext->unk_28[1] = (value >> 8) & 0xFF;
    gJoyBusContext->unk_28[2] = (value >> 16) & 0xFF;
    gJoyBusContext->unk_28[3] = (value >> 24) & 0xFF;
    gJoyBusContext->unk_30 = mode;
    func_080D05DC();
}

u32 func_080D0678(void)
{
    return (u32)gJoyBusContext->unk_2C[0]
        | ((u32)gJoyBusContext->unk_2C[1] << 8)
        | ((u32)gJoyBusContext->unk_2C[2] << 16)
        | ((u32)gJoyBusContext->unk_2C[3] << 24);
}

void func_080D06A8(void)
{
    func_080D0A94(0xB);
}

u32 func_080D06B4(void)
{
    return gJoyBusContext->active_operation == 0;
}

u32 func_080D06D0(void)
{
    return gJoyBusContext->completed_result;
}

static u32 func_080CFF60(void)
{
    if (gJoyBusContext->total_halfwords == 0)
        return 0;
    return gJoyBusContext->reported_halfwords * 100 / gJoyBusContext->total_halfwords;
}

#elif defined(REGION_US)

void func_080D05DC(void)
{
    JoyBusCommand command;
    gJoyBusContext->active_operation = 5;
    if (gJoyBusContext->unk_30 != 0)
    {
        command.kind = 1;
        EnqueueJoyBusCommand(&command);
    }
    command.kind = 4;
    command.buffer = &gJoyBusContext->unk_24;
    command.halfword_count = 2;
    command.checksum = 0;
    EnqueueJoyBusCommand(&command);
    command.kind = 3;
    command.buffer = &gJoyBusContext->unk_2C;
    command.halfword_count = 2;
    command.checksum = 0;
    EnqueueJoyBusCommand(&command);
    command.kind = 2;
    command.buffer = &gJoyBusContext->unk_28;
    command.halfword_count = 2;
    command.checksum = 0;
    EnqueueJoyBusCommand(&command);
}

void func_080D0644(u32 value, u32 mode)
{
    gJoyBusContext->unk_28[0] = value & 0xFF;
    gJoyBusContext->unk_28[1] = (value >> 8) & 0xFF;
    gJoyBusContext->unk_28[2] = (value >> 16) & 0xFF;
    gJoyBusContext->unk_28[3] = (value >> 24) & 0xFF;
    gJoyBusContext->unk_30 = mode;
    func_080D05DC();
}

u32 func_080D0678(void)
{
    return (u32)gJoyBusContext->unk_2C[0]
        | ((u32)gJoyBusContext->unk_2C[1] << 8)
        | ((u32)gJoyBusContext->unk_2C[2] << 16)
        | ((u32)gJoyBusContext->unk_2C[3] << 24);
}

void func_080D06A8(void)
{
    func_080D0A94(0xB);
}

u32 func_080D06B4(void)
{
    return gJoyBusContext->active_operation == 0;
}

u32 func_080D06D0(void)
{
    return gJoyBusContext->completed_result;
}

static u32 func_080CFF60(void)
{
    if (gJoyBusContext->total_halfwords == 0)
        return 0;
    return gJoyBusContext->reported_halfwords * 100 / gJoyBusContext->total_halfwords;
}

#endif

void HandleJoyBusInterrupt(void)
{
    enum {
        JOY_BUS_RESET_EVENT = 1,
        JOY_BUS_RECEIVE_EVENT = 2,
        JOY_BUS_SEND_EVENT = 4,
    };
    u32 result = 0;
    u32 events = REG_JOYCNT;
    if (gJoyBusContext->handling_suspended == 0) {
        if (events & JOY_BUS_RECEIVE_EVENT) {
            u32 received = REG_JOY_RECV;
            result = HandleJoyBusReceivedPacket(&received);
        }
        if (result == 0 && (events & JOY_BUS_SEND_EVENT))
            result = HandleJoyBusSend();
        if (events & JOY_BUS_RESET_EVENT)
            HandleJoyBusResetSignal();
    }
    if (result != 0) {
        REG_JOYSTAT = 0;
        FinishJoyBusCommand(result);
    }
    REG_JOYCNT = events;
    gJoyBusContext->register_retry_ticks = 0;
    gJoyBusContext->command_timeout_ticks = 0;
}

enum {
    JOY_BUS_SEND_HEADER = 'A',
    JOY_BUS_RECEIVE_HEADER = 'B',
    JOY_BUS_HEADER_ACK = 'C',
    JOY_BUS_DATA_PACKET = 'D',
    JOY_BUS_CHECKSUM_PACKET = 'E',
    JOY_BUS_CHECKSUM_ACK = 'F',
};

// Take separate snapshots of command fields shared with the interrupt handler.
#define READ_JOY_BUS_COMMAND_WORD(field) (*(u32 const volatile *)&(field))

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
    case 0:
        break;
    case 1:
        switch (gCurrentJoyBusCommand->phase) {
        case 0:
        case 1:
            break;
        case 2:
            if (*(u32 const *)(void const *)packet != gJoyBusContext->remote_code)
                return 1;
            REG_JOYSTAT = 0x30;
            ResetJoyBusCommandResult();
            break;
        }
        break;
    case 2:
    case 4:
        command = gCurrentJoyBusCommand;
        switch (command->phase) {
        case 0:
            if (packet[0] == JOY_BUS_RECEIVE_HEADER) {
                u32 size = packet[2] | (packet[3] << 8);
                if (size != command->halfword_count)
                    return 4;
                SendJoyBusAcknowledgment(command, &acknowledgment, JOY_BUS_HEADER_ACK);
            } else if (packet[0] == JOY_BUS_SEND_HEADER)
                return 5;
            break;
        case 1:
            return 7;
        case 2:
            if (packet[0] != JOY_BUS_CHECKSUM_ACK)
                return 7;
            ResetJoyBusCommandResult();
            break;
        }
        break;
    case 3:
        command = gCurrentJoyBusCommand;
        switch (command->phase) {
        case 0:
            if (packet[0] == JOY_BUS_SEND_HEADER) {
                u32 size = packet[2] | (packet[3] << 8);
                if (size != command->halfword_count)
                    return 4;
                SendJoyBusAcknowledgment(command, &acknowledgment, JOY_BUS_HEADER_ACK);
            } else if (packet[0] == JOY_BUS_RECEIVE_HEADER)
                return 6;
            break;
        case 1:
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
                    return 3;
                SendJoyBusAcknowledgment(command, &acknowledgment, JOY_BUS_CHECKSUM_ACK);
            }
            break;
        case 2:
        invalid_data:
            return 8;
        }
        break;
    default:
        return 9;
    }
    return 0;
}

u32 HandleJoyBusSend(void)
{
    u8 packet[4] ALIGN(4);

    switch (READ_JOY_BUS_COMMAND_WORD(gCurrentJoyBusCommand->kind)) {
    case 0:
        break;
    case 1:
        {
            JoyBusCommand * command = gCurrentJoyBusCommand;
            if (READ_JOY_BUS_COMMAND_WORD(command->phase) == 1)
                command->phase = READ_JOY_BUS_COMMAND_WORD(command->phase) + 1;
        }
        break;
    case 2:
    case 4:
        {
            JoyBusCommand * command = gCurrentJoyBusCommand;
            if (READ_JOY_BUS_COMMAND_WORD(command->phase) == 1) {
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
                    if (READ_JOY_BUS_COMMAND_WORD(command->kind) != 4)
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
    case 3:
        {
            u32 phase = READ_JOY_BUS_COMMAND_WORD(gCurrentJoyBusCommand->phase);
            if (phase > 1) {
                if (phase == 2)
                    ResetJoyBusCommandResult();
            }
        }
        break;
    default:
        return 9;
    }
    return 0;
}

#undef READ_JOY_BUS_COMMAND_WORD

void HandleJoyBusResetSignal(void)
{
    JoyBusCommand * command = gCurrentJoyBusCommand;
    if (command->kind == 1 && command->phase <= 2) {
        (void)REG_JOY_RECV;
        REG_JOY_TRANS = gJoyBusContext->local_code;
        REG_JOYSTAT = 0x20;
        ++command->phase;
    }
}

void FinishJoyBusCommand(u32 result)
{
    gCurrentJoyBusCommand->kind = 0;
    gJoyBusContext->result = result;
}

void ResetJoyBusCommandResult(void)
{
    gCurrentJoyBusCommand->kind = 0;
    gJoyBusContext->result = 0;
}

#if defined(REGION_JP)

void func_080D0A94(u32 result)
{
    gJoyBusContext->handling_suspended = 1;
    FinishJoyBusCommand(result);
    gJoyBusContext->handling_suspended = 0;
}

#elif defined(REGION_US)

void func_080D0A94(u32 result)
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
    REG_RCNT = 0xC000;
    if (set_status_flags == 0)
        REG_JOYSTAT = 0;
    else
        REG_JOYSTAT = 0x30;
    (void)REG_JOY_RECV;
    REG_JOY_TRANS = 0;
    REG_JOYCNT = 0x47;
    REG_IF = INTR_FLAG_SERIAL;
    REG_IME = enabled;
}

void ResetJoyBusCommandQueue(void)
{
    JoyBusContext * context = gJoyBusContext;
    context->read_index = 0;
    context->write_index = 0;
    gCurrentJoyBusCommand = &context->commands[0];
    context->commands[0].kind = 0;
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
    context->commands[context->write_index].kind = 0;
    context->read_index = context->write_index;
    gCurrentJoyBusCommand = &context->commands[context->read_index];
}
