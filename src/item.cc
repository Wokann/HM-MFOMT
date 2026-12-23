#include "constants/articles.h"
#include "constants/food.h"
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

    // TODO: icon id constants
    return 468; // Turnip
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

    // TODO: icon id constants
    return 439; // Stones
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

    return 468; // Turnip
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
    /* 0x00 */ { gText_Item_Tool_IronSickle_Name          , 413 , gText_Item_Tool_IronSickle_Description },
    /* 0x01 */ { gText_Item_Tool_CopperSickle_Name        , 414 , gText_Item_Tool_CopperSickle_Description },
    /* 0x02 */ { gText_Item_Tool_SilverSickle_Name        , 415 , gText_Item_Tool_SilverSickle_Description },
    /* 0x03 */ { gText_Item_Tool_GoldSickle_Name          , 416 , gText_Item_Tool_GoldSickle_Description },
    /* 0x04 */ { gText_Item_Tool_MystrileSickle_Name      , 417 , gText_Item_Tool_MystrileSickle_Description },
    /* 0x05 */ { gText_Item_Tool_CursedSickle_Name        , 419 , gText_Item_Tool_CursedSickle_Description },
    /* 0x06 */ { gText_Item_Tool_BlessedSickle_Name       , 418 , gText_Item_Tool_BlessedSickle_Description },
    /* 0x07 */ { gText_Item_Tool_MythicSickle_Name        , 420 , gText_Item_Tool_MythicSickle_Description },
    /* 0x08 */ { gText_Item_Tool_IronHoe_Name             , 237 , gText_Item_Tool_IronHoe_Description },
    /* 0x09 */ { gText_Item_Tool_CopperHoe_Name           , 238 , gText_Item_Tool_CopperHoe_Description },
    /* 0x0A */ { gText_Item_Tool_SilverHoe_Name           , 239 , gText_Item_Tool_SilverHoe_Description },
    /* 0x0B */ { gText_Item_Tool_GoldHoe_Name             , 240 , gText_Item_Tool_GoldHoe_Description },
    /* 0x0C */ { gText_Item_Tool_MystrileHoe_Name         , 241 , gText_Item_Tool_MystrileHoe_Description },
    /* 0x0D */ { gText_Item_Tool_CursedHoe_Name           , 243 , gText_Item_Tool_CursedHoe_Description },
    /* 0x0E */ { gText_Item_Tool_BlessedHoe_Name          , 242 , gText_Item_Tool_BlessedHoe_Description },
    /* 0x0F */ { gText_Item_Tool_MythicHoe_Name           , 244 , gText_Item_Tool_MythicHoe_Description },
    /* 0x10 */ { gText_Item_Tool_IronAxe_Name             , 13  , gText_Item_Tool_IronAxe_Description },
    /* 0x11 */ { gText_Item_Tool_CopperAxe_Name           , 14  , gText_Item_Tool_CopperAxe_Description },
    /* 0x12 */ { gText_Item_Tool_SilverAxe_Name           , 15  , gText_Item_Tool_SilverAxe_Description },
    /* 0x13 */ { gText_Item_Tool_GoldAxe_Name             , 16  , gText_Item_Tool_GoldAxe_Description },
    /* 0x14 */ { gText_Item_Tool_MystrileAxe_Name         , 17  , gText_Item_Tool_MystrileAxe_Description },
    /* 0x15 */ { gText_Item_Tool_CursedAxe_Name           , 19  , gText_Item_Tool_CursedAxe_Description },
    /* 0x16 */ { gText_Item_Tool_BlessedAxe_Name          , 18  , gText_Item_Tool_BlessedAxe_Description },
    /* 0x17 */ { gText_Item_Tool_MythicAxe_Name           , 20  , gText_Item_Tool_MythicAxe_Description },
    /* 0x18 */ { gText_Item_Tool_IronHammer_Name          , 226 , gText_Item_Tool_IronHammer_Description },
    /* 0x19 */ { gText_Item_Tool_CopperHammer_Name        , 227 , gText_Item_Tool_CopperHammer_Description },
    /* 0x1A */ { gText_Item_Tool_SilverHammer_Name        , 228 , gText_Item_Tool_SilverHammer_Description },
    /* 0x1B */ { gText_Item_Tool_GoldHammer_Name          , 229 , gText_Item_Tool_GoldHammer_Description },
    /* 0x1C */ { gText_Item_Tool_MystrileHammer_Name      , 230 , gText_Item_Tool_MystrileHammer_Description },
    /* 0x1D */ { gText_Item_Tool_CursedHammer_Name        , 232 , gText_Item_Tool_CursedHammer_Description },
    /* 0x1E */ { gText_Item_Tool_BlessedHammer_Name       , 231 , gText_Item_Tool_BlessedHammer_Description },
    /* 0x1F */ { gText_Item_Tool_MythicHammer_Name        , 233 , gText_Item_Tool_MythicHammer_Description },
    /* 0x20 */ { gText_Item_Tool_WateringCan_Name         , 473 , gText_Item_Tool_WateringCan_Description },
    /* 0x21 */ { gText_Item_Tool_CopperWateringCan_Name   , 474 , gText_Item_Tool_CopperWateringCan_Description },
    /* 0x22 */ { gText_Item_Tool_SilverWateringCan_Name   , 475 , gText_Item_Tool_SilverWateringCan_Description },
    /* 0x23 */ { gText_Item_Tool_GoldWateringCan_Name     , 476 , gText_Item_Tool_GoldWateringCan_Description },
    /* 0x24 */ { gText_Item_Tool_MystrileWateringCan_Name , 477 , gText_Item_Tool_MystrileWateringCan_Description },
    /* 0x25 */ { gText_Item_Tool_CursedWateringCan_Name   , 479 , gText_Item_Tool_CursedWateringCan_Description },
    /* 0x26 */ { gText_Item_Tool_BlessedWateringCan_Name  , 478 , gText_Item_Tool_BlessedWateringCan_Description },
    /* 0x27 */ { gText_Item_Tool_MythicWateringCan_Name   , 480 , gText_Item_Tool_MythicWateringCan_Description },
    /* 0x28 */ { gText_Item_Tool_FishingRod_Name          , 151 , gText_Item_Tool_FishingRod_Description },
    /* 0x29 */ { gText_Item_Tool_CopperFishingRod_Name    , 152 , gText_Item_Tool_CopperFishingRod_Description },
    /* 0x2A */ { gText_Item_Tool_SilverFishingRod_Name    , 153 , gText_Item_Tool_SilverFishingRod_Description },
    /* 0x2B */ { gText_Item_Tool_GoldFishingRod_Name      , 154 , gText_Item_Tool_GoldFishingRod_Description },
    /* 0x2C */ { gText_Item_Tool_MystrileFishingRod_Name  , 155 , gText_Item_Tool_MystrileFishingRod_Description },
    /* 0x2D */ { gText_Item_Tool_CursedFishingRod_Name    , 157 , gText_Item_Tool_CursedFishingRod_Description },
    /* 0x2E */ { gText_Item_Tool_BlessedFishingRod_Name   , 156 , gText_Item_Tool_BlessedFishingRod_Description },
    /* 0x2F */ { gText_Item_Tool_MythicFishingRod_Name    , 158 , gText_Item_Tool_MythicFishingRod_Description },
    /* 0x30 */ { gText_Item_Tool_CowMiraclePotion_Name    , 91  , gText_Item_Tool_CowMiraclePotion_Description },
    /* 0x31 */ { gText_Item_Tool_SheepMiraclePotion_Name  , 412 , gText_Item_Tool_SheepMiraclePotion_Description },
    /* 0x32 */ { gText_Item_Tool_TurnipSeeds_Name         , 469 , gText_Item_Tool_TurnipSeeds_Description },
    /* 0x33 */ { gText_Item_Tool_PotatoSeeds_Name         , 352 , gText_Item_Tool_PotatoSeeds_Description },
    /* 0x34 */ { gText_Item_Tool_CucumberSeeds_Name       , 116 , gText_Item_Tool_CucumberSeeds_Description },
    /* 0x35 */ { gText_Item_Tool_StrawberrySeeds_Name     , 444 , gText_Item_Tool_StrawberrySeeds_Description },
    /* 0x36 */ { gText_Item_Tool_CabbageSeeds_Name        , 85  , gText_Item_Tool_CabbageSeeds_Description },
    /* 0x37 */ { gText_Item_Tool_TomatoSeeds_Name         , 461 , gText_Item_Tool_TomatoSeeds_Description },
    /* 0x38 */ { gText_Item_Tool_CornSeeds_Name           , 113 , gText_Item_Tool_CornSeeds_Description },
    /* 0x39 */ { gText_Item_Tool_OnionSeeds_Name          , 324 , gText_Item_Tool_OnionSeeds_Description },
    /* 0x3A */ { gText_Item_Tool_PumpkinSeeds_Name        , 360 , gText_Item_Tool_PumpkinSeeds_Description },
    /* 0x3B */ { gText_Item_Tool_PineappleSeeds_Name      , 339 , gText_Item_Tool_PineappleSeeds_Description },
    /* 0x3C */ { gText_Item_Tool_EggplantSeeds_Name       , 137 , gText_Item_Tool_EggplantSeeds_Description },
    /* 0x3D */ { gText_Item_Tool_CarrotSeeds_Name         , 90  , gText_Item_Tool_CarrotSeeds_Description },
    /* 0x3E */ { gText_Item_Tool_SweetPotatoSeeds_Name    , 451 , gText_Item_Tool_SweetPotatoSeeds_Description },
    /* 0x3F */ { gText_Item_Tool_SpinachSeeds_Name        , 435 , gText_Item_Tool_SpinachSeeds_Description },
    /* 0x40 */ { gText_Item_Tool_GreenPepperSeeds_Name    , 222 , gText_Item_Tool_GreenPepperSeeds_Description },
    /* 0x41 */ { gText_Item_Tool_GrassSeeds_Name          , 218 , gText_Item_Tool_GrassSeeds_Description },
    /* 0x42 */ { gText_Item_Tool_MoonDropSeeds_Name       , 309 , gText_Item_Tool_MoonDropSeeds_Description },
    /* 0x43 */ { gText_Item_Tool_PinkCatSeeds_Name        , 343 , gText_Item_Tool_PinkCatSeeds_Description },
    /* 0x44 */ { gText_Item_Tool_MagicSeeds_Name          , 280 , gText_Item_Tool_MagicSeeds_Description },
    /* 0x45 */ { gText_Item_Tool_ToyFlowerSeeds_Name      , 465 , gText_Item_Tool_ToyFlowerSeeds_Description },
    /* 0x46 */ { gText_Item_Tool_Brush_Name               , 80  , gText_Item_Tool_Brush_Description },
    /* 0x47 */ { gText_Item_Tool_Milker_Name              , 298 , gText_Item_Tool_Milker_Description },
    /* 0x48 */ { gText_Item_Tool_Clipper_Name             , 225 , gText_Item_Tool_Clipper_Description },
    /* 0x49 */ { gText_Item_Tool_Bell_Name                , 59  , gText_Item_Tool_Bell_Description },
    /* 0x4A */ { gText_Item_Tool_AnimalMedicine_Name      , 6   , gText_Item_Tool_AnimalMedicine_Description },
    /* 0x4B */ { gText_Item_Tool_BlueFeather_Name         , 67  , gText_Item_Tool_BlueFeather_Description },
    /* 0x4C */ { gText_Item_Tool_Pedometer_Name           , 332 , gText_Item_Tool_Pedometer_Description },
    /* 0x4D */ { gText_Item_Tool_TeleportStone_Name       , 168 , gText_Item_Tool_TeleportStone_Description },
    /* 0x4E */ { gText_Item_Tool_GemOfTheGoddess_Name     , 211 , gText_Item_Tool_GemOfTheGoddess_Description },
    /* 0x4F */ { gText_Item_Tool_GemOfTheKappa_Name       , 265 , gText_Item_Tool_GemOfTheKappa_Description },
    /* 0x50 */ { gText_Item_Tool_GemOfTruth_Name          , 467 , gText_Item_Tool_GemOfTruth_Description },
};

