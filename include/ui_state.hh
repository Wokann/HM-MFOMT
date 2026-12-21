#ifndef UI_STATE_HH
#define UI_STATE_HH

#include "prelude.h"

// These adjacent objects are loaded independently by the native UI callers.
// Keep their physical order in ui_state.cc; each has its own real relocation.
extern u32 const gUiSharedTileData[];
extern u16 const gUiSharedPaletteData[];
extern u32 const * const gUiSharedTiles;
extern u32 const gUiSharedTileByteCount;
extern u16 const * const gUiSharedPalette;
extern u32 const gUiSharedPaletteByteCount;

#endif // UI_STATE_HH
