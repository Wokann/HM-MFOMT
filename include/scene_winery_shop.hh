#ifndef SCENE_WINERY_SHOP_HH
#define SCENE_WINERY_SHOP_HH

#include "config.h"
#include "scene.hh"
#include "smart_ptr.hh"
#include "shop_common.hh"
#include "utility/fixed_str.hh"

struct GameStateSaveImage;

enum WineryShopSlot {
    WINERY_SHOP_SLOT_WINE,
    WINERY_SHOP_SLOT_GRAPE_JUICE,
    WINERY_SHOP_SLOT_COUNT,
};

enum WineryShopPhase {
    WINERY_SHOP_PHASE_BROWSE_CATALOG,
    WINERY_SHOP_PHASE_RETURN_AFTER_MESSAGE,
    WINERY_SHOP_PHASE_AFTER_PURCHASE,
    WINERY_SHOP_PHASE_CHOOSE_QUANTITY,
    WINERY_SHOP_PHASE_LEAVE_AFTER_MESSAGE,
};

#pragma interface "scene_winery_shop.hh"

struct WineryShopSceneCore;

struct WineryShopScene : AScene {
    WineryShopScene(SceneTransitionOwner next, GameStateSaveImage * image);
    virtual ~WineryShopScene();
    virtual SceneTransitionOwner Run();

    SmartPtr<WineryShopSceneCore> core;
    SceneTransitionOwner continuation;
};

struct WineryShopSceneCore : ShopScreenCore {
    WineryShopSceneCore(GameStateSaveImage * image);
    virtual ~WineryShopSceneCore();
    void Run();

    i32 phase;
    bool has_purchased;
    // Native RAM capacity: 99 content bytes followed by the terminating NUL.
    FixedStr<99> description;
};

struct WineryShopCatalogEntry
{
    u32 food_id;
    u32 price;
};

extern WineryShopCatalogEntry const gWineryShopCatalog[WINERY_SHOP_SLOT_COUNT];

extern char const gText_WineryShop_InventoryFull[];
extern char const gText_WineryShop_BlankLinePair[];
extern char const gText_WineryShop_InsufficientGold[];
extern char const gText_WineryShop_ReturnCustomer[];
extern char const gText_WineryShop_NoPurchase[];
extern char const gText_WineryShop_Delivery[];
#if defined(BUGFIX) || defined(LANGUAGE_JP)
extern char const gText_WineryShop_Delivery_2[];
#endif
extern char const gText_WineryShop_PurchaseComplete[];
extern char const gText_WineryShop_PurchaseMorePrompt[];

#endif // SCENE_WINERY_SHOP_HH
