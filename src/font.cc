#include "font.hh"

#include <string.h>

// Converts one Shift-JIS two-byte code to the index used by the font's
// double-width glyph map. Returns -1 for a code outside that map.
i32 GetShiftJisGlyphMapIndex(i32 character)
{
    if (static_cast<u32>(character) > 0xFFFF)
        return -1;

    u32 low_byte = character & 0xFF;
    u32 high_byte = (character & 0xFF00) >> 8;
    if (low_byte - 0x40 > 0xBC
        || high_byte <= 0x80
        || high_byte > 0xEA
        || high_byte - 0xA0 <= 0x3F) {
        return -1;
    }

    if (high_byte <= 0x9F)
        high_byte -= 0x81;
    else
        high_byte -= 0xC1;

    low_byte -= 0x40;
    u32 const row = high_byte * 3;
    return (row << 6) - row + low_byte;
}

// Resolves an encoded character to its glyph and writes it to the renderer's
// 16-by-16-pixel scratch buffer. The return value is the display width in tiles.
i32 DrawCharacterGlyph(FontGlyphTiles *destination, i32 character)
{
    i32 glyph_width = FONT_GLYPH_NO_ADVANCE;
    i32 glyph_index = -1;

#if defined(LANGUAGE_US)
    switch (character) {
    // Entries follow the order of the glyphs in the bitmap.
    case FONT_CHAR_HEART:
        DrawGlyph1Tile(&gFontSpecialGlyphBlocks[0], destination);
        return FONT_GLYPH_SINGLE_WIDTH;
    case FONT_CHAR_WHITE_SPADE:
        DrawGlyph1Tile(&gFontSpecialGlyphBlocks[1], destination);
        return FONT_GLYPH_SINGLE_WIDTH;
    case FONT_CHAR_BLACK_SPADE:
        DrawGlyph1Tile(&gFontSpecialGlyphBlocks[2], destination);
        return FONT_GLYPH_SINGLE_WIDTH;
    case FONT_CHAR_FEMALE:
        DrawGlyph1Tile(&gFontSpecialGlyphBlocks[3], destination);
        return FONT_GLYPH_SINGLE_WIDTH;
    case FONT_CHAR_MALE:
        DrawGlyph1Tile(&gFontSpecialGlyphBlocks[4], destination);
        return FONT_GLYPH_SINGLE_WIDTH;
    case FONT_CHAR_MUSIC_NOTE:
        DrawGlyph1Tile(&gFontSpecialGlyphBlocks[5], destination);
        return FONT_GLYPH_SINGLE_WIDTH;
    case FONT_CHAR_LOWER_A_UMLAUT:
        DrawGlyph1Tile(&gFontSpecialGlyphBlocks[6], destination);
        return FONT_GLYPH_SINGLE_WIDTH;
    case FONT_CHAR_LOWER_U_UMLAUT:
        DrawGlyph1Tile(&gFontSpecialGlyphBlocks[7], destination);
        return FONT_GLYPH_SINGLE_WIDTH;
    case FONT_CHAR_LOWER_O_UMLAUT:
        DrawGlyph1Tile(&gFontSpecialGlyphBlocks[8], destination);
        return FONT_GLYPH_SINGLE_WIDTH;
    case FONT_CHAR_SHARP_S:
        DrawGlyph1Tile(&gFontSpecialGlyphBlocks[9], destination);
        return FONT_GLYPH_SINGLE_WIDTH;
    case FONT_CHAR_ACUTE_ACCENT:
        DrawGlyph1Tile(&gFontSpecialGlyphBlocks[10], destination);
        return FONT_GLYPH_SINGLE_WIDTH;
    case FONT_CHAR_DOTTED_CROSS:
        DrawGlyph1Tile(&gFontSpecialGlyphBlocks[11], destination);
        return FONT_GLYPH_SINGLE_WIDTH;
    case FONT_CHAR_UPPER_A_UMLAUT:
        DrawGlyph1Tile(&gFontSpecialGlyphBlocks[12], destination);
        return FONT_GLYPH_SINGLE_WIDTH;
    case FONT_CHAR_UPPER_O_UMLAUT:
        DrawGlyph1Tile(&gFontSpecialGlyphBlocks[13], destination);
        return FONT_GLYPH_SINGLE_WIDTH;
    case FONT_CHAR_UPPER_U_UMLAUT:
        DrawGlyph1Tile(&gFontUppercaseUWithUmlaut, destination);
        return FONT_GLYPH_SINGLE_WIDTH;
    }
#endif
#if defined(LANGUAGE_JP)
    if (character == FONT_CHAR_DOUBLE_WIDTH_HEART) {
        DrawGlyph2Tile(&gFontDoubleWidthHeart, destination);
        return FONT_GLYPH_DOUBLE_WIDTH;
    }
#endif

    if (character > 0) {
        if (character <= 0xFF) {
            glyph_index = gFontSingleByteGlyphIndices[character];
            glyph_width = FONT_GLYPH_SINGLE_WIDTH;
        } else if (character <= 0xFFFF) {
            i32 shift_jis_index = GetShiftJisGlyphMapIndex(character);

            if (shift_jis_index >= 0) {
                glyph_index = gFontShiftJisGlyphIndices[shift_jis_index];
                glyph_width = FONT_GLYPH_DOUBLE_WIDTH;
            }
        }
    }

    if (destination != nullptr) {
        if (glyph_index >= 0) {
            if (glyph_width != FONT_GLYPH_SINGLE_WIDTH) {
                DrawGlyph2Tile(&gFontDoubleWidthGlyphData[glyph_index], destination);
            } else {
                DrawGlyph1Tile(&gFontSingleWidthGlyphData[glyph_index], destination);
            }
        } else {
            memset(destination, 0, sizeof(*destination));
        }
    }

    return glyph_index >= 0 ? glyph_width : FONT_GLYPH_NO_ADVANCE;
}
