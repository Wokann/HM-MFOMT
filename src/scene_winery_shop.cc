#include "constants/food.h"
#include "scene_winery_shop.hh"

extern char const gWineryShopBadAlloc[] = "bad_alloc";

WineryShopCatalogEntry const gWineryShopCatalog[] = {
    { ITEM_FOOD_WINE       , 300 },
    { ITEM_FOOD_GRAPE_JUICE, 200 },
};

#include FOMT_TEXT_INCLUDE(scene_winery_shop.cc)
