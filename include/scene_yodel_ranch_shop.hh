#ifndef SCENE_YODEL_RANCH_SHOP_HH
#define SCENE_YODEL_RANCH_SHOP_HH

#include "config.h"
#include "barn.hh"
#include "scene.hh"
#include "smart_ptr.hh"
#include "shop_common.hh"
#include "utility/fixed_str.hh"
#include "ui_text_commands.hh"
#include "ui_text_rows.hh"

struct GameStateSaveImage;

struct YodelRanchAnimalSaleEntry {
    i32 animal_index;
    u32 price;
};

typedef UiTextTileBuffer<12> YodelRanchNameTiles;

struct YodelRanchAnimalDescription {
    bool ready;
    FixedStr<127> text;
};

struct YodelRanchShopSceneCore;

enum LivestockShopResumeMode {
    LIVESTOCK_ENTER_SHOP,
    LIVESTOCK_RETURN_FROM_COW_NAMING,
    LIVESTOCK_RETURN_FROM_SHEEP_NAMING,
};

enum LivestockShopSpecies {
    LIVESTOCK_SHOP_COW,
    LIVESTOCK_SHOP_SHEEP,
    LIVESTOCK_SHOP_NO_SELECTION = 999,
};

enum LivestockSaleList {
    LIVESTOCK_SALE_LIST_COW = 30,
    LIVESTOCK_SALE_LIST_SHEEP = 31,
};

enum LivestockProduct {
    LIVESTOCK_PRODUCT_FODDER,
    LIVESTOCK_PRODUCT_BUY_COW,
    LIVESTOCK_PRODUCT_BUY_SHEEP,
    LIVESTOCK_PRODUCT_COW_POTION,
    LIVESTOCK_PRODUCT_SHEEP_POTION,
    LIVESTOCK_PRODUCT_MEDICINE,
    LIVESTOCK_PRODUCT_BELL,
    LIVESTOCK_PRODUCT_SELL_COW,
    LIVESTOCK_PRODUCT_SELL_SHEEP,
    LIVESTOCK_PRODUCT_COW_SALE_ROW,
    LIVESTOCK_PRODUCT_SHEEP_SALE_ROW,
    LIVESTOCK_PRODUCT_COUNT,
};

enum LivestockShopEntryKind {
    LIVESTOCK_ENTRY_ARTICLE,
    LIVESTOCK_ENTRY_BUY_ANIMAL,
    LIVESTOCK_ENTRY_TOOL,
    LIVESTOCK_ENTRY_SELL_ANIMAL,
    LIVESTOCK_ENTRY_SALE_ROW,
};

enum LivestockShopPhase {
    LIVESTOCK_BROWSE,
    LIVESTOCK_SELL,
    LIVESTOCK_QUANTITY,
    LIVESTOCK_BUY_BELL,
    LIVESTOCK_BUY_ANIMAL,
    LIVESTOCK_NAMED_COW,
    LIVESTOCK_NAMED_SHEEP,
    LIVESTOCK_PURCHASED,
    LIVESTOCK_MESSAGE,
    LIVESTOCK_SOLD,
    LIVESTOCK_CONFIRM_SALE,
    LIVESTOCK_CLOSE,
    LIVESTOCK_START_NAMING,
};

#pragma interface "scene_yodel_ranch_shop.hh"
struct YodelRanchShopScene : AScene {
    YodelRanchShopScene(SceneTransitionOwner next, GameStateSaveImage * image, u32 resume_mode);
    virtual ~YodelRanchShopScene();
    virtual SceneTransitionOwner Run();
    SmartPtr<YodelRanchShopSceneCore> core;
    SceneTransitionOwner continuation;
    u32 resume_mode;
    GameStateSaveImage * save;
};

struct YodelRanchShopSceneCore : ShopScreenCore {
    YodelRanchShopSceneCore(GameStateSaveImage * image, u32 resume_mode);
    virtual ~YodelRanchShopSceneCore();
    u32 DrawCatalog();
    u32 DrawAnimalSaleList(u32 sale_list);
    u32 GetAffectionHearts(u32 affection) const;
    u32 GetNamingSpecies() const;
    void UpdateDescription(u32 selection);
    u32 GetAnimalSalePrice(u32 index, u32 species) const;
    u32 CountPregnantAnimals() const;
    i32 Run();

