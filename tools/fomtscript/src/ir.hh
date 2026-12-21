#ifndef FOMTSCRIPT_IR_HH
#define FOMTSCRIPT_IR_HH

#include "../include/script_opcodes.h"
#include <cstddef>
#include <cstdint>
#include <vector>

namespace fomtscript
{

using Bytes = std::vector<std::uint8_t>;
using Integer = std::int64_t;

// The IR combines all three integer widths. Labels and cases occupy no CODE bytes.
enum class Op : unsigned
{
    Assign = SCRIPT_OP_ASSIGN,
    AssignAdd = SCRIPT_OP_ASSIGN_ADD,
    AssignSub = SCRIPT_OP_ASSIGN_SUB,
    AssignMul = SCRIPT_OP_ASSIGN_MUL,
    AssignDiv = SCRIPT_OP_ASSIGN_DIV,
    AssignMod = SCRIPT_OP_ASSIGN_MOD,
    Add = SCRIPT_OP_ADD,
    Sub = SCRIPT_OP_SUB,
    Mul = SCRIPT_OP_MUL,
    Div = SCRIPT_OP_DIV,
    Mod = SCRIPT_OP_MOD,
    LogicalAnd = SCRIPT_OP_LOGICAL_AND,
    LogicalOr = SCRIPT_OP_LOGICAL_OR,
    Inc = SCRIPT_OP_INC,
    Dec = SCRIPT_OP_DEC,
    Neg = SCRIPT_OP_NEG,
    LogicalNot = SCRIPT_OP_LOGICAL_NOT,
    Cmp = SCRIPT_OP_CMP,
    PushVar = SCRIPT_OP_PUSH_VAR,
    PopVar = SCRIPT_OP_POP_VAR,
    Dupe = SCRIPT_OP_DUPE,
    Discard = SCRIPT_OP_DISCARD,
    PushInt = SCRIPT_OP_PUSH_INT32,
    Jmp = SCRIPT_OP_JMP,
    Blt = SCRIPT_OP_BLT,
    Ble = SCRIPT_OP_BLE,
    Beq = SCRIPT_OP_BEQ,
    Bne = SCRIPT_OP_BNE,
    Bge = SCRIPT_OP_BGE,
    Bgt = SCRIPT_OP_BGT,
    JmpIndirect = SCRIPT_OP_JUMP_INDIRECT,
    Exit = SCRIPT_OP_EXIT,
    Call = SCRIPT_OP_CALL,
    Switch = SCRIPT_OP_SWITCH,
    Label = 0x100,
    Case
};

struct Instruction
{
    Op op;
    Integer argument = 0;
    Integer case_value = 0;
    bool default_case = false;
    std::size_t source_line = 0;
    // Instruction index where evaluation of a source-level condition starts.
    std::size_t condition_start = SIZE_MAX;
    bool jump_on_true = false;
};

struct Script
{
    std::vector<Instruction> instructions;
    std::vector<Bytes> strings;
};

inline bool encodable_integer(Integer value)
{
    return value >= INT32_MIN && value <= UINT32_MAX;
}

} // namespace fomtscript
#endif
