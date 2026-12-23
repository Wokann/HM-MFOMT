#include "constants/articles.h"
#include "constants/food.h"
#include "constants/object_icons.h"
#include "constants/products.h"
#include "constants/tools.h"
#include "config.h"
#include "item.hh"

static inline bool IsValidFoodId(u8 id)
{
    return id < ITEM_FOOD_NONE;
}

static inline bool IsValidArticleId(u8 id)
{
    return id < ITEM_ARTICLE_NONE;
}

static inline bool IsValidProductId(u8 id)
{
    return id < NUM_PRODUCTS;
}

static inline bool IsValidToolId(u8 id)
{
    return id < ITEM_TOOL_NONE;
}

Tool::Tool(u32 a_id)
{
    id = a_id;
}

int Tool::GetId() const
{
    return id;
}

#include <algorithm>

// The leading invalid-item labels and tool text are physically contiguous.
// Select their regional source here so all item text stays under its region.
#include FOMT_TEXT_INCLUDE(item_1.cc)

char const * Tool::GetName() const
{
    if (IsValidToolId(id))
        return gToolInfo[id].name;

    return gBrokenToolName;
}

u16 Tool::GetIconId() const
{
    if (IsValidToolId(id))
        return gToolInfo[id].icon_id;

    return ICON_FOOD_TURNIP;
}

char const * Tool::GetDesc() const
{
    if (IsValidToolId(id)) {
        char const * description = gToolInfo[id].desc;
        return description != nullptr ? description : gNoExplanation;
    }

    return gNoExplanation;
}

ToolStack::ToolStack()
    : Tool(ITEM_TOOL_NONE)
{
    amount = 0;
}

ToolStack::ToolStack(Tool kind, u32 a_amount)
    : Tool(kind)
{
    if (a_amount != 0)
    {
        // ugh
        amount = *(u8 *)&std::min(u32(MAX_AMOUNT), a_amount);
    }
    else
    {
        amount = 1;
    }
}

Tool ToolStack::GetTool() const
{
    if (amount != 0)
        return *this;

    return Tool(ITEM_TOOL_NONE);
}

bool ToolStack::IsEmpty() const
{
    return amount == 0;
}

u32 ToolStack::GetAmount() const
{
    if (amount != 0)
        return amount;

    return 0;
}

void ToolStack::AddAmount(u32 a_amount)
{
    if (amount != 0)
    {
        amount = std::min(u32(MAX_AMOUNT), amount + a_amount);
    }
}

void ToolStack::SubtractAmount(u32 a_amount)
{
    if (amount != 0)
    {
        if (amount <= a_amount)
            amount = 0;
        else
            amount -= a_amount;
    }
}

Food::Food(u32 a_id)
{
    id = a_id;
    stamina_bonus = 0;
    fatigue_bonus = 0;
}

int Food::GetId() const
{
    return id;
}

char const * Food::GetName() const
{
    if (IsValidFoodId(id))
        return gFoodInfo[id].name;

    return gBrokenFoodName;
}

u16 Food::GetIconId() const
{
    if (IsValidFoodId(id))
        return gFoodInfo[id].icon_id;

    return ICON_ARTICLE_STONES;
}

int Food::GetStaminaGain() const
{
    if (IsValidFoodId(id))
        return gFoodInfo[id].stamina + stamina_bonus;

    return -100;
}

int Food::GetFatigueGain() const
{
    if (IsValidFoodId(id))
        return gFoodInfo[id].fatigue + fatigue_bonus;

    return +100;
}

int Food::GetStaminaBonus() const
{
    if (IsValidFoodId(id))
        return stamina_bonus;

    return -100;
}

int Food::GetFatigueBonus() const
{
    if (IsValidFoodId(id))
        return fatigue_bonus;

    return +100;
}

u32 Food::IsDrink() const
{
    if (IsValidFoodId(id))
        return gFoodInfo[id].is_drink;

    return false;
}

char const * Food::GetDesc() const
{
    if (IsValidFoodId(id)) {
        char const * description = gFoodInfo[id].desc;
        return description != nullptr ? description : gNoExplanation;
    }

    return gNoExplanation;
}

void Food::AddBonuses(i8 stamina_amount, i8 fatigue_amount)
{
    int total;

    if (IsValidFoodId(id))
    {
        total = stamina_bonus + stamina_amount;

        if (total < -128)
            total = -128;
        else if (total > 127)
            total = 127;

        stamina_bonus = total;

        total = fatigue_bonus + fatigue_amount;

        if (total < -128)
            total = -128;
        else if (total > 127)
            total = 127;

        fatigue_bonus = total;
    }
}

FoodStack::FoodStack()
    : Food(ITEM_FOOD_NONE)
{
    amount = 0;
}

FoodStack::FoodStack(Food food, u32 a_amount)
    : Food(food)
{
    if (a_amount != 0)
    {
        // ugh
        amount = *(u8 *)&std::min(u32(MAX_AMOUNT), a_amount);
    }
    else
    {
        amount = 1;
    }
}

Food FoodStack::GetFood() const
{
    if (amount > 0)
        return *this;

    return Food(ITEM_FOOD_NONE);
}

bool FoodStack::IsEmpty() const
{
    return amount == 0;
}

u32 FoodStack::GetAmount() const
{
    if (amount > 0)
        return amount;

    return 0;
}

void FoodStack::AddAmount(u32 a_amount)
{
    if (amount != 0)
    {
        amount = std::min(u32(MAX_AMOUNT), amount + a_amount);
    }
}

void FoodStack::SubtractAmount(u32 a_amount)
{
    if (amount != 0)
    {
        if (amount <= a_amount)
            amount = 0;
        else
            amount -= a_amount;
    }
}

Article::Article(u32 a_id)
{
    id = a_id;
}

int Article::GetId() const
{
    return id;
}

char const * Article::GetName() const
{
    if (IsValidArticleId(id))
        return gArticleInfo[id].name;

    return gBrokenArticleName;
}

u16 Article::GetIconId() const
{
    if (IsValidArticleId(id))
        return gArticleInfo[id].icon_id;

    return ICON_FOOD_TURNIP;
}

bool Article::CanBeDiscarded() const
{
    switch (id)
    {
        default:
            return true;

        case ITEM_ARTICLE_HARVEST_GODDESS_JEWEL:
        case ITEM_ARTICLE_KAPPA_JEWEL:
        case ITEM_ARTICLE_JEWEL_OF_TRUTH:
        case ITEM_ARTICLE_FRISBEE:
        case ITEM_ARTICLE_RICKS_WATCH:
        case ITEM_ARTICLE_KAIS_LUCKY_CHARM:
        case ITEM_ARTICLE_CLIFFS_NECKLACE:
        case ITEM_ARTICLE_GRAYS_BROOCH:
        case ITEM_ARTICLE_DOCTORS_GOODIES:
            return false;
    }
}

char const * Article::GetDesc() const
{
    if (IsValidArticleId(id)) {
        char const * description = gArticleInfo[id].desc;
        return description != nullptr ? description : gNoExplanation;
    }

    return gNoExplanation;
}

ArticleStack::ArticleStack()
    : Article(ITEM_ARTICLE_NONE)
{
    amount = 0;
}

ArticleStack::ArticleStack(Article article, u32 a_amount)
    : Article(article)
{
    if (a_amount != 0)
    {
        // ugh
        amount = *(u8 *)&std::min(u32(MAX_AMOUNT), a_amount);
    }
    else
    {
        amount = 1;
    }
}

Article ArticleStack::GetArticle() const
{
    if (amount != 0)
        return *this;

    return Article(ITEM_ARTICLE_NONE);
}

bool ArticleStack::IsEmpty() const
{
    return amount == 0;
}

u32 ArticleStack::GetAmount() const
{
    if (amount != 0)
        return amount;

    return 0;
}

void ArticleStack::AddAmount(u32 a_amount)
{
    if (amount != 0)
    {
        amount = std::min(u32(MAX_AMOUNT), amount + a_amount);
    }
}

void ArticleStack::SubtractAmount(u32 a_amount)
{
    if (amount != 0)
    {
        if (amount <= a_amount)
            amount = 0;
        else
            amount -= a_amount;
    }
}

Product::Product()
{
    id = PRODUCT_NONE;
}

Product::Product(u32 a_id)
{
    id = a_id;
}

Product::Product(Food food)
{
    id = PRODUCT_NONE;

    u32 food_id = food.GetId();

    for (int i = 0; i < PRODUCT_NONE; i++)
    {
        ProductInfo const * info = gProductInfo + i;

        if (info->kind == ProductInfo::KIND_FOOD && info->item == food_id)
        {
            id = i;
            break;
        }
    }
}

Product::Product(Article article)
{
    id = PRODUCT_NONE;

    u32 article_id = article.GetId();

    for (int i = 0; i < PRODUCT_NONE; ++i)
    {
        ProductInfo const * info = gProductInfo + i;

        if (info->kind == ProductInfo::KIND_ARTICLE && info->item == article_id)
        {
            id = i;
            break;
        }
    }
}

int Product::GetId() const
{
    return id;
}

u32 Product::GetPrice() const
{
    if (IsValidProductId(id))
        return gProductInfo[id].price;

    return 0;
}

char const * Product::GetName() const
{
    if (IsValidProductId(id))
    {
        ProductInfo const * info = gProductInfo + id;

        if (info->kind == ProductInfo::KIND_FOOD)
        {
            return Food(info->item).GetName();
        }
        else
        {
            return Article(info->item).GetName();
        }
    }

    return gBrokenShipmentName;
}

u16 Product::GetIconId() const
{
    if (IsValidProductId(id))
    {
        ProductInfo const * info = gProductInfo + id;

        if (info->kind == ProductInfo::KIND_FOOD)
        {
            return Food(info->item).GetIconId();
        }
        else
        {
            return Article(info->item).GetIconId();
        }
    }

    return 0;
}

Tool ItemVariant::AsTool() const
{
    return (kind == KIND_TOOL) ? Tool(id) : Tool(ITEM_TOOL_NONE);
}

Food ItemVariant::AsFood() const
{
    return (kind == KIND_FOOD) ? Food(id) : Food(ITEM_FOOD_NONE);
}

Article ItemVariant::AsArticle() const
{
    return (kind == KIND_ARTICLE) ? Article(id) : Article(ITEM_ARTICLE_NONE);
}

// Item Info tables

// The first selected text run above is immediately before this catalog.

