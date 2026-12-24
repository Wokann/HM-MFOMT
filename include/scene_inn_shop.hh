#ifndef SCENE_INN_SHOP_HH
#define SCENE_INN_SHOP_HH

#include "scene.hh"
#include "smart_ptr.hh"
#include "shop_common.hh"

struct GameStateSaveImage;

enum InnMenuSlot {
    INN_WATER,
    INN_BOX_LUNCH,
    INN_SALAD,
    INN_APPLE_PIE,
    INN_CHEESE_CAKE,
    INN_COOKIES,
    INN_GRAPE_JUICE,
    INN_PINEAPPLE_JUICE,
    INN_MILK,
    INN_MENU_COUNT,
};

enum InnShopPhase {
    INN_BROWSE_MENU,
    INN_SHOW_ORDER_NOTICE,
    INN_PAY_FOR_ORDER,
    INN_LEAVE,
};

enum {
    INN_LAST_LUNCH_HOUR = 17,
};

#pragma interface "scene_inn_shop.hh"

struct InnShopSceneCore;

struct InnShopScene : AScene {
    InnShopScene(SceneTransitionOwner next, GameStateSaveImage * image);
    virtual ~InnShopScene();
    virtual SceneTransitionOwner Run();
    SmartPtr<ShopMealOrder> TakeOrder();

    SmartPtr<InnShopSceneCore> core;
    SceneTransitionOwner continuation;
};

struct InnShopSceneCore : ShopScreenCore {
    InnShopSceneCore(GameStateSaveImage * image);
    virtual ~InnShopSceneCore();
    SmartPtr<ShopMealOrder> TakeOrder();
    void UpdateDescription(u32 selection);
    void Run();

    i32 phase;
    bool has_ordered;
    SmartPtr<ShopMealOrder> order;
};

extern ShopMealMenuEntry const gInnShopMenu[INN_MENU_COUNT];

extern char const gText_InnShop_WaterDescription[];
extern char const gText_InnShop_BoxLunchDescription[];
extern char const gText_InnShop_Empty[];
extern char const gText_InnShop_MilkDescription[];
extern char const gText_InnShop_InsufficientGold[];
extern char const gText_InnShop_NoOrder[];
extern char const gText_InnShop_OrderComplete[];

#endif // SCENE_INN_SHOP_HH
