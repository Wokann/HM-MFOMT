#include "scene_yodel_ranch_shop.hh"

extern char const gLivestockShopBadAlloc[] = "bad_alloc";

#include FOMT_TEXT_INCLUDE(scene_yodel_ranch_shop_1.cc)

LivestockShopCatalogEntry const gLivestockShopCatalog[] = {
    { 0x60, gText_LivestockShop_Empty    , 20  , gText_LivestockShop_Empty    , 0 },
    { 0x01, gText_LivestockShop_BuyCow   , 5000, gText_LivestockShop_BuyCow   , 1 },
    { 0x02, gText_LivestockShop_BuySheep , 4000, gText_LivestockShop_BuySheep , 1 },
    { 0x30, gText_LivestockShop_Empty    , 3000, gText_LivestockShop_Empty    , 2 },
    { 0x31, gText_LivestockShop_Empty    , 3000, gText_LivestockShop_Empty    , 2 },
    { 0x4A, gText_LivestockShop_Empty    , 1000, gText_LivestockShop_Empty    , 2 },
    { 0x49, gText_LivestockShop_Empty    , 500 , gText_LivestockShop_Empty    , 2 },
    { 0x07, gText_LivestockShop_SellCow  , 0   , gText_LivestockShop_SellCow  , 3 },
    { 0x08, gText_LivestockShop_SellSheep, 0   , gText_LivestockShop_SellSheep, 3 },
    { 0x09, gText_LivestockShop_Empty    , 0   , gText_LivestockShop_Empty    , 4 },
    { 0x0A, gText_LivestockShop_Empty    , 0   , gText_LivestockShop_Empty    , 4 },
};

#include FOMT_TEXT_INCLUDE(scene_yodel_ranch_shop_2.cc)
