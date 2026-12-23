#ifndef SCENE_BEACH_CAFE_SHOP_HH
#define SCENE_BEACH_CAFE_SHOP_HH

#include "scene.hh"
#include "smart_ptr.hh"
#include "shop_common.hh"

struct GameStateSaveImage;

enum BeachCafePhase {
    BEACH_CAFE_SELECTING,
    BEACH_CAFE_DIALOGUE,
    BEACH_CAFE_CHARGE_ORDER,
    BEACH_CAFE_CLOSING,
};

#pragma interface "scene_beach_cafe_shop.hh"

struct BeachCafeShopSceneCore;

struct BeachCafeShopScene : AScene {
    BeachCafeShopScene(SceneTransitionOwner next, GameStateSaveImage * image);
    virtual ~BeachCafeShopScene();
    virtual SceneTransitionOwner Run();
    SmartPtr<ShopMealOrder> TakeOrder();

    SmartPtr<BeachCafeShopSceneCore> core;
    SceneTransitionOwner continuation;
};

struct BeachCafeShopSceneCore : ShopScreenCore {
    BeachCafeShopSceneCore(GameStateSaveImage * image);
    virtual ~BeachCafeShopSceneCore();
    SmartPtr<ShopMealOrder> TakeOrder();
    void UpdateDescription(u32 selection);
    void Run();

    i32 phase;
    bool has_ordered;
    SmartPtr<ShopMealOrder> order;
};

extern ShopMealMenuEntry const gBeachCafeShopMenu[];

extern char const gText_BeachCafeShop_WaterDescription[];
extern char const gText_BeachCafeShop_EmptyDescription[];
extern char const gText_BeachCafeShop_SpaghettiDescription[];
extern char const gText_BeachCafeShop_SnowConeDescription[];
extern char const gText_BeachCafeShop_InsufficientGold[];
extern char const gText_BeachCafeShop_NoOrder[];
extern char const gText_BeachCafeShop_OrderComplete[];

#endif // SCENE_BEACH_CAFE_SHOP_HH
