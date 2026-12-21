#ifndef SCENE_POULTRY_FARM_SHOP_HH
#define SCENE_POULTRY_FARM_SHOP_HH

#include "prelude.h"

struct PoultryShopCatalogEntry
{
    u32 code;
    char const * primary_text;
    u32 price;
    char const * secondary_text;
    u32 mode;
};

extern PoultryShopCatalogEntry const gPoultryShopCatalog[];

extern char const gText_PoultryShop_Empty[];
extern char const gText_PoultryShop_BuyChicken[];
extern char const gText_PoultryShop_SellChicken[];
extern char const gText_PoultryShop_PageBreak[];
extern char const gText_PoultryShop_StatusSick[];
extern char const gText_PoultryShop_StatusUnhappy[];
extern char const gText_PoultryShop_StatusHealthy[];
extern char const gText_PoultryShop_StatusSpacer[];
extern char const gText_PoultryShop_Age[];
extern char const gText_PoultryShop_Spring[];
extern char const gText_PoultryShop_Summer[];
extern char const gText_PoultryShop_Autumn[];
extern char const gText_PoultryShop_Winter[];
extern char const gText_PoultryShop_DailySellingPrice[];
extern char const gText_PoultryShop_Currency[];
extern char const gText_PoultryShop_InsufficientGold[];
extern char const gText_PoultryShop_FeedBinFull[];
extern char const gText_PoultryShop_BlankLinePair[];
extern char const gText_PoultryShop_InventoryFull[];
extern char const gText_PoultryShop_CoopFull[];
extern char const gText_PoultryShop_NameChickenPrompt[];
extern char const gText_PoultryShop_NoChickensToSell[];
extern char const gText_PoultryShop_NotInterested[];
extern char const gText_PoultryShop_PurchaseDeclined[];
extern char const gText_PoultryShop_Yes[];
extern char const gText_PoultryShop_No[];
extern char const gText_PoultryShop_FeedPurchaseComplete[];
extern char const gText_PoultryShop_PurchaseDeliveryPartial[];
extern char const gText_PoultryShop_MedicinePurchaseComplete[];
extern char const gText_PoultryShop_PurchaseComplete[];
extern char const gText_PoultryShop_ChickenPurchaseComplete[];
extern char const gText_PoultryShop_PurchaseMorePrompt[];
extern char const gText_PoultryShop_ChickenSold[];
extern char const gText_PoultryShop_PricePromptPrefix[];
extern char const gText_PoultryShop_PricePromptSuffix[];

#endif // SCENE_POULTRY_FARM_SHOP_HH