ToolInfo const gToolInfo[] = {
    /* 0x00 */ { gText_Item_Tool_IronSickle_Name          , ICON_TOOL_SICKLE_IRON          , gText_Item_Tool_IronSickle_Description },
    /* 0x01 */ { gText_Item_Tool_CopperSickle_Name        , ICON_TOOL_SICKLE_COPPER        , gText_Item_Tool_CopperSickle_Description },
    /* 0x02 */ { gText_Item_Tool_SilverSickle_Name        , ICON_TOOL_SICKLE_SILVER        , gText_Item_Tool_SilverSickle_Description },
    /* 0x03 */ { gText_Item_Tool_GoldSickle_Name          , ICON_TOOL_SICKLE_GOLD          , gText_Item_Tool_GoldSickle_Description },
    /* 0x04 */ { gText_Item_Tool_MystrileSickle_Name      , ICON_TOOL_SICKLE_MYSTRILE      , gText_Item_Tool_MystrileSickle_Description },
    /* 0x05 */ { gText_Item_Tool_CursedSickle_Name        , ICON_TOOL_SICKLE_CURSED        , gText_Item_Tool_CursedSickle_Description },
    /* 0x06 */ { gText_Item_Tool_BlessedSickle_Name       , ICON_TOOL_SICKLE_BLESSED       , gText_Item_Tool_BlessedSickle_Description },
    /* 0x07 */ { gText_Item_Tool_MythicSickle_Name        , ICON_TOOL_SICKLE_MYTHIC        , gText_Item_Tool_MythicSickle_Description },
    /* 0x08 */ { gText_Item_Tool_IronHoe_Name             , ICON_TOOL_HOE_IRON             , gText_Item_Tool_IronHoe_Description },
    /* 0x09 */ { gText_Item_Tool_CopperHoe_Name           , ICON_TOOL_HOE_COPPER           , gText_Item_Tool_CopperHoe_Description },
    /* 0x0A */ { gText_Item_Tool_SilverHoe_Name           , ICON_TOOL_HOE_SILVER           , gText_Item_Tool_SilverHoe_Description },
    /* 0x0B */ { gText_Item_Tool_GoldHoe_Name             , ICON_TOOL_HOE_GOLD             , gText_Item_Tool_GoldHoe_Description },
    /* 0x0C */ { gText_Item_Tool_MystrileHoe_Name         , ICON_TOOL_HOE_MYSTRILE         , gText_Item_Tool_MystrileHoe_Description },
    /* 0x0D */ { gText_Item_Tool_CursedHoe_Name           , ICON_TOOL_HOE_CURSED           , gText_Item_Tool_CursedHoe_Description },
    /* 0x0E */ { gText_Item_Tool_BlessedHoe_Name          , ICON_TOOL_HOE_BLESSED          , gText_Item_Tool_BlessedHoe_Description },
    /* 0x0F */ { gText_Item_Tool_MythicHoe_Name           , ICON_TOOL_HOE_MYTHIC           , gText_Item_Tool_MythicHoe_Description },
    /* 0x10 */ { gText_Item_Tool_IronAxe_Name             , ICON_TOOL_AXE_IRON             , gText_Item_Tool_IronAxe_Description },
    /* 0x11 */ { gText_Item_Tool_CopperAxe_Name           , ICON_TOOL_AXE_COPPER           , gText_Item_Tool_CopperAxe_Description },
    /* 0x12 */ { gText_Item_Tool_SilverAxe_Name           , ICON_TOOL_AXE_SILVER           , gText_Item_Tool_SilverAxe_Description },
    /* 0x13 */ { gText_Item_Tool_GoldAxe_Name             , ICON_TOOL_AXE_GOLD             , gText_Item_Tool_GoldAxe_Description },
    /* 0x14 */ { gText_Item_Tool_MystrileAxe_Name         , ICON_TOOL_AXE_MYSTRILE         , gText_Item_Tool_MystrileAxe_Description },
    /* 0x15 */ { gText_Item_Tool_CursedAxe_Name           , ICON_TOOL_AXE_CURSED           , gText_Item_Tool_CursedAxe_Description },
    /* 0x16 */ { gText_Item_Tool_BlessedAxe_Name          , ICON_TOOL_AXE_BLESSED          , gText_Item_Tool_BlessedAxe_Description },
    /* 0x17 */ { gText_Item_Tool_MythicAxe_Name           , ICON_TOOL_AXE_MYTHIC           , gText_Item_Tool_MythicAxe_Description },
    /* 0x18 */ { gText_Item_Tool_IronHammer_Name          , ICON_TOOL_HAMMER_IRON          , gText_Item_Tool_IronHammer_Description },
    /* 0x19 */ { gText_Item_Tool_CopperHammer_Name        , ICON_TOOL_HAMMER_COPPER        , gText_Item_Tool_CopperHammer_Description },
    /* 0x1A */ { gText_Item_Tool_SilverHammer_Name        , ICON_TOOL_HAMMER_SILVER        , gText_Item_Tool_SilverHammer_Description },
    /* 0x1B */ { gText_Item_Tool_GoldHammer_Name          , ICON_TOOL_HAMMER_GOLD          , gText_Item_Tool_GoldHammer_Description },
    /* 0x1C */ { gText_Item_Tool_MystrileHammer_Name      , ICON_TOOL_HAMMER_MYSTRILE      , gText_Item_Tool_MystrileHammer_Description },
    /* 0x1D */ { gText_Item_Tool_CursedHammer_Name        , ICON_TOOL_HAMMER_CURSED        , gText_Item_Tool_CursedHammer_Description },
    /* 0x1E */ { gText_Item_Tool_BlessedHammer_Name       , ICON_TOOL_HAMMER_BLESSED       , gText_Item_Tool_BlessedHammer_Description },
    /* 0x1F */ { gText_Item_Tool_MythicHammer_Name        , ICON_TOOL_HAMMER_MYTHIC        , gText_Item_Tool_MythicHammer_Description },
    /* 0x20 */ { gText_Item_Tool_WateringCan_Name         , ICON_TOOL_WATERING_CAN_IRON    , gText_Item_Tool_WateringCan_Description },
    /* 0x21 */ { gText_Item_Tool_CopperWateringCan_Name   , ICON_TOOL_WATERING_CAN_COPPER  , gText_Item_Tool_CopperWateringCan_Description },
    /* 0x22 */ { gText_Item_Tool_SilverWateringCan_Name   , ICON_TOOL_WATERING_CAN_SILVER  , gText_Item_Tool_SilverWateringCan_Description },
    /* 0x23 */ { gText_Item_Tool_GoldWateringCan_Name     , ICON_TOOL_WATERING_CAN_GOLD    , gText_Item_Tool_GoldWateringCan_Description },
    /* 0x24 */ { gText_Item_Tool_MystrileWateringCan_Name , ICON_TOOL_WATERING_CAN_MYSTRILE, gText_Item_Tool_MystrileWateringCan_Description },
    /* 0x25 */ { gText_Item_Tool_CursedWateringCan_Name   , ICON_TOOL_WATERING_CAN_CURSED  , gText_Item_Tool_CursedWateringCan_Description },
    /* 0x26 */ { gText_Item_Tool_BlessedWateringCan_Name  , ICON_TOOL_WATERING_CAN_BLESSED , gText_Item_Tool_BlessedWateringCan_Description },
    /* 0x27 */ { gText_Item_Tool_MythicWateringCan_Name   , ICON_TOOL_WATERING_CAN_MYTHIC  , gText_Item_Tool_MythicWateringCan_Description },
    /* 0x28 */ { gText_Item_Tool_FishingRod_Name          , ICON_TOOL_FISHING_ROD_IRON     , gText_Item_Tool_FishingRod_Description },
    /* 0x29 */ { gText_Item_Tool_CopperFishingRod_Name    , ICON_TOOL_FISHING_ROD_COPPER   , gText_Item_Tool_CopperFishingRod_Description },
    /* 0x2A */ { gText_Item_Tool_SilverFishingRod_Name    , ICON_TOOL_FISHING_ROD_SILVER   , gText_Item_Tool_SilverFishingRod_Description },
    /* 0x2B */ { gText_Item_Tool_GoldFishingRod_Name      , ICON_TOOL_FISHING_ROD_GOLD     , gText_Item_Tool_GoldFishingRod_Description },
    /* 0x2C */ { gText_Item_Tool_MystrileFishingRod_Name  , ICON_TOOL_FISHING_ROD_MYSTRILE , gText_Item_Tool_MystrileFishingRod_Description },
    /* 0x2D */ { gText_Item_Tool_CursedFishingRod_Name    , ICON_TOOL_FISHING_ROD_CURSED   , gText_Item_Tool_CursedFishingRod_Description },
    /* 0x2E */ { gText_Item_Tool_BlessedFishingRod_Name   , ICON_TOOL_FISHING_ROD_BLESSED  , gText_Item_Tool_BlessedFishingRod_Description },
    /* 0x2F */ { gText_Item_Tool_MythicFishingRod_Name    , ICON_TOOL_FISHING_ROD_MYTHIC   , gText_Item_Tool_MythicFishingRod_Description },
    /* 0x30 */ { gText_Item_Tool_CowMiraclePotion_Name    , ICON_TOOL_MIRACLE_POTION_COW   , gText_Item_Tool_CowMiraclePotion_Description },
    /* 0x31 */ { gText_Item_Tool_SheepMiraclePotion_Name  , ICON_TOOL_MIRACLE_POTION_SHEEP , gText_Item_Tool_SheepMiraclePotion_Description },
    /* 0x32 */ { gText_Item_Tool_TurnipSeeds_Name         , ICON_TOOL_SEEDS_TURNIP         , gText_Item_Tool_TurnipSeeds_Description },
    /* 0x33 */ { gText_Item_Tool_PotatoSeeds_Name         , ICON_TOOL_SEEDS_POTATO         , gText_Item_Tool_PotatoSeeds_Description },
    /* 0x34 */ { gText_Item_Tool_CucumberSeeds_Name       , ICON_TOOL_SEEDS_CUCUMBER       , gText_Item_Tool_CucumberSeeds_Description },
    /* 0x35 */ { gText_Item_Tool_StrawberrySeeds_Name     , ICON_TOOL_SEEDS_STRAWBERRY     , gText_Item_Tool_StrawberrySeeds_Description },
    /* 0x36 */ { gText_Item_Tool_CabbageSeeds_Name        , ICON_TOOL_SEEDS_CABBAGE        , gText_Item_Tool_CabbageSeeds_Description },
    /* 0x37 */ { gText_Item_Tool_TomatoSeeds_Name         , ICON_TOOL_SEEDS_TOMATO         , gText_Item_Tool_TomatoSeeds_Description },
    /* 0x38 */ { gText_Item_Tool_CornSeeds_Name           , ICON_TOOL_SEEDS_CORN           , gText_Item_Tool_CornSeeds_Description },
    /* 0x39 */ { gText_Item_Tool_OnionSeeds_Name          , ICON_TOOL_SEEDS_ONION          , gText_Item_Tool_OnionSeeds_Description },
    /* 0x3A */ { gText_Item_Tool_PumpkinSeeds_Name        , ICON_TOOL_SEEDS_PUMPKIN        , gText_Item_Tool_PumpkinSeeds_Description },
    /* 0x3B */ { gText_Item_Tool_PineappleSeeds_Name      , ICON_TOOL_SEEDS_PINEAPPLE      , gText_Item_Tool_PineappleSeeds_Description },
    /* 0x3C */ { gText_Item_Tool_EggplantSeeds_Name       , ICON_TOOL_SEEDS_EGGPLANT       , gText_Item_Tool_EggplantSeeds_Description },
    /* 0x3D */ { gText_Item_Tool_CarrotSeeds_Name         , ICON_TOOL_SEEDS_CARROT         , gText_Item_Tool_CarrotSeeds_Description },
    /* 0x3E */ { gText_Item_Tool_SweetPotatoSeeds_Name    , ICON_TOOL_SEEDS_SWEET_POTATO   , gText_Item_Tool_SweetPotatoSeeds_Description },
    /* 0x3F */ { gText_Item_Tool_SpinachSeeds_Name        , ICON_TOOL_SEEDS_SPINACH        , gText_Item_Tool_SpinachSeeds_Description },
    /* 0x40 */ { gText_Item_Tool_GreenPepperSeeds_Name    , ICON_TOOL_SEEDS_GREEN_PEPPER   , gText_Item_Tool_GreenPepperSeeds_Description },
    /* 0x41 */ { gText_Item_Tool_GrassSeeds_Name          , ICON_TOOL_SEEDS_GRASS          , gText_Item_Tool_GrassSeeds_Description },
    /* 0x42 */ { gText_Item_Tool_MoonDropSeeds_Name       , ICON_TOOL_SEEDS_MOON_DROP      , gText_Item_Tool_MoonDropSeeds_Description },
    /* 0x43 */ { gText_Item_Tool_PinkCatSeeds_Name        , ICON_TOOL_SEEDS_PINK_CAT       , gText_Item_Tool_PinkCatSeeds_Description },
    /* 0x44 */ { gText_Item_Tool_MagicSeeds_Name          , ICON_TOOL_SEEDS_MAGIC          , gText_Item_Tool_MagicSeeds_Description },
    /* 0x45 */ { gText_Item_Tool_ToyFlowerSeeds_Name      , ICON_TOOL_SEEDS_TOY_FLOWER     , gText_Item_Tool_ToyFlowerSeeds_Description },
    /* 0x46 */ { gText_Item_Tool_Brush_Name               , ICON_TOOL_BRUSH                , gText_Item_Tool_Brush_Description },
    /* 0x47 */ { gText_Item_Tool_Milker_Name              , ICON_TOOL_MILKER               , gText_Item_Tool_Milker_Description },
    /* 0x48 */ { gText_Item_Tool_Clipper_Name             , ICON_TOOL_CLIPPER_OR_CLIPPERS  , gText_Item_Tool_Clipper_Description },
    /* 0x49 */ { gText_Item_Tool_Bell_Name                , ICON_TOOL_BELL                 , gText_Item_Tool_Bell_Description },
    /* 0x4A */ { gText_Item_Tool_AnimalMedicine_Name      , ICON_TOOL_ANIMAL_MEDICINE      , gText_Item_Tool_AnimalMedicine_Description },
    /* 0x4B */ { gText_Item_Tool_BlueFeather_Name         , ICON_TOOL_BLUE_FEATHER         , gText_Item_Tool_BlueFeather_Description },
    /* 0x4C */ { gText_Item_Tool_Pedometer_Name           , ICON_TOOL_PEDOMETER            , gText_Item_Tool_Pedometer_Description },
    /* 0x4D */ { gText_Item_Tool_TeleportStone_Name       , ICON_TOOL_TELEPORT_STONE       , gText_Item_Tool_TeleportStone_Description },
    /* 0x4E */ { gText_Item_Tool_GemOfTheGoddess_Name     , ICON_TOOL_GEM_GODDESS          , gText_Item_Tool_GemOfTheGoddess_Description },
    /* 0x4F */ { gText_Item_Tool_GemOfTheKappa_Name       , ICON_TOOL_GEM_KAPPA            , gText_Item_Tool_GemOfTheKappa_Description },
    /* 0x50 */ { gText_Item_Tool_GemOfTruth_Name          , ICON_TOOL_GEM_TRUTH            , gText_Item_Tool_GemOfTruth_Description },
};