#include FOMT_TEXT_INCLUDE(item_2.cc)

FoodInfo const gFoodInfo[] = {
    /* 0x00 */ { gText_Item_Food_Turnip_Name                , false , 3   , -1 , 468, gText_Item_Food_Turnip_Description },
    /* 0x01 */ { gText_Item_Food_Potato_Name                , false , 3   , -1 , 351, gText_Item_Food_Potato_Description },
    /* 0x02 */ { gText_Item_Food_Cucumber_Name              , false , 4   , -1 , 115, gText_Item_Food_Cucumber_Description },
    /* 0x03 */ { gText_Item_Food_Strawberry_Name            , false , 5   , -2 , 441, gText_Item_Food_Strawberry_Description },
    /* 0x04 */ { gText_Item_Food_Cabbage_Name               , false , 3   , -1 , 84 , gText_Item_Food_Cabbage_Description },
    /* 0x05 */ { gText_Item_Food_Tomato_Name                , false , 4   , -1 , 459, gText_Item_Food_Tomato_Description },
    /* 0x06 */ { gText_Item_Food_Corn_Name                  , false , 3   , -1 , 111, gText_Item_Food_Corn_Description },
    /* 0x07 */ { gText_Item_Food_Onion_Name                 , false , 3   , -1 , 323, gText_Item_Food_Onion_Description },
    /* 0x08 */ { gText_Item_Food_Pumpkin_Name               , false , 3   , -1 , 358, gText_Item_Food_Pumpkin_Description },
    /* 0x09 */ { gText_Item_Food_Pineapple_Name             , false , 5   , -2 , 338, gText_Item_Food_Pineapple_Description },
    /* 0x0A */ { gText_Item_Food_Eggplant_Name              , false , 3   , -1 , 135, gText_Item_Food_Eggplant_Description },
    /* 0x0B */ { gText_Item_Food_Carrot_Name                , false , 4   , -1 , 89 , gText_Item_Food_Carrot_Description },
    /* 0x0C */ { gText_Item_Food_SweetPotato_Name           , false , 3   , -1 , 450, gText_Item_Food_SweetPotato_Description },
    /* 0x0D */ { gText_Item_Food_Spinach_Name               , false , 3   , -1 , 434, gText_Item_Food_Spinach_Description },
    /* 0x0E */ { gText_Item_Food_GreenPepper_Name           , false , 3   , -1 , 221, gText_Item_Food_GreenPepper_Description },
    /* 0x0F */ { gText_Item_Food_RegularQualityEgg_Name     , false , 3   , -1 , 128, gText_Item_Food_RegularQualityEgg_Description },
    /* 0x10 */ { gText_Item_Food_GoodQualityEgg_Name        , false , 3   , -1 , 129, gText_Item_Food_GoodQualityEgg_Description },
    /* 0x11 */ { gText_Item_Food_HighQualityEgg_Name        , false , 3   , -1 , 130, gText_Item_Food_HighQualityEgg_Description },
    /* 0x12 */ { gText_Item_Food_GoldenEgg_Name             , false , 4   , -2 , 131, gText_Item_Food_GoldenEgg_Description },
    /* 0x13 */ { gText_Item_Food_PEgg_Name                  , false , 5   , -3 , 132, gText_Item_Food_PEgg_Description },
    /* 0x14 */ { gText_Item_Food_XEgg_Name                  , false , 6   , -4 , 133, gText_Item_Food_XEgg_Description },
    /* 0x15 */ { gText_Item_Food_SpaboiledEgg_Name          , false , 4   , -2 , 134, gText_Item_Food_SpaboiledEgg_Description },
    /* 0x16 */ { gText_Item_Food_MayonnaiseS_Name           , false , 1   , -1 , 288, gText_Item_Food_MayonnaiseS_Description },
    /* 0x17 */ { gText_Item_Food_MayonnaiseM_Name           , false , 2   , -1 , 289, gText_Item_Food_MayonnaiseM_Description },
    /* 0x18 */ { gText_Item_Food_MayonnaiseL_Name           , false , 3   , -1 , 290, gText_Item_Food_MayonnaiseL_Description },
    /* 0x19 */ { gText_Item_Food_MayonnaiseG_Name           , false , 4   , -2 , 291, gText_Item_Food_MayonnaiseG_Description },
    /* 0x1A */ { gText_Item_Food_MayonnaiseP_Name           , false , 5   , -3 , 292, gText_Item_Food_MayonnaiseP_Description },
    /* 0x1B */ { gText_Item_Food_MayonnaiseX_Name           , false , 6   , -3 , 293, gText_Item_Food_MayonnaiseX_Description },
    /* 0x1C */ { gText_Item_Food_MilkS_Name                 , true  , 2   , -2 , 300, gText_Item_Food_MilkS_Description },
    /* 0x1D */ { gText_Item_Food_MilkM_Name                 , true  , 3   , -2 , 297, gText_Item_Food_MilkM_Description },
    /* 0x1E */ { gText_Item_Food_MilkL_Name                 , true  , 4   , -2 , 296, gText_Item_Food_MilkL_Description },
    /* 0x1F */ { gText_Item_Food_MilkG_Name                 , true  , 5   , -3 , 295, gText_Item_Food_MilkG_Description },
    /* 0x20 */ { gText_Item_Food_MilkP_Name                 , true  , 6   , -4 , 299, gText_Item_Food_MilkP_Description },
    /* 0x21 */ { gText_Item_Food_MilkX_Name                 , true  , 7   , -5 , 301, gText_Item_Food_MilkX_Description },
    /* 0x22 */ { gText_Item_Food_CheeseS_Name               , false , 5   , -1 , 92 , gText_Item_Food_CheeseS_Description },
    /* 0x23 */ { gText_Item_Food_CheeseM_Name               , false , 6   , -1 , 93 , gText_Item_Food_CheeseM_Description },
    /* 0x24 */ { gText_Item_Food_CheeseL_Name               , false , 7   , -1 , 94 , gText_Item_Food_CheeseL_Description },
    /* 0x25 */ { gText_Item_Food_CheeseG_Name               , false , 8   , -2 , 95 , gText_Item_Food_CheeseG_Description },
    /* 0x26 */ { gText_Item_Food_CheeseP_Name               , false , 9   , -3 , 96 , gText_Item_Food_CheeseP_Description },
    /* 0x27 */ { gText_Item_Food_CheeseX_Name               , false , 10  , -4 , 97 , gText_Item_Food_CheeseX_Description },
    /* 0x28 */ { gText_Item_Food_Apple_Name                 , false , 2   , -2 , 8  , gText_Item_Food_Apple_Description },
    /* 0x29 */ { gText_Item_Food_Honey_Name                 , false , 2   , -2 , 245, gText_Item_Food_Honey_Description },
    /* 0x2A */ { gText_Item_Food_BambooShoot_Name           , false , 10  , -1 , 50 , gText_Item_Food_BambooShoot_Description },
    /* 0x2B */ { gText_Item_Food_WildGrapes_Name            , false , 10  , -2 , 313, gText_Item_Food_WildGrapes_Description },
    /* 0x2C */ { gText_Item_Food_Mushroom_Name              , false , 10  , -1 , 310, gText_Item_Food_Mushroom_Description },
    /* 0x2D */ { gText_Item_Food_PoisonousMushroom_Name     , false , -50 , 10 , 248, gText_Item_Food_PoisonousMushroom_Description },
    /* 0x2E */ { gText_Item_Food_Truffle_Name               , false , 20  , -1 , 285, gText_Item_Food_Truffle_Description },
    /* 0x2F */ { gText_Item_Food_BlueGrass_Name             , false , 10  , -1 , 65 , gText_Item_Food_BlueGrass_Description },
    /* 0x30 */ { gText_Item_Food_GreenGrass_Name            , false , 0   , -2 , 219, gText_Item_Food_GreenGrass_Description },
    /* 0x31 */ { gText_Item_Food_RedGrass_Name              , false , -10 , 5  , 385, gText_Item_Food_RedGrass_Description },
    /* 0x32 */ { gText_Item_Food_YellowGrass_Name           , false , -5  , -5 , 501, gText_Item_Food_YellowGrass_Description },
    /* 0x33 */ { gText_Item_Food_OrangeGrass_Name           , false , 0   , 0  , 326, gText_Item_Food_OrangeGrass_Description },
    /* 0x34 */ { gText_Item_Food_PurpleGrass_Name           , false , 5   , -2 , 361, gText_Item_Food_PurpleGrass_Description },
    /* 0x35 */ { gText_Item_Food_IndigoGrass_Name           , false , 20  , -1 , 259, gText_Item_Food_IndigoGrass_Description },
    /* 0x36 */ { gText_Item_Food_BlackGrass_Name            , false , 5   , -5 , 63 , gText_Item_Food_BlackGrass_Description },
    /* 0x37 */ { gText_Item_Food_WhiteGrass_Name            , false , 10  , -10, 484, gText_Item_Food_WhiteGrass_Description },
    /* 0x38 */ { gText_Item_Food_QueenOfTheNight_Name       , false , 0   , 0  , 58 , gText_Item_Food_QueenOfTheNight_Description },
    /* 0x39 */ { gText_Item_Food_Bodigizer_Name             , true  , 50  , -1 , 353, gText_Item_Food_Bodigizer_Description },
    /* 0x3A */ { gText_Item_Food_BodigizerXl_Name           , true  , 100 , -1 , 354, gText_Item_Food_BodigizerXl_Description },
    /* 0x3B */ { gText_Item_Food_Turbojolt_Name             , true  , 0   , -20, 149, gText_Item_Food_Turbojolt_Description },
    /* 0x3C */ { gText_Item_Food_TurbojoltXl_Name           , true  , 0   , -50, 150, gText_Item_Food_TurbojoltXl_Description },
    /* 0x3D */ { gText_Item_Food_Wine_Name                  , true  , 1   , -5 , 486, gText_Item_Food_Wine_Description },
    /* 0x3E */ { gText_Item_Food_GrapeJuice_Name            , true  , 5   , -5 , 224, gText_Item_Food_GrapeJuice_Description },
    /* 0x3F */ { gText_Item_Food_RiceBall_Name              , false , 2   , -1 , 389, gText_Item_Food_RiceBall_Description },
    /* 0x40 */ { gText_Item_Food_Bread_Name                 , false , 2   , -1 , 78 , gText_Item_Food_Bread_Description },
    /* 0x41 */ { gText_Item_Food_Oil_Name                   , false , 1   , 1  , 319, gText_Item_Food_Oil_Description },
    /* 0x42 */ { gText_Item_Food_Flour_Name                 , false , 1   , 1  , 166, gText_Item_Food_Flour_Description },
    /* 0x43 */ { gText_Item_Food_CurryPowder_Name           , false , 1   , 1  , 120, gText_Item_Food_CurryPowder_Description },
    /* 0x44 */ { gText_Item_Food_MuffinMix_Name             , false , 1   , 1  , 125, gText_Item_Food_MuffinMix_Description },
    /* 0x45 */ { gText_Item_Food_Chocolate_Name             , false , 2   , -2 , 103, gText_Item_Food_Chocolate_Description },
    /* 0x46 */ { gText_Item_Food_RelaxTeaLeaves_Name        , false , 2   , -3 , 388, gText_Item_Food_RelaxTeaLeaves_Description },
    /* 0x47 */ { gText_Item_Food_SugdwApple_Name            , false , 2   , -2 , 446, gText_Item_Food_SugdwApple_Description },
    /* 0x48 */ { gText_Item_Food_HmsgbApple_Name            , false , 2   , -2 , 236, gText_Item_Food_HmsgbApple_Description },
    /* 0x49 */ { gText_Item_Food_AepfeApple_Name            , false , 2   , -2 , 1  , gText_Item_Food_AepfeApple_Description },
    /* 0x4A */ { gText_Item_Food_BuckwheatFlour_Name        , false , 1   , 1  , 81 , gText_Item_Food_BuckwheatFlour_Description },
    /* 0x4B */ { gText_Item_Food_WildGrapeJuice_Name        , true  , 1   , -40, 217, gText_Item_Food_WildGrapeJuice_Description },
    /* 0x4C */ { gText_Item_Food_Salad_Name                 , false , 20  , -5 , 405, gText_Item_Food_Salad_Description },
    /* 0x4D */ { gText_Item_Food_CurryRice_Name             , false , 30  , -2 , 117, gText_Item_Food_CurryRice_Description },
    /* 0x4E */ { gText_Item_Food_Stew_Name                  , false , 30  , -2 , 438, gText_Item_Food_Stew_Description },
    /* 0x4F */ { gText_Item_Food_MisoSoup_Name              , false , 5   , -3 , 302, gText_Item_Food_MisoSoup_Description },
    /* 0x50 */ { gText_Item_Food_StirFry_Name               , false , 40  , -1 , 209, gText_Item_Food_StirFry_Description },
    /* 0x51 */ { gText_Item_Food_FriedRice_Name             , false , 40  , -1 , 397, gText_Item_Food_FriedRice_Description },
    /* 0x52 */ { gText_Item_Food_SavoryPancake_Name         , false , 50  , -1 , 320, gText_Item_Food_SavoryPancake_Description },
    /* 0x53 */ { gText_Item_Food_Sandwich_Name              , false , 40  , -5 , 407, gText_Item_Food_Sandwich_Description },
    /* 0x54 */ { gText_Item_Food_FruitJuice_Name            , true  , 20  , -15, 205, gText_Item_Food_FruitJuice_Description },
    /* 0x55 */ { gText_Item_Food_VegetableJuice_Name        , true  , 20  , -20, 470, gText_Item_Food_VegetableJuice_Description },
    /* 0x56 */ { gText_Item_Food_MixedJuice_Name            , true  , 50  , -30, 304, gText_Item_Food_MixedJuice_Description },
    /* 0x57 */ { gText_Item_Food_FruitLatte_Name            , true  , 30  , -15, 206, gText_Item_Food_FruitLatte_Description },
    /* 0x58 */ { gText_Item_Food_VegetableLatte_Name        , true  , 30  , -20, 471, gText_Item_Food_VegetableLatte_Description },
    /* 0x59 */ { gText_Item_Food_MixedLatte_Name            , true  , 60  , -20, 305, gText_Item_Food_MixedLatte_Description },
    /* 0x5A */ { gText_Item_Food_StrawberryMilk_Name        , true  , 30  , -15, 443, gText_Item_Food_StrawberryMilk_Description },
    /* 0x5B */ { gText_Item_Food_StrawberryJam_Name         , false , 5   , -5 , 442, gText_Item_Food_StrawberryJam_Description },
    /* 0x5C */ { gText_Item_Food_TomatoJuice_Name           , true  , 20  , -20, 460, gText_Item_Food_TomatoJuice_Description },
    /* 0x5D */ { gText_Item_Food_PickledTurnip_Name         , false , 20  , -4 , 337, gText_Item_Food_PickledTurnip_Description },
    /* 0x5E */ { gText_Item_Food_FrenchFries_Name           , false , 30  , -2 , 208, gText_Item_Food_FrenchFries_Description },
    /* 0x5F */ { gText_Item_Food_Pickles_Name               , false , 20  , -7 , 336, gText_Item_Food_Pickles_Description },
    /* 0x60 */ { gText_Item_Food_Ketchup_Name               , false , 1   , 0  , 267, gText_Item_Food_Ketchup_Description },
    /* 0x61 */ { gText_Item_Food_Popcorn_Name               , false , 30  , -1 , 347, gText_Item_Food_Popcorn_Description },
    /* 0x62 */ { gText_Item_Food_CornFlakes_Name            , false , 10  , -2 , 112, gText_Item_Food_CornFlakes_Description },
    /* 0x63 */ { gText_Item_Food_BakedCorn_Name             , false , 7   , -1 , 393, gText_Item_Food_BakedCorn_Description },
    /* 0x64 */ { gText_Item_Food_PineappleJuice_Name        , true  , 5   , -15, 363, gText_Item_Food_PineappleJuice_Description },
    /* 0x65 */ { gText_Item_Food_PumpkinPudding_Name        , false , 50  , -10, 359, gText_Item_Food_PumpkinPudding_Description },
    /* 0x66 */ { gText_Item_Food_PumpkinStew_Name           , false , 8   , -1 , 70 , gText_Item_Food_PumpkinStew_Description },
    /* 0x67 */ { gText_Item_Food_HappyEggplant_Name         , false , 30  , -2 , 136, gText_Item_Food_HappyEggplant_Description },
    /* 0x68 */ { gText_Item_Food_SweetPotatoes_Name         , false , 40  , -5 , 452, gText_Item_Food_SweetPotatoes_Description },
    /* 0x69 */ { gText_Item_Food_BakedSweetPotato_Name      , false , 40  , -5 , 396, gText_Item_Food_BakedSweetPotato_Description },
    /* 0x6A */ { gText_Item_Food_Greens_Name                , false , 20  , -1 , 318, gText_Item_Food_Greens_Description },
    /* 0x6B */ { gText_Item_Food_ScrambledEggs_Name         , false , 40  , -3 , 394, gText_Item_Food_ScrambledEggs_Description },
    /* 0x6C */ { gText_Item_Food_Omelet_Name                , false , 50  , -4 , 321, gText_Item_Food_Omelet_Description },
    /* 0x6D */ { gText_Item_Food_OmeletRice_Name            , false , 60  , -4 , 322, gText_Item_Food_OmeletRice_Description },
    /* 0x6E */ { gText_Item_Food_BoiledEgg_Name             , false , 20  , -2 , 68 , gText_Item_Food_BoiledEgg_Description },
    /* 0x6F */ { gText_Item_Food_HotMilk_Name               , true  , 20  , -10, 247, gText_Item_Food_HotMilk_Description },
    /* 0x70 */ { gText_Item_Food_Butter_Name                , false , 1   , 0  , 82 , gText_Item_Food_Butter_Description },
    /* 0x71 */ { gText_Item_Food_CheeseCake_Name            , false , 50  , -5 , 98 , gText_Item_Food_CheeseCake_Description },
    /* 0x72 */ { gText_Item_Food_CheeseFondue_Name          , false , 40  , -3 , 99 , gText_Item_Food_CheeseFondue_Description },
    /* 0x73 */ { gText_Item_Food_ApplePie_Name              , false , 50  , -8 , 11 , gText_Item_Food_ApplePie_Description },
    /* 0x74 */ { gText_Item_Food_AppleJam_Name              , false , 5   , -5 , 10 , gText_Item_Food_AppleJam_Description },
    /* 0x75 */ { gText_Item_Food_BakedApple_Name            , false , 8   , -2 , 392, gText_Item_Food_BakedApple_Description },
    /* 0x76 */ { gText_Item_Food_MushroomRice_Name          , false , 30  , -1 , 312, gText_Item_Food_MushroomRice_Description },
    /* 0x77 */ { gText_Item_Food_BambooRice_Name            , false , 30  , -1 , 453, gText_Item_Food_BambooRice_Description },
    /* 0x78 */ { gText_Item_Food_TruffleRice_Name           , false , 60  , -1 , 287, gText_Item_Food_TruffleRice_Description },
    /* 0x79 */ { gText_Item_Food_Sushi_Name                 , false , 40  , -1 , 449, gText_Item_Food_Sushi_Description },
    /* 0x7A */ { gText_Item_Food_JamBun_Name                , false , 40  , -5 , 263, gText_Item_Food_JamBun_Description },
    /* 0x7B */ { gText_Item_Food_DinnerRoll_Name            , false , 40  , -2 , 83 , gText_Item_Food_DinnerRoll_Description },
    /* 0x7C */ { gText_Item_Food_RaisinBread_Name           , false , 30  , -4 , 215, gText_Item_Food_RaisinBread_Description },
    /* 0x7D */ { gText_Item_Food_GrapeJam_Name              , false , 5   , -5 , 216, gText_Item_Food_GrapeJam_Description },
    /* 0x7E */ { gText_Item_Food_CurryBread_Name            , false , 30  , -2 , 118, gText_Item_Food_CurryBread_Description },
    /* 0x7F */ { gText_Item_Food_Sashimi_Name               , false , 30  , -3 , 408, gText_Item_Food_Sashimi_Description },
    /* 0x80 */ { gText_Item_Food_GrilledFish_Name           , false , 30  , -1 , 223, gText_Item_Food_GrilledFish_Description },
    /* 0x81 */ { gText_Item_Food_ChirashiSushi_Name         , false , 50  , -1 , 102, gText_Item_Food_ChirashiSushi_Description },
    /* 0x82 */ { gText_Item_Food_Pizza_Name                 , false , 40  , -1 , 345, gText_Item_Food_Pizza_Description },
    /* 0x83 */ { gText_Item_Food_Noodles_Name               , false , 40  , -3 , 316, gText_Item_Food_Noodles_Description },
    /* 0x84 */ { gText_Item_Food_CurryNoodles_Name          , false , 60  , -3 , 119, gText_Item_Food_CurryNoodles_Description },
    /* 0x85 */ { gText_Item_Food_TempuraNoodles_Name        , false , 60  , -3 , 456, gText_Item_Food_TempuraNoodles_Description },
    /* 0x86 */ { gText_Item_Food_FriedNoodles_Name          , false , 60  , -2 , 395, gText_Item_Food_FriedNoodles_Description },
    /* 0x87 */ { gText_Item_Food_BuckwheatNoodles_Name      , false , 40  , -3 , 503, gText_Item_Food_BuckwheatNoodles_Description },
    /* 0x88 */ { gText_Item_Food_NoodlesWTempura_Name       , false , 60  , -3 , 457, gText_Item_Food_NoodlesWTempura_Description },
#if defined(BUGFIX) || defined(REGION_JP)
    /* 0x89 */ { gText_Item_Food_FriedBuckwheatNoodles_Name , false , 60  , -2 , 400, gText_Item_Food_FriedBuckwheatNoodles_Description },
#elif defined(REGION_US)
    /* 0x89 */ { gText_Item_Food_FriedNoodles_Name          , false , 60  , -2 , 400, gText_Item_Food_FriedNoodles_Description },
#endif
    /* 0x8A */ { gText_Item_Food_BuckwheatChips_Name        , false , 15  , -2 , 432, gText_Item_Food_BuckwheatChips_Description },
    /* 0x8B */ { gText_Item_Food_Cookies_Name               , false , 15  , -5 , 109, gText_Item_Food_Cookies_Description },
    /* 0x8C */ { gText_Item_Food_ChocolateCookies_Name      , false , 30  , -5 , 105, gText_Item_Food_ChocolateCookies_Description },
    /* 0x8D */ { gText_Item_Food_Tempura_Name               , false , 20  , -2 , 454, gText_Item_Food_Tempura_Description },
    /* 0x8E */ { gText_Item_Food_IceCream_Name              , false , 30  , -20, 251, gText_Item_Food_IceCream_Description },
    /* 0x8F */ { gText_Item_Food_Cake_Name                  , false , 40  , -8 , 86 , gText_Item_Food_Cake_Description },
    /* 0x90 */ { gText_Item_Food_ChocolateCake_Name         , false , 70  , -8 , 104, gText_Item_Food_ChocolateCake_Description },
    /* 0x91 */ { gText_Item_Food_RelaxationTea_Name         , true  , 50  , -50, 387, gText_Item_Food_RelaxationTea_Description },
    /* 0x92 */ { gText_Item_Food_Toast_Name                 , false , 7   , -1 , 458, gText_Item_Food_Toast_Description },
    /* 0x93 */ { gText_Item_Food_FrenchToast_Name           , false , 30  , -2 , 171, gText_Item_Food_FrenchToast_Description },
    /* 0x94 */ { gText_Item_Food_Pudding_Name               , false , 30  , -8 , 357, gText_Item_Food_Pudding_Description },
    /* 0x95 */ { gText_Item_Food_MountainStew_Name          , false , 40  , -1 , 101, gText_Item_Food_MountainStew_Description },
    /* 0x96 */ { gText_Item_Food_MoonDumplings_Name         , false , 40  , -3 , 121, gText_Item_Food_MoonDumplings_Description },
    /* 0x97 */ { gText_Item_Food_RiceCake_Name              , false , 2   , -1 , 390, gText_Item_Food_RiceCake_Description },
    /* 0x98 */ { gText_Item_Food_RoastedRiceCake_Name       , false , 10  , -2 , 399, gText_Item_Food_RoastedRiceCake_Description },
    /* 0x99 */ { gText_Item_Food_ElliLeaves_Name            , false , 100 , -50, 141, gText_Item_Food_ElliLeaves_Description },
    /* 0x9A */ { gText_Item_Food_FailedDish_Name            , false , -10 , 10 , 143, gText_Item_Food_FailedDish_Description },
    /* 0x9B */ { gText_Item_Food_FailedDrink_Name           , true  , -10 , 10 , 146, gText_Item_Food_FailedDish_Description },
    /* 0x9C */ { gText_Item_Food_FailedPotDish_Name         , false , -10 , 10 , 148, gText_Item_Food_FailedDish_Description },
    /* 0x9D */ { gText_Item_Food_FailedDessert_Name         , false , -10 , 10 , 145, gText_Item_Food_FailedDish_Description },
    /* 0x9E */ { gText_Item_Food_FailedBread_Name           , false , -10 , 10 , 144, gText_Item_Food_FailedDish_Description },
    /* 0x9F */ { gText_Item_Food_FailedNoodles_Name         , false , -10 , 10 , 147, gText_Item_Food_FailedDish_Description },
    /* 0xA0 */ { gText_Item_Food_SmallFish_Name             , false , 2   , -1 , 162, gText_Item_Food_SmallFish_Description },
    /* 0xA1 */ { gText_Item_Food_MediumFish_Name            , false , 3   , -1 , 161, gText_Item_Food_MediumFish_Description },
    /* 0xA2 */ { gText_Item_Food_LargeFish_Name             , false , 4   , -1 , 160, gText_Item_Food_LargeFish_Description },
    /* 0xA3 */ { gText_Item_Food_ToastedRiceBall_Name       , false , 5   , -1 , 398, gText_Item_Food_ToastedRiceBall_Description },
    /* 0xA4 */ { gText_Item_Food_TempuraRice_Name           , false , 30  , -2 , 455, gText_Item_Food_TempuraRice_Description },
    /* 0xA5 */ { gText_Item_Food_EggOverRice_Name           , false , 20  , -1 , 138, gText_Item_Food_EggOverRice_Description },
    /* 0xA6 */ { gText_Item_Food_RiceGruel_Name             , false , 5   , -3 , 391, gText_Item_Food_RiceGruel_Description },
    /* 0xA7 */ { gText_Item_Food_Pancakes_Name              , false , 20  , -3 , 246, gText_Item_Food_Pancakes_Description },
    /* 0xA8 */ { gText_Item_Food_FishSticks_Name            , false , 5   , -1 , 69 , gText_Item_Food_FishSticks_Description },
    /* 0xA9 */ { gText_Item_Food_CandiedPotato_Name         , false , 8   , -1 , 88 , gText_Item_Food_CandiedPotato_Description },
    /* 0xAA */ { gText_Item_Food_PotatoPancakes_Name        , false , 20  , -2 , 114, gText_Item_Food_PotatoPancakes_Description },
};

