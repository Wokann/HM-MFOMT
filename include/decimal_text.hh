#ifndef DECIMAL_TEXT_HH
#define DECIMAL_TEXT_HH

#include "prelude.h"

EXTERN_C
// Writes two-byte full-width digits, spaces and hyphens followed by a NUL.
// Width zero uses the original ten-character limit; nonzero width pads or
// truncates to that many characters. Width must fit the original twelve-byte
// work buffers; output needs two bytes per resulting character plus the NUL.
void FormatFullWidthDecimal(i32 value, char * output, u32 width);

// Native signed ASCII formatter. A nonzero width pads or truncates the
// magnitude before prepending the sign; zero selects its actual digit count.
// The twelve-byte work buffer and the original extreme-input behavior remain.
void FormatSignedDecimal(i32 value, char * output, u32 width);

EXTERN_C_END

// Shared buffers must also fit full-width Japanese digits.
enum { MENU_MAX_DIGIT_WIDTH = 2 };

// Japanese menu digits occupy two bytes and two tiles per character.
#if defined(REGION_JP)
#define MENU_DIGIT_WIDTH 2
#define FormatMenuDecimal FormatFullWidthDecimal
#elif defined(REGION_US)
#define MENU_DIGIT_WIDTH 1
#define FormatMenuDecimal FormatSignedDecimal
#endif

// FormatFullWidthDecimal copies the two encoded bytes without the terminator.
extern char const gText_Decimal_FullWidthDigits[10][3];
extern char const gText_Decimal_FullWidthSpace[];
extern char const gText_Decimal_FullWidthHyphen[];


#endif // DECIMAL_TEXT_HH
