#ifndef SCENE_SUPERMARKET_HH
#define SCENE_SUPERMARKET_HH

#include "config.h"
#include "scene.hh"
#include "smart_ptr.hh"
#include "shop_common.hh"
#include "utility/fixed_str.hh"

enum SupermarketSeedSlot {
    SUPERMARKET_SEED_TURNIP,
    SUPERMARKET_SEED_POTATO,
    SUPERMARKET_SEED_CUCUMBER,
    SUPERMARKET_SEED_STRAWBERRY,
    SUPERMARKET_SEED_TOMATO,
    SUPERMARKET_SEED_CORN,
    SUPERMARKET_SEED_ONION,
    SUPERMARKET_SEED_PUMPKIN,
    SUPERMARKET_SEED_EGGPLANT,
    SUPERMARKET_SEED_CARROT,
    SUPERMARKET_SEED_SWEET_POTATO,
    SUPERMARKET_SEED_SPINACH,
    SUPERMARKET_SEED_GRASS,
    SUPERMARKET_SEED_COUNT,
};

enum SupermarketSeedPhase {
    SUPERMARKET_BROWSE_SEEDS,
    SUPERMARKET_OFFER_MORE_SEEDS,
    SUPERMARKET_DISMISS_SEED_NOTICE,
    SUPERMARKET_CHOOSE_SEED_QUANTITY,
    SUPERMARKET_CLOSE_SEED_SHOP,
};

enum {
    SUPERMARKET_SEED_SHIPPING_REQUIREMENT = 100,
};

enum SupermarketFoodPurchasePhase {
    SUPERMARKET_CHOOSE_FOOD_QUANTITY,
    SUPERMARKET_SHOW_FOOD_PURCHASE_RECEIPT,
    SUPERMARKET_FADE_OUT_FOOD_PURCHASE,
};

#pragma interface "scene_supermarket.hh"

struct GameStateSaveImage;

struct SupermarketSceneCore;
struct SupermarketPurchaseSceneCore;

// Native scene destructors release the continuation before deleting the core.
struct SupermarketScene : AScene {
    SupermarketScene(SceneTransitionOwner next, GameStateSaveImage * image);
    virtual ~SupermarketScene();
    virtual SceneTransitionOwner Run();

    SmartPtr<SupermarketSceneCore> core;
    SceneTransitionOwner continuation;
};

struct SupermarketPurchaseScene : AScene {
    SupermarketPurchaseScene(SceneTransitionOwner next, GameStateSaveImage * image, i32 slot);
    virtual ~SupermarketPurchaseScene();
    virtual SceneTransitionOwner Run();

    SmartPtr<SupermarketPurchaseSceneCore> core;
    SceneTransitionOwner continuation;
};

struct SupermarketSceneCore : ShopScreenCore {
    SupermarketSceneCore(GameStateSaveImage * image);
    virtual ~SupermarketSceneCore();
    void UpdateDescription(u32 selection);
    void Run();

    // The native append path admits 99 bytes plus the terminating NUL.
    FixedStr<99> description;
    i32 phase;
    bool has_purchased;
};

struct SupermarketPurchaseSceneCore : ShopScreenCore {
    SupermarketPurchaseSceneCore(GameStateSaveImage * image, i32 slot);
    virtual ~SupermarketPurchaseSceneCore();
    void UpdateDescription(u32 selection);
    void Run();

    i32 food_slot;
    FixedStr<99> description;
    i32 phase;
};

// Both catalogs store an item identifier and price. The seed menu uses
// ToolUi; the separate grocery purchase flow uses FoodUi and SupermarketItemId.
struct SupermarketCatalogEntry
{
    u32 item_id;
    u32 price;
};

extern SupermarketCatalogEntry const gSupermarketCropSeedCatalog[SUPERMARKET_SEED_COUNT];
extern SupermarketCatalogEntry const gSupermarketFoodCatalog[];

extern char const gText_Supermarket_EquipmentCapacityFull[];
extern char const gText_Supermarket_BlankLinePair[];
extern char const gText_Supermarket_InsufficientGold[];
extern char const gText_Supermarket_ThankYou[];
extern char const gText_Supermarket_PurchaseConfirmation[];
extern char const gText_Supermarket_PurchaseMorePrompt[];
extern char const gText_Supermarket_EquipmentDelivery[];
extern char const gText_Supermarket_FoodDelivery[];
extern char const gText_Supermarket_FoodPurchaseConfirmation[];

extern char const gText_Supermarket_DeliveryPartial[];
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
extern char const gText_Supermarket_FoodDelivery_2[];
#endif

#endif // SCENE_SUPERMARKET_HH