#include FOMT_TEXT_INCLUDE(item_2.cc)

FoodInfo const gFoodInfo[] = {
    /* 0x00 */ { gText_Item_Food_Turnip_Name                , false , 3   , -1 , ICON_FOOD_TURNIP                              , gText_Item_Food_Turnip_Description },
    /* 0x01 */ { gText_Item_Food_Potato_Name                , false , 3   , -1 , ICON_FOOD_POTATO                              , gText_Item_Food_Potato_Description },
    /* 0x02 */ { gText_Item_Food_Cucumber_Name              , false , 4   , -1 , ICON_FOOD_CUCUMBER                            , gText_Item_Food_Cucumber_Description },
    /* 0x03 */ { gText_Item_Food_Strawberry_Name            , false , 5   , -2 , ICON_FOOD_STRAWBERRY                          , gText_Item_Food_Strawberry_Description },
    /* 0x04 */ { gText_Item_Food_Cabbage_Name               , false , 3   , -1 , ICON_FOOD_CABBAGE                             , gText_Item_Food_Cabbage_Description },
    /* 0x05 */ { gText_Item_Food_Tomato_Name                , false , 4   , -1 , ICON_FOOD_TOMATO                              , gText_Item_Food_Tomato_Description },
    /* 0x06 */ { gText_Item_Food_Corn_Name                  , false , 3   , -1 , ICON_FOOD_CORN                                , gText_Item_Food_Corn_Description },
    /* 0x07 */ { gText_Item_Food_Onion_Name                 , false , 3   , -1 , ICON_FOOD_ONION                               , gText_Item_Food_Onion_Description },
    /* 0x08 */ { gText_Item_Food_Pumpkin_Name               , false , 3   , -1 , ICON_FOOD_PUMPKIN                             , gText_Item_Food_Pumpkin_Description },
    /* 0x09 */ { gText_Item_Food_Pineapple_Name             , false , 5   , -2 , ICON_FOOD_PINEAPPLE                           , gText_Item_Food_Pineapple_Description },
    /* 0x0A */ { gText_Item_Food_Eggplant_Name              , false , 3   , -1 , ICON_FOOD_EGGPLANT                            , gText_Item_Food_Eggplant_Description },
    /* 0x0B */ { gText_Item_Food_Carrot_Name                , false , 4   , -1 , ICON_FOOD_CARROT                              , gText_Item_Food_Carrot_Description },
    /* 0x0C */ { gText_Item_Food_SweetPotato_Name           , false , 3   , -1 , ICON_FOOD_SWEET_POTATO                        , gText_Item_Food_SweetPotato_Description },
    /* 0x0D */ { gText_Item_Food_Spinach_Name               , false , 3   , -1 , ICON_FOOD_SPINACH                             , gText_Item_Food_Spinach_Description },
    /* 0x0E */ { gText_Item_Food_GreenPepper_Name           , false , 3   , -1 , ICON_FOOD_GREEN_PEPPER                        , gText_Item_Food_GreenPepper_Description },
    /* 0x0F */ { gText_Item_Food_RegularQualityEgg_Name     , false , 3   , -1 , ICON_FOOD_REGULAR_QUALITY_EGG                 , gText_Item_Food_RegularQualityEgg_Description },
    /* 0x10 */ { gText_Item_Food_GoodQualityEgg_Name        , false , 3   , -1 , ICON_FOOD_GOOD_QUALITY_EGG                    , gText_Item_Food_GoodQualityEgg_Description },
    /* 0x11 */ { gText_Item_Food_HighQualityEgg_Name        , false , 3   , -1 , ICON_FOOD_HIGH_QUALITY_EGG                    , gText_Item_Food_HighQualityEgg_Description },
    /* 0x12 */ { gText_Item_Food_GoldenEgg_Name             , false , 4   , -2 , ICON_FOOD_GOLDEN_EGG                          , gText_Item_Food_GoldenEgg_Description },
    /* 0x13 */ { gText_Item_Food_PEgg_Name                  , false , 5   , -3 , ICON_FOOD_P_EGG                               , gText_Item_Food_PEgg_Description },
    /* 0x14 */ { gText_Item_Food_XEgg_Name                  , false , 6   , -4 , ICON_FOOD_X_EGG                               , gText_Item_Food_XEgg_Description },
    /* 0x15 */ { gText_Item_Food_SpaboiledEgg_Name          , false , 4   , -2 , ICON_FOOD_SPA_BOILED_EGG                      , gText_Item_Food_SpaboiledEgg_Description },
    /* 0x16 */ { gText_Item_Food_MayonnaiseS_Name           , false , 1   , -1 , ICON_FOOD_MAYONNAISE_S                        , gText_Item_Food_MayonnaiseS_Description },
    /* 0x17 */ { gText_Item_Food_MayonnaiseM_Name           , false , 2   , -1 , ICON_FOOD_MAYONNAISE_M                        , gText_Item_Food_MayonnaiseM_Description },
    /* 0x18 */ { gText_Item_Food_MayonnaiseL_Name           , false , 3   , -1 , ICON_FOOD_MAYONNAISE_L                        , gText_Item_Food_MayonnaiseL_Description },
    /* 0x19 */ { gText_Item_Food_MayonnaiseG_Name           , false , 4   , -2 , ICON_FOOD_MAYONNAISE_G                        , gText_Item_Food_MayonnaiseG_Description },
    /* 0x1A */ { gText_Item_Food_MayonnaiseP_Name           , false , 5   , -3 , ICON_FOOD_MAYONNAISE_P                        , gText_Item_Food_MayonnaiseP_Description },
    /* 0x1B */ { gText_Item_Food_MayonnaiseX_Name           , false , 6   , -3 , ICON_FOOD_MAYONNAISE_X                        , gText_Item_Food_MayonnaiseX_Description },
    /* 0x1C */ { gText_Item_Food_MilkS_Name                 , true  , 2   , -2 , ICON_FOOD_MILK_S                              , gText_Item_Food_MilkS_Description },
    /* 0x1D */ { gText_Item_Food_MilkM_Name                 , true  , 3   , -2 , ICON_FOOD_MILK_M                              , gText_Item_Food_MilkM_Description },
    /* 0x1E */ { gText_Item_Food_MilkL_Name                 , true  , 4   , -2 , ICON_FOOD_MILK_L                              , gText_Item_Food_MilkL_Description },
    /* 0x1F */ { gText_Item_Food_MilkG_Name                 , true  , 5   , -3 , ICON_FOOD_MILK_G                              , gText_Item_Food_MilkG_Description },
    /* 0x20 */ { gText_Item_Food_MilkP_Name                 , true  , 6   , -4 , ICON_FOOD_MILK_P                              , gText_Item_Food_MilkP_Description },
    /* 0x21 */ { gText_Item_Food_MilkX_Name                 , true  , 7   , -5 , ICON_FOOD_MILK_X                              , gText_Item_Food_MilkX_Description },
    /* 0x22 */ { gText_Item_Food_CheeseS_Name               , false , 5   , -1 , ICON_FOOD_CHEESE_S                            , gText_Item_Food_CheeseS_Description },
    /* 0x23 */ { gText_Item_Food_CheeseM_Name               , false , 6   , -1 , ICON_FOOD_CHEESE_M                            , gText_Item_Food_CheeseM_Description },
    /* 0x24 */ { gText_Item_Food_CheeseL_Name               , false , 7   , -1 , ICON_FOOD_CHEESE_L                            , gText_Item_Food_CheeseL_Description },
    /* 0x25 */ { gText_Item_Food_CheeseG_Name               , false , 8   , -2 , ICON_FOOD_CHEESE_G                            , gText_Item_Food_CheeseG_Description },
    /* 0x26 */ { gText_Item_Food_CheeseP_Name               , false , 9   , -3 , ICON_FOOD_CHEESE_P                            , gText_Item_Food_CheeseP_Description },
    /* 0x27 */ { gText_Item_Food_CheeseX_Name               , false , 10  , -4 , ICON_FOOD_CHEESE_X                            , gText_Item_Food_CheeseX_Description },
    /* 0x28 */ { gText_Item_Food_Apple_Name                 , false , 2   , -2 , ICON_FOOD_APPLE                               , gText_Item_Food_Apple_Description },
    /* 0x29 */ { gText_Item_Food_Honey_Name                 , false , 2   , -2 , ICON_FOOD_HONEY                               , gText_Item_Food_Honey_Description },
    /* 0x2A */ { gText_Item_Food_BambooShoot_Name           , false , 10  , -1 , ICON_FOOD_BAMBOO_SHOOT                        , gText_Item_Food_BambooShoot_Description },
    /* 0x2B */ { gText_Item_Food_WildGrapes_Name            , false , 10  , -2 , ICON_FOOD_WILD_GRAPES                         , gText_Item_Food_WildGrapes_Description },
    /* 0x2C */ { gText_Item_Food_Mushroom_Name              , false , 10  , -1 , ICON_FOOD_MUSHROOM                            , gText_Item_Food_Mushroom_Description },
    /* 0x2D */ { gText_Item_Food_PoisonousMushroom_Name     , false , -50 , 10 , ICON_FOOD_POISONOUS_MUSHROOM                  , gText_Item_Food_PoisonousMushroom_Description },
    /* 0x2E */ { gText_Item_Food_Truffle_Name               , false , 20  , -1 , ICON_FOOD_TRUFFLE                             , gText_Item_Food_Truffle_Description },
    /* 0x2F */ { gText_Item_Food_BlueGrass_Name             , false , 10  , -1 , ICON_FOOD_BLUE_GRASS                          , gText_Item_Food_BlueGrass_Description },
    /* 0x30 */ { gText_Item_Food_GreenGrass_Name            , false , 0   , -2 , ICON_FOOD_GREEN_GRASS                         , gText_Item_Food_GreenGrass_Description },
    /* 0x31 */ { gText_Item_Food_RedGrass_Name              , false , -10 , 5  , ICON_FOOD_RED_GRASS                           , gText_Item_Food_RedGrass_Description },
    /* 0x32 */ { gText_Item_Food_YellowGrass_Name           , false , -5  , -5 , ICON_FOOD_YELLOW_GRASS                        , gText_Item_Food_YellowGrass_Description },
    /* 0x33 */ { gText_Item_Food_OrangeGrass_Name           , false , 0   , 0  , ICON_FOOD_ORANGE_GRASS                        , gText_Item_Food_OrangeGrass_Description },
    /* 0x34 */ { gText_Item_Food_PurpleGrass_Name           , false , 5   , -2 , ICON_FOOD_PURPLE_GRASS                        , gText_Item_Food_PurpleGrass_Description },
    /* 0x35 */ { gText_Item_Food_IndigoGrass_Name           , false , 20  , -1 , ICON_FOOD_INDIGO_GRASS                        , gText_Item_Food_IndigoGrass_Description },
    /* 0x36 */ { gText_Item_Food_BlackGrass_Name            , false , 5   , -5 , ICON_FOOD_BLACK_GRASS                         , gText_Item_Food_BlackGrass_Description },
    /* 0x37 */ { gText_Item_Food_WhiteGrass_Name            , false , 10  , -10, ICON_FOOD_WHITE_GRASS                         , gText_Item_Food_WhiteGrass_Description },
    /* 0x38 */ { gText_Item_Food_QueenOfTheNight_Name       , false , 0   , 0  , ICON_FOOD_QUEEN_OF_THE_NIGHT_OR_MYSTERY_FLOWER, gText_Item_Food_QueenOfTheNight_Description },
    /* 0x39 */ { gText_Item_Food_Bodigizer_Name             , true  , 50  , -1 , ICON_FOOD_BODIGIZER                           , gText_Item_Food_Bodigizer_Description },
    /* 0x3A */ { gText_Item_Food_BodigizerXl_Name           , true  , 100 , -1 , ICON_FOOD_BODIGIZER_XL                        , gText_Item_Food_BodigizerXl_Description },
    /* 0x3B */ { gText_Item_Food_Turbojolt_Name             , true  , 0   , -20, ICON_FOOD_TURBOJOLT                           , gText_Item_Food_Turbojolt_Description },
    /* 0x3C */ { gText_Item_Food_TurbojoltXl_Name           , true  , 0   , -50, ICON_FOOD_TURBOJOLT_XL                        , gText_Item_Food_TurbojoltXl_Description },
    /* 0x3D */ { gText_Item_Food_Wine_Name                  , true  , 1   , -5 , ICON_FOOD_WINE                                , gText_Item_Food_Wine_Description },
    /* 0x3E */ { gText_Item_Food_GrapeJuice_Name            , true  , 5   , -5 , ICON_FOOD_GRAPE_JUICE                         , gText_Item_Food_GrapeJuice_Description },
    /* 0x3F */ { gText_Item_Food_RiceBall_Name              , false , 2   , -1 , ICON_FOOD_RICE_BALL                           , gText_Item_Food_RiceBall_Description },
    /* 0x40 */ { gText_Item_Food_Bread_Name                 , false , 2   , -1 , ICON_FOOD_BREAD                               , gText_Item_Food_Bread_Description },
    /* 0x41 */ { gText_Item_Food_Oil_Name                   , false , 1   , 1  , ICON_FOOD_OIL                                 , gText_Item_Food_Oil_Description },
    /* 0x42 */ { gText_Item_Food_Flour_Name                 , false , 1   , 1  , ICON_FOOD_FLOUR                               , gText_Item_Food_Flour_Description },
    /* 0x43 */ { gText_Item_Food_CurryPowder_Name           , false , 1   , 1  , ICON_FOOD_CURRY_POWDER                        , gText_Item_Food_CurryPowder_Description },
    /* 0x44 */ { gText_Item_Food_MuffinMix_Name             , false , 1   , 1  , ICON_FOOD_MUFFIN_MIX_OR_RICE_FLOUR            , gText_Item_Food_MuffinMix_Description },
    /* 0x45 */ { gText_Item_Food_Chocolate_Name             , false , 2   , -2 , ICON_FOOD_CHOCOLATE                           , gText_Item_Food_Chocolate_Description },
    /* 0x46 */ { gText_Item_Food_RelaxTeaLeaves_Name        , false , 2   , -3 , ICON_FOOD_RELAX_TEA_LEAVES                    , gText_Item_Food_RelaxTeaLeaves_Description },
    /* 0x47 */ { gText_Item_Food_SugdwApple_Name            , false , 2   , -2 , ICON_FOOD_SUGDW_APPLE                         , gText_Item_Food_SugdwApple_Description },
    /* 0x48 */ { gText_Item_Food_HmsgbApple_Name            , false , 2   , -2 , ICON_FOOD_HMSGB_APPLE                         , gText_Item_Food_HmsgbApple_Description },
    /* 0x49 */ { gText_Item_Food_AepfeApple_Name            , false , 2   , -2 , ICON_FOOD_AEPFE_APPLE                         , gText_Item_Food_AepfeApple_Description },
    /* 0x4A */ { gText_Item_Food_BuckwheatFlour_Name        , false , 1   , 1  , ICON_FOOD_BUCKWHEAT_FLOUR                     , gText_Item_Food_BuckwheatFlour_Description },
    /* 0x4B */ { gText_Item_Food_WildGrapeJuice_Name        , true  , 1   , -40, ICON_FOOD_WILD_GRAPE_JUICE                    , gText_Item_Food_WildGrapeJuice_Description },
    /* 0x4C */ { gText_Item_Food_Salad_Name                 , false , 20  , -5 , ICON_FOOD_SALAD                               , gText_Item_Food_Salad_Description },
    /* 0x4D */ { gText_Item_Food_CurryRice_Name             , false , 30  , -2 , ICON_FOOD_CURRY_RICE                          , gText_Item_Food_CurryRice_Description },
    /* 0x4E */ { gText_Item_Food_Stew_Name                  , false , 30  , -2 , ICON_FOOD_STEW                                , gText_Item_Food_Stew_Description },
    /* 0x4F */ { gText_Item_Food_MisoSoup_Name              , false , 5   , -3 , ICON_FOOD_MISO_SOUP                           , gText_Item_Food_MisoSoup_Description },
    /* 0x50 */ { gText_Item_Food_StirFry_Name               , false , 40  , -1 , ICON_FOOD_STIR_FRY                            , gText_Item_Food_StirFry_Description },
    /* 0x51 */ { gText_Item_Food_FriedRice_Name             , false , 40  , -1 , ICON_FOOD_FRIED_RICE                          , gText_Item_Food_FriedRice_Description },
    /* 0x52 */ { gText_Item_Food_SavoryPancake_Name         , false , 50  , -1 , ICON_FOOD_SAVORY_PANCAKE                      , gText_Item_Food_SavoryPancake_Description },
    /* 0x53 */ { gText_Item_Food_Sandwich_Name              , false , 40  , -5 , ICON_FOOD_SANDWICH                            , gText_Item_Food_Sandwich_Description },
    /* 0x54 */ { gText_Item_Food_FruitJuice_Name            , true  , 20  , -15, ICON_FOOD_FRUIT_JUICE                         , gText_Item_Food_FruitJuice_Description },
    /* 0x55 */ { gText_Item_Food_VegetableJuice_Name        , true  , 20  , -20, ICON_FOOD_VEGETABLE_JUICE                     , gText_Item_Food_VegetableJuice_Description },
    /* 0x56 */ { gText_Item_Food_MixedJuice_Name            , true  , 50  , -30, ICON_FOOD_MIXED_JUICE                         , gText_Item_Food_MixedJuice_Description },
    /* 0x57 */ { gText_Item_Food_FruitLatte_Name            , true  , 30  , -15, ICON_FOOD_FRUIT_LATTE                         , gText_Item_Food_FruitLatte_Description },
    /* 0x58 */ { gText_Item_Food_VegetableLatte_Name        , true  , 30  , -20, ICON_FOOD_VEGETABLE_LATTE                     , gText_Item_Food_VegetableLatte_Description },
    /* 0x59 */ { gText_Item_Food_MixedLatte_Name            , true  , 60  , -20, ICON_FOOD_MIXED_LATTE                         , gText_Item_Food_MixedLatte_Description },
    /* 0x5A */ { gText_Item_Food_StrawberryMilk_Name        , true  , 30  , -15, ICON_FOOD_STRAWBERRY_MILK                     , gText_Item_Food_StrawberryMilk_Description },
    /* 0x5B */ { gText_Item_Food_StrawberryJam_Name         , false , 5   , -5 , ICON_FOOD_STRAWBERRY_JAM                      , gText_Item_Food_StrawberryJam_Description },
    /* 0x5C */ { gText_Item_Food_TomatoJuice_Name           , true  , 20  , -20, ICON_FOOD_TOMATO_JUICE                        , gText_Item_Food_TomatoJuice_Description },
    /* 0x5D */ { gText_Item_Food_PickledTurnip_Name         , false , 20  , -4 , ICON_FOOD_PICKLED_TURNIP                      , gText_Item_Food_PickledTurnip_Description },
    /* 0x5E */ { gText_Item_Food_FrenchFries_Name           , false , 30  , -2 , ICON_FOOD_FRENCH_FRIES                        , gText_Item_Food_FrenchFries_Description },
    /* 0x5F */ { gText_Item_Food_Pickles_Name               , false , 20  , -7 , ICON_FOOD_PICKLES                             , gText_Item_Food_Pickles_Description },
    /* 0x60 */ { gText_Item_Food_Ketchup_Name               , false , 1   , 0  , ICON_FOOD_KETCHUP                             , gText_Item_Food_Ketchup_Description },
    /* 0x61 */ { gText_Item_Food_Popcorn_Name               , false , 30  , -1 , ICON_FOOD_POPCORN                             , gText_Item_Food_Popcorn_Description },
    /* 0x62 */ { gText_Item_Food_CornFlakes_Name            , false , 10  , -2 , ICON_FOOD_CORN_FLAKES                         , gText_Item_Food_CornFlakes_Description },
    /* 0x63 */ { gText_Item_Food_BakedCorn_Name             , false , 7   , -1 , ICON_FOOD_BAKED_CORN                          , gText_Item_Food_BakedCorn_Description },
    /* 0x64 */ { gText_Item_Food_PineappleJuice_Name        , true  , 5   , -15, ICON_FOOD_PINEAPPLE_JUICE                     , gText_Item_Food_PineappleJuice_Description },
    /* 0x65 */ { gText_Item_Food_PumpkinPudding_Name        , false , 50  , -10, ICON_FOOD_PUMPKIN_PUDDING                     , gText_Item_Food_PumpkinPudding_Description },
    /* 0x66 */ { gText_Item_Food_PumpkinStew_Name           , false , 8   , -1 , ICON_FOOD_PUMPKIN_STEW                        , gText_Item_Food_PumpkinStew_Description },
    /* 0x67 */ { gText_Item_Food_HappyEggplant_Name         , false , 30  , -2 , ICON_FOOD_HAPPY_EGGPLANT                      , gText_Item_Food_HappyEggplant_Description },
    /* 0x68 */ { gText_Item_Food_SweetPotatoes_Name         , false , 40  , -5 , ICON_FOOD_SWEET_POTATOES                      , gText_Item_Food_SweetPotatoes_Description },
    /* 0x69 */ { gText_Item_Food_BakedSweetPotato_Name      , false , 40  , -5 , ICON_FOOD_BAKED_SWEET_POTATO                  , gText_Item_Food_BakedSweetPotato_Description },
    /* 0x6A */ { gText_Item_Food_Greens_Name                , false , 20  , -1 , ICON_FOOD_GREENS                              , gText_Item_Food_Greens_Description },
    /* 0x6B */ { gText_Item_Food_ScrambledEggs_Name         , false , 40  , -3 , ICON_FOOD_SCRAMBLED_EGGS_OR_JAPANESE_OMELET   , gText_Item_Food_ScrambledEggs_Description },
    /* 0x6C */ { gText_Item_Food_Omelet_Name                , false , 50  , -4 , ICON_FOOD_OMELET                              , gText_Item_Food_Omelet_Description },
    /* 0x6D */ { gText_Item_Food_OmeletRice_Name            , false , 60  , -4 , ICON_FOOD_OMELET_RICE                         , gText_Item_Food_OmeletRice_Description },
    /* 0x6E */ { gText_Item_Food_BoiledEgg_Name             , false , 20  , -2 , ICON_FOOD_BOILED_EGG                          , gText_Item_Food_BoiledEgg_Description },
    /* 0x6F */ { gText_Item_Food_HotMilk_Name               , true  , 20  , -10, ICON_FOOD_HOT_MILK                            , gText_Item_Food_HotMilk_Description },
    /* 0x70 */ { gText_Item_Food_Butter_Name                , false , 1   , 0  , ICON_FOOD_BUTTER                              , gText_Item_Food_Butter_Description },
    /* 0x71 */ { gText_Item_Food_CheeseCake_Name            , false , 50  , -5 , ICON_FOOD_CHEESE_CAKE                         , gText_Item_Food_CheeseCake_Description },
    /* 0x72 */ { gText_Item_Food_CheeseFondue_Name          , false , 40  , -3 , ICON_FOOD_CHEESE_FONDUE                       , gText_Item_Food_CheeseFondue_Description },
    /* 0x73 */ { gText_Item_Food_ApplePie_Name              , false , 50  , -8 , ICON_FOOD_APPLE_PIE                           , gText_Item_Food_ApplePie_Description },
    /* 0x74 */ { gText_Item_Food_AppleJam_Name              , false , 5   , -5 , ICON_FOOD_APPLE_JAM                           , gText_Item_Food_AppleJam_Description },
    /* 0x75 */ { gText_Item_Food_BakedApple_Name            , false , 8   , -2 , ICON_FOOD_BAKED_APPLE                         , gText_Item_Food_BakedApple_Description },
    /* 0x76 */ { gText_Item_Food_MushroomRice_Name          , false , 30  , -1 , ICON_FOOD_MUSHROOM_RICE                       , gText_Item_Food_MushroomRice_Description },
    /* 0x77 */ { gText_Item_Food_BambooRice_Name            , false , 30  , -1 , ICON_FOOD_BAMBOO_RICE                         , gText_Item_Food_BambooRice_Description },
    /* 0x78 */ { gText_Item_Food_TruffleRice_Name           , false , 60  , -1 , ICON_FOOD_TRUFFLE_RICE                        , gText_Item_Food_TruffleRice_Description },
    /* 0x79 */ { gText_Item_Food_Sushi_Name                 , false , 40  , -1 , ICON_FOOD_SUSHI                               , gText_Item_Food_Sushi_Description },
    /* 0x7A */ { gText_Item_Food_JamBun_Name                , false , 40  , -5 , ICON_FOOD_JAM_BUN                             , gText_Item_Food_JamBun_Description },
    /* 0x7B */ { gText_Item_Food_DinnerRoll_Name            , false , 40  , -2 , ICON_FOOD_DINNER_ROLL                         , gText_Item_Food_DinnerRoll_Description },
    /* 0x7C */ { gText_Item_Food_RaisinBread_Name           , false , 30  , -4 , ICON_FOOD_RAISIN_BREAD                        , gText_Item_Food_RaisinBread_Description },
    /* 0x7D */ { gText_Item_Food_GrapeJam_Name              , false , 5   , -5 , ICON_FOOD_GRAPE_JAM                           , gText_Item_Food_GrapeJam_Description },
    /* 0x7E */ { gText_Item_Food_CurryBread_Name            , false , 30  , -2 , ICON_FOOD_CURRY_BREAD                         , gText_Item_Food_CurryBread_Description },
    /* 0x7F */ { gText_Item_Food_Sashimi_Name               , false , 30  , -3 , ICON_FOOD_SASHIMI                             , gText_Item_Food_Sashimi_Description },
    /* 0x80 */ { gText_Item_Food_GrilledFish_Name           , false , 30  , -1 , ICON_FOOD_GRILLED_FISH                        , gText_Item_Food_GrilledFish_Description },
    /* 0x81 */ { gText_Item_Food_ChirashiSushi_Name         , false , 50  , -1 , ICON_FOOD_CHIRASHI_SUSHI                      , gText_Item_Food_ChirashiSushi_Description },
    /* 0x82 */ { gText_Item_Food_Pizza_Name                 , false , 40  , -1 , ICON_FOOD_PIZZA                               , gText_Item_Food_Pizza_Description },
    /* 0x83 */ { gText_Item_Food_Noodles_Name               , false , 40  , -3 , ICON_FOOD_NOODLES                             , gText_Item_Food_Noodles_Description },
    /* 0x84 */ { gText_Item_Food_CurryNoodles_Name          , false , 60  , -3 , ICON_FOOD_CURRY_NOODLES                       , gText_Item_Food_CurryNoodles_Description },
    /* 0x85 */ { gText_Item_Food_TempuraNoodles_Name        , false , 60  , -3 , ICON_FOOD_TEMPURA_NOODLES                     , gText_Item_Food_TempuraNoodles_Description },
    /* 0x86 */ { gText_Item_Food_FriedNoodles_Name          , false , 60  , -2 , ICON_FOOD_FRIED_NOODLES                       , gText_Item_Food_FriedNoodles_Description },
    /* 0x87 */ { gText_Item_Food_BuckwheatNoodles_Name      , false , 40  , -3 , ICON_FOOD_BUCKWHEAT_NOODLES                   , gText_Item_Food_BuckwheatNoodles_Description },
    /* 0x88 */ { gText_Item_Food_NoodlesWTempura_Name       , false , 60  , -3 , ICON_FOOD_NOODLES_W_TEMPURA                   , gText_Item_Food_NoodlesWTempura_Description },
#if defined(BUGFIX) || defined(REGION_JP)
    /* 0x89 */ { gText_Item_Food_FriedBuckwheatNoodles_Name , false , 60  , -2 , ICON_FOOD_FRIED_BUCKWHEAT_NOODLES             , gText_Item_Food_FriedBuckwheatNoodles_Description },
#elif defined(REGION_US)
    /* 0x89 */ { gText_Item_Food_FriedNoodles_Name          , false , 60  , -2 , ICON_FOOD_FRIED_BUCKWHEAT_NOODLES             , gText_Item_Food_FriedNoodles_Description },
#endif
    /* 0x8A */ { gText_Item_Food_BuckwheatChips_Name        , false , 15  , -2 , ICON_FOOD_BUCKWHEAT_CHIPS                     , gText_Item_Food_BuckwheatChips_Description },
    /* 0x8B */ { gText_Item_Food_Cookies_Name               , false , 15  , -5 , ICON_FOOD_COOKIES                             , gText_Item_Food_Cookies_Description },
    /* 0x8C */ { gText_Item_Food_ChocolateCookies_Name      , false , 30  , -5 , ICON_FOOD_CHOCOLATE_COOKIES                   , gText_Item_Food_ChocolateCookies_Description },
    /* 0x8D */ { gText_Item_Food_Tempura_Name               , false , 20  , -2 , ICON_FOOD_TEMPURA                             , gText_Item_Food_Tempura_Description },
    /* 0x8E */ { gText_Item_Food_IceCream_Name              , false , 30  , -20, ICON_FOOD_ICE_CREAM                           , gText_Item_Food_IceCream_Description },
    /* 0x8F */ { gText_Item_Food_Cake_Name                  , false , 40  , -8 , ICON_FOOD_CAKE                                , gText_Item_Food_Cake_Description },
    /* 0x90 */ { gText_Item_Food_ChocolateCake_Name         , false , 70  , -8 , ICON_FOOD_CHOCOLATE_CAKE                      , gText_Item_Food_ChocolateCake_Description },
    /* 0x91 */ { gText_Item_Food_RelaxationTea_Name         , true  , 50  , -50, ICON_FOOD_RELAXATION_TEA                      , gText_Item_Food_RelaxationTea_Description },
    /* 0x92 */ { gText_Item_Food_Toast_Name                 , false , 7   , -1 , ICON_FOOD_TOAST                               , gText_Item_Food_Toast_Description },
    /* 0x93 */ { gText_Item_Food_FrenchToast_Name           , false , 30  , -2 , ICON_FOOD_FRENCH_TOAST                        , gText_Item_Food_FrenchToast_Description },
    /* 0x94 */ { gText_Item_Food_Pudding_Name               , false , 30  , -8 , ICON_FOOD_PUDDING                             , gText_Item_Food_Pudding_Description },
    /* 0x95 */ { gText_Item_Food_MountainStew_Name          , false , 40  , -1 , ICON_FOOD_MOUNTAIN_STEW                       , gText_Item_Food_MountainStew_Description },
    /* 0x96 */ { gText_Item_Food_MoonDumplings_Name         , false , 40  , -3 , ICON_FOOD_MOON_DUMPLINGS                      , gText_Item_Food_MoonDumplings_Description },
    /* 0x97 */ { gText_Item_Food_RiceCake_Name              , false , 2   , -1 , ICON_FOOD_RICE_CAKE                           , gText_Item_Food_RiceCake_Description },
    /* 0x98 */ { gText_Item_Food_RoastedRiceCake_Name       , false , 10  , -2 , ICON_FOOD_ROASTED_RICE_CAKE                   , gText_Item_Food_RoastedRiceCake_Description },
    /* 0x99 */ { gText_Item_Food_ElliLeaves_Name            , false , 100 , -50, ICON_FOOD_ELLI_LEAVES                         , gText_Item_Food_ElliLeaves_Description },
    /* 0x9A */ { gText_Item_Food_FailedDish_Name            , false , -10 , 10 , ICON_FOOD_FAILED_DISH                         , gText_Item_Food_FailedDish_Description },
    /* 0x9B */ { gText_Item_Food_FailedDrink_Name           , true  , -10 , 10 , ICON_FOOD_FAILED_DRINK                        , gText_Item_Food_FailedDish_Description },
    /* 0x9C */ { gText_Item_Food_FailedPotDish_Name         , false , -10 , 10 , ICON_FOOD_FAILED_POT_DISH                     , gText_Item_Food_FailedDish_Description },
    /* 0x9D */ { gText_Item_Food_FailedDessert_Name         , false , -10 , 10 , ICON_FOOD_FAILED_DESSERT                      , gText_Item_Food_FailedDish_Description },
    /* 0x9E */ { gText_Item_Food_FailedBread_Name           , false , -10 , 10 , ICON_FOOD_FAILED_BREAD                        , gText_Item_Food_FailedDish_Description },
    /* 0x9F */ { gText_Item_Food_FailedNoodles_Name         , false , -10 , 10 , ICON_FOOD_FAILED_NOODLES                      , gText_Item_Food_FailedDish_Description },
    /* 0xA0 */ { gText_Item_Food_SmallFish_Name             , false , 2   , -1 , ICON_FOOD_SMALL_FISH                          , gText_Item_Food_SmallFish_Description },
    /* 0xA1 */ { gText_Item_Food_MediumFish_Name            , false , 3   , -1 , ICON_FOOD_MEDIUM_FISH                         , gText_Item_Food_MediumFish_Description },
    /* 0xA2 */ { gText_Item_Food_LargeFish_Name             , false , 4   , -1 , ICON_FOOD_LARGE_FISH                          , gText_Item_Food_LargeFish_Description },
    /* 0xA3 */ { gText_Item_Food_ToastedRiceBall_Name       , false , 5   , -1 , ICON_FOOD_TOASTED_RICE_BALL                   , gText_Item_Food_ToastedRiceBall_Description },
    /* 0xA4 */ { gText_Item_Food_TempuraRice_Name           , false , 30  , -2 , ICON_FOOD_TEMPURA_RICE                        , gText_Item_Food_TempuraRice_Description },
    /* 0xA5 */ { gText_Item_Food_EggOverRice_Name           , false , 20  , -1 , ICON_FOOD_EGG_OVER_RICE_OR_EGG_BOWL           , gText_Item_Food_EggOverRice_Description },
    /* 0xA6 */ { gText_Item_Food_RiceGruel_Name             , false , 5   , -3 , ICON_FOOD_RICE_GRUEL                          , gText_Item_Food_RiceGruel_Description },
    /* 0xA7 */ { gText_Item_Food_Pancakes_Name              , false , 20  , -3 , ICON_FOOD_PANCAKES                            , gText_Item_Food_Pancakes_Description },
    /* 0xA8 */ { gText_Item_Food_FishSticks_Name            , false , 5   , -1 , ICON_FOOD_FISH_STICKS                         , gText_Item_Food_FishSticks_Description },
    /* 0xA9 */ { gText_Item_Food_CandiedPotato_Name         , false , 8   , -1 , ICON_FOOD_CANDIED_POTATO                      , gText_Item_Food_CandiedPotato_Description },
    /* 0xAA */ { gText_Item_Food_PotatoPancakes_Name        , false , 20  , -2 , ICON_FOOD_POTATO_PANCAKES_OR_CROQUETTE        , gText_Item_Food_PotatoPancakes_Description },
};