    i32 phase;
    bool has_purchased;
    // Sixteen native barn slots; -1 marks an unused sale entry.
    YodelRanchAnimalSaleEntry animals[Barn::MAX_CAPACITY];
    ShopScreenList<u32, Barn::MAX_CAPACITY> animal_menu;
    YodelRanchNameTiles name_tiles[Barn::MAX_CAPACITY + 1];
    FixedStr<127> description;
    FixedStr<99> purchase_description;
    YodelRanchAnimalDescription animal_descriptions[Barn::MAX_CAPACITY];
    u32 naming_species;
    i32 naming_animal_index;
};

// The entry kind selects an article ID, tool ID or livestock product slot.
struct LivestockShopCatalogEntry
{
    u32 code;
    char const * primary_text;
    u32 price;
    char const * secondary_text;
    i32 entry_kind;
};

extern char const gText_LivestockShop_Empty[];
extern char const gText_LivestockShop_BuyCow[];
extern char const gText_LivestockShop_BuySheep[];
extern char const gText_LivestockShop_SellCow[];
extern char const gText_LivestockShop_SellSheep[];
extern LivestockShopCatalogEntry const gLivestockShopCatalog[LIVESTOCK_PRODUCT_COUNT];

extern char const gText_LivestockShop_PageBreak[];
extern char const gText_LivestockShop_StatusSick[];
extern char const gText_LivestockShop_StatusUnhappy[];
extern char const gText_LivestockShop_StatusHealthy[];
extern char const gText_LivestockShop_StatusSpacer[];
extern char const gText_LivestockShop_Age[];
#if defined(UNIFY_REGIONS) || (defined(BUGFIX) && !defined(REGION_JP))
extern char const gText_LivestockShop_AgeSingular[];
#endif
extern char const gText_LivestockShop_Spring[];
extern char const gText_LivestockShop_Summer[];
extern char const gText_LivestockShop_Autumn[];
extern char const gText_LivestockShop_Winter[];
extern char const gText_LivestockShop_DailySellingPrice[];
extern char const gText_LivestockShop_Currency[];
extern char const gText_LivestockShop_SecondaryDailySellingPrice[];

#if defined(REGION_US) && !defined(UNIFY_REGIONS)
extern char const gText_LivestockShop_SecondaryStatusSick[];
extern char const gText_LivestockShop_SecondaryAge[];
#endif

extern char const gText_LivestockShop_InsufficientGold[];
extern char const gText_LivestockShop_FeedBinFull[];
extern char const gText_LivestockShop_BlankLinePair[];
extern char const gText_LivestockShop_InventoryFull[];
extern char const gText_LivestockShop_BarnFull[];
extern char const gText_LivestockShop_NameAnimalPrompt[];
extern char const gText_LivestockShop_NoCowsToSell[];
extern char const gText_LivestockShop_NoSheepToSell[];
extern char const gText_LivestockShop_ComeAgain[];
extern char const gText_LivestockShop_PurchaseConfirmation[];
extern char const gText_LivestockShop_Yes[];
extern char const gText_LivestockShop_No[];
extern char const gText_LivestockShop_FeedPurchaseComplete[];
extern char const gText_LivestockShop_PurchaseDeliveryPartial[];
extern char const gText_LivestockShop_PurchaseDeliveryAll[];
extern char const gText_LivestockShop_PurchaseComplete[];
extern char const gText_LivestockShop_AnimalPurchaseComplete[];
extern char const gText_LivestockShop_PurchaseMorePrompt[];
extern char const gText_LivestockShop_AnimalSalePrefix[];
extern char const gText_LivestockShop_AnimalDelivery[];
#if defined(REGION_US) && !defined(BUGFIX)
extern char const gText_LivestockShop_AnimalDelivery_2[];
#endif

#if defined(UNIFY_REGIONS) || defined(REGION_US)
extern char const gText_LivestockShop_PricePromptPrefix[];
#endif
extern char const gText_LivestockShop_PricePromptSuffix[];

#endif // SCENE_YODEL_RANCH_SHOP_HH
