#ifndef SCENE_WINERY_SHOP_HH
#define SCENE_WINERY_SHOP_HH

#include "prelude.h"

struct WineryShopCatalogEntry
{
    u32 food_id;
    u32 price;
};

extern WineryShopCatalogEntry const gWineryShopCatalog[];

extern char const gText_WineryShop_InventoryFull[];
extern char const gText_WineryShop_BlankLinePair[];
extern char const gText_WineryShop_InsufficientGold[];
extern char const gText_WineryShop_ReturnCustomer[];
extern char const gText_WineryShop_NoPurchase[];
extern char const gText_WineryShop_Delivery[];
extern char const gText_WineryShop_Delivery_2[];
extern char const gText_WineryShop_PurchaseComplete[];
extern char const gText_WineryShop_PurchaseMorePrompt[];

#endif // SCENE_WINERY_SHOP_HH