#include FOMT_TEXT_INCLUDE(item_3.cc)

ArticleInfo const gArticleInfo[] = {
    /* 0x00 */ { gText_Item_Article_MoonDropGrass_Name         , ICON_ARTICLE_FLOWER_MOON_DROP         , gText_Item_Article_MoonDropGrass_Description },
    /* 0x01 */ { gText_Item_Article_PinkCatGrass_Name          , ICON_ARTICLE_FLOWER_PINK_CAT          , gText_Item_Article_PinkCatGrass_Description },
    /* 0x02 */ { gText_Item_Article_BlueMagicGrass_Name        , ICON_ARTICLE_FLOWER_MAGIC_BLUE        , gText_Item_Article_BlueMagicGrass_Description },
    /* 0x03 */ { gText_Item_Article_RedMagicGrass_Name         , ICON_ARTICLE_FLOWER_MAGIC_RED         , gText_Item_Article_RedMagicGrass_Description },
    /* 0x04 */ { gText_Item_Article_ToyFlower_Name             , ICON_ARTICLE_FLOWER_TOY               , gText_Item_Article_ToyFlower_Description },
    /* 0x05 */ { gText_Item_Article_WoolS_Name                 , ICON_ARTICLE_WOOL_S                   , gText_Item_Article_WoolS_Description },
    /* 0x06 */ { gText_Item_Article_WoolM_Name                 , ICON_ARTICLE_WOOL_M                   , gText_Item_Article_WoolM_Description },
    /* 0x07 */ { gText_Item_Article_WoolL_Name                 , ICON_ARTICLE_WOOL_L                   , gText_Item_Article_WoolL_Description },
    /* 0x08 */ { gText_Item_Article_WoolG_Name                 , ICON_ARTICLE_WOOL_G                   , gText_Item_Article_WoolG_Description },
    /* 0x09 */ { gText_Item_Article_WoolP_Name                 , ICON_ARTICLE_WOOL_P                   , gText_Item_Article_WoolP_Description },
    /* 0x0A */ { gText_Item_Article_WoolX_Name                 , ICON_ARTICLE_WOOL_X                   , gText_Item_Article_WoolX_Description },
    /* 0x0B */ { gText_Item_Article_YarnS_Name                 , ICON_ARTICLE_YARN_S                   , gText_Item_Article_YarnS_Description },
    /* 0x0C */ { gText_Item_Article_YarnM_Name                 , ICON_ARTICLE_YARN_M                   , gText_Item_Article_YarnM_Description },
    /* 0x0D */ { gText_Item_Article_YarnL_Name                 , ICON_ARTICLE_YARN_L                   , gText_Item_Article_YarnL_Description },
    /* 0x0E */ { gText_Item_Article_YarnG_Name                 , ICON_ARTICLE_YARN_G                   , gText_Item_Article_YarnG_Description },
    /* 0x0F */ { gText_Item_Article_YarnP_Name                 , ICON_ARTICLE_YARN_P                   , gText_Item_Article_YarnP_Description },
    /* 0x10 */ { gText_Item_Article_YarnX_Name                 , ICON_ARTICLE_YARN_X                   , gText_Item_Article_YarnX_Description },
    /* 0x11 */ { gText_Item_Article_JunkOre_Name               , ICON_ARTICLE_JUNK_ORE                 , gText_Item_Article_JunkOre_Description },
    /* 0x12 */ { gText_Item_Article_Copper_Name                , ICON_ARTICLE_COPPER                   , gText_Item_Article_Copper_Description },
    /* 0x13 */ { gText_Item_Article_Silver_Name                , ICON_ARTICLE_SILVER                   , gText_Item_Article_Silver_Description },
    /* 0x14 */ { gText_Item_Article_Gold_Name                  , ICON_ARTICLE_GOLD                     , gText_Item_Article_Gold_Description },
    /* 0x15 */ { gText_Item_Article_Mystrile_Name              , ICON_ARTICLE_MYSTRILE                 , gText_Item_Article_Mystrile_Description },
    /* 0x16 */ { gText_Item_Article_Orichalc_Name              , ICON_ARTICLE_ORICHALC                 , gText_Item_Article_Orichalc_Description },
    /* 0x17 */ { gText_Item_Article_Adamantite_Name            , ICON_ARTICLE_ADAMANTITE               , gText_Item_Article_Adamantite_Description },
    /* 0x18 */ { gText_Item_Article_MoonStone_Name             , ICON_ARTICLE_MOON_STONE               , gText_Item_Article_MoonStone_Description },
    /* 0x19 */ { gText_Item_Article_SandRose_Name              , ICON_ARTICLE_SAND_ROSE                , gText_Item_Article_SandRose_Description },
    /* 0x1A */ { gText_Item_Article_PinkDiamond_Name           , ICON_ARTICLE_PINK_DIAMOND             , gText_Item_Article_PinkDiamond_Description },
    /* 0x1B */ { gText_Item_Article_Alexandrite_Name           , ICON_ARTICLE_ALEXANDRITE              , gText_Item_Article_Alexandrite_Description },
    /* 0x1C */ { gText_Item_Article_MythicStone_Name           , ICON_ARTICLE_MYTHIC_STONE             , gText_Item_Article_MythicStone_Description },
    /* 0x1D */ { gText_Item_Article_Diamond_Name               , ICON_ARTICLE_DIAMOND                  , gText_Item_Article_Diamond_Description },
    /* 0x1E */ { gText_Item_Article_Emerald_Name               , ICON_ARTICLE_EMERALD                  , gText_Item_Article_Emerald_Description },
    /* 0x1F */ { gText_Item_Article_Ruby_Name                  , ICON_ARTICLE_RUBY                     , gText_Item_Article_Ruby_Description },
    /* 0x20 */ { gText_Item_Article_Topaz_Name                 , ICON_ARTICLE_TOPAZ                    , gText_Item_Article_Topaz_Description },
    /* 0x21 */ { gText_Item_Article_Peridot_Name               , ICON_ARTICLE_PERIDOT                  , gText_Item_Article_Peridot_Description },
    /* 0x22 */ { gText_Item_Article_Fluorite_Name              , ICON_ARTICLE_FLUORITE                 , gText_Item_Article_Fluorite_Description },
    /* 0x23 */ { gText_Item_Article_Agate_Name                 , ICON_ARTICLE_AGATE                    , gText_Item_Article_Agate_Description },
    /* 0x24 */ { gText_Item_Article_Amethyst_Name              , ICON_ARTICLE_AMETHYST                 , gText_Item_Article_Amethyst_Description },
    /* 0x25 */ { gText_Item_Article_HarvestGoddessJewel_Name   , ICON_ARTICLE_HARVEST_GODDESS_JEWEL    , gText_Item_Article_HarvestGoddessJewel_Description },
    /* 0x26 */ { gText_Item_Article_KappaJewel_Name            , ICON_ARTICLE_KAPPA_JEWEL              , gText_Item_Article_KappaJewel_Description },
    /* 0x27 */ { gText_Item_Article_JewelOfTruth_Name          , ICON_ARTICLE_JEWEL_OF_TRUTH           , gText_Item_Article_JewelOfTruth_Description },
    /* 0x28 */ { gText_Item_Article_TheSpringSun_Name          , ICON_ARTICLE_SPRING_SUN               , gText_Item_Article_TheSpringSun_Description },
    /* 0x29 */ { gText_Item_Article_TheSummerSun_Name          , ICON_ARTICLE_SUMMER_SUN               , gText_Item_Article_TheSpringSun_Description },
    /* 0x2A */ { gText_Item_Article_TheAutumnSun_Name          , ICON_ARTICLE_AUTUMN_SUN               , gText_Item_Article_TheSpringSun_Description },
    /* 0x2B */ { gText_Item_Article_TheWinterSun_Name          , ICON_ARTICLE_WINTER_SUN               , gText_Item_Article_TheSpringSun_Description },
    /* 0x2C */ { gText_Item_Article_Bracelet_Name              , ICON_ARTICLE_BRACELET                 , gText_Item_Article_Bracelet_Description },
    /* 0x2D */ { gText_Item_Article_Necklace_Name              , ICON_ARTICLE_NECKLACE                 , gText_Item_Article_Necklace_Description },
    /* 0x2E */ { gText_Item_Article_Earrings_Name              , ICON_ARTICLE_EARRINGS                 , gText_Item_Article_Earrings_Description },
    /* 0x2F */ { gText_Item_Article_Broach_Name                , ICON_ARTICLE_BROOCH                   , gText_Item_Article_Broach_Description },
    /* 0x30 */ { gText_Item_Article_Weeds_Name                 , ICON_ARTICLE_WEEDS                    , gText_Item_Article_Weeds_Description },
    /* 0x31 */ { gText_Item_Article_Stones_Name                , ICON_ARTICLE_STONES                   , gText_Item_Article_Stones_Description },
    /* 0x32 */ { gText_Item_Article_Branches_Name              , ICON_ARTICLE_BRANCHES                 , gText_Item_Article_Branches_Description },
    /* 0x33 */ { gText_Item_Article_Lithograph_Name            , ICON_ARTICLE_LITHOGRAPH               , gText_Item_Article_Lithograph_Description },
    /* 0x34 */ { gText_Item_Article_MessageInABottle_Name      , ICON_ARTICLE_MESSAGE_IN_A_BOTTLE      , gText_Item_Article_MessageInABottle_Description },
    /* 0x35 */ { gText_Item_Article_Ball_Name                  , ICON_ARTICLE_BALL                     , gText_Item_Article_Ball_Description },
    /* 0x36 */ { gText_Item_Article_PirateTreasure_Name        , ICON_ARTICLE_PIRATE_TREASURE          , gText_Item_Article_PirateTreasure_Description },
    /* 0x37 */ { gText_Item_Article_FossilOfFish_Name          , ICON_ARTICLE_FOSSIL_OF_FISH           , gText_Item_Article_FossilOfFish_Description },
    /* 0x38 */ { gText_Item_Article_EmptyCan_Name              , ICON_ARTICLE_EMPTY_CAN                , gText_Item_Article_EmptyCan_Description },
    /* 0x39 */ { gText_Item_Article_Boots_Name                 , ICON_ARTICLE_BOOTS                    , gText_Item_Article_Boots_Description },
    /* 0x3A */ { gText_Item_Article_FishBones_Name             , ICON_ARTICLE_FISH_BONES               , gText_Item_Article_FishBones_Description },
    /* 0x3B */ { gText_Item_Article_VansFavorite_Name          , ICON_ARTICLE_VANS_FAVORITE            , gText_Item_Article_VansFavorite_Description },
    /* 0x3C */ { gText_Item_Article_TvChanger_Name             , ICON_ARTICLE_TV_CHANGER               , gText_Item_Article_TvChanger_Description },
    /* 0x3D */ { gText_Item_Article_ShoppingMaster_Name        , ICON_ARTICLE_SHOPPING_MASTER          , gText_Item_Article_ShoppingMaster_Description },
    /* 0x3E */ { gText_Item_Article_RiddleBook_Name            , ICON_ARTICLE_RIDDLE_BOOK              , gText_Item_Article_RiddleBook_Description },
    /* 0x3F */ { gText_Item_Article_GiftFromHarvestGoddess_Name, ICON_ARTICLE_GIFT_FROM_HARVEST_GODDESS, gText_Item_Article_GiftFromHarvestGoddess_Description },
    /* 0x40 */ { gText_Item_Article_Album1_Name                , ICON_ARTICLE_ALBUM_1                  , gText_Item_Article_Album1_Description },
    /* 0x41 */ { gText_Item_Article_Album2_Name                , ICON_ARTICLE_ALBUM_2                  , gText_Item_Article_Album2_Description },
    /* 0x42 */ { gText_Item_Article_Album3_Name                , ICON_ARTICLE_ALBUM_3                  , gText_Item_Article_Album3_Description },
    /* 0x43 */ { gText_Item_Article_Album4_Name                , ICON_ARTICLE_ALBUM_4                  , gText_Item_Article_Album4_Description },
    /* 0x44 */ { gText_Item_Article_Album5_Name                , ICON_ARTICLE_ALBUM_5                  , gText_Item_Article_Album5_Description },
    /* 0x45 */ { gText_Item_Article_Album6_Name                , ICON_ARTICLE_ALBUM_6                  , gText_Item_Article_Album6_Description },
    /* 0x46 */ { gText_Item_Article_Album7_Name                , ICON_ARTICLE_ALBUM_7                  , gText_Item_Article_Album7_Description },
    /* 0x47 */ { gText_Item_Article_Album8_Name                , ICON_ARTICLE_ALBUM_8                  , gText_Item_Article_Album8_Description },
    /* 0x48 */ { gText_Item_Article_Album9_Name                , ICON_ARTICLE_ALBUM_9                  , gText_Item_Article_Album9_Description },
    /* 0x49 */ { gText_Item_Article_Album10_Name               , ICON_ARTICLE_ALBUM_10                 , gText_Item_Article_Album10_Description },
    /* 0x4A */ { gText_Item_Article_RpsPrize_Name              , ICON_ARTICLE_RPS_PRIZE_90_WINS        , gText_Item_Article_RpsPrize90Wins_Description },
    /* 0x4B */ { gText_Item_Article_RpsPrize_Name              , ICON_ARTICLE_RPS_PRIZE_80_WINS        , gText_Item_Article_RpsPrize80Wins_Description },
    /* 0x4C */ { gText_Item_Article_RpsPrize_Name              , ICON_ARTICLE_RPS_PRIZE_70_WINS        , gText_Item_Article_RpsPrize70Wins_Description },
    /* 0x4D */ { gText_Item_Article_RpsPrize_Name              , ICON_ARTICLE_RPS_PRIZE_60_WINS        , gText_Item_Article_RpsPrize60Wins_Description },
    /* 0x4E */ { gText_Item_Article_AllAboutBgm_Name           , ICON_ARTICLE_ALL_ABOUT_BGM            , gText_Item_Article_AllAboutBgm_Description },
    /* 0x4F */ { gText_Item_Article_NewRecord1_Name            , ICON_ARTICLE_NEW_RECORD_1             , gText_Item_Article_NewRecord1_Description },
    /* 0x50 */ { gText_Item_Article_NewRecord1_Name            , ICON_ARTICLE_NEW_RECORD_2             , gText_Item_Article_NewRecord2_Description },
    /* 0x51 */ { gText_Item_Article_NewRecord1_Name            , ICON_ARTICLE_NEW_RECORD_3             , gText_Item_Article_NewRecord3_Description },
    /* 0x52 */ { gText_Item_Article_NewRecord1_Name            , ICON_ARTICLE_NEW_RECORD_4             , gText_Item_Article_NewRecord4_Description },
    /* 0x53 */ { gText_Item_Article_NewRecord1_Name            , ICON_ARTICLE_NEW_RECORD_5             , gText_Item_Article_NewRecord5_Description },
    /* 0x54 */ { gText_Item_Article_NextNumber_Name            , ICON_ARTICLE_NEXT_NUMBER              , gText_Item_Article_NextNumber_Description },
    /* 0x55 */ { gText_Item_Article_AllAboutLetters_Name       , ICON_ARTICLE_ALL_ABOUT_LETTERS        , gText_Item_Article_AllAboutLetters_Description },
    /* 0x56 */ { gText_Item_Article_Perfume_Name               , ICON_ARTICLE_PERFUME                  , gText_Item_Article_Perfume_Description },
    /* 0x57 */ { gText_Item_Article_Photo_Name                 , ICON_ARTICLE_PHOTO                    , gText_Item_Article_Photo_Description },
    /* 0x58 */ { gText_Item_Article_AllAboutBooks_Name         , ICON_ARTICLE_ALL_ABOUT_BOOKS          , gText_Item_Article_AllAboutBooks_Description },
    /* 0x59 */ { gText_Item_Article_Invitation_Name            , ICON_ARTICLE_INVITATION               , gText_Item_Article_Invitation_Description },
    /* 0x5A */ { gText_Item_Article_Dress_Name                 , ICON_ARTICLE_DRESS                    , gText_Item_Article_Dress_Description },
    /* 0x5B */ { gText_Item_Article_FacialPack_Name            , ICON_ARTICLE_FACIAL_PACK              , gText_Item_Article_FacialPack_Description },
    /* 0x5C */ { gText_Item_Article_SkinLotion_Name            , ICON_ARTICLE_SKIN_LOTION              , gText_Item_Article_SkinLotion_Description },
    /* 0x5D */ { gText_Item_Article_Sunblock_Name              , ICON_ARTICLE_SUNBLOCK                 , gText_Item_Article_Sunblock_Description },
    /* 0x5E */ { gText_Item_Article_Lumber_Name                , ICON_ARTICLE_LUMBER                   , gText_Item_Article_Lumber_Description },
    /* 0x5F */ { gText_Item_Article_GoldenLumber_Name          , ICON_ARTICLE_GOLDEN_LUMBER            , gText_Item_Article_GoldenLumber_Description },
    /* 0x60 */ { gText_Item_Article_AnimalFodder_Name          , ICON_ARTICLE_ANIMAL_FODDER            , gText_Item_Article_AnimalFodder_Description },
    /* 0x61 */ { gText_Item_Article_ChickenFeed_Name           , ICON_ARTICLE_CHICKEN_FEED             , gText_Item_Article_ChickenFeed_Description },
    /* 0x62 */ { gText_Item_Article_RpsMasterQualification_Name, ICON_ARTICLE_RPS_MASTER_QUALIFICATION , gText_Item_Article_RpsMasterQualification_Description },
    /* 0x63 */ { gText_Item_Article_Frisbee_Name               , ICON_ARTICLE_FRISBEE                  , gText_Item_Article_Frisbee_Description },
    /* 0x64 */ { gText_Item_Article_RicksWatch_Name            , ICON_ARTICLE_RICKS_WATCH              , gText_Item_Article_RicksWatch_Description },
    /* 0x65 */ { gText_Item_Article_KaisLuckyCharm_Name        , ICON_ARTICLE_KAIS_LUCKY_CHARM         , gText_Item_Article_KaisLuckyCharm_Description },
    /* 0x66 */ { gText_Item_Article_CliffsNecklace_Name        , ICON_ARTICLE_CLIFFS_NECKLACE          , gText_Item_Article_CliffsNecklace_Description },
    /* 0x67 */ { gText_Item_Article_GraysBrooch_Name           , ICON_ARTICLE_GRAYS_BROOCH             , gText_Item_Article_GraysBrooch_Description },
    /* 0x68 */ { gText_Item_Article_DoctorsGoodies_Name        , ICON_ARTICLE_DOCTORS_GOODIES          , gText_Item_Article_DoctorsGoodies_Description },
    /* 0x69 */ { gText_Item_Article_MysteryTicket_Name         , ICON_ARTICLE_MYSTERY_TICKET           , gText_Item_Article_MysteryTicket_Description },
};

