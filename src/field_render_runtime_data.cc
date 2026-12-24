#include "field_render_runtime_data.hh"

char const gCppRuntimeError_FieldRenderRuntime[] =
    "Error";

char const gText_FieldRenderFallbackNone[] =
#if defined(LANGUAGE_JP)
    "\x82\xC8\x82\xB5"; // "なし"
#else
    "N/A ";
#endif
