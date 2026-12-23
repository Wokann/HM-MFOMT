#include "font.hh"

#if defined(LANGUAGE_US)
FontSingleWidthGlyph const gFontSpecialGlyphBlocks[FONT_SPECIAL_GLYPH_COUNT] ALIGN(4) =
    INCBIN_U32("graphics/others/font/special_single_width.1bpp");
FontSingleWidthGlyph const gFontUppercaseUWithUmlaut ALIGN(4) =
    INCBIN_U32("graphics/others/font/uppercase_u_with_umlaut.1bpp");
#endif
#if defined(LANGUAGE_JP)
FontDoubleWidthGlyph const gFontDoubleWidthHeart ALIGN(4) =
    INCBIN_U32("graphics/others/font/double_width_heart.1bpp");
#endif
