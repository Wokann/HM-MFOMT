#ifndef SHOP_UI_HH
#define SHOP_UI_HH

#include "decimal_text.hh"
#include "shop_common.hh"
#include "utility/fixed_str.hh"

EXTERN_C
// These two paths set/clear all six low UI flags and select text speed 0x100/0.
void SetShopMessageText(ShopScreenCore * core, char const * text);
void SetShopDescriptionText(ShopScreenCore * core, char const * text);
// A pending button press is published when the selection can act on it.
u8 IsShopCancelReady(ShopScreenCore const * core);
u8 IsShopConfirmReady(ShopScreenCore const * core);
// The native receiver is unused; the comparison line is passed in r1.
void SetVCountCompareRegister(void * receiver, u16 line);
EXTERN_C_END

// All shops reserve room for seven full-width digits and a terminator.
enum {
    SHOP_QUANTITY_DIGITS = 7,
    SHOP_QUANTITY_BUFFER_SIZE = SHOP_QUANTITY_DIGITS * MENU_MAX_DIGIT_WIDTH + 1,
};

static inline void AppendShopOwnedQuantity(FixedStr<99> & text, char const * quantity)
{
    text += gShopCommonOwnedQuantityLabelTextRef;
    text += quantity;
    text += gShopCommonQuantitySuffixTextRef;
}

#endif // SHOP_UI_HH
