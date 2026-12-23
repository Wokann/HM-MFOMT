#ifndef ITEM_HH
#define ITEM_HH

#include "prelude.h"


struct FoodInfo
{
    /* +00 */ char const * name;
    /* +04 */ bool is_drink : 1;
    /* +05 */ i8 stamina;
    /* +06 */ i8 fatigue;
    /* +08 */ u16 icon_id;
    /* +0C */ char const * desc;
};

struct ArticleInfo
{
    /* +00 */ char const * name;
    /* +04 */ u16 icon_id;
    /* +08 */ char const * desc;
};

struct ProductInfo
{
    enum Kind
    {
        KIND_FOOD,
        KIND_ARTICLE,
    };

    /* +00 */ u32 price : 15;
    /* +01 */ u32 kind : 1;
    /* +02 */ u32 item : 8;
};

struct ToolInfo
{
    /* +00 */ char const * name;
    /* +04 */ u16 icon_id;
    /* +08 */ char const * desc;
};

extern FoodInfo const gFoodInfo[];
extern ArticleInfo const gArticleInfo[];
extern ProductInfo const gProductInfo[];
extern ToolInfo const gToolInfo[];

enum ToolChargeLevel
{
    TOOL_CHARGE_IRON = 0,
    TOOL_CHARGE_COPPER = 1,
    TOOL_CHARGE_SILVER = 2,
    TOOL_CHARGE_GOLD = 3,
    TOOL_CHARGE_MYSTRILE = 4,
    TOOL_CHARGE_CURSED_OR_BLESSED = 5,
    TOOL_CHARGE_MYTHIC = 6,
    TOOL_CHARGE_COUNT,
};

struct PACKED Tool
{
    // Upgradeable tools use the low three bits for the level.
    enum {
        KIND_SHIFT = 3,
        LEVEL_COUNT = 1 << KIND_SHIFT,
        LEVEL_MASK = LEVEL_COUNT - 1,
    };

    Tool(u32 id);

    int GetId() const;
    char const * GetName() const;
    u16 GetIconId() const;
    char const * GetDesc() const;

    /* +00 */ u8 id;
};

struct PACKED ToolStack : public Tool
{
    enum
    {
        MAX_AMOUNT = 99
    };

    ToolStack();
    ToolStack(Tool kind, u32 amount);

    Tool GetTool() const;
    bool IsEmpty() const;
    u32 GetAmount() const;
    void AddAmount(u32 amount);
    void SubtractAmount(u32 amount);

    /* +01 */ u8 amount;
};

struct PACKED Food
{
    Food(u32 id);

    int GetId() const;
    char const * GetName() const;
    u16 GetIconId() const;
    int GetStaminaGain() const;
    int GetFatigueGain() const;
    int GetStaminaBonus() const;
    int GetFatigueBonus() const;
    u32 IsDrink() const;
    char const * GetDesc() const;
    void AddBonuses(i8 stamina_amount, i8 fatigue_amount);

    /* +00 */ u8 id;
    /* +01 */ i8 stamina_bonus;
    /* +02 */ i8 fatigue_bonus;
};

struct FoodStack : public Food
{
    enum
    {
        MAX_AMOUNT = 99
    };

    FoodStack();
    FoodStack(Food food, u32 a_amount);

    Food GetFood() const;
    bool IsEmpty() const;
    u32 GetAmount() const;
    void AddAmount(u32 amount);
    void SubtractAmount(u32 amount);

    /* +03 */ u8 amount;
};

struct PACKED Article
{
    Article(u32 id);

    int GetId() const;
    char const * GetName() const;
    u16 GetIconId() const;
    bool CanBeDiscarded() const;
    char const * GetDesc() const;

    /* +00 */ u8 id;
};

struct PACKED ArticleStack : public Article
{
    enum
    {
        MAX_AMOUNT = 99
    };

    ArticleStack();
    ArticleStack(Article article, u32 a_amount);

    Article GetArticle() const;
    bool IsEmpty() const;
    u32 GetAmount() const;
    void AddAmount(u32 amount);
    void SubtractAmount(u32 amount);

    /* +01 */ u8 amount;
};

struct PACKED Product
{
    Product();
    Product(u32 id);
    Product(Food food);
    Product(Article article);

    int GetId() const;
    u32 GetPrice() const;
    char const * GetName() const;
    u16 GetIconId() const;

    /* +00 */ u8 id;
};

struct PACKED ALIGN(2) ItemVariant
{
    enum Kind
    {
        KIND_TOOL,
        KIND_FOOD,
        KIND_ARTICLE,
    };

    Tool AsTool() const;
    Food AsFood() const;
    Article AsArticle() const;

    /* +00 */ u32 kind : 2;
    /* +00 */ u32 id : 14;
};

// Item text declarations.


