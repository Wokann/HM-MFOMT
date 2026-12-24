#ifndef SCENE_SPECIAL_MERCHANT_SHOP_HH
#define SCENE_SPECIAL_MERCHANT_SHOP_HH

#include "scene.hh"
#include "smart_ptr.hh"
#include "shop_common.hh"
#include "utility/fixed_str.hh"

struct GameStateSaveImage;

enum SpecialMerchantShopSlot {
    SPECIAL_MERCHANT_SLOT_ALBUM_1,
    SPECIAL_MERCHANT_SLOT_ALBUM_2,
    SPECIAL_MERCHANT_SLOT_ALBUM_3,
    SPECIAL_MERCHANT_SLOT_ALBUM_4,
    SPECIAL_MERCHANT_SLOT_ALBUM_5,
    SPECIAL_MERCHANT_SLOT_ALBUM_6,
    SPECIAL_MERCHANT_SLOT_ALBUM_7,
    SPECIAL_MERCHANT_SLOT_ALBUM_8,
    SPECIAL_MERCHANT_SLOT_ALBUM_9,
    SPECIAL_MERCHANT_SLOT_ALBUM_10,
    SPECIAL_MERCHANT_SLOT_RECORD_PLAYER,
    SPECIAL_MERCHANT_SLOT_COPPER,
    SPECIAL_MERCHANT_SLOT_SILVER,
    SPECIAL_MERCHANT_SLOT_GOLD,
    SPECIAL_MERCHANT_SLOT_MYSTRILE,
    SPECIAL_MERCHANT_SLOT_COUNT,
};

enum SpecialMerchantShopPhase {
    SPECIAL_MERCHANT_BROWSE,
    SPECIAL_MERCHANT_BUY_ONE,
    SPECIAL_MERCHANT_WAIT_FOR_RECEIPT,
    SPECIAL_MERCHANT_WAIT_FOR_DIALOG,
    SPECIAL_MERCHANT_CHOOSE_QUANTITY,
    SPECIAL_MERCHANT_LEAVE,
};

#pragma interface "scene_special_merchant_shop.hh"

struct SpecialMerchantShopSceneCore;

struct SpecialMerchantShopScene : AScene {
    SpecialMerchantShopScene(SceneTransitionOwner next, GameStateSaveImage * image);
    virtual ~SpecialMerchantShopScene();
    virtual SceneTransitionOwner Run();

    SmartPtr<SpecialMerchantShopSceneCore> core;
    SceneTransitionOwner continuation;
};

struct SpecialMerchantShopSceneCore : ShopScreenCore {
    SpecialMerchantShopSceneCore(GameStateSaveImage * image);
    virtual ~SpecialMerchantShopSceneCore();
    void DrawCatalog();
    void UpdateDescription(u32 selection);
    void Run();

    i32 phase;
    bool has_purchased;
    // Native RAM capacity: 99 content bytes followed by the terminating NUL.
    FixedStr<99> description;
};

struct SpecialMerchantShopCatalogEntry
{
    // The record player stores its catalog slot in place of an article ID.
    u32 item_id;
    u32 price;
};

extern SpecialMerchantShopCatalogEntry const gSpecialMerchantShopCatalog[SPECIAL_MERCHANT_SLOT_COUNT];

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
