#include "constants/food.h"
#include "scene_beach_cafe_shop.hh"

extern char const gBeachCafeShopBadAlloc[] = "bad_alloc";

#include FOMT_TEXT_INCLUDE(scene_beach_cafe_shop_1.cc)

ShopMealMenuEntry const gBeachCafeShopMenu[] = {
    { 0x1D8               ,   0, gText_BeachCafeShop_WaterDescription    , 1,  1,   0, 1 },
    { ITEM_FOOD_BAKED_CORN, 250, gText_BeachCafeShop_EmptyDescription    , 0, 20,  -3, 0 },
    { 0x1B1               , 300, gText_BeachCafeShop_SpaghettiDescription, 1, 40,  -5, 0 },
    { ITEM_FOOD_PIZZA     , 200, gText_BeachCafeShop_EmptyDescription    , 0, 30,  -3, 0 },
    { 0xFA                , 300, gText_BeachCafeShop_SnowConeDescription , 1,  1, -20, 0 },
};

#include FOMT_TEXT_INCLUDE(scene_beach_cafe_shop_2.cc)
