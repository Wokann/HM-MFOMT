#ifndef SCRIPT_ENGINE_BASE_HH
#define SCRIPT_ENGINE_BASE_HH

#include "prelude.h"
#include <string.h>

#define SCRIPT_STACK_MAX 100
#define SCRIPT_LOCAL_COUNT 100

// Chunk payloads follow an eight-byte header; the RIFF header is twelve bytes.
struct ScriptRiffHeader
{
    u32 riff_magic;
    u32 length;
    u32 scr_magic;
};

struct ScriptChunkHeader
{
    u32 magic;
    u32 length;
};


#include "script_jump_table_search.hh"

struct ScriptStack
{
    void Clear()
    {
        top = 0;
        memset(data, 0, sizeof(data));
    }

    int & Top() { return data[top - 1]; }

    void Pop()
    {
        if (top != 0)
            top--;
    }

    void Push(int const & val)
    {
        if (top < SCRIPT_STACK_MAX)
        {
            data[top++] = val;
        }
    }

    i32 data[SCRIPT_STACK_MAX];
    u32 top;
};

enum ScriptStepResult
{
    SCRIPT_STEP_ERROR = -3,
    SCRIPT_DIVISION_BY_ZERO = -2,
    SCRIPT_INVALID_OPCODE = -1,
    SCRIPT_CONTINUE = 0,
    SCRIPT_YIELD = 1,
    SCRIPT_END = 2,
};

enum ScriptExecutionState
{
    SCRIPT_STOPPED = 0,
    SCRIPT_RUNNING = 1,
};

#pragma interface "script_engine_base.hh"
struct AScriptEngine
{
    AScriptEngine();
    virtual ~AScriptEngine();

    bool Load(u8 const * script_data);
    virtual int RunUntilYield();
    int GetExecutionState() const;
    int Opcode(int offset) const;
    fu8 UsesOperandBase(int offset) const;
    u32 Operand32(int offset) const;
    u32 Operand16(int offset) const;
    u32 Operand8(int offset) const;
    void NoOp() const;
    int ExecuteInstruction();
    char const * GetString(u32 id) const;

    virtual int OnCall(int id) = 0;

    /* +000 */ i32 execution_state;
    /* +004 */ u8 const * code;
    /* +008 */ u32 pc;
    /* +00C */ u32 code_length;
    /* +010 */ u32 string_count;
    /* +014 */ u32 const * string_offset_table;
    /* +018 */ char const * string_pool;
    /* +01C */ u32 jump_count;
    /* +020 */ u8 const * jump_table;
    /* +024 */ ScriptStack stack;
    /* +1B8 */ i32 locals[SCRIPT_LOCAL_COUNT];
    /* +348 */ i32 operand_base;
    /* +34C */ // vtable
};

#endif // SCRIPT_ENGINE_BASE_HH
