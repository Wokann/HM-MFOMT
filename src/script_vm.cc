#pragma implementation "script_vm.hh"
#include <algorithm>
#include "config.h"
#include "script_vm.hh"
#include "tools/fomtscript/include/script_opcodes.h"

extern template JumpTableEnt const * std::__lower_bound(
    JumpTableEnt const *, JumpTableEnt const *, int const &,
    ScriptJumpTableSearchCompare, ptrdiff_t *);

// An offset in the JUMP directory leads to this header and its case entries.
struct ScriptJumpTableBlock {
    u32 count;
    u32 default_target;
    JumpTableEnt entries[0];
};

AScriptEngine::AScriptEngine()
    : execution_state(SCRIPT_STOPPED)
{
    stack.Clear();
}

AScriptEngine::~AScriptEngine() {}

bool AScriptEngine::Load(u8 const * script_data)
{
    if (script_data == nullptr)
        return false;

    u8 const * const script = script_data;

    ScriptRiffHeader head;
    memcpy(&head, script, sizeof(ScriptRiffHeader));

    u32 offset = sizeof(ScriptRiffHeader);

    // 'RIFF' & 'SCR '
    if (head.riff_magic == 0x46464952 && head.scr_magic == 0x20524353)
    {
        u32 length = head.length;

        code = nullptr;

#ifdef BUGFIX
        while (offset < length)
#else
        // BUG: At the declared end of the script, the retail loader reads one more chunk header.
        while (offset <= length)
#endif
        {
            ScriptChunkHeader chunk;
            memcpy(&chunk, script + offset, sizeof(ScriptChunkHeader));

            offset = offset + sizeof(ScriptChunkHeader);

            if (chunk.magic == 0x45444F43) // 'CODE'
            {
                pc = 0;
                code_length = *reinterpret_cast<u32 const *>(script + offset);
                code = script + offset + sizeof(u32);
            }
            else if (chunk.magic == 0x20525453) // 'STR '
            {
                string_count = *reinterpret_cast<u32 const *>(script + offset);
                string_offset_table = reinterpret_cast<u32 const *>(script + sizeof(u32) + offset);
                string_pool = reinterpret_cast<char const *>(string_offset_table + string_count);
            }
            else if (chunk.magic == 0x504D554A) // 'JUMP'
            {
                jump_count = *reinterpret_cast<u32 const *>(script + offset);
                jump_table = script + offset + sizeof(u32);
            }

            offset = offset + chunk.length;
        }

        if (code != nullptr)
        {
            stack.Clear();
            operand_base = 0;
            memset(locals, 0, sizeof(locals));
            execution_state = SCRIPT_RUNNING;

            return true;
        }
    }

    return false;
}

int AScriptEngine::RunUntilYield()
{
    if (execution_state != SCRIPT_STOPPED)
    {
        switch (execution_state)
        {
            case SCRIPT_RUNNING:
                for (int result = SCRIPT_CONTINUE; result == SCRIPT_CONTINUE;)
                {
                    result = ExecuteInstruction();

                    switch (result)
                    {
                        case SCRIPT_STEP_ERROR:
                            execution_state = SCRIPT_STOPPED;
                            break;

                        case SCRIPT_DIVISION_BY_ZERO:
                            execution_state = SCRIPT_STOPPED;
                            break;

                        case SCRIPT_INVALID_OPCODE:
                            execution_state = SCRIPT_STOPPED;
                            break;

                        case SCRIPT_YIELD:
                            break;

                        case SCRIPT_END:
                            execution_state = SCRIPT_STOPPED;
                            break;
                    }
                }
                break;
        }
    }

    return execution_state;
}

int AScriptEngine::GetExecutionState() const
{
    return execution_state;
}

int AScriptEngine::Opcode(int offset) const
{
    return code[offset] & SCRIPT_OPCODE_MASK;
}

fu8 AScriptEngine::UsesOperandBase(int offset) const
{
    return code[offset] >> SCRIPT_OPERAND_BASE_SHIFT;
}

u32 AScriptEngine::Operand32(int offset) const
{
    u32 result;

    fu8 flag = UsesOperandBase(offset);

    result = code[offset + 1];
    result += code[offset + 2] << 8;
    result += code[offset + 3] << 16;
    result += code[offset + 4] << 24;

    if (flag != 0)
    {
        result += operand_base;
    }

    return result;
}

