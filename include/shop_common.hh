#ifndef SHOP_COMMON_HH
#define SHOP_COMMON_HH

#include "prelude.h"

struct ShopMealMenuEntry {
    u32 food_or_icon_id;
    u32 price;
    char const * description_override;
    u32 uses_description_override;
    i32 stamina_change;
    i32 fatigue_change;
    u32 unk_18;
};

extern u16 const gShopDigitGlyphs[10];
extern char const gText_ShopCommon_GoldUnit[];
extern char const gText_ShopCommon_QuantitySuffix[];
extern char const * const gShopCommonQuantitySuffixTextRef;
extern char const gText_ShopCommon_OwnedQuantityLabel[];
extern char const * const gShopCommonOwnedQuantityLabelTextRef;

#endif // SHOP_COMMON_HH
