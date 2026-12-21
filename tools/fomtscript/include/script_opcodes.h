#ifndef GUARD_SCRIPT_OPCODES_H
#define GUARD_SCRIPT_OPCODES_H

/* The low seven bits select an instruction. Bit 7 adds the operand base. */
#define SCRIPT_OPCODE_MASK 0x7F
#define SCRIPT_OPERAND_BASE_SHIFT 7

/* ASSIGN keeps the result on the stack. POP_VAR consumes it.
 * CMP pushes -1, 0 or 1. BLT through BGT each pop a test value.
 * JMP_INDIRECT pops a byte offset from the start of CODE. */
enum ScriptOpcode
{
    SCRIPT_OP_NOP            = 0x00,
    SCRIPT_OP_ASSIGN         = 0x01,
    SCRIPT_OP_ASSIGN_ADD     = 0x02,
    SCRIPT_OP_ASSIGN_SUB     = 0x03,
    SCRIPT_OP_ASSIGN_MUL     = 0x04,
    SCRIPT_OP_ASSIGN_DIV     = 0x05,
    SCRIPT_OP_ASSIGN_MOD     = 0x06,
    SCRIPT_OP_ADD            = 0x07,
    SCRIPT_OP_SUB            = 0x08,
    SCRIPT_OP_MUL            = 0x09,
    SCRIPT_OP_DIV            = 0x0A,
    SCRIPT_OP_MOD            = 0x0B,
    SCRIPT_OP_LOGICAL_AND    = 0x0C,
    SCRIPT_OP_LOGICAL_OR     = 0x0D,
    SCRIPT_OP_INC            = 0x0E,
    SCRIPT_OP_DEC            = 0x0F,
    SCRIPT_OP_NEG            = 0x10,
    SCRIPT_OP_LOGICAL_NOT    = 0x11,
    SCRIPT_OP_CMP            = 0x12,
    SCRIPT_OP_PUSH_VAR       = 0x13,
    SCRIPT_OP_POP_VAR        = 0x14,
    SCRIPT_OP_DUPE           = 0x15,
    SCRIPT_OP_DISCARD        = 0x16,
    SCRIPT_OP_PUSH_INT32     = 0x17,
    SCRIPT_OP_JMP            = 0x18,
    SCRIPT_OP_BLT            = 0x19,
    SCRIPT_OP_BLE            = 0x1A,
    SCRIPT_OP_BEQ            = 0x1B,
    SCRIPT_OP_BNE            = 0x1C,
    SCRIPT_OP_BGE            = 0x1D,
    SCRIPT_OP_BGT            = 0x1E,
    SCRIPT_OP_JUMP_INDIRECT  = 0x1F,
    SCRIPT_OP_EXIT           = 0x20,
    SCRIPT_OP_CALL           = 0x21,
    SCRIPT_OP_PUSH_INT16     = 0x22,
    SCRIPT_OP_PUSH_INT8      = 0x23,
    SCRIPT_OP_SWITCH         = 0x24,
};

#endif // GUARD_SCRIPT_OPCODES_H
