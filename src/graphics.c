#include "types.h"

const u8 gMapClockStatusGlyphTiles[] = INCBIN_U8(
    "graphics/others/clock_font/clock_status_glyphs.4bpp"
#if defined(REGION_US)
    , "graphics/others/clock_font/tail.bin"
#endif
);

#include "graphics/archives/clock_indicators/clock_indicators.c"

const u32 gUiSharedTileData[] = INCBIN_U32("graphics/others/text_window/border.4bpp");

const u16 gUiSharedPaletteData[] = INCBIN_U16("graphics/others/text_window/border.gbapal");
