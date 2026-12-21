#include "constants/food.h"
#include "scene_clinic_shop.hh"

extern char const gClinicBadAlloc[] = "bad_alloc";

ClinicCatalogEntry const gClinicCatalog[] = {
    { ITEM_FOOD_BODIGIZER   , 500 },
    { ITEM_FOOD_BODIGIZER_XL, 1000 },
    { ITEM_FOOD_TURBOJOLT   , 1000 },
    { ITEM_FOOD_TURBOJOLT_XL, 2000 },
};

#include FOMT_TEXT_INCLUDE(scene_clinic_shop.cc)
