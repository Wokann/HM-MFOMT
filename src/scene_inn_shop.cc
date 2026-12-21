#include "constants/food.h"
#include "scene_inn_shop.hh"

extern char const gInnShopBadAlloc[] = "bad_alloc";

#include FOMT_TEXT_INCLUDE(scene_inn_shop_1.cc)

ShopMealMenuEntry const gInnShopMenu[] = {
    { 0x1D8                     ,   0, gText_InnShop_WaterDescription   , 1,   1,   0, 1 },
    { 0x19B                     , 500, gText_InnShop_BoxLunchDescription, 1, 100, -20, 0 },
    { ITEM_FOOD_SALAD           , 300, gText_InnShop_Empty              , 0,  20, -30, 0 },
    { ITEM_FOOD_APPLE_PIE       , 300, gText_InnShop_Empty              , 0,  50,  -3, 0 },
    { ITEM_FOOD_CHEESE_CAKE     , 250, gText_InnShop_Empty              , 0,  40,  -3, 0 },
    { ITEM_FOOD_COOKIES         , 200, gText_InnShop_Empty              , 0,  20,  -3, 0 },
    { ITEM_FOOD_WILD_GRAPE_JUICE, 500, gText_InnShop_Empty              , 0,   1, -40, 0 },
    { ITEM_FOOD_PINEAPPLE_JUICE , 300, gText_InnShop_Empty              , 0,   3, -30, 0 },
    { 0x126                     , 200, gText_InnShop_MilkDescription    , 1,   3, -20, 1 },
};

#include FOMT_TEXT_INCLUDE(scene_inn_shop_2.cc)
