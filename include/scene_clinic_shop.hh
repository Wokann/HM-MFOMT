#ifndef SCENE_CLINIC_SHOP_HH
#define SCENE_CLINIC_SHOP_HH

#include "scene.hh"
#include "smart_ptr.hh"
#include "shop_common.hh"
#include "utility/fixed_str.hh"

struct GameStateSaveImage;

enum ClinicCatalogSlot {
    CLINIC_BODIGIZER,
    CLINIC_BODIGIZER_XL,
    CLINIC_TURBOJOLT,
    CLINIC_TURBOJOLT_XL,
    CLINIC_CATALOG_COUNT,
};

enum ClinicShopPhase {
    CLINIC_BROWSE_MEDICINE,
    CLINIC_OFFER_MORE_MEDICINE,
    CLINIC_RETURN_TO_CATALOG,
    CLINIC_CHOOSE_MEDICINE_QUANTITY,
    CLINIC_CLOSE_SHOP,
};

enum {
    CLINIC_HERB_SHIPPING_REQUIREMENT = 50,
};

#pragma interface "scene_clinic_shop.hh"

struct ClinicShopSceneCore;

struct ClinicShopScene : AScene {
    ClinicShopScene(SceneTransitionOwner next, GameStateSaveImage * image);
    virtual ~ClinicShopScene();
    virtual SceneTransitionOwner Run();

    SmartPtr<ClinicShopSceneCore> core;
    SceneTransitionOwner continuation;
};

struct ClinicShopSceneCore : ShopScreenCore {
    ClinicShopSceneCore(GameStateSaveImage * image);
    virtual ~ClinicShopSceneCore();
    void UpdateDescription(u32 selection);
    void Run();

    // Native RAM capacity: 99 content bytes followed by the terminating NUL.
    FixedStr<99> description;
    i32 phase;
    bool has_purchased;
};

// Member order releases the continuation before this owned core.

struct ClinicCatalogEntry
{
    u32 food_id;
    u32 price;
};

extern ClinicCatalogEntry const gClinicCatalog[CLINIC_CATALOG_COUNT];

extern char const gText_Clinic_InventoryFull[];
extern char const gText_Clinic_BlankLinePair[];
extern char const gText_Clinic_InsufficientGold[];
extern char const gText_Clinic_NoAdditionalPurchase[];
extern char const gText_Clinic_NoPurchaseRestAdvice[];
extern char const gText_Clinic_PurchaseMorePrompt[];
extern char const gText_Clinic_Delivery[];
extern char const gText_Clinic_DeliveryPartial[];
extern char const gText_Clinic_PurchaseComplete[];

#endif // SCENE_CLINIC_SHOP_HH
