#ifndef SCENE_BLACKSMITH_SHOP_HH
#define SCENE_BLACKSMITH_SHOP_HH

#include "prelude.h"

struct BlacksmithCatalogEntry
{
    u32 selection_id;
    char const * menu_text;
    u32 price;
    i32 entry_kind;
    char const * detail_text;
};

extern BlacksmithCatalogEntry const gBlacksmithCatalog[];

extern char const gText_Blacksmith_ToolUpgradeMenuLabel[];
extern char const gText_Blacksmith_ToolUpgradeTitle[];
extern char const gText_Blacksmith_Empty[];
extern char const gText_Blacksmith_MakeMayonnaiseMaker[];
extern char const gText_Blacksmith_CostAdamantite[];
extern char const gText_Blacksmith_MakeCheeseMaker[];
extern char const gText_Blacksmith_MakeYarnMaker[];
extern char const gText_Blacksmith_MakeNecklace[];
extern char const gText_Blacksmith_CostOrichalc[];
extern char const gText_Blacksmith_MakeEarrings[];
extern char const gText_Blacksmith_MakeBracelet[];
extern char const gText_Blacksmith_MakeBroach[];
extern char const gText_Blacksmith_InsufficientGoldAdamantite[];
extern char const gText_Blacksmith_InsufficientGoldOrichalc[];
extern char const gText_Blacksmith_MakerFiveDays[];
extern char const gText_Blacksmith_MakerOneDay[];
extern char const gText_Blacksmith_InsufficientOreAdamantite[];
extern char const gText_Blacksmith_InsufficientOreOrichalc[];
extern char const gText_Blacksmith_SelectToolAndOre[];
extern char const gText_Blacksmith_InsufficientGold[];
extern char const gText_Blacksmith_EquipmentFull[];
extern char const gText_Blacksmith_NeedAnythingElse[];
extern char const gText_Blacksmith_NothingElse[];
extern char const gText_Blacksmith_PurchaseComplete[];
extern char const gText_Blacksmith_Delivery[];
extern char const gText_Blacksmith_PurchaseMore[];
extern char const gText_Blacksmith_MakeIt[];
extern char const gText_Blacksmith_DontMakeIt[];
extern char const gText_Blacksmith_StartWork[];
extern char const gText_Blacksmith_NoToolToUpgrade[];
extern char const gText_Blacksmith_NoOreToUpgrade[];
extern char const gText_Blacksmith_CannotChangeMind[];

#endif // SCENE_BLACKSMITH_SHOP_HH
