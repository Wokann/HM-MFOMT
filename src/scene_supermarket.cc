#include "constants/food.h"
#include "constants/tools.h"
#include "scene_supermarket.hh"

extern char const gSupermarketBadAlloc[] = "bad_alloc";

SupermarketCatalogEntry const gSupermarketCropSeedCatalog[] = {
    { ITEM_TOOL_SEEDS_TURNIP      , 120 },
    { ITEM_TOOL_SEEDS_POTATO      , 150 },
    { ITEM_TOOL_SEEDS_CUCUMBER    , 200 },
    { ITEM_TOOL_SEEDS_STRAWBERRY  , 150 },
    { ITEM_TOOL_SEEDS_TOMATO      , 200 },
    { ITEM_TOOL_SEEDS_CORN        , 300 },
    { ITEM_TOOL_SEEDS_ONION       , 150 },
    { ITEM_TOOL_SEEDS_PUMPKIN     , 500 },
    { ITEM_TOOL_SEEDS_EGGPLANT    , 120 },
    { ITEM_TOOL_SEEDS_CARROT      , 300 },
    { ITEM_TOOL_SEEDS_SWEET_POTATO, 300 },
    { ITEM_TOOL_SEEDS_SPINACH     , 200 },
    { ITEM_TOOL_SEEDS_GRASS       , 500 },
};

#include FOMT_TEXT_INCLUDE(scene_supermarket_1.cc)

SupermarketCatalogEntry const gSupermarketFoodCatalog[] = {
    { ITEM_FOOD_RICE_BALL               , 100 },
    { ITEM_FOOD_BREAD                   , 100 },
    { ITEM_FOOD_OIL                     , 50  },
    { ITEM_FOOD_FLOUR                   , 50  },
    { ITEM_FOOD_CURRY_POWDER            , 50  },
    { ITEM_FOOD_MUFFIN_MIX_OR_RICE_FLOUR, 100 },
    { ITEM_FOOD_CHOCOLATE               , 100 },
    { 0                                 , 0   }, // Retained zero entry; the purchase routine indexes the table directly.
};

#include FOMT_TEXT_INCLUDE(scene_supermarket_2.cc)