ProductInfo const gProductInfo[] = {
    /* 0x00 */ { 60    , ProductInfo::KIND_FOOD   , ITEM_FOOD_TURNIP },
    /* 0x01 */ { 80    , ProductInfo::KIND_FOOD   , ITEM_FOOD_POTATO },
    /* 0x02 */ { 60    , ProductInfo::KIND_FOOD   , ITEM_FOOD_CUCUMBER },
    /* 0x03 */ { 250   , ProductInfo::KIND_FOOD   , ITEM_FOOD_CABBAGE },
    /* 0x04 */ { 30    , ProductInfo::KIND_FOOD   , ITEM_FOOD_STRAWBERRY },
    /* 0x05 */ { 60    , ProductInfo::KIND_FOOD   , ITEM_FOOD_TOMATO },
    /* 0x06 */ { 100   , ProductInfo::KIND_FOOD   , ITEM_FOOD_CORN },
    /* 0x07 */ { 80    , ProductInfo::KIND_FOOD   , ITEM_FOOD_ONION },
    /* 0x08 */ { 500   , ProductInfo::KIND_FOOD   , ITEM_FOOD_PINEAPPLE },
    /* 0x09 */ { 250   , ProductInfo::KIND_FOOD   , ITEM_FOOD_PUMPKIN },
    /* 0x0A */ { 80    , ProductInfo::KIND_FOOD   , ITEM_FOOD_EGGPLANT },
    /* 0x0B */ { 120   , ProductInfo::KIND_FOOD   , ITEM_FOOD_CARROT },
    /* 0x0C */ { 120   , ProductInfo::KIND_FOOD   , ITEM_FOOD_SWEET_POTATO },
    /* 0x0D */ { 40    , ProductInfo::KIND_FOOD   , ITEM_FOOD_GREEN_PEPPER },
    /* 0x0E */ { 80    , ProductInfo::KIND_FOOD   , ITEM_FOOD_SPINACH },
    /* 0x0F */ { 50    , ProductInfo::KIND_FOOD   , ITEM_FOOD_REGULAR_QUALITY_EGG },
    /* 0x10 */ { 60    , ProductInfo::KIND_FOOD   , ITEM_FOOD_GOOD_QUALITY_EGG },
    /* 0x11 */ { 80    , ProductInfo::KIND_FOOD   , ITEM_FOOD_HIGH_QUALITY_EGG },
    /* 0x12 */ { 100   , ProductInfo::KIND_FOOD   , ITEM_FOOD_GOLDEN_EGG },
    /* 0x13 */ { 180   , ProductInfo::KIND_FOOD   , ITEM_FOOD_P_EGG },
    /* 0x14 */ { 350   , ProductInfo::KIND_FOOD   , ITEM_FOOD_X_EGG },
    /* 0x15 */ { 80    , ProductInfo::KIND_FOOD   , ITEM_FOOD_SPA_BOILED_EGG },
    /* 0x16 */ { 100   , ProductInfo::KIND_FOOD   , ITEM_FOOD_MAYONNAISE_S },
    /* 0x17 */ { 150   , ProductInfo::KIND_FOOD   , ITEM_FOOD_MAYONNAISE_M },
    /* 0x18 */ { 200   , ProductInfo::KIND_FOOD   , ITEM_FOOD_MAYONNAISE_L },
    /* 0x19 */ { 300   , ProductInfo::KIND_FOOD   , ITEM_FOOD_MAYONNAISE_G },
    /* 0x1A */ { 450   , ProductInfo::KIND_FOOD   , ITEM_FOOD_MAYONNAISE_P },
    /* 0x1B */ { 800   , ProductInfo::KIND_FOOD   , ITEM_FOOD_MAYONNAISE_X },
    /* 0x1C */ { 100   , ProductInfo::KIND_FOOD   , ITEM_FOOD_MILK_S },
    /* 0x1D */ { 150   , ProductInfo::KIND_FOOD   , ITEM_FOOD_MILK_M },
    /* 0x1E */ { 200   , ProductInfo::KIND_FOOD   , ITEM_FOOD_MILK_L },
    /* 0x1F */ { 300   , ProductInfo::KIND_FOOD   , ITEM_FOOD_MILK_G },
    /* 0x20 */ { 500   , ProductInfo::KIND_FOOD   , ITEM_FOOD_MILK_P },
    /* 0x21 */ { 800   , ProductInfo::KIND_FOOD   , ITEM_FOOD_MILK_X },
    /* 0x22 */ { 300   , ProductInfo::KIND_FOOD   , ITEM_FOOD_CHEESE_S },
    /* 0x23 */ { 400   , ProductInfo::KIND_FOOD   , ITEM_FOOD_CHEESE_M },
    /* 0x24 */ { 500   , ProductInfo::KIND_FOOD   , ITEM_FOOD_CHEESE_L },
    /* 0x25 */ { 600   , ProductInfo::KIND_FOOD   , ITEM_FOOD_CHEESE_G },
    /* 0x26 */ { 750   , ProductInfo::KIND_FOOD   , ITEM_FOOD_CHEESE_P },
    /* 0x27 */ { 1500  , ProductInfo::KIND_FOOD   , ITEM_FOOD_CHEESE_X },
    /* 0x28 */ { 50    , ProductInfo::KIND_FOOD   , ITEM_FOOD_APPLE },
    /* 0x29 */ { 50    , ProductInfo::KIND_FOOD   , ITEM_FOOD_SUGDW_APPLE },
    /* 0x2A */ { 50    , ProductInfo::KIND_FOOD   , ITEM_FOOD_HMSGB_APPLE },
    /* 0x2B */ { 50    , ProductInfo::KIND_FOOD   , ITEM_FOOD_AEPFE_APPLE },
    /* 0x2C */ { 50    , ProductInfo::KIND_FOOD   , ITEM_FOOD_HONEY },
    /* 0x2D */ { 50    , ProductInfo::KIND_FOOD   , ITEM_FOOD_BAMBOO_SHOOT },
    /* 0x2E */ { 50    , ProductInfo::KIND_FOOD   , ITEM_FOOD_WILD_GRAPES },
    /* 0x2F */ { 70    , ProductInfo::KIND_FOOD   , ITEM_FOOD_MUSHROOM },
    /* 0x30 */ { 100   , ProductInfo::KIND_FOOD   , ITEM_FOOD_POISONOUS_MUSHROOM },
    /* 0x31 */ { 500   , ProductInfo::KIND_FOOD   , ITEM_FOOD_TRUFFLE },
    /* 0x32 */ { 100   , ProductInfo::KIND_FOOD   , ITEM_FOOD_BLUE_GRASS },
    /* 0x33 */ { 100   , ProductInfo::KIND_FOOD   , ITEM_FOOD_GREEN_GRASS },
    /* 0x34 */ { 110   , ProductInfo::KIND_FOOD   , ITEM_FOOD_RED_GRASS },
    /* 0x35 */ { 120   , ProductInfo::KIND_FOOD   , ITEM_FOOD_YELLOW_GRASS },
    /* 0x36 */ { 100   , ProductInfo::KIND_FOOD   , ITEM_FOOD_ORANGE_GRASS },
    /* 0x37 */ { 120   , ProductInfo::KIND_FOOD   , ITEM_FOOD_PURPLE_GRASS },
    /* 0x38 */ { 100   , ProductInfo::KIND_FOOD   , ITEM_FOOD_INDIGO_GRASS },
    /* 0x39 */ { 10    , ProductInfo::KIND_FOOD   , ITEM_FOOD_BLACK_GRASS },
    /* 0x3A */ { 150   , ProductInfo::KIND_FOOD   , ITEM_FOOD_WHITE_GRASS },
    /* 0x3B */ { 100   , ProductInfo::KIND_FOOD   , ITEM_FOOD_CHOCOLATE },
    /* 0x3C */ { 1000  , ProductInfo::KIND_FOOD   , ITEM_FOOD_RELAX_TEA_LEAVES },
    // Regional product-price difference -- BUG (JP product-price data): the
    // JP v0 baseline swaps the small- and large-fish prices (200/50); documented
    // JP values and the US table use 50/200.  Preserve the erroneous JP values
    // for byte-exact reconstruction.
    /* 0x3D */ { 50    , ProductInfo::KIND_FOOD   , ITEM_FOOD_SMALL_FISH },
    /* 0x3E */ { 120   , ProductInfo::KIND_FOOD   , ITEM_FOOD_MEDIUM_FISH },
    /* 0x3F */ { 200   , ProductInfo::KIND_FOOD   , ITEM_FOOD_LARGE_FISH },
    /* 0x40 */ { 10000 , ProductInfo::KIND_ARTICLE, ITEM_ARTICLE_PIRATE_TREASURE },
    /* 0x41 */ { 5000  , ProductInfo::KIND_ARTICLE, ITEM_ARTICLE_FOSSIL_OF_FISH },
    /* 0x42 */ { 200   , ProductInfo::KIND_ARTICLE, ITEM_ARTICLE_FLOWER_MAGIC_RED },
    /* 0x43 */ { 100   , ProductInfo::KIND_ARTICLE, ITEM_ARTICLE_WOOL_S },
    /* 0x44 */ { 400   , ProductInfo::KIND_ARTICLE, ITEM_ARTICLE_WOOL_M },
    /* 0x45 */ { 500   , ProductInfo::KIND_ARTICLE, ITEM_ARTICLE_WOOL_L },
    /* 0x46 */ { 600   , ProductInfo::KIND_ARTICLE, ITEM_ARTICLE_WOOL_G },
    /* 0x47 */ { 1000  , ProductInfo::KIND_ARTICLE, ITEM_ARTICLE_WOOL_P },
    /* 0x48 */ { 2000  , ProductInfo::KIND_ARTICLE, ITEM_ARTICLE_WOOL_X },
    /* 0x49 */ { 300   , ProductInfo::KIND_ARTICLE, ITEM_ARTICLE_YARN_S },
    /* 0x4A */ { 700   , ProductInfo::KIND_ARTICLE, ITEM_ARTICLE_YARN_M },
    /* 0x4B */ { 800   , ProductInfo::KIND_ARTICLE, ITEM_ARTICLE_YARN_L },
    /* 0x4C */ { 1000  , ProductInfo::KIND_ARTICLE, ITEM_ARTICLE_YARN_G },
    /* 0x4D */ { 1500  , ProductInfo::KIND_ARTICLE, ITEM_ARTICLE_YARN_P },
    /* 0x4E */ { 4000  , ProductInfo::KIND_ARTICLE, ITEM_ARTICLE_YARN_X },
    /* 0x4F */ { 2000  , ProductInfo::KIND_ARTICLE, ITEM_ARTICLE_BRACELET },
    /* 0x50 */ { 2000  , ProductInfo::KIND_ARTICLE, ITEM_ARTICLE_NECKLACE },
    /* 0x51 */ { 2000  , ProductInfo::KIND_ARTICLE, ITEM_ARTICLE_EARRINGS },
    /* 0x52 */ { 2000  , ProductInfo::KIND_ARTICLE, ITEM_ARTICLE_BROOCH },
    /* 0x53 */ { 1     , ProductInfo::KIND_ARTICLE, ITEM_ARTICLE_JUNK_ORE },
    /* 0x54 */ { 15    , ProductInfo::KIND_ARTICLE, ITEM_ARTICLE_COPPER },
    /* 0x55 */ { 20    , ProductInfo::KIND_ARTICLE, ITEM_ARTICLE_SILVER },
    /* 0x56 */ { 25    , ProductInfo::KIND_ARTICLE, ITEM_ARTICLE_GOLD },
    /* 0x57 */ { 40    , ProductInfo::KIND_ARTICLE, ITEM_ARTICLE_MYSTRILE },
    /* 0x58 */ { 50    , ProductInfo::KIND_ARTICLE, ITEM_ARTICLE_ORICHALC },
    /* 0x59 */ { 50    , ProductInfo::KIND_ARTICLE, ITEM_ARTICLE_ADAMANTITE },
    /* 0x5A */ { 20000 , ProductInfo::KIND_ARTICLE, ITEM_ARTICLE_MYTHIC_STONE },
    /* 0x5B */ { 10000 , ProductInfo::KIND_ARTICLE, ITEM_ARTICLE_PINK_DIAMOND },
    /* 0x5C */ { 10000 , ProductInfo::KIND_ARTICLE, ITEM_ARTICLE_ALEXANDRITE },
    /* 0x5D */ { 55    , ProductInfo::KIND_ARTICLE, ITEM_ARTICLE_MOON_STONE },
    /* 0x5E */ { 60    , ProductInfo::KIND_ARTICLE, ITEM_ARTICLE_SAND_ROSE },
    /* 0x5F */ { 100   , ProductInfo::KIND_ARTICLE, ITEM_ARTICLE_DIAMOND },
    /* 0x60 */ { 80    , ProductInfo::KIND_ARTICLE, ITEM_ARTICLE_EMERALD },
    /* 0x61 */ { 75    , ProductInfo::KIND_ARTICLE, ITEM_ARTICLE_RUBY },
    /* 0x62 */ { 70    , ProductInfo::KIND_ARTICLE, ITEM_ARTICLE_TOPAZ },
    /* 0x63 */ { 68    , ProductInfo::KIND_ARTICLE, ITEM_ARTICLE_PERIDOT },
    /* 0x64 */ { 65    , ProductInfo::KIND_ARTICLE, ITEM_ARTICLE_FLUORITE },
    /* 0x65 */ { 62    , ProductInfo::KIND_ARTICLE, ITEM_ARTICLE_AGATE },
    /* 0x66 */ { 60    , ProductInfo::KIND_ARTICLE, ITEM_ARTICLE_AMETHYST },
};
