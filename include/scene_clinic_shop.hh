#ifndef SCENE_CLINIC_SHOP_HH
#define SCENE_CLINIC_SHOP_HH

#include "prelude.h"

struct ClinicCatalogEntry
{
    u32 food_id;
    u32 price;
};

extern ClinicCatalogEntry const gClinicCatalog[];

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
