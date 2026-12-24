#ifndef SCENE_WON_SHOP_HH
#define SCENE_WON_SHOP_HH

#include "config.h"
#include "scene.hh"
#include "smart_ptr.hh"
#include "shop_common.hh"
#include "utility/fixed_str.hh"

enum WonShopSlot {
    WON_SHOP_SLOT_BALL,
    WON_SHOP_SLOT_FRISBEE,
    WON_SHOP_SLOT_JEWEL_OF_TRUTH,
    WON_SHOP_SLOT_CABBAGE_SEEDS,
    WON_SHOP_SLOT_PINEAPPLE_SEEDS,
    WON_SHOP_SLOT_GREEN_PEPPER_SEEDS,
    WON_SHOP_SLOT_MOON_DROP_SEEDS,
    WON_SHOP_SLOT_PINK_CAT_SEEDS,
    WON_SHOP_SLOT_MAGIC_SEEDS,
    WON_SHOP_SLOT_TOY_FLOWER_SEEDS,
    WON_SHOP_SLOT_COUNT,
};

enum WonShopPhase {
    WON_SHOP_PHASE_BROWSE = 0,
    WON_SHOP_PHASE_AFTER_PURCHASE = 1,
    WON_SHOP_PHASE_RETURN_AFTER_MESSAGE = 2,
    WON_SHOP_PHASE_CHOOSE_QUANTITY = 3,
    WON_SHOP_PHASE_LEAVE_AFTER_MESSAGE = 4,
};

#pragma interface "scene_won_shop.hh"

struct GameStateSaveImage;
struct WonShopSceneCore;

struct WonShopScene : AScene {
    WonShopScene(SceneTransitionOwner next, GameStateSaveImage * image);
    virtual ~WonShopScene();
    virtual SceneTransitionOwner Run();

    SmartPtr<WonShopSceneCore> core;
    SceneTransitionOwner continuation;
};

struct WonShopSceneCore : ShopScreenCore {
    WonShopSceneCore(GameStateSaveImage * image);
    virtual ~WonShopSceneCore();
    void UpdateDescription(u32 selection);
    i32 DrawCatalog();
    void Run();
    bool IsArticle(i32 catalog_index) const;

    // The native formatter reserves 99 content bytes and one terminating NUL.
    FixedStr<99> description;
    i32 phase;
    bool has_purchased;
};

// The original menu determines item kind from position: entries 0-2 are
// ArticleUi items, while entries 3-9 are ToolUi items.
struct WonShopCatalogEntry
{
    u32 item_id;
    u32 price;
};

extern WonShopCatalogEntry const gWonShopCatalog[WON_SHOP_SLOT_COUNT];

extern char const gText_WonShop_ToolCapacityFull[];
extern char const gText_WonShop_ItemCapacityFull[];
extern char const gText_WonShop_BlankLinePair[];
extern char const gText_WonShop_Delivery[];
extern char const gText_WonShop_DeliveryMultiple[];
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
extern char const gText_WonShop_Delivery_2[];
extern char const gText_WonShop_DeliveryMultiple_2[];
#endif
extern char const gText_WonShop_PurchaseComplete[];
extern char const gText_WonShop_InsufficientGold[];
extern char const gText_WonShop_PurchaseMorePrompt[];
extern char const gText_WonShop_NoPurchase[];
extern char const gText_WonShop_NoAdditionalPurchase[];

#endif // SCENE_WON_SHOP_HH
