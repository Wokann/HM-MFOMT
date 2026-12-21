#ifndef FONT_HH
#define FONT_HH

#include "prelude.h"

typedef u32 FontSingleWidthGlyph[3];
typedef u32 FontDoubleWidthGlyph[6];

extern FontSingleWidthGlyph const gFontSingleWidthGlyphData[];
extern i16 const gFontSingleByteGlyphIndices[256];
extern FontDoubleWidthGlyph const gFontDoubleWidthGlyphData[];
extern i16 const gFontShiftJisGlyphIndices[7938];

#if defined(REGION_JP)
extern FontDoubleWidthGlyph const gFontSpecialGlyph81CD;
#elif defined(REGION_US)
extern FontSingleWidthGlyph const gFontSpecialGlyphBlocks[14];
extern FontSingleWidthGlyph const gFontSpecialGlyphC3;
#endif

#endif