extern char const gText_Item_Tool_IronSickle_Name[];
extern char const gText_Item_Tool_IronSickle_Description[];
extern char const gText_Item_Tool_CopperSickle_Name[];
extern char const gText_Item_Tool_CopperSickle_Description[];
extern char const gText_Item_Tool_SilverSickle_Name[];
extern char const gText_Item_Tool_SilverSickle_Description[];
extern char const gText_Item_Tool_GoldSickle_Name[];
extern char const gText_Item_Tool_GoldSickle_Description[];
extern char const gText_Item_Tool_MystrileSickle_Name[];
extern char const gText_Item_Tool_MystrileSickle_Description[];
extern char const gText_Item_Tool_CursedSickle_Name[];
extern char const gText_Item_Tool_CursedSickle_Description[];
extern char const gText_Item_Tool_BlessedSickle_Name[];
extern char const gText_Item_Tool_BlessedSickle_Description[];
extern char const gText_Item_Tool_MythicSickle_Name[];
extern char const gText_Item_Tool_MythicSickle_Description[];
extern char const gText_Item_Tool_IronHoe_Name[];
extern char const gText_Item_Tool_IronHoe_Description[];
extern char const gText_Item_Tool_CopperHoe_Name[];
extern char const gText_Item_Tool_CopperHoe_Description[];
extern char const gText_Item_Tool_SilverHoe_Name[];
extern char const gText_Item_Tool_SilverHoe_Description[];
extern char const gText_Item_Tool_GoldHoe_Name[];
extern char const gText_Item_Tool_GoldHoe_Description[];
extern char const gText_Item_Tool_MystrileHoe_Name[];
extern char const gText_Item_Tool_MystrileHoe_Description[];
extern char const gText_Item_Tool_CursedHoe_Name[];
extern char const gText_Item_Tool_CursedHoe_Description[];
extern char const gText_Item_Tool_BlessedHoe_Name[];
extern char const gText_Item_Tool_BlessedHoe_Description[];
extern char const gText_Item_Tool_MythicHoe_Name[];
extern char const gText_Item_Tool_MythicHoe_Description[];
extern char const gText_Item_Tool_IronAxe_Name[];
extern char const gText_Item_Tool_IronAxe_Description[];
extern char const gText_Item_Tool_CopperAxe_Name[];
extern char const gText_Item_Tool_CopperAxe_Description[];
extern char const gText_Item_Tool_SilverAxe_Name[];
extern char const gText_Item_Tool_SilverAxe_Description[];
extern char const gText_Item_Tool_GoldAxe_Name[];
extern char const gText_Item_Tool_GoldAxe_Description[];
extern char const gText_Item_Tool_MystrileAxe_Name[];
extern char const gText_Item_Tool_MystrileAxe_Description[];
extern char const gText_Item_Tool_CursedAxe_Name[];
extern char const gText_Item_Tool_CursedAxe_Description[];
extern char const gText_Item_Tool_BlessedAxe_Name[];
extern char const gText_Item_Tool_BlessedAxe_Description[];
extern char const gText_Item_Tool_MythicAxe_Name[];
extern char const gText_Item_Tool_MythicAxe_Description[];
extern char const gText_Item_Tool_IronHammer_Name[];
extern char const gText_Item_Tool_IronHammer_Description[];
extern char const gText_Item_Tool_CopperHammer_Name[];
extern char const gText_Item_Tool_CopperHammer_Description[];
extern char const gText_Item_Tool_SilverHammer_Name[];
extern char const gText_Item_Tool_SilverHammer_Description[];
extern char const gText_Item_Tool_GoldHammer_Name[];
extern char const gText_Item_Tool_GoldHammer_Description[];
extern char const gText_Item_Tool_MystrileHammer_Name[];
extern char const gText_Item_Tool_MystrileHammer_Description[];
extern char const gText_Item_Tool_CursedHammer_Name[];
extern char const gText_Item_Tool_CursedHammer_Description[];
extern char const gText_Item_Tool_BlessedHammer_Name[];
extern char const gText_Item_Tool_BlessedHammer_Description[];
extern char const gText_Item_Tool_MythicHammer_Name[];
extern char const gText_Item_Tool_MythicHammer_Description[];
extern char const gText_Item_Tool_WateringCan_Name[];
extern char const gText_Item_Tool_WateringCan_Description[];
extern char const gText_Item_Tool_CopperWateringCan_Name[];
extern char const gText_Item_Tool_CopperWateringCan_Description[];
extern char const gText_Item_Tool_SilverWateringCan_Name[];
extern char const gText_Item_Tool_SilverWateringCan_Description[];
extern char const gText_Item_Tool_GoldWateringCan_Name[];
extern char const gText_Item_Tool_GoldWateringCan_Description[];
extern char const gText_Item_Tool_MystrileWateringCan_Name[];
extern char const gText_Item_Tool_MystrileWateringCan_Description[];
extern char const gText_Item_Tool_CursedWateringCan_Name[];
extern char const gText_Item_Tool_CursedWateringCan_Description[];
extern char const gText_Item_Tool_BlessedWateringCan_Name[];
extern char const gText_Item_Tool_BlessedWateringCan_Description[];
extern char const gText_Item_Tool_MythicWateringCan_Name[];
extern char const gText_Item_Tool_MythicWateringCan_Description[];
extern char const gText_Item_Tool_FishingRod_Name[];
extern char const gText_Item_Tool_FishingRod_Description[];
extern char const gText_Item_Tool_CopperFishingRod_Name[];
extern char const gText_Item_Tool_CopperFishingRod_Description[];
extern char const gText_Item_Tool_SilverFishingRod_Name[];
extern char const gText_Item_Tool_SilverFishingRod_Description[];
extern char const gText_Item_Tool_GoldFishingRod_Name[];
extern char const gText_Item_Tool_GoldFishingRod_Description[];
extern char const gText_Item_Tool_MystrileFishingRod_Name[];
extern char const gText_Item_Tool_MystrileFishingRod_Description[];
extern char const gText_Item_Tool_CursedFishingRod_Name[];
extern char const gText_Item_Tool_CursedFishingRod_Description[];
extern char const gText_Item_Tool_BlessedFishingRod_Name[];
extern char const gText_Item_Tool_BlessedFishingRod_Description[];
extern char const gText_Item_Tool_MythicFishingRod_Name[];
extern char const gText_Item_Tool_MythicFishingRod_Description[];
extern char const gText_Item_Tool_CowMiraclePotion_Name[];
extern char const gText_Item_Tool_CowMiraclePotion_Description[];
extern char const gText_Item_Tool_SheepMiraclePotion_Name[];
extern char const gText_Item_Tool_SheepMiraclePotion_Description[];
extern char const gText_Item_Tool_TurnipSeeds_Name[];
extern char const gText_Item_Tool_TurnipSeeds_Description[];
extern char const gText_Item_Tool_PotatoSeeds_Name[];
extern char const gText_Item_Tool_PotatoSeeds_Description[];
extern char const gText_Item_Tool_CucumberSeeds_Name[];
extern char const gText_Item_Tool_CucumberSeeds_Description[];
extern char const gText_Item_Tool_StrawberrySeeds_Name[];
extern char const gText_Item_Tool_StrawberrySeeds_Description[];
extern char const gText_Item_Tool_CabbageSeeds_Name[];
extern char const gText_Item_Tool_CabbageSeeds_Description[];
extern char const gText_Item_Tool_TomatoSeeds_Name[];
extern char const gText_Item_Tool_TomatoSeeds_Description[];
extern char const gText_Item_Tool_CornSeeds_Name[];
extern char const gText_Item_Tool_CornSeeds_Description[];
extern char const gText_Item_Tool_OnionSeeds_Name[];
extern char const gText_Item_Tool_OnionSeeds_Description[];
extern char const gText_Item_Tool_PumpkinSeeds_Name[];
extern char const gText_Item_Tool_PumpkinSeeds_Description[];
extern char const gText_Item_Tool_PineappleSeeds_Name[];
extern char const gText_Item_Tool_PineappleSeeds_Description[];
extern char const gText_Item_Tool_EggplantSeeds_Name[];
extern char const gText_Item_Tool_EggplantSeeds_Description[];
extern char const gText_Item_Tool_CarrotSeeds_Name[];
extern char const gText_Item_Tool_CarrotSeeds_Description[];
extern char const gText_Item_Tool_SweetPotatoSeeds_Name[];
extern char const gText_Item_Tool_SweetPotatoSeeds_Description[];
extern char const gText_Item_Tool_SpinachSeeds_Name[];
extern char const gText_Item_Tool_SpinachSeeds_Description[];
extern char const gText_Item_Tool_GreenPepperSeeds_Name[];
extern char const gText_Item_Tool_GreenPepperSeeds_Description[];
extern char const gText_Item_Tool_GrassSeeds_Name[];
extern char const gText_Item_Tool_GrassSeeds_Description[];
extern char const gText_Item_Tool_MoonDropSeeds_Name[];
extern char const gText_Item_Tool_MoonDropSeeds_Description[];
extern char const gText_Item_Tool_PinkCatSeeds_Name[];
extern char const gText_Item_Tool_PinkCatSeeds_Description[];
extern char const gText_Item_Tool_MagicSeeds_Name[];
extern char const gText_Item_Tool_MagicSeeds_Description[];
extern char const gText_Item_Tool_ToyFlowerSeeds_Name[];
extern char const gText_Item_Tool_ToyFlowerSeeds_Description[];
extern char const gText_Item_Tool_Brush_Name[];
extern char const gText_Item_Tool_Brush_Description[];
extern char const gText_Item_Tool_Milker_Name[];
extern char const gText_Item_Tool_Milker_Description[];
extern char const gText_Item_Tool_Clipper_Name[];
extern char const gText_Item_Tool_Clipper_Description[];
extern char const gText_Item_Tool_Bell_Name[];
extern char const gText_Item_Tool_Bell_Description[];
extern char const gText_Item_Tool_AnimalMedicine_Name[];
extern char const gText_Item_Tool_AnimalMedicine_Description[];
extern char const gText_Item_Tool_BlueFeather_Name[];
extern char const gText_Item_Tool_BlueFeather_Description[];
extern char const gText_Item_Tool_Pedometer_Name[];
extern char const gText_Item_Tool_Pedometer_Description[];
extern char const gText_Item_Tool_TeleportStone_Name[];
extern char const gText_Item_Tool_TeleportStone_Description[];
extern char const gText_Item_Tool_GemOfTheGoddess_Name[];
extern char const gText_Item_Tool_GemOfTheGoddess_Description[];
extern char const gText_Item_Tool_GemOfTheKappa_Name[];
extern char const gText_Item_Tool_GemOfTheKappa_Description[];
extern char const gText_Item_Tool_GemOfTruth_Name[];
extern char const gText_Item_Tool_GemOfTruth_Description[];
extern char const gText_Item_Food_Turnip_Name[];
extern char const gText_Item_Food_Turnip_Description[];
extern char const gText_Item_Food_Potato_Name[];
extern char const gText_Item_Food_Potato_Description[];
extern char const gText_Item_Food_Cucumber_Name[];
extern char const gText_Item_Food_Cucumber_Description[];
extern char const gText_Item_Food_Strawberry_Name[];
extern char const gText_Item_Food_Strawberry_Description[];
extern char const gText_Item_Food_Cabbage_Name[];
extern char const gText_Item_Food_Cabbage_Description[];
extern char const gText_Item_Food_Tomato_Name[];
extern char const gText_Item_Food_Tomato_Description[];
extern char const gText_Item_Food_Corn_Name[];
extern char const gText_Item_Food_Corn_Description[];
extern char const gText_Item_Food_Onion_Name[];
extern char const gText_Item_Food_Onion_Description[];
extern char const gText_Item_Food_Pumpkin_Name[];
extern char const gText_Item_Food_Pumpkin_Description[];
extern char const gText_Item_Food_Pineapple_Name[];
extern char const gText_Item_Food_Pineapple_Description[];
extern char const gText_Item_Food_Eggplant_Name[];
extern char const gText_Item_Food_Eggplant_Description[];
extern char const gText_Item_Food_Carrot_Name[];
extern char const gText_Item_Food_Carrot_Description[];
extern char const gText_Item_Food_SweetPotato_Name[];
extern char const gText_Item_Food_SweetPotato_Description[];
extern char const gText_Item_Food_Spinach_Name[];
extern char const gText_Item_Food_Spinach_Description[];
extern char const gText_Item_Food_GreenPepper_Name[];
extern char const gText_Item_Food_GreenPepper_Description[];
extern char const gText_Item_Food_RegularQualityEgg_Name[];
extern char const gText_Item_Food_RegularQualityEgg_Description[];
extern char const gText_Item_Food_GoodQualityEgg_Name[];
extern char const gText_Item_Food_GoodQualityEgg_Description[];
extern char const gText_Item_Food_HighQualityEgg_Name[];
extern char const gText_Item_Food_HighQualityEgg_Description[];
extern char const gText_Item_Food_GoldenEgg_Name[];
extern char const gText_Item_Food_GoldenEgg_Description[];
extern char const gText_Item_Food_PEgg_Name[];
extern char const gText_Item_Food_PEgg_Description[];
extern char const gText_Item_Food_XEgg_Name[];
extern char const gText_Item_Food_XEgg_Description[];
extern char const gText_Item_Food_SpaboiledEgg_Name[];
extern char const gText_Item_Food_SpaboiledEgg_Description[];
extern char const gText_Item_Food_MayonnaiseS_Name[];
extern char const gText_Item_Food_MayonnaiseS_Description[];
extern char const gText_Item_Food_MayonnaiseM_Name[];
extern char const gText_Item_Food_MayonnaiseM_Description[];
extern char const gText_Item_Food_MayonnaiseL_Name[];
extern char const gText_Item_Food_MayonnaiseL_Description[];
extern char const gText_Item_Food_MayonnaiseG_Name[];
extern char const gText_Item_Food_MayonnaiseG_Description[];
extern char const gText_Item_Food_MayonnaiseP_Name[];
extern char const gText_Item_Food_MayonnaiseP_Description[];
extern char const gText_Item_Food_MayonnaiseX_Name[];
extern char const gText_Item_Food_MayonnaiseX_Description[];
extern char const gText_Item_Food_MilkS_Name[];
extern char const gText_Item_Food_MilkS_Description[];
extern char const gText_Item_Food_MilkM_Name[];
extern char const gText_Item_Food_MilkM_Description[];
extern char const gText_Item_Food_MilkL_Name[];
extern char const gText_Item_Food_MilkL_Description[];
extern char const gText_Item_Food_MilkG_Name[];
extern char const gText_Item_Food_MilkG_Description[];
extern char const gText_Item_Food_MilkP_Name[];
extern char const gText_Item_Food_MilkP_Description[];
extern char const gText_Item_Food_MilkX_Name[];
extern char const gText_Item_Food_MilkX_Description[];
extern char const gText_Item_Food_CheeseS_Name[];
extern char const gText_Item_Food_CheeseS_Description[];
extern char const gText_Item_Food_CheeseM_Name[];
extern char const gText_Item_Food_CheeseM_Description[];
extern char const gText_Item_Food_CheeseL_Name[];
extern char const gText_Item_Food_CheeseL_Description[];
extern char const gText_Item_Food_CheeseG_Name[];
extern char const gText_Item_Food_CheeseG_Description[];
extern char const gText_Item_Food_CheeseP_Name[];
extern char const gText_Item_Food_CheeseP_Description[];
extern char const gText_Item_Food_CheeseX_Name[];
extern char const gText_Item_Food_CheeseX_Description[];
extern char const gText_Item_Food_Apple_Name[];
extern char const gText_Item_Food_Apple_Description[];
extern char const gText_Item_Food_Honey_Name[];
extern char const gText_Item_Food_Honey_Description[];
extern char const gText_Item_Food_BambooShoot_Name[];
extern char const gText_Item_Food_BambooShoot_Description[];
extern char const gText_Item_Food_WildGrapes_Name[];
extern char const gText_Item_Food_WildGrapes_Description[];
extern char const gText_Item_Food_Mushroom_Name[];
extern char const gText_Item_Food_Mushroom_Description[];
extern char const gText_Item_Food_PoisonousMushroom_Name[];
extern char const gText_Item_Food_PoisonousMushroom_Description[];
extern char const gText_Item_Food_Truffle_Name[];
extern char const gText_Item_Food_Truffle_Description[];
extern char const gText_Item_Food_BlueGrass_Name[];
extern char const gText_Item_Food_BlueGrass_Description[];
extern char const gText_Item_Food_GreenGrass_Name[];
extern char const gText_Item_Food_GreenGrass_Description[];
extern char const gText_Item_Food_RedGrass_Name[];
extern char const gText_Item_Food_RedGrass_Description[];
extern char const gText_Item_Food_YellowGrass_Name[];
extern char const gText_Item_Food_YellowGrass_Description[];
extern char const gText_Item_Food_OrangeGrass_Name[];
extern char const gText_Item_Food_OrangeGrass_Description[];
extern char const gText_Item_Food_PurpleGrass_Name[];
extern char const gText_Item_Food_PurpleGrass_Description[];
extern char const gText_Item_Food_IndigoGrass_Name[];
extern char const gText_Item_Food_IndigoGrass_Description[];
extern char const gText_Item_Food_BlackGrass_Name[];
extern char const gText_Item_Food_BlackGrass_Description[];
extern char const gText_Item_Food_WhiteGrass_Name[];
extern char const gText_Item_Food_WhiteGrass_Description[];
extern char const gText_Item_Food_MysteryFlower_Name[];
extern char const gText_Item_Food_MysteryFlower_Description[];
extern char const gText_Item_Food_Bodigizer_Name[];
extern char const gText_Item_Food_Bodigizer_Description[];
extern char const gText_Item_Food_BodigizerXl_Name[];
extern char const gText_Item_Food_BodigizerXl_Description[];
extern char const gText_Item_Food_Turbojolt_Name[];
extern char const gText_Item_Food_Turbojolt_Description[];
extern char const gText_Item_Food_TurbojoltXl_Name[];
extern char const gText_Item_Food_TurbojoltXl_Description[];
extern char const gText_Item_Food_Wine_Name[];
extern char const gText_Item_Food_Wine_Description[];
extern char const gText_Item_Food_GrapeJuice_Name[];
extern char const gText_Item_Food_GrapeJuice_Description[];
extern char const gText_Item_Food_RiceBall_Name[];
extern char const gText_Item_Food_RiceBall_Description[];
extern char const gText_Item_Food_Bread_Name[];
extern char const gText_Item_Food_Bread_Description[];
extern char const gText_Item_Food_Oil_Name[];
extern char const gText_Item_Food_Oil_Description[];
extern char const gText_Item_Food_Flour_Name[];
extern char const gText_Item_Food_Flour_Description[];
extern char const gText_Item_Food_CurryPowder_Name[];
extern char const gText_Item_Food_CurryPowder_Description[];
extern char const gText_Item_Food_DumplingFlour_Name[];
extern char const gText_Item_Food_DumplingFlour_Description[];
extern char const gText_Item_Food_Chocolate_Name[];
extern char const gText_Item_Food_Chocolate_Description[];
extern char const gText_Item_Food_RelaxTeaLeaves_Name[];
extern char const gText_Item_Food_RelaxTeaLeaves_Description[];
extern char const gText_Item_Food_SugdwApple_Name[];
extern char const gText_Item_Food_SugdwApple_Description[];
extern char const gText_Item_Food_HmsgbApple_Name[];
extern char const gText_Item_Food_HmsgbApple_Description[];
extern char const gText_Item_Food_AepfeApple_Name[];
extern char const gText_Item_Food_AepfeApple_Description[];
extern char const gText_Item_Food_BuckwheatFlour_Name[];
extern char const gText_Item_Food_BuckwheatFlour_Description[];
extern char const gText_Item_Food_WildGrapeJuice_Name[];
extern char const gText_Item_Food_WildGrapeJuice_Description[];
extern char const gText_Item_Food_Salad_Name[];
extern char const gText_Item_Food_Salad_Description[];
extern char const gText_Item_Food_CurryRice_Name[];
extern char const gText_Item_Food_CurryRice_Description[];
extern char const gText_Item_Food_Stew_Name[];
extern char const gText_Item_Food_Stew_Description[];
extern char const gText_Item_Food_MisoSoup_Name[];
extern char const gText_Item_Food_MisoSoup_Description[];
extern char const gText_Item_Food_StirFry_Name[];
extern char const gText_Item_Food_StirFry_Description[];
extern char const gText_Item_Food_FriedRice_Name[];
extern char const gText_Item_Food_FriedRice_Description[];
extern char const gText_Item_Food_SavoryPancake_Name[];
extern char const gText_Item_Food_SavoryPancake_Description[];
extern char const gText_Item_Food_Sandwich_Name[];
extern char const gText_Item_Food_Sandwich_Description[];
extern char const gText_Item_Food_FruitJuice_Name[];
extern char const gText_Item_Food_FruitJuice_Description[];
extern char const gText_Item_Food_VegetableJuice_Name[];
extern char const gText_Item_Food_VegetableJuice_Description[];
extern char const gText_Item_Food_MixedJuice_Name[];
extern char const gText_Item_Food_MixedJuice_Description[];
extern char const gText_Item_Food_FruitLatte_Name[];
extern char const gText_Item_Food_FruitLatte_Description[];
extern char const gText_Item_Food_VegetableLatte_Name[];
extern char const gText_Item_Food_VegetableLatte_Description[];
extern char const gText_Item_Food_MixedLatte_Name[];
extern char const gText_Item_Food_MixedLatte_Description[];
extern char const gText_Item_Food_StrawberryMilk_Name[];
extern char const gText_Item_Food_StrawberryMilk_Description[];
extern char const gText_Item_Food_StrawberryJam_Name[];
extern char const gText_Item_Food_StrawberryJam_Description[];
extern char const gText_Item_Food_TomatoJuice_Name[];
extern char const gText_Item_Food_TomatoJuice_Description[];
extern char const gText_Item_Food_PickledTurnip_Name[];
extern char const gText_Item_Food_PickledTurnip_Description[];
extern char const gText_Item_Food_FrenchFries_Name[];
extern char const gText_Item_Food_FrenchFries_Description[];
extern char const gText_Item_Food_Pickles_Name[];
extern char const gText_Item_Food_Pickles_Description[];
extern char const gText_Item_Food_Ketchup_Name[];
extern char const gText_Item_Food_Ketchup_Description[];
extern char const gText_Item_Food_Popcorn_Name[];
extern char const gText_Item_Food_Popcorn_Description[];
extern char const gText_Item_Food_CornFlakes_Name[];
extern char const gText_Item_Food_CornFlakes_Description[];
extern char const gText_Item_Food_BakedCorn_Name[];
extern char const gText_Item_Food_BakedCorn_Description[];
extern char const gText_Item_Food_PineappleJuice_Name[];
extern char const gText_Item_Food_PineappleJuice_Description[];
extern char const gText_Item_Food_PumpkinPudding_Name[];
extern char const gText_Item_Food_PumpkinPudding_Description[];
extern char const gText_Item_Food_PumpkinStew_Name[];
extern char const gText_Item_Food_PumpkinStew_Description[];
extern char const gText_Item_Food_HappyEggplant_Name[];
extern char const gText_Item_Food_HappyEggplant_Description[];
extern char const gText_Item_Food_SweetPotatoes_Name[];
extern char const gText_Item_Food_SweetPotatoes_Description[];
extern char const gText_Item_Food_BakedSweetPotato_Name[];
extern char const gText_Item_Food_BakedSweetPotato_Description[];
extern char const gText_Item_Food_Greens_Name[];
extern char const gText_Item_Food_Greens_Description[];
extern char const gText_Item_Food_JapaneseOmelet_Name[];
extern char const gText_Item_Food_JapaneseOmelet_Description[];
extern char const gText_Item_Food_Omelet_Name[];
extern char const gText_Item_Food_Omelet_Description[];
extern char const gText_Item_Food_OmeletRice_Name[];
extern char const gText_Item_Food_OmeletRice_Description[];
extern char const gText_Item_Food_BoiledEgg_Name[];
extern char const gText_Item_Food_BoiledEgg_Description[];
extern char const gText_Item_Food_HotMilk_Name[];
extern char const gText_Item_Food_HotMilk_Description[];
extern char const gText_Item_Food_Butter_Name[];
extern char const gText_Item_Food_Butter_Description[];
extern char const gText_Item_Food_CheeseCake_Name[];
extern char const gText_Item_Food_CheeseCake_Description[];
extern char const gText_Item_Food_CheeseFondue_Name[];
extern char const gText_Item_Food_CheeseFondue_Description[];
extern char const gText_Item_Food_ApplePie_Name[];
extern char const gText_Item_Food_ApplePie_Description[];
extern char const gText_Item_Food_AppleJam_Name[];
extern char const gText_Item_Food_AppleJam_Description[];
extern char const gText_Item_Food_BakedApple_Name[];
extern char const gText_Item_Food_BakedApple_Description[];
extern char const gText_Item_Food_MushroomRice_Name[];
extern char const gText_Item_Food_MushroomRice_Description[];
extern char const gText_Item_Food_BambooRice_Name[];
extern char const gText_Item_Food_BambooRice_Description[];
extern char const gText_Item_Food_TruffleRice_Name[];
extern char const gText_Item_Food_TruffleRice_Description[];
extern char const gText_Item_Food_Sushi_Name[];
extern char const gText_Item_Food_Sushi_Description[];
extern char const gText_Item_Food_JamBun_Name[];
extern char const gText_Item_Food_JamBun_Description[];
extern char const gText_Item_Food_DinnerRoll_Name[];
extern char const gText_Item_Food_DinnerRoll_Description[];
extern char const gText_Item_Food_RaisinBread_Name[];
extern char const gText_Item_Food_RaisinBread_Description[];
extern char const gText_Item_Food_GrapeJam_Name[];
extern char const gText_Item_Food_GrapeJam_Description[];
extern char const gText_Item_Food_CurryBread_Name[];
extern char const gText_Item_Food_CurryBread_Description[];
extern char const gText_Item_Food_Sashimi_Name[];
extern char const gText_Item_Food_Sashimi_Description[];
extern char const gText_Item_Food_GrilledFish_Name[];
extern char const gText_Item_Food_GrilledFish_Description[];
extern char const gText_Item_Food_ChirashiSushi_Name[];
extern char const gText_Item_Food_ChirashiSushi_Description[];
extern char const gText_Item_Food_Pizza_Name[];
extern char const gText_Item_Food_Pizza_Description[];
extern char const gText_Item_Food_Noodles_Name[];
extern char const gText_Item_Food_Noodles_Description[];
extern char const gText_Item_Food_CurryNoodles_Name[];
extern char const gText_Item_Food_CurryNoodles_Description[];
extern char const gText_Item_Food_TempuraNoodles_Name[];
extern char const gText_Item_Food_TempuraNoodles_Description[];
extern char const gText_Item_Food_FriedNoodles_Name[];
extern char const gText_Item_Food_FriedNoodles_Description[];
extern char const gText_Item_Food_FriedBuckwheatNoodles_Name[];
extern char const gText_Item_Food_FriedBuckwheatNoodles_Description[];
extern char const gText_Item_Food_BuckwheatNoodles_Name[];
extern char const gText_Item_Food_BuckwheatNoodles_Description[];
extern char const gText_Item_Food_NoodlesWTempura_Name[];
extern char const gText_Item_Food_NoodlesWTempura_Description[];
extern char const gText_Item_Food_BuckwheatChips_Name[];
extern char const gText_Item_Food_BuckwheatChips_Description[];
extern char const gText_Item_Food_Cookies_Name[];
extern char const gText_Item_Food_Cookies_Description[];
extern char const gText_Item_Food_ChocolateCookies_Name[];
extern char const gText_Item_Food_ChocolateCookies_Description[];
extern char const gText_Item_Food_Tempura_Name[];
extern char const gText_Item_Food_Tempura_Description[];
extern char const gText_Item_Food_IceCream_Name[];
extern char const gText_Item_Food_IceCream_Description[];
extern char const gText_Item_Food_Cake_Name[];
extern char const gText_Item_Food_Cake_Description[];
extern char const gText_Item_Food_ChocolateCake_Name[];
extern char const gText_Item_Food_ChocolateCake_Description[];
extern char const gText_Item_Food_RelaxationTea_Name[];
extern char const gText_Item_Food_RelaxationTea_Description[];
extern char const gText_Item_Food_Toast_Name[];
extern char const gText_Item_Food_Toast_Description[];
extern char const gText_Item_Food_FrenchToast_Name[];
extern char const gText_Item_Food_FrenchToast_Description[];
extern char const gText_Item_Food_Pudding_Name[];
extern char const gText_Item_Food_Pudding_Description[];
extern char const gText_Item_Food_MountainStew_Name[];
extern char const gText_Item_Food_MountainStew_Description[];
extern char const gText_Item_Food_MoonDumplings_Name[];
extern char const gText_Item_Food_MoonDumplings_Description[];
extern char const gText_Item_Food_RiceCake_Name[];
extern char const gText_Item_Food_RiceCake_Description[];
extern char const gText_Item_Food_RoastedRiceCake_Name[];
extern char const gText_Item_Food_RoastedRiceCake_Description[];
extern char const gText_Item_Food_ElliLeaves_Name[];
extern char const gText_Item_Food_ElliLeaves_Description[];
extern char const gText_Item_Food_FailedDish_Name[];
extern char const gText_Item_Food_FailedDish_Description[];
extern char const gText_Item_Food_FailedDrink_Name[];
extern char const gText_Item_Food_FailedPotDish_Name[];
extern char const gText_Item_Food_FailedDessert_Name[];
extern char const gText_Item_Food_FailedBread_Name[];
extern char const gText_Item_Food_FailedNoodles_Name[];
extern char const gText_Item_Food_SmallFish_Name[];
extern char const gText_Item_Food_SmallFish_Description[];
extern char const gText_Item_Food_MediumFish_Name[];
extern char const gText_Item_Food_MediumFish_Description[];
extern char const gText_Item_Food_LargeFish_Name[];
extern char const gText_Item_Food_LargeFish_Description[];
extern char const gText_Item_Food_ToastedRiceBall_Name[];
extern char const gText_Item_Food_ToastedRiceBall_Description[];
extern char const gText_Item_Food_TempuraRice_Name[];
extern char const gText_Item_Food_TempuraRice_Description[];
extern char const gText_Item_Food_EggBowl_Name[];
extern char const gText_Item_Food_EggBowl_Description[];
extern char const gText_Item_Food_RiceGruel_Name[];
extern char const gText_Item_Food_RiceGruel_Description[];
extern char const gText_Item_Food_Pancakes_Name[];
extern char const gText_Item_Food_Pancakes_Description[];
extern char const gText_Item_Food_FishSticks_Name[];
extern char const gText_Item_Food_FishSticks_Description[];
extern char const gText_Item_Food_CandiedPotato_Name[];
extern char const gText_Item_Food_CandiedPotato_Description[];
extern char const gText_Item_Food_Croquette_Name[];
extern char const gText_Item_Food_Croquette_Description[];
extern char const gText_Item_Article_MoonDropGrass_Name[];
extern char const gText_Item_Article_MoonDropGrass_Description[];
extern char const gText_Item_Article_PinkCatGrass_Name[];
extern char const gText_Item_Article_PinkCatGrass_Description[];
extern char const gText_Item_Article_BlueMagicGrass_Name[];
extern char const gText_Item_Article_BlueMagicGrass_Description[];
extern char const gText_Item_Article_RedMagicGrass_Name[];
extern char const gText_Item_Article_RedMagicGrass_Description[];
extern char const gText_Item_Article_ToyFlower_Name[];
extern char const gText_Item_Article_ToyFlower_Description[];
extern char const gText_Item_Article_WoolS_Name[];
extern char const gText_Item_Article_WoolS_Description[];
extern char const gText_Item_Article_WoolM_Name[];
extern char const gText_Item_Article_WoolM_Description[];
extern char const gText_Item_Article_WoolL_Name[];
extern char const gText_Item_Article_WoolL_Description[];
extern char const gText_Item_Article_WoolG_Name[];
extern char const gText_Item_Article_WoolG_Description[];
extern char const gText_Item_Article_WoolP_Name[];
extern char const gText_Item_Article_WoolP_Description[];
extern char const gText_Item_Article_WoolX_Name[];
extern char const gText_Item_Article_WoolX_Description[];
extern char const gText_Item_Article_YarnS_Name[];
extern char const gText_Item_Article_YarnS_Description[];
extern char const gText_Item_Article_YarnM_Name[];
extern char const gText_Item_Article_YarnM_Description[];
extern char const gText_Item_Article_YarnL_Name[];
extern char const gText_Item_Article_YarnL_Description[];
extern char const gText_Item_Article_YarnG_Name[];
extern char const gText_Item_Article_YarnG_Description[];
extern char const gText_Item_Article_YarnP_Name[];
extern char const gText_Item_Article_YarnP_Description[];
extern char const gText_Item_Article_YarnX_Name[];
extern char const gText_Item_Article_YarnX_Description[];
extern char const gText_Item_Article_JunkOre_Name[];
extern char const gText_Item_Article_JunkOre_Description[];
extern char const gText_Item_Article_Copper_Name[];
extern char const gText_Item_Article_Copper_Description[];
extern char const gText_Item_Article_Silver_Name[];
extern char const gText_Item_Article_Silver_Description[];
extern char const gText_Item_Article_Gold_Name[];
extern char const gText_Item_Article_Gold_Description[];
extern char const gText_Item_Article_Mystrile_Name[];
extern char const gText_Item_Article_Mystrile_Description[];
extern char const gText_Item_Article_Orichalc_Name[];
extern char const gText_Item_Article_Orichalc_Description[];
extern char const gText_Item_Article_Adamantite_Name[];
extern char const gText_Item_Article_Adamantite_Description[];
extern char const gText_Item_Article_MoonStone_Name[];
extern char const gText_Item_Article_MoonStone_Description[];
extern char const gText_Item_Article_SandRose_Name[];
extern char const gText_Item_Article_SandRose_Description[];
extern char const gText_Item_Article_PinkDiamond_Name[];
extern char const gText_Item_Article_PinkDiamond_Description[];
extern char const gText_Item_Article_Alexandrite_Name[];
extern char const gText_Item_Article_Alexandrite_Description[];
extern char const gText_Item_Article_MythicStone_Name[];
extern char const gText_Item_Article_MythicStone_Description[];
extern char const gText_Item_Article_Diamond_Name[];
extern char const gText_Item_Article_Diamond_Description[];
extern char const gText_Item_Article_Emerald_Name[];
extern char const gText_Item_Article_Emerald_Description[];
extern char const gText_Item_Article_Ruby_Name[];
extern char const gText_Item_Article_Ruby_Description[];
extern char const gText_Item_Article_Topaz_Name[];
extern char const gText_Item_Article_Topaz_Description[];
extern char const gText_Item_Article_Peridot_Name[];
extern char const gText_Item_Article_Peridot_Description[];
extern char const gText_Item_Article_Fluorite_Name[];
extern char const gText_Item_Article_Fluorite_Description[];
extern char const gText_Item_Article_Agate_Name[];
extern char const gText_Item_Article_Agate_Description[];
extern char const gText_Item_Article_Amethyst_Name[];
extern char const gText_Item_Article_Amethyst_Description[];
extern char const gText_Item_Article_HarvestGoddessJewel_Name[];
extern char const gText_Item_Article_HarvestGoddessJewel_Description[];
extern char const gText_Item_Article_KappaJewel_Name[];
extern char const gText_Item_Article_KappaJewel_Description[];
extern char const gText_Item_Article_JewelOfTruth_Name[];
extern char const gText_Item_Article_JewelOfTruth_Description[];
extern char const gText_Item_Article_TheSpringSun_Name[];
extern char const gText_Item_Article_TheSpringSun_Description[];
extern char const gText_Item_Article_TheSummerSun_Name[];
extern char const gText_Item_Article_TheAutumnSun_Name[];
extern char const gText_Item_Article_TheWinterSun_Name[];
extern char const gText_Item_Article_Bracelet_Name[];
extern char const gText_Item_Article_Bracelet_Description[];
extern char const gText_Item_Article_Necklace_Name[];
extern char const gText_Item_Article_Necklace_Description[];
extern char const gText_Item_Article_Earrings_Name[];
extern char const gText_Item_Article_Earrings_Description[];
extern char const gText_Item_Article_Broach_Name[];
extern char const gText_Item_Article_Broach_Description[];
extern char const gText_Item_Article_Weeds_Name[];
extern char const gText_Item_Article_Weeds_Description[];
extern char const gText_Item_Article_Stones_Name[];
extern char const gText_Item_Article_Stones_Description[];
extern char const gText_Item_Article_Branches_Name[];
extern char const gText_Item_Article_Branches_Description[];
extern char const gText_Item_Article_Lithograph_Name[];
extern char const gText_Item_Article_Lithograph_Description[];
extern char const gText_Item_Article_MessageInABottle_Name[];
extern char const gText_Item_Article_MessageInABottle_Description[];
extern char const gText_Item_Article_Ball_Name[];
extern char const gText_Item_Article_Ball_Description[];
extern char const gText_Item_Article_PirateTreasure_Name[];
extern char const gText_Item_Article_PirateTreasure_Description[];
extern char const gText_Item_Article_FossilOfFish_Name[];
extern char const gText_Item_Article_FossilOfFish_Description[];
extern char const gText_Item_Article_EmptyCan_Name[];
extern char const gText_Item_Article_EmptyCan_Description[];
extern char const gText_Item_Article_Boots_Name[];
extern char const gText_Item_Article_Boots_Description[];
extern char const gText_Item_Article_FishBones_Name[];
extern char const gText_Item_Article_FishBones_Description[];
extern char const gText_Item_Article_VansFavorite_Name[];
extern char const gText_Item_Article_VansFavorite_Description[];
extern char const gText_Item_Article_TvChanger_Name[];
extern char const gText_Item_Article_TvChanger_Description[];
extern char const gText_Item_Article_ShoppingMaster_Name[];
extern char const gText_Item_Article_ShoppingMaster_Description[];
extern char const gText_Item_Article_RiddleBook_Name[];
extern char const gText_Item_Article_RiddleBook_Description[];
extern char const gText_Item_Article_GiftFromHarvestGoddess_Name[];
extern char const gText_Item_Article_GiftFromHarvestGoddess_Description[];
extern char const gText_Item_Article_Album1_Name[];
extern char const gText_Item_Article_Album1_Description[];
extern char const gText_Item_Article_Album2_Name[];
extern char const gText_Item_Article_Album2_Description[];
extern char const gText_Item_Article_Album3_Name[];
extern char const gText_Item_Article_Album3_Description[];
extern char const gText_Item_Article_Album4_Name[];
extern char const gText_Item_Article_Album4_Description[];
extern char const gText_Item_Article_Album5_Name[];
extern char const gText_Item_Article_Album5_Description[];
extern char const gText_Item_Article_Album6_Name[];
extern char const gText_Item_Article_Album6_Description[];
extern char const gText_Item_Article_Album7_Name[];
extern char const gText_Item_Article_Album7_Description[];
extern char const gText_Item_Article_Album8_Name[];
extern char const gText_Item_Article_Album8_Description[];
extern char const gText_Item_Article_Album9_Name[];
extern char const gText_Item_Article_Album9_Description[];
extern char const gText_Item_Article_Album10_Name[];
extern char const gText_Item_Article_Album10_Description[];
extern char const gText_Item_Article_RpsPrize_Name[];
extern char const gText_Item_Article_RpsPrize90Wins_Description[];
extern char const gText_Item_Article_RpsPrize80Wins_Description[];
extern char const gText_Item_Article_RpsPrize70Wins_Description[];
extern char const gText_Item_Article_RpsPrize60Wins_Description[];
extern char const gText_Item_Article_AllAboutBgm_Name[];
extern char const gText_Item_Article_AllAboutBgm_Description[];
extern char const gText_Item_Article_NewRecord1_Name[];
extern char const gText_Item_Article_NewRecord1_Description[];
extern char const gText_Item_Article_NewRecord2_Description[];
extern char const gText_Item_Article_NewRecord3_Description[];
extern char const gText_Item_Article_NewRecord4_Description[];
extern char const gText_Item_Article_NewRecord5_Description[];
extern char const gText_Item_Article_NextNumber_Name[];
extern char const gText_Item_Article_NextNumber_Description[];
extern char const gText_Item_Article_AllAboutLetters_Name[];
extern char const gText_Item_Article_AllAboutLetters_Description[];
extern char const gText_Item_Article_Perfume_Name[];
extern char const gText_Item_Article_Perfume_Description[];
extern char const gText_Item_Article_Photo_Name[];
extern char const gText_Item_Article_Photo_Description[];
extern char const gText_Item_Article_AllAboutBooks_Name[];
extern char const gText_Item_Article_AllAboutBooks_Description[];
extern char const gText_Item_Article_Invitation_Name[];
extern char const gText_Item_Article_Invitation_Description[];
extern char const gText_Item_Article_Dress_Name[];
extern char const gText_Item_Article_Dress_Description[];
extern char const gText_Item_Article_FacialPack_Name[];
extern char const gText_Item_Article_FacialPack_Description[];
extern char const gText_Item_Article_SkinLotion_Name[];
extern char const gText_Item_Article_SkinLotion_Description[];
extern char const gText_Item_Article_Sunblock_Name[];
extern char const gText_Item_Article_Sunblock_Description[];
extern char const gText_Item_Article_Lumber_Name[];
extern char const gText_Item_Article_Lumber_Description[];
extern char const gText_Item_Article_GoldenLumber_Name[];
extern char const gText_Item_Article_GoldenLumber_Description[];
extern char const gText_Item_Article_AnimalFodder_Name[];
extern char const gText_Item_Article_AnimalFodder_Description[];
extern char const gText_Item_Article_ChickenFeed_Name[];
extern char const gText_Item_Article_ChickenFeed_Description[];
extern char const gText_Item_Article_RpsMasterQualification_Name[];
extern char const gText_Item_Article_RpsMasterQualification_Description[];
extern char const gText_Item_Article_Frisbee_Name[];
extern char const gText_Item_Article_Frisbee_Description[];
extern char const gText_Item_Article_RicksWatch_Name[];
extern char const gText_Item_Article_RicksWatch_Description[];
extern char const gText_Item_Article_KaisLuckyCharm_Name[];
extern char const gText_Item_Article_KaisLuckyCharm_Description[];
extern char const gText_Item_Article_CliffsNecklace_Name[];
extern char const gText_Item_Article_CliffsNecklace_Description[];
extern char const gText_Item_Article_GraysBrooch_Name[];
extern char const gText_Item_Article_GraysBrooch_Description[];
extern char const gText_Item_Article_DoctorsGoodies_Name[];
extern char const gText_Item_Article_DoctorsGoodies_Description[];
extern char const gText_Item_Article_MysteryTicket_Name[];
extern char const gText_Item_Article_MysteryTicket_Description[];

#endif // ITEM_HH
