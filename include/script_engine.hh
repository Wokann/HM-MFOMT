#ifndef SCRIPT_ENGINE_HH
#define SCRIPT_ENGINE_HH

#include "prelude.h"

// Invalid script-string IDs return these game-level error texts.
extern char const gText_ScriptEngineUi_Error[];
// Regional fallback text (JP "なし", overseas "N/A "), not a C++ library literal.
extern char const gText_ScriptEngineUi_FallbackNone[];

#endif // SCRIPT_ENGINE_HH