#include FOMT_TEXT_INCLUDE(item_3.cc)

ArticleInfo const gArticleInfo[] = {
    /* 0x00 */ { gText_Item_Article_MoonDropGrass_Name         , 307 , gText_Item_Article_MoonDropGrass_Description },
    /* 0x01 */ { gText_Item_Article_PinkCatGrass_Name          , 341 , gText_Item_Article_PinkCatGrass_Description },
    /* 0x02 */ { gText_Item_Article_BlueMagicGrass_Name        , 276 , gText_Item_Article_BlueMagicGrass_Description },
    /* 0x03 */ { gText_Item_Article_RedMagicGrass_Name         , 278 , gText_Item_Article_RedMagicGrass_Description },
    /* 0x04 */ { gText_Item_Article_ToyFlower_Name             , 463 , gText_Item_Article_ToyFlower_Description },
    /* 0x05 */ { gText_Item_Article_WoolS_Name                 , 499 , gText_Item_Article_WoolS_Description },
    /* 0x06 */ { gText_Item_Article_WoolM_Name                 , 497 , gText_Item_Article_WoolM_Description },
    /* 0x07 */ { gText_Item_Article_WoolL_Name                 , 496 , gText_Item_Article_WoolL_Description },
    /* 0x08 */ { gText_Item_Article_WoolG_Name                 , 495 , gText_Item_Article_WoolG_Description },
    /* 0x09 */ { gText_Item_Article_WoolP_Name                 , 498 , gText_Item_Article_WoolP_Description },
    /* 0x0A */ { gText_Item_Article_WoolX_Name                 , 500 , gText_Item_Article_WoolX_Description },
    /* 0x0B */ { gText_Item_Article_YarnS_Name                 , 493 , gText_Item_Article_YarnS_Description },
    /* 0x0C */ { gText_Item_Article_YarnM_Name                 , 491 , gText_Item_Article_YarnM_Description },
    /* 0x0D */ { gText_Item_Article_YarnL_Name                 , 490 , gText_Item_Article_YarnL_Description },
    /* 0x0E */ { gText_Item_Article_YarnG_Name                 , 489 , gText_Item_Article_YarnG_Description },
    /* 0x0F */ { gText_Item_Article_YarnP_Name                 , 492 , gText_Item_Article_YarnP_Description },
    /* 0x10 */ { gText_Item_Article_YarnX_Name                 , 494 , gText_Item_Article_YarnX_Description },
    /* 0x11 */ { gText_Item_Article_JunkOre_Name               , 270 , gText_Item_Article_JunkOre_Description },
    /* 0x12 */ { gText_Item_Article_Copper_Name                , 110 , gText_Item_Article_Copper_Description },
    /* 0x13 */ { gText_Item_Article_Silver_Name                , 421 , gText_Item_Article_Silver_Description },
    /* 0x14 */ { gText_Item_Article_Gold_Name                  , 212 , gText_Item_Article_Gold_Description },
    /* 0x15 */ { gText_Item_Article_Mystrile_Name              , 303 , gText_Item_Article_Mystrile_Description },
    /* 0x16 */ { gText_Item_Article_Orichalc_Name              , 330 , gText_Item_Article_Orichalc_Description },
    /* 0x17 */ { gText_Item_Article_Adamantite_Name            , 0   , gText_Item_Article_Adamantite_Description },
    /* 0x18 */ { gText_Item_Article_MoonStone_Name             , 306 , gText_Item_Article_MoonStone_Description },
    /* 0x19 */ { gText_Item_Article_SandRose_Name              , 406 , gText_Item_Article_SandRose_Description },
    /* 0x1A */ { gText_Item_Article_PinkDiamond_Name           , 340 , gText_Item_Article_PinkDiamond_Description },
    /* 0x1B */ { gText_Item_Article_Alexandrite_Name           , 3   , gText_Item_Article_Alexandrite_Description },
    /* 0x1C */ { gText_Item_Article_MythicStone_Name           , 404 , gText_Item_Article_MythicStone_Description },
    /* 0x1D */ { gText_Item_Article_Diamond_Name               , 122 , gText_Item_Article_Diamond_Description },
    /* 0x1E */ { gText_Item_Article_Emerald_Name               , 140 , gText_Item_Article_Emerald_Description },
    /* 0x1F */ { gText_Item_Article_Ruby_Name                  , 402 , gText_Item_Article_Ruby_Description },
    /* 0x20 */ { gText_Item_Article_Topaz_Name                 , 462 , gText_Item_Article_Topaz_Description },
    /* 0x21 */ { gText_Item_Article_Peridot_Name               , 334 , gText_Item_Article_Peridot_Description },
    /* 0x22 */ { gText_Item_Article_Fluorite_Name              , 167 , gText_Item_Article_Fluorite_Description },
    /* 0x23 */ { gText_Item_Article_Agate_Name                 , 2   , gText_Item_Article_Agate_Description },
    /* 0x24 */ { gText_Item_Article_Amethyst_Name              , 5   , gText_Item_Article_Amethyst_Description },
    /* 0x25 */ { gText_Item_Article_HarvestGoddessJewel_Name   , 210 , gText_Item_Article_HarvestGoddessJewel_Description },
    /* 0x26 */ { gText_Item_Article_KappaJewel_Name            , 264 , gText_Item_Article_KappaJewel_Description },
    /* 0x27 */ { gText_Item_Article_JewelOfTruth_Name          , 466 , gText_Item_Article_JewelOfTruth_Description },
    /* 0x28 */ { gText_Item_Article_TheSpringSun_Name          , 437 , gText_Item_Article_TheSpringSun_Description },
    /* 0x29 */ { gText_Item_Article_TheSummerSun_Name          , 447 , gText_Item_Article_TheSpringSun_Description },
    /* 0x2A */ { gText_Item_Article_TheAutumnSun_Name          , 12  , gText_Item_Article_TheSpringSun_Description },
    /* 0x2B */ { gText_Item_Article_TheWinterSun_Name          , 487 , gText_Item_Article_TheSpringSun_Description },
    /* 0x2C */ { gText_Item_Article_Bracelet_Name              , 75  , gText_Item_Article_Bracelet_Description },
    /* 0x2D */ { gText_Item_Article_Necklace_Name              , 315 , gText_Item_Article_Necklace_Description },
    /* 0x2E */ { gText_Item_Article_Earrings_Name              , 126 , gText_Item_Article_Earrings_Description },
    /* 0x2F */ { gText_Item_Article_Broach_Name                , 79  , gText_Item_Article_Broach_Description },
    /* 0x30 */ { gText_Item_Article_Weeds_Name                 , 482 , gText_Item_Article_Weeds_Description },
    /* 0x31 */ { gText_Item_Article_Stones_Name                , 439 , gText_Item_Article_Stones_Description },
    /* 0x32 */ { gText_Item_Article_Branches_Name              , 76  , gText_Item_Article_Branches_Description },
    /* 0x33 */ { gText_Item_Article_Lithograph_Name            , 273 , gText_Item_Article_Lithograph_Description },
    /* 0x34 */ { gText_Item_Article_MessageInABottle_Name      , 74  , gText_Item_Article_MessageInABottle_Description },
    /* 0x35 */ { gText_Item_Article_Ball_Name                  , 49  , gText_Item_Article_Ball_Description },
    /* 0x36 */ { gText_Item_Article_PirateTreasure_Name        , 344 , gText_Item_Article_PirateTreasure_Description },
    /* 0x37 */ { gText_Item_Article_FossilOfFish_Name          , 170 , gText_Item_Article_FossilOfFish_Description },
    /* 0x38 */ { gText_Item_Article_EmptyCan_Name              , 87  , gText_Item_Article_EmptyCan_Description },
    /* 0x39 */ { gText_Item_Article_Boots_Name                 , 73  , gText_Item_Article_Boots_Description },
    /* 0x3A */ { gText_Item_Article_FishBones_Name             , 71  , gText_Item_Article_FishBones_Description },
    /* 0x3B */ { gText_Item_Article_VansFavorite_Name          , 266 , gText_Item_Article_VansFavorite_Description },
    /* 0x3C */ { gText_Item_Article_TvChanger_Name             , 349 , gText_Item_Article_TvChanger_Description },
    /* 0x3D */ { gText_Item_Article_ShoppingMaster_Name        , 364 , gText_Item_Article_ShoppingMaster_Description },
    /* 0x3E */ { gText_Item_Article_RiddleBook_Name            , 281 , gText_Item_Article_RiddleBook_Description },
    /* 0x3F */ { gText_Item_Article_GiftFromHarvestGoddess_Name, 139 , gText_Item_Article_GiftFromHarvestGoddess_Description },
    /* 0x40 */ { gText_Item_Article_Album1_Name                , 365 , gText_Item_Article_Album1_Description },
    /* 0x41 */ { gText_Item_Article_Album2_Name                , 366 , gText_Item_Article_Album2_Description },
    /* 0x42 */ { gText_Item_Article_Album3_Name                , 367 , gText_Item_Article_Album3_Description },
    /* 0x43 */ { gText_Item_Article_Album4_Name                , 368 , gText_Item_Article_Album4_Description },
    /* 0x44 */ { gText_Item_Article_Album5_Name                , 369 , gText_Item_Article_Album5_Description },
    /* 0x45 */ { gText_Item_Article_Album6_Name                , 370 , gText_Item_Article_Album6_Description },
    /* 0x46 */ { gText_Item_Article_Album7_Name                , 371 , gText_Item_Article_Album7_Description },
    /* 0x47 */ { gText_Item_Article_Album8_Name                , 372 , gText_Item_Article_Album8_Description },
    /* 0x48 */ { gText_Item_Article_Album9_Name                , 373 , gText_Item_Article_Album9_Description },
    /* 0x49 */ { gText_Item_Article_Album10_Name               , 374 , gText_Item_Article_Album10_Description },
    /* 0x4A */ { gText_Item_Article_Unused4A_Name              , 375 , gText_Item_Article_Unused4A_Description },
    /* 0x4B */ { gText_Item_Article_Unused4A_Name              , 376 , gText_Item_Article_Unused4B_Description },
    /* 0x4C */ { gText_Item_Article_Unused4A_Name              , 377 , gText_Item_Article_Unused4C_Description },
    /* 0x4D */ { gText_Item_Article_Unused4A_Name              , 378 , gText_Item_Article_Unused4D_Description },
    /* 0x4E */ { gText_Item_Article_AllAboutBgm_Name           , 379 , gText_Item_Article_AllAboutBgm_Description },
    /* 0x4F */ { gText_Item_Article_NewRecord1_Name            , 380 , gText_Item_Article_NewRecord1_Description },
    /* 0x50 */ { gText_Item_Article_NewRecord1_Name            , 381 , gText_Item_Article_NewRecord2_Description },
    /* 0x51 */ { gText_Item_Article_NewRecord1_Name            , 382 , gText_Item_Article_NewRecord3_Description },
    /* 0x52 */ { gText_Item_Article_NewRecord1_Name            , 383 , gText_Item_Article_NewRecord4_Description },
    /* 0x53 */ { gText_Item_Article_NewRecord1_Name            , 384 , gText_Item_Article_NewRecord5_Description },
    /* 0x54 */ { gText_Item_Article_NextNumber_Name            , 52  , gText_Item_Article_NextNumber_Description },
    /* 0x55 */ { gText_Item_Article_AllAboutLetters_Name       , 72  , gText_Item_Article_AllAboutLetters_Description },
    /* 0x56 */ { gText_Item_Article_Perfume_Name               , 333 , gText_Item_Article_Perfume_Description },
    /* 0x57 */ { gText_Item_Article_Photo_Name                 , 335 , gText_Item_Article_Photo_Description },
    /* 0x58 */ { gText_Item_Article_AllAboutBooks_Name         , 346 , gText_Item_Article_AllAboutBooks_Description },
    /* 0x59 */ { gText_Item_Article_Invitation_Name            , 261 , gText_Item_Article_Invitation_Description },
    /* 0x5A */ { gText_Item_Article_Dress_Name                 , 124 , gText_Item_Article_Dress_Description },
    /* 0x5B */ { gText_Item_Article_FacialPack_Name            , 142 , gText_Item_Article_FacialPack_Description },
    /* 0x5C */ { gText_Item_Article_SkinLotion_Name            , 422 , gText_Item_Article_SkinLotion_Description },
    /* 0x5D */ { gText_Item_Article_Sunblock_Name              , 448 , gText_Item_Article_Sunblock_Description },
    /* 0x5E */ { gText_Item_Article_Lumber_Name                , 282 , gText_Item_Article_Lumber_Description },
    /* 0x5F */ { gText_Item_Article_GoldenLumber_Name          , 213 , gText_Item_Article_GoldenLumber_Description },
    /* 0x60 */ { gText_Item_Article_AnimalFodder_Name          , 169 , gText_Item_Article_AnimalFodder_Description },
    /* 0x61 */ { gText_Item_Article_ChickenFeed_Name           , 234 , gText_Item_Article_ChickenFeed_Description },
    /* 0x62 */ { gText_Item_Article_RpsMasterQualification_Name, 274 , gText_Item_Article_RpsMasterQualification_Description },
    /* 0x63 */ { gText_Item_Article_Frisbee_Name               , 204 , gText_Item_Article_Frisbee_Description },
    /* 0x64 */ { gText_Item_Article_RicksWatch_Name            , 100 , gText_Item_Article_RicksWatch_Description },
    /* 0x65 */ { gText_Item_Article_KaisLuckyCharm_Name        , 409 , gText_Item_Article_KaisLuckyCharm_Description },
    /* 0x66 */ { gText_Item_Article_CliffsNecklace_Name        , 106 , gText_Item_Article_CliffsNecklace_Description },
    /* 0x67 */ { gText_Item_Article_GraysBrooch_Name           , 423 , gText_Item_Article_GraysBrooch_Description },
    /* 0x68 */ { gText_Item_Article_DoctorsGoodies_Name        , 123 , gText_Item_Article_DoctorsGoodies_Description },
    /* 0x69 */ { gText_Item_Article_MysteryTicket_Name         , 275 , gText_Item_Article_MysteryTicket_Description },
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