u32 AScriptEngine::Operand16(int offset) const
{
    u32 result;

    fu8 flag = UsesOperandBase(offset);

    result = code[offset + 1];
    result += code[offset + 2] << 8;

    if (flag != 0)
    {
        result += operand_base;
    }

    return result;
}

u32 AScriptEngine::Operand8(int offset) const
{
    u32 result;

    fu8 flag = UsesOperandBase(offset);

    result = code[offset + 1];

    if (flag != 0)
    {
        result += operand_base;
    }

    return result;
}

void AScriptEngine::NoOp() const {}

int AScriptEngine::ExecuteInstruction()
{
    switch (Opcode(pc))
    {
        case SCRIPT_OP_NOP:
        {
            pc += 1;
            break;
        }

        case SCRIPT_OP_ASSIGN:
        {
            int op2 = stack.Top();
            stack.Pop();
            int op1 = stack.Top();
            locals[op1] = stack.Top() = op2;
            pc += 1;
            break;
        }

        case SCRIPT_OP_ASSIGN_ADD:
        {
            int op2 = stack.Top();
            stack.Pop();
            int op1 = stack.Top();
            int val = locals[op1] + op2;
            locals[op1] = stack.Top() = val;
            pc += 1;
            break;
        }

        case SCRIPT_OP_ASSIGN_SUB:
        {
            int op2 = stack.Top();
            stack.Pop();
            int op1 = stack.Top();
            int val = locals[op1] - op2;
            locals[op1] = stack.Top() = val;
            pc += 1;
            break;
        }

        case SCRIPT_OP_ASSIGN_MUL:
        {
            int op2 = stack.Top();
            stack.Pop();
            int op1 = stack.Top();
            int val = locals[op1] * op2;
            locals[op1] = stack.Top() = val;
            pc += 1;
            break;
        }

        case SCRIPT_OP_ASSIGN_DIV:
        {
            int op2 = stack.Top();
            stack.Pop();
            int op1 = stack.Top();

            if (op2 == 0)
                return SCRIPT_DIVISION_BY_ZERO;

            int val = locals[op1] / op2;
            locals[op1] = stack.Top() = val;
            pc += 1;
            break;
        }

        case SCRIPT_OP_ASSIGN_MOD:
        {
            int op2 = stack.Top();
            stack.Pop();
            int op1 = stack.Top();

            if (op2 == 0)
                return SCRIPT_DIVISION_BY_ZERO;

            int val = locals[op1] % op2;
            locals[op1] = stack.Top() = val;
            pc += 1;
            break;
        }

        case SCRIPT_OP_ADD:
        {
            int op2 = stack.Top();
            stack.Pop();
            int op1 = stack.Top();
            int val = op1 + op2;
            stack.Top() = val;
            pc += 1;
            break;
        }

        case SCRIPT_OP_SUB:
        {
            int op2 = stack.Top();
            stack.Pop();
            int op1 = stack.Top();
            int val = op1 - op2;
            stack.Top() = val;
            pc += 1;
            break;
        }

        case SCRIPT_OP_MUL:
        {
            int op2 = stack.Top();
            stack.Pop();
            int op1 = stack.Top();
            int val = op1 * op2;
            stack.Top() = val;
            pc += 1;
            break;
        }

        case SCRIPT_OP_DIV:
        {
            int op2 = stack.Top();
            stack.Pop();

            if (op2 == 0)
                return SCRIPT_DIVISION_BY_ZERO;

            int op1 = stack.Top();
            int val = op1 / op2;
            stack.Top() = val;
            pc += 1;
            break;
        }

        case SCRIPT_OP_MOD:
        {
            int op2 = stack.Top();
            stack.Pop();

            if (op2 == 0)
                return SCRIPT_DIVISION_BY_ZERO;

            int op1 = stack.Top();
            int val = op1 % op2;
            stack.Top() = val;
            pc += 1;
            break;
        }

        case SCRIPT_OP_LOGICAL_AND:
        {
            int op2 = stack.Top();
            stack.Pop();
            stack.Top() = stack.Top() && op2;
            pc += 1;
            break;
        }

        case SCRIPT_OP_LOGICAL_OR:
        {
            int op2 = stack.Top();
            stack.Pop();
            stack.Top() = stack.Top() || op2;
            pc += 1;
            break;
        }

        case SCRIPT_OP_INC:
        {
            stack.Top() = stack.Top() + 1;
            pc += 1;
            break;
        }

        case SCRIPT_OP_DEC:
        {
            stack.Top() = stack.Top() - 1;
            pc += 1;
            break;
        }

        case SCRIPT_OP_NEG:
        {
            stack.Top() = -stack.Top();
            pc += 1;
            break;
        }

        case SCRIPT_OP_LOGICAL_NOT:
        {
            stack.Top() = !stack.Top();
            pc += 1;
            break;
        }

        case SCRIPT_OP_PUSH_VAR:
        {
            int var = Operand32(pc);
            stack.Push(locals[var]);
            pc += 5;
            break;
        }

        case SCRIPT_OP_POP_VAR:
        {
            int var = Operand32(pc);
            locals[var] = stack.Top();
            stack.Pop();
            pc += 5;
            break;
        }

        case SCRIPT_OP_DUPE:
        {
            int val = stack.Top();
            stack.Push(val);
            pc += 1;
            break;
        }

        case SCRIPT_OP_DISCARD:
        {
            stack.Pop();
            pc += 1;
            break;
        }

        case SCRIPT_OP_PUSH_INT32:
        {
            int value = Operand32(pc);
            stack.Push(value);
            pc += 5;
            break;
        }

        case SCRIPT_OP_PUSH_INT16:
        {
            int value = Operand16(pc);
            stack.Push(value);
            pc += 3;
            break;
        }

        case SCRIPT_OP_PUSH_INT8:
        {
            int value = Operand8(pc);
            stack.Push(value);
            pc += 2;
            break;
        }

        case SCRIPT_OP_CMP:
        {
            int op2 = stack.Top();
            stack.Pop();
            int op1 = stack.Top();
            stack.Pop();

            if (op1 > op2)
                stack.Push(1);
            else if (op1 < op2)
                stack.Push(-1);
            else
                stack.Push(0);

            pc += 1;
            break;
        }

        case SCRIPT_OP_JMP:
        {
            pc = Operand32(pc);
            break;
        }

        case SCRIPT_OP_BLT:
        {
            int target = Operand32(pc);
            pc += 5;

            if (stack.Top() < 0)
                pc = target;

            stack.Pop();
            break;
        }

        case SCRIPT_OP_BLE:
        {
            int operand = Operand32(pc);
            pc += 5;

            if (stack.Top() <= 0)
                pc = operand;

            stack.Pop();
            break;
        }

        case SCRIPT_OP_BEQ:
        {
            int operand = Operand32(pc);
            pc += 5;

            if (stack.Top() == 0)
                pc = operand;

            stack.Pop();
            break;
        }

        case SCRIPT_OP_BNE:
        {
            int operand = Operand32(pc);
            pc += 5;

            if (stack.Top() != 0)
                pc = operand;

            stack.Pop();
            break;
        }

        case SCRIPT_OP_BGE:
        {
            int operand = Operand32(pc);
            pc += 5;

            if (stack.Top() >= 0)
                pc = operand;

            stack.Pop();
            break;
        }

        case SCRIPT_OP_BGT:
        {
            int operand = Operand32(pc);
            pc += 5;

            if (stack.Top() > 0)
                pc = operand;

            stack.Pop();
            break;
        }

        case SCRIPT_OP_JUMP_INDIRECT:
        {
            pc = stack.Top();
            stack.Pop();
            break;
        }

        case SCRIPT_OP_EXIT:
        {
            pc += 1;
            return SCRIPT_END;
        }

        case SCRIPT_OP_CALL:
        {
            int operand = Operand32(pc);
            pc += 5;
            return OnCall(operand);
        }

        case SCRIPT_OP_SWITCH:
        {
            ScriptJumpTableBlock const * table = reinterpret_cast<ScriptJumpTableBlock const *>(
                jump_table + reinterpret_cast<u32 const *>(jump_table)[Operand32(pc)]);
            JumpTableEnt const * beg = table->entries;
            JumpTableEnt const * end = table->entries + table->count;

            int value = stack.Top();
            stack.Pop();

            JumpTableEnt const * ent = std::lower_bound(beg, end, value, ScriptJumpTableSearchCompare());

            if (ent != end && ent->value == value)
            {
                pc = ent->target;
                return SCRIPT_CONTINUE;
            }

            // note: this means there can't be a case at offset 0
            if (static_cast<i32>(table->default_target) > 0)
            {
                pc = table->default_target;
                return SCRIPT_CONTINUE;
            }

            pc += 5;
            break;
        }

        default:
            return SCRIPT_INVALID_OPCODE;
    }

    return SCRIPT_CONTINUE;
}
