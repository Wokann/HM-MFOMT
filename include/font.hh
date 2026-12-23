#ifndef FONT_HH
#define FONT_HH

#include "prelude.h"

#ifdef __cplusplus
extern "C" {
#endif

// Twelve packed 1bpp rows, one byte wide or two bytes wide.
// The ARM renderer loads the rows in aligned words.
typedef u32 FontSingleWidthGlyph[3];
typedef u32 FontDoubleWidthGlyph[6];

// Four 4bpp tiles in upper-left, upper-right, lower-left, lower-right order.
enum { FONT_TILE_ROWS = 8, FONT_GLYPH_ROWS = 12 };
typedef u32 FontGlyphTiles[4 * FONT_TILE_ROWS];

// Thumb callers reach the ARM glyph renderers in IWRAM through long calls.
void DrawGlyph2Tile(FontDoubleWidthGlyph const *glyph, FontGlyphTiles *destination)
#ifndef FOMT_ARM_CODE
    __attribute__((long_call))
#endif
    ;

void DrawGlyph1Tile(FontSingleWidthGlyph const *glyph, FontGlyphTiles *destination)
#ifndef FOMT_ARM_CODE
    __attribute__((long_call))
#endif
    ;

// Converts one Shift-JIS two-byte code to the index used by the font's
// double-width glyph map. Returns -1 for a code outside that map.
i32 GetShiftJisGlyphMapIndex(i32 character);
i32 DrawCharacterGlyph(FontGlyphTiles *destination, i32 character);

// Fourteen uncompressed 4bpp UI numeral/symbol tiles. The native DMA users
// select their own character-RAM slot and runtime palette.
extern u8 const gUiNumberGlyphTiles[];

extern FontSingleWidthGlyph const gFontSingleWidthGlyphData[];
extern i16 const gFontSingleByteGlyphIndices[256];
extern FontDoubleWidthGlyph const gFontDoubleWidthGlyphData[];
extern i16 const gFontShiftJisGlyphIndices[7938];

#if defined(LANGUAGE_US)
extern FontSingleWidthGlyph const gFontSpecialGlyphBlocks[14];
extern FontSingleWidthGlyph const gFontSpecialGlyphC3;
#endif
#if defined(LANGUAGE_JP)
extern FontDoubleWidthGlyph const gFontSpecialGlyph81CD;
#endif

#ifdef __cplusplus
}
#endif

#endif // FONT_HH
