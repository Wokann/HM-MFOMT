#include "shop_common.hh"

extern char const gShopCommonBadAlloc[] = "bad_alloc";

#if defined(REGION_JP)
u16 const gShopDigitGlyphs[10] = {
        0x824F, 0x8250, 0x8251, 0x8252, 0x8253,
        0x8254, 0x8255, 0x8256, 0x8257, 0x8258,
    };
#elif defined(REGION_US)
u16 const gShopDigitGlyphs[10] = {
        0x0030, 0x0031, 0x0032, 0x0033, 0x0034,
        0x0035, 0x0036, 0x0037, 0x0038, 0x0039,
    };
#endif

#include FOMT_TEXT_INCLUDE(shop_common_1.cc)

char const * const gShopCommonQuantitySuffixTextRef =
    gText_ShopCommon_QuantitySuffix;

#include FOMT_TEXT_INCLUDE(shop_common_2.cc)

char const * const gShopCommonOwnedQuantityLabelTextRef =
    gText_ShopCommon_OwnedQuantityLabel;
