#ifndef SCENE_POULTRY_FARM_SHOP_HH
#define SCENE_POULTRY_FARM_SHOP_HH

#include "config.h"
#include "coop.hh"
#include "scene.hh"
#include "smart_ptr.hh"
#include "shop_common.hh"
#include "ui_text_rows.hh"
#include "utility/fixed_str.hh"

struct GameStateSaveImage;
struct Animal;

struct PoultryShopChickenSaleEntry {
    i32 chicken_index;
    u32 price;
};

// The name labels use the shared 12 x 2 4bpp text buffer.
typedef UiTextTileBuffer<12> PoultryShopNameTiles;

enum PoultryShopResumeMode {
    POULTRY_ENTER_SHOP,
    POULTRY_RETURN_FROM_NAMING,
};

enum PoultryShopPhase {
    POULTRY_BROWSE,
    POULTRY_SELL,
    POULTRY_QUANTITY,
    POULTRY_BUY_CHICKEN,
    POULTRY_NAMED_CHICKEN,
    POULTRY_PURCHASED,
    POULTRY_MESSAGE,
    POULTRY_SOLD,
    POULTRY_CONFIRM_SALE,
    POULTRY_CLOSE,
    POULTRY_START_NAMING,
};

enum PoultryProduct {
    POULTRY_PRODUCT_FEED,
    POULTRY_PRODUCT_MEDICINE,
    POULTRY_PRODUCT_BUY,
    POULTRY_PRODUCT_SELL,
    POULTRY_PRODUCT_SALE_ROW,
    POULTRY_PRODUCT_COUNT,
};

#pragma interface "scene_poultry_farm_shop.hh"
struct PoultryFarmShopSceneCore;

struct PoultryFarmShopScene : AScene {
    PoultryFarmShopScene(SceneTransitionOwner next, GameStateSaveImage * image, u32 resume_mode);
    virtual ~PoultryFarmShopScene();
    virtual SceneTransitionOwner Run();
    SmartPtr<PoultryFarmShopSceneCore> core;
    SceneTransitionOwner continuation;
    u32 resume_mode;
    GameStateSaveImage * save;
};

struct PoultryFarmShopSceneCore : ShopScreenCore {
    PoultryFarmShopSceneCore(GameStateSaveImage * image, u32 resume_mode);
    virtual ~PoultryFarmShopSceneCore();
    u32 DrawCatalog();
    u32 DrawChickenSaleList();
    u32 GetChickenAffectionHearts(Animal const * chicken) const;
    void UpdateDescription(u32 selection);
    u32 GetChickenSalePrice(u32 chicken_index) const;
    i32 Run();

    i32 phase;
    u8 has_purchased;
    // Native capacity is eight chickens; -1 marks an unused sale entry.
    PoultryShopChickenSaleEntry chickens[Coop::MAX_CAPACITY];
    ShopScreenList<u32, Coop::MAX_CAPACITY> chicken_menu;
    PoultryShopNameTiles name_tiles[Coop::MAX_CAPACITY + 1];
    // Original append paths enforce these byte limits, including one NUL.
    FixedStr<127> description;
    FixedStr<99> purchase_description;
    i32 naming_chicken_index;
};

// Member order releases the continuation before this owned core.

// The original shop directory consists of five contiguous 32-bit fields.
// Keep both text pointers: some entries intentionally point at one text twice.
struct PoultryShopCatalogEntry
{
    u32 code;
    char const * primary_text;
    u32 price;
    char const * secondary_text;
    u32 product;
};

extern char const gText_PoultryShop_Empty[];
extern char const gText_PoultryShop_BuyChicken[];
extern char const gText_PoultryShop_SellChicken[];
extern PoultryShopCatalogEntry const gPoultryShopCatalog[POULTRY_PRODUCT_COUNT];

extern char const gText_PoultryShop_PageBreak[];
extern char const gText_PoultryShop_StatusSick[];
extern char const gText_PoultryShop_StatusUnhappy[];
extern char const gText_PoultryShop_StatusHealthy[];
extern char const gText_PoultryShop_StatusSpacer[];
extern char const gText_PoultryShop_Age[];
#if defined(UNIFY_REGIONS) || (defined(BUGFIX) && !defined(REGION_JP))
extern char const gText_PoultryShop_AgeSingular[];
#endif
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

#if defined(UNIFY_REGIONS) || defined(REGION_US)
extern char const gText_PoultryShop_PricePromptPrefix[];
#endif
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
extern char const gText_PoultryShop_PricePromptSuffix[];
#endif

#endif // SCENE_POULTRY_FARM_SHOP_HH
