#ifndef SCENE_SPECIAL_MERCHANT_SHOP_HH
#define SCENE_SPECIAL_MERCHANT_SHOP_HH

#include "prelude.h"

// The original entry at index 10 is handled as a Record Player rather than
// as an ArticleUi item.  Its first word is a catalog sentinel, not a tool ID.
enum
{
    SPECIAL_MERCHANT_RECORD_PLAYER_SENTINEL = 10,
};

struct SpecialMerchantShopCatalogEntry
{
    u32 item_id;
    u32 price;
};

extern SpecialMerchantShopCatalogEntry const gSpecialMerchantShopCatalog[];

extern char const gText_SpecialMerchantShop_RecordPlayerDescription[];
extern char const gText_SpecialMerchantShop_InsufficientGold[];
extern char const gText_SpecialMerchantShop_InventoryFull[];
extern char const gText_SpecialMerchantShop_BlankLinePair[];
extern char const gText_SpecialMerchantShop_PurchaseComplete[];
extern char const gText_SpecialMerchantShop_RecordPlayerDelivery[];
extern char const gText_SpecialMerchantShop_PurchaseCompleteShort[];
extern char const gText_SpecialMerchantShop_ArticleDelivery[];
extern char const gText_SpecialMerchantShop_PurchaseMorePrompt[];

#endif // SCENE_SPECIAL_MERCHANT_SHOP_HH
