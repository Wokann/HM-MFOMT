#ifndef FONT_HH
#define FONT_HH

#include "prelude.h"

#ifdef __cplusplus
extern "C" {
#endif

enum {
    FONT_TILE_ROWS = 8,
    FONT_TILE_WIDTH = 8,
    FONT_GLYPH_ROWS = 12,
    FONT_GLYPH_TOP_MARGIN = 2,
    FONT_SINGLE_BYTE_INDEX_COUNT = 256,
    // Lead bytes 81-9F and E0-EA, with trail slots 40-FC including 7F.
    FONT_SHIFT_JIS_INDEX_COUNT = 42 * 189,
    FONT_SPECIAL_GLYPH_COUNT = 14,
};

// Horizontal advance in tiles. Zero also covers an incomplete character.
enum FontGlyphWidth {
    FONT_GLYPH_NO_ADVANCE = 0,
    FONT_GLYPH_SINGLE_WIDTH = 1,
    FONT_GLYPH_DOUBLE_WIDTH = 2,
};

// The single-byte overrides occupy kana codes in the Japanese character set.
enum FontSpecialCharacter {
    FONT_CHAR_FEMALE = 0xB1,
    FONT_CHAR_MALE = 0xB2,
    FONT_CHAR_MUSIC_NOTE = 0xB3,
    FONT_CHAR_HEART = 0xB4,
    FONT_CHAR_WHITE_SPADE = 0xB6,
    FONT_CHAR_BLACK_SPADE = 0xB7,
    FONT_CHAR_LOWER_A_UMLAUT = 0xBB,
    FONT_CHAR_LOWER_U_UMLAUT = 0xBC,
    FONT_CHAR_LOWER_O_UMLAUT = 0xBD,
    FONT_CHAR_SHARP_S = 0xBE,
    FONT_CHAR_ACUTE_ACCENT = 0xBF,
    FONT_CHAR_DOTTED_CROSS = 0xC0,
    FONT_CHAR_UPPER_A_UMLAUT = 0xC1,
    FONT_CHAR_UPPER_O_UMLAUT = 0xC2,
    FONT_CHAR_UPPER_U_UMLAUT = 0xC3,
    FONT_CHAR_DOUBLE_WIDTH_HEART = 0x81CD,
};

// The ARM renderer loads packed 1bpp rows in aligned words.
typedef u32 FontSingleWidthGlyph[FONT_GLYPH_ROWS / 4];
typedef u32 FontDoubleWidthGlyph[FONT_GLYPH_ROWS / 2];

// Four 4bpp tiles in upper-left, upper-right, lower-left, lower-right order.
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
extern i16 const gFontSingleByteGlyphIndices[FONT_SINGLE_BYTE_INDEX_COUNT];
extern FontDoubleWidthGlyph const gFontDoubleWidthGlyphData[];
extern i16 const gFontShiftJisGlyphIndices[FONT_SHIFT_JIS_INDEX_COUNT];

#if defined(LANGUAGE_US)
extern FontSingleWidthGlyph const gFontSpecialGlyphBlocks[FONT_SPECIAL_GLYPH_COUNT];
extern FontSingleWidthGlyph const gFontUppercaseUWithUmlaut;
#endif
#if defined(LANGUAGE_JP)
extern FontDoubleWidthGlyph const gFontDoubleWidthHeart;
#endif

#ifdef __cplusplus
}
#endif

#endif // FONT_HH
