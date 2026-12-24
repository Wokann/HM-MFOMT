#ifndef UI_TEXT_STREAM_HH
#define UI_TEXT_STREAM_HH

#include "prelude.h"
#include "utility/fixed_str.hh"

struct UiTextInput;
struct UiTextOutput;
struct ScriptTextVariableStore;

enum UiTextControl
{
    UI_TEXT_WAIT_FOR_INPUT = 0x05,
    UI_TEXT_NEXT_PAGE = 0x0C,
};

enum UiTextStreamPhase
{
    UI_TEXT_STREAM_IDLE,
    UI_TEXT_STREAM_READING,
    UI_TEXT_STREAM_WAITING,
};

// The parser temporarily switches from cursor to replacement_cursor while
// consuming a substituted value stored in the inline 32-byte buffer.
struct UiTextStream
{
    u32 phase;
    u16 speed;
    u16 progress;
    char const * cursor;
    ScriptTextVariableStore * variables;
    char const * replacement_cursor;
    FixedStr<31> replacement;

    UiTextStream();
};

EXTERN_C
void SetUiTextStreamText(UiTextStream *, char const *, ScriptTextVariableStore *);
void SetUiTextStreamSpeed(UiTextStream *, u16);
u32 UpdateUiTextStream(UiTextStream *, UiTextOutput *, UiTextInput *);
// Advance Q8 progress and return the number of whole character ticks crossed.
int AdvanceUiTextStreamClock(UiTextStream *);
EXTERN_C_END

#endif // UI_TEXT_STREAM_HH
