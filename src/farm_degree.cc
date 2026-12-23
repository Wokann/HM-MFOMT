#include "farm_degree.hh"
#include "game_scene_controller.hh"
#include "game_state.hh"
#include "constants/entities.h"
#include "constants/events.h"
#include "constants/television.h"
#include "constants/vars.h"
#include "time_of_day.hh"

extern "C" {
u32 GetFarmDegreeShipmentScore(FarmDegree const * degree);
u32 GetFarmDegreeFishingScore(FarmDegree const * degree);
u32 GetFarmDegreeAnimalsScore(FarmDegree const * degree);
u32 GetFarmDegreePeopleScore(FarmDegree const * degree);
u32 GetFarmDegreeCookingScore(FarmDegree const * degree);
u32 GetFarmDegreeBuildingScore(FarmDegree const * degree);
u32 GetFarmDegreeToolsScore(FarmDegree const * degree);
u32 GetFarmDegreeLettersScore(FarmDegree const * degree);
u32 GetFarmDegreeEventsScore(FarmDegree const * degree);
u32 GetFarmDegreeHeroineScore(FarmDegree const * degree);
}

FarmDegree::FarmDegree(GameStateSaveImage const * image)
    : game(image)
{
}

u32 GetFarmDegreeScore(FarmDegree const * degree, u32 category)
{
    switch (category) {
    case FARM_DEGREE_SHIPMENT:
        return GetFarmDegreeShipmentScore(degree);
    case FARM_DEGREE_FISHING:
        return GetFarmDegreeFishingScore(degree);
    case FARM_DEGREE_ANIMALS:
        return GetFarmDegreeAnimalsScore(degree);
    case FARM_DEGREE_PEOPLE:
        return GetFarmDegreePeopleScore(degree);
    case FARM_DEGREE_COOKING:
        return GetFarmDegreeCookingScore(degree);
    case FARM_DEGREE_BUILDING:
        return GetFarmDegreeBuildingScore(degree);
    case FARM_DEGREE_TOOLS:
        return GetFarmDegreeToolsScore(degree);
    case FARM_DEGREE_LETTERS:
        return GetFarmDegreeLettersScore(degree);
    case FARM_DEGREE_EVENTS:
        return GetFarmDegreeEventsScore(degree);
    case FARM_DEGREE_HEROINE:
        return GetFarmDegreeHeroineScore(degree);
    default:
        return 0;
    }
}

char const * GetFarmDegreeLabel(FarmDegree const *, u32 category)
{
    return gFarmDegreeLabels[category];
}

u32 GetFarmDegreeShipmentScore(FarmDegree const * degree)
{
    u32 score = 0;
    ScriptEngine & engine = gCurrentGameSceneScriptController->script_engine;
    for (i32 product = 0; product < NUM_PRODUCTS; ++product) {
        u32 amount = 0;
        if (degree->game->farm.shipping_bin.IsDisplayEnabled(product))
            amount = degree->game->farm.shipping_bin.GetAmountShipped(product);
        if (amount != 0) {
            score += 500;
            if (amount >= 10000)
                amount = 10000;
            score += amount;
        }
    }
    if (engine.VarGet(VAR_ACHIEVEMENT_SHIPPED_EVERY_ITEM_KIND_STATE) == 2)
        score += 1000;
    score /= 100;
    if (score > 1000)
        score = 1000;
    return score;
}

u32 GetFarmDegreeFishingScore(FarmDegree const * degree)
{
    u32 score = 0;
    ScriptEngine & engine = gCurrentGameSceneScriptController->script_engine;
    for (i32 fish = 0; fish < FISHING_RECORD_COUNT; ++fish) {
        u32 count = degree->game->fishing_records.GetCatchCount(fish);
        if (count != 0) {
            if (fish < FISHING_RECORD_JAPANESE_HUCHEN) {
                score += 500;
                score += 10 * degree->game->fishing_records.GetMaximumSize(fish);
                if (count > 10000)
                    count = 10000;
                score += count;
            } else {
                score += 1000;
            }
        }
    }
    if (engine.VarGet(VAR_ACHIEVEMENT_CAUGHT_EVERY_FISH_SPECIES_STATE) == 2)
        score += 1000;
    score /= 100;
    if (score > 1000)
        score = 1000;
    return score;
}

u32 GetFarmDegreeAnimalsScore(FarmDegree const * degree)
{
    u32 score = 0;
    ScriptEngine & engine = gCurrentGameSceneScriptController->script_engine;
    u32 affection = degree->game->dog.GetAffection();
    u32 training = degree->game->dog.GetAdequacy();
    Horse const * horse = degree->game->farm.GetHorse();
    if (horse != nullptr) {
        affection += horse->GetAffection();
        training += horse->GetAdequacy();
    }
    for (u32 i = 0; i < degree->game->farm.barn.GetCapacity(); ++i) {
        Cow const * cow = degree->game->farm.barn.GetCow(i);
        if (cow != nullptr)
            affection += cow->GetAffection();
        else {
            Sheep const * sheep = degree->game->farm.barn.GetSheep(i);
            if (sheep != nullptr)
                affection += sheep->GetAffection();
        }
    }
    for (u32 i = 0; i < degree->game->farm.coop.GetCapacity(); ++i) {
        Chicken const * chicken = degree->game->farm.coop.GetChicken(i);
        if (chicken != nullptr)
            affection += chicken->GetAffection();
    }
    score += (affection + training) * 10;
    score += (engine.VarGet(VAR_FRISBEE_TOURNAMENT_WINS)
            + engine.VarGet(VAR_HORSE_RACE_WINS)
            + engine.VarGet(VAR_CHICKEN_FESTIVAL_WINS)
            + engine.VarGet(VAR_COW_FESTIVAL_WINS)
            + engine.VarGet(VAR_SHEEP_FESTIVAL_WINS)) * 1000;
    score /= 100;
    if (score > 1000)
        score = 1000;
    return score;
}

u32 GetFarmDegreePeopleScore(FarmDegree const * degree)
{
    i32 score = 0;
    u32 highest_love = 0;
    for (u32 id = ENTITY_LILLIA; id <= ENTITY_TIMID; ++id) {
        if (id != ENTITY_CHILD)
            score += (degree->game->npcs.GetNpc(id)->GetFriendship() - 50) * 10;
        else if (degree->game->npcs.GetChild() != nullptr)
            score += (degree->game->npcs.GetNpc(ENTITY_CHILD)->GetFriendship() - 50) * 10;
        if (id >= ENTITY_STAID) {
            score += (degree->game->npcs.GetHarvestSpriteByCharacterId(id)->GetTaskExperience(HARVEST_SPRITE_TASK_HARVEST)
                    + degree->game->npcs.GetHarvestSpriteByCharacterId(id)->GetTaskExperience(HARVEST_SPRITE_TASK_WATER)
                    + degree->game->npcs.GetHarvestSpriteByCharacterId(id)->GetTaskExperience(HARVEST_SPRITE_TASK_ANIMALS)) * 10;
        }
        MarriageCandidate const * bachelor = degree->game->npcs.GetMarriageCandidate(id);
        if (bachelor != nullptr) {
            u32 love = bachelor->GetLove();
            if (love > highest_love)
                highest_love = love;
        }
    }
    score += highest_love;
    score /= 100;
    if (score < 0)
        score = 0;
    if (score > 1000)
        score = 1000;
    return score;
}

u32 GetFarmDegreeCookingScore(FarmDegree const * degree)
{
    ScriptEngine & engine = gCurrentGameSceneScriptController->script_engine;
    u32 score = degree->game->cooking_recipes.CountLearnedRecipes() * 500;
    score += engine.VarGet(VAR_COOKING_FESTIVAL_WINS) * 1000;
    score += (engine.VarGet(VAR_RECIPE_LEARNED_FROM_LILLIA)
            + engine.VarGet(VAR_RECIPE_LEARNED_FROM_BARLEY)
            + engine.VarGet(VAR_RECIPE_LEARNED_FROM_SAIBARA)
            + engine.VarGet(VAR_RECIPE_LEARNED_FROM_MANNA)
            + engine.VarGet(VAR_RECIPE_LEARNED_FROM_BASIL)
            + engine.VarGet(VAR_RECIPE_LEARNED_FROM_HARRIS)
            + engine.VarGet(VAR_RECIPE_LEARNED_FROM_ELLEN)
            + engine.VarGet(VAR_RECIPE_LEARNED_FROM_SASHA)
            + engine.VarGet(VAR_RECIPE_LEARNED_FROM_DOCTOR)
            + engine.VarGet(VAR_RECIPE_LEARNED_FROM_CARTER)
            + engine.VarGet(VAR_RECIPE_LEARNED_FROM_DOUG)
            + engine.VarGet(VAR_RECIPE_LEARNED_FROM_KAI)
            + engine.VarGet(VAR_RECIPE_LEARNED_FROM_GOTZ)
            + engine.VarGet(VAR_RECIPE_LEARNED_FROM_ZACK)
            + engine.VarGet(VAR_RECIPE_LEARNED_FROM_CHEF)
            + engine.VarGet(VAR_GAMECUBE_LINK_LOU_OR_RUBY_RECIPES_LEARNED)) * 1000;
    score /= 100;
    if (score > 1000)
        score = 1000;
    return score;
}

u32 GetFarmDegreeBuildingScore(FarmDegree const * degree)
{
    u32 score = (degree->game->farm.farm_house.GetUpgradeLevel()
               + degree->game->farm.coop.GetUpgradeLevel()
               + degree->game->farm.barn.GetUpgradeLevel()
               + degree->game->farm.farm_house.HasBathroom()) * 5000;
    score += (degree->game->farm.farm_house.HasMirror()
            + degree->game->farm.farm_house.HasClock()
            + degree->game->farm.farm_house.HasKitchen()
            + degree->game->farm.farm_house.HasLargeBed()
            + degree->game->farm.farm_house.HasCarpet()
            + degree->game->farm.farm_house.HasKitchenKnife()
            + degree->game->farm.farm_house.HasKitchenFryingPan()
            + degree->game->farm.farm_house.HasKitchenPot()
            + degree->game->farm.farm_house.HasKitchenMixer()
            + degree->game->farm.farm_house.HasKitchenWhisk()
            + degree->game->farm.farm_house.HasKitchenRollingPin()
            + degree->game->farm.farm_house.HasKitchenOven()
            + degree->game->farm.farm_house.HasKitchenSeasoningSet()) * 3000;
    if (degree->game->farm.farm_house.GetFridge() != nullptr)
        score += 3000;
    if (degree->game->farm.farm_house.GetShelf() != nullptr)
        score += 3000;
    score += (degree->game->farm.coop.HasMayonnaiseMaker()
            + degree->game->farm.barn.HasCheeseMaker()
            + degree->game->farm.barn.HasYarnMaker()) * 4000;
    score += (degree->game->HasMountainCottage()
            + degree->game->HasTownCottage()
            + degree->game->HasSeasideCottage()) * 2000;
    score += (degree->game->farm.farm_house.HasVase()
            + degree->game->farm.farm_house.HasStocking()) * 5000;
    if (degree->game->farm.farm_house.GetRecordPlayer() != nullptr)
        score += 2000;
    score /= 100;
    if (score > 1000)
        score = 1000;
    return score;
}

u32 GetFarmDegreeToolsScore(FarmDegree const * degree)
{
    u32 score = 0;
    u32 carried = 0;
    for (u32 i = 0; i < degree->game->farmer.rucksack.GetSize(); ++i) {
        if (!degree->game->farmer.rucksack.GetItemAt(i).IsEmpty())
            ++carried;
        if (!degree->game->farmer.rucksack.GetToolAt(i).IsEmpty())
            ++carried;
    }
    if (!IsHeldItemEmpty(&degree->game->farmer.held_item)
        && (degree->game->farmer.held_item.GetKind() == HELD_ITEM_KIND_FOOD
            || degree->game->farmer.held_item.GetKind() == HELD_ITEM_KIND_ARTICLE))
        ++carried;
    if (!degree->game->farmer.held_tool.IsEmpty())
        ++carried;
    score += carried * 100;

    for (u32 i = 0; i < ToolChest::CAPACITY; ++i) {
        if (!degree->game->farm.farm_house.tool_chest.GetToolStackAt(i)->IsEmpty())
            score += 100;
    }
    Fridge const * fridge = degree->game->farm.farm_house.GetFridge();
    if (fridge != nullptr) {
        for (u32 i = 0; i < Fridge::CAPACITY; ++i) {
            FoodStack food = *fridge->GetFoodStackAt(i);
            if (!food.IsEmpty())
                score += 100;
        }
    }
    Shelf const * shelf = degree->game->farm.farm_house.GetShelf();
    if (shelf != nullptr) {
        for (u32 i = 0; i < Shelf::CAPACITY; ++i) {
            ArticleStack article = *shelf->GetArticleStackAt(i);
            if (!article.IsEmpty())
                score += 100;
        }
    }

    if (degree->game->farmer.HasShippingBasket())
        score += 3000;
    score += degree->game->farmer.rucksack.GetUpgradeLevel() * 2000;
    score += (GetToolUpgradeExperience(GetFarmerToolLevel(degree->game->farmer, Farmer::TOOL_SLOT_HOE))
            + GetToolUpgradeExperience(GetFarmerToolLevel(degree->game->farmer, Farmer::TOOL_SLOT_SICKLE))
            + GetToolUpgradeExperience(GetFarmerToolLevel(degree->game->farmer, Farmer::TOOL_SLOT_AXE))
            + GetToolUpgradeExperience(GetFarmerToolLevel(degree->game->farmer, Farmer::TOOL_SLOT_HAMMER))
            + GetToolUpgradeExperience(GetFarmerToolLevel(degree->game->farmer, Farmer::TOOL_SLOT_WATERING_CAN))
            + GetToolUpgradeExperience(GetFarmerToolLevel(degree->game->farmer, Farmer::TOOL_SLOT_FISHING_ROD))) / 5;
    score /= 100;
    if (score > 1000)
        score = 1000;
    return score;
}

u32 GetFarmDegreeLettersScore(FarmDegree const * degree)
{
    u32 score = degree->game->farm.farm_house.mailbox.GetReadLetterCount() * 1100;
    score /= 100;
    if (score > 1000)
        score = 1000;
    return score;
}

u32 GetFarmDegreeEventsScore(FarmDegree const * degree)
{
    u32 score = 0;
    ScriptEngine & engine = gCurrentGameSceneScriptController->script_engine;

    if (engine.VarGet(VAR_RICK_BLACK_HEART_EVENT_STATE) == 2
        || engine.VarGet(VAR_KAI_BLACK_HEART_EVENT_STATE) == 2
        || engine.VarGet(VAR_CLIFF_BLACK_HEART_EVENT_STATE) == 2
        || engine.VarGet(VAR_GRAY_BLACK_HEART_EVENT_STATE) == 2
        || engine.VarGet(VAR_DOCTOR_BLACK_HEART_EVENT_STATE) == 2)
        score += 5000;

    if (engine.VarGet(VAR_RICK_PURPLE_HEART_EVENT_STATE) == 2
        || engine.VarGet(VAR_KAI_PURPLE_HEART_EVENT_STATE) == 2
        || engine.VarGet(VAR_CLIFF_PURPLE_HEART_EVENT_STATE) == 2
        || engine.VarGet(VAR_GRAY_PURPLE_HEART_EVENT_STATE) == 2
        || engine.VarGet(VAR_DOCTOR_PURPLE_HEART_EVENT_STATE) == 2)
        score += 5000;

    if (engine.VarGet(VAR_RICK_BLUE_HEART_EVENT_STATE) == 2
        || engine.VarGet(VAR_KAI_BLUE_HEART_EVENT_STATE) == 2
        || engine.VarGet(VAR_CLIFF_BLUE_HEART_EVENT_STATE) == 2
        || engine.VarGet(VAR_GRAY_BLUE_HEART_EVENT_STATE) == 2
        || engine.VarGet(VAR_DOCTOR_BLUE_HEART_EVENT_STATE) == 2)
        score += 5000;

    if (engine.VarGet(VAR_RICK_YELLOW_HEART_EVENT_STATE) == 2
        || engine.VarGet(VAR_KAI_YELLOW_HEART_EVENT_STATE) == 2
        || engine.VarGet(VAR_CLIFF_YELLOW_HEART_EVENT_STATE) == 2
        || engine.VarGet(VAR_GRAY_YELLOW_HEART_EVENT_STATE) == 2
        || engine.VarGet(VAR_DOCTOR_PROPOSAL_EVENT_STATE) == 2)
        score += 5000;

    if (engine.VarGet(VAR_RICK_PROPOSAL_EVENT_STATE) == 2
        || engine.VarGet(VAR_KAI_PROPOSAL_EVENT_STATE) == 2
        || engine.VarGet(VAR_CLIFF_PROPOSAL_EVENT_STATE) == 2
        || engine.VarGet(VAR_GRAY_PROPOSAL_EVENT_STATE) == 2
        || engine.VarGet(VAR_DOCTOR_YELLOW_HEART_EVENT_STATE) == 2
        || engine.VarGet(VAR_KAPPA_PROPOSAL_EVENT_STATE) == 2
        || engine.VarGet(VAR_WON_PROPOSAL_EVENT_STATE) == 2
        || engine.VarGet(VAR_GOURMET_PROPOSAL_EVENT_STATE) == 2)
        score += 5000;

    if (engine.VarGet(VAR_RICK_MARRIAGE_STATE) == 2
        || engine.VarGet(VAR_KAI_MARRIAGE_STATE) == 2
        || engine.VarGet(VAR_CLIFF_MARRIAGE_STATE) == 2
        || engine.VarGet(VAR_GRAY_MARRIAGE_STATE) == 2
        || engine.VarGet(VAR_DOCTOR_MARRIAGE_STATE) == 2
        || engine.VarGet(VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE) == 2
        || engine.VarGet(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE) == 2
        || engine.VarGet(VAR_GOURMET_WEDDING_AND_NICKNAME_EVENT_STATE) == 2)
        score += 5000;

    if (engine.VarGet(VAR_KAI_PREGNANCY_EVENT_STATE) == 2
        || engine.VarGet(VAR_CLIFF_PREGNANCY_EVENT_STATE) == 2
        || engine.VarGet(VAR_DOCTOR_PREGNANCY_EVENT_STATE) == 2
        || engine.VarGet(VAR_RICK_PREGNANCY_EVENT_STATE) == 2
        || engine.VarGet(VAR_GRAY_PREGNANCY_EVENT_STATE) == 2
        || engine.VarGet(VAR_KAPPA_PREGNANCY_EVENT_STATE) == 2
        || engine.VarGet(VAR_WON_PREGNANCY_EVENT_STATE) == 2
        || engine.VarGet(VAR_GOURMET_PREGNANCY_EVENT_STATE) == 2)
        score += 5000;

    if (engine.VarGet(VAR_KAI_CHILDBIRTH_EVENT_STATE) == 2
        || engine.VarGet(VAR_CLIFF_CHILDBIRTH_EVENT_STATE) == 2
        || engine.VarGet(VAR_DOCTOR_CHILDBIRTH_EVENT_STATE) == 2
        || engine.VarGet(VAR_RICK_CHILDBIRTH_EVENT_STATE) == 2
        || engine.VarGet(VAR_GRAY_CHILDBIRTH_EVENT_STATE) == 2
        || engine.VarGet(VAR_KAPPA_CHILDBIRTH_EVENT_STATE) == 2
        || engine.VarGet(VAR_WON_CHILDBIRTH_EVENT_STATE) == 2
        || engine.VarGet(VAR_GOURMET_CHILDBIRTH_EVENT_STATE) == 2)
        score += 5000;

    if (engine.VarGet(VAR_KAI_CHILD_FIRST_STEPS_EVENT_STATE) == 2
        || engine.VarGet(VAR_CLIFF_CHILD_FIRST_STEPS_EVENT_STATE) == 2
        || engine.VarGet(VAR_DOCTOR_CHILD_FIRST_STEPS_EVENT_STATE) == 2
        || engine.VarGet(VAR_RICK_CHILD_FIRST_STEPS_EVENT_STATE) == 2
        || engine.VarGet(VAR_GRAY_CHILD_FIRST_STEPS_EVENT_STATE) == 2
        || engine.VarGet(VAR_KAPPA_CHILD_FIRST_STEPS_EVENT_STATE) == 2
        || engine.VarGet(VAR_WON_CHILD_FIRST_STEPS_EVENT_STATE) == 2
        || engine.VarGet(VAR_GOURMET_CHILD_FIRST_STEPS_EVENT_STATE) == 2)
        score += 5000;

    if (engine.VarGet(VAR_KAI_CHILD_INJURY_EVENT_STATE) == 2
        || engine.VarGet(VAR_CLIFF_CHILD_INJURY_EVENT_STATE) == 2
        || engine.VarGet(VAR_DOCTOR_CHILD_INJURY_EVENT_STATE) == 2
        || engine.VarGet(VAR_RICK_CHILD_INJURY_EVENT_STATE) == 2
        || engine.VarGet(VAR_GRAY_CHILD_INJURY_EVENT_STATE) == 2
        || engine.VarGet(VAR_KAPPA_CHILD_INJURY_EVENT_STATE) == 2
        || engine.VarGet(VAR_WON_CHILD_INJURY_EVENT_STATE) == 2
        || engine.VarGet(VAR_GOURMET_CHILD_INJURY_EVENT_STATE) == 2)
        score += 5000;

    if (engine.VarGet(VAR_KAI_SPOUSE_COLLAPSE_EVENT_STATE) == 2
        || engine.VarGet(VAR_CLIFF_SPOUSE_COLLAPSE_EVENT_STATE) == 2
        || engine.VarGet(VAR_DOCTOR_SPOUSE_COLLAPSE_EVENT_STATE) == 2
        || engine.VarGet(VAR_RICK_SPOUSE_COLLAPSE_EVENT_STATE) == 2
        || engine.VarGet(VAR_GRAY_SPOUSE_COLLAPSE_EVENT_STATE) == 2)
        score += 5000;

    if (engine.VarGet(VAR_KAI_FIFTIETH_ANNIVERSARY_GIFT_EVENT_STATE) == 2
        || engine.VarGet(VAR_CLIFF_FIFTIETH_ANNIVERSARY_GIFT_EVENT_STATE) == 2
        || engine.VarGet(VAR_DOCTOR_FIFTIETH_ANNIVERSARY_GIFT_EVENT_STATE) == 2
        || engine.VarGet(VAR_RICK_FIFTIETH_ANNIVERSARY_GIFT_EVENT_STATE) == 2
        || engine.VarGet(VAR_GRAY_FIFTIETH_ANNIVERSARY_GIFT_EVENT_STATE) == 2
        || engine.VarGet(VAR_KAPPA_FIFTIETH_ANNIVERSARY_GIFT_EVENT_STATE) == 2
        || engine.VarGet(VAR_WON_FIFTIETH_ANNIVERSARY_GIFT_EVENT_STATE) == 2
        || engine.VarGet(VAR_GOURMET_FIFTIETH_ANNIVERSARY_GIFT_EVENT_STATE) == 2)
        score += 5000;

    if (engine.VarGet(VAR_RICK_KAREN_RIVAL_EVENT_1_STATE) == 2)
        score += 500;
    if (engine.VarGet(VAR_RICK_KAREN_RIVAL_EVENT_2_STATE) == 2)
        score += 500;
    if (engine.VarGet(VAR_RICK_KAREN_RIVAL_EVENT_3_STATE) == 2)
        score += 500;
    if (engine.VarGet(VAR_RICK_KAREN_RIVAL_EVENT_4_STATE) == 2)
        score += 500;
    if (engine.VarGet(VAR_RICK_KAREN_WEDDING_EVENT_STATE) == 2)
        score += 500;
    if (engine.VarGet(VAR_RICK_KAREN_WEDDING_POPURI_INTRO_EVENT_STATE) == 2)
        score += 500;
    if (engine.VarGet(VAR_RICK_KAREN_RIVAL_MARRIAGE_STATE) == 2)
        score += 500;
    if (engine.VarGet(VAR_POPURI_KAI_RIVAL_EVENT_1_STATE) == 2)
        score += 500;
    if (engine.VarGet(VAR_POPURI_KAI_RIVAL_EVENT_2_STATE) == 2)
        score += 500;
    if (engine.VarGet(VAR_POPURI_KAI_RIVAL_EVENT_3_STATE) == 2)
        score += 500;
    if (engine.VarGet(VAR_POPURI_KAI_RIVAL_EVENT_4_STATE) == 2)
        score += 500;
    if (engine.VarGet(VAR_POPURI_KAI_WEDDING_EVENT_STATE) == 2)
        score += 500;
    if (engine.VarGet(VAR_POPURI_KAI_RIVAL_MARRIAGE_STATE) == 2)
        score += 500;
    if (engine.VarGet(VAR_ANN_CLIFF_RIVAL_EVENT_1_STATE) == 2)
        score += 500;
    if (engine.VarGet(VAR_ANN_CLIFF_RIVAL_EVENT_2_STATE) == 2)
        score += 500;
    if (engine.VarGet(VAR_ANN_CLIFF_RIVAL_EVENT_3_STATE) == 2)
        score += 500;
    if (engine.VarGet(VAR_ANN_CLIFF_RIVAL_EVENT_4_STATE) == 2)
        score += 500;
    if (engine.VarGet(VAR_ANN_CLIFF_WEDDING_EVENT_STATE) == 2)
        score += 500;
    if (engine.VarGet(VAR_ANN_CLIFF_RIVAL_MARRIAGE_STATE) == 2)
        score += 500;
    if (engine.VarGet(VAR_MARY_GRAY_RIVAL_EVENT_1_STATE) == 2)
        score += 500;
    if (engine.VarGet(VAR_MARY_GRAY_RIVAL_EVENT_2_STATE) == 2)
        score += 500;
    if (engine.VarGet(VAR_MARY_GRAY_RIVAL_EVENT_3_STATE) == 2)
        score += 500;
    if (engine.VarGet(VAR_MARY_GRAY_RIVAL_EVENT_4_STATE) == 2)
        score += 500;
    if (engine.VarGet(VAR_MARY_GRAY_WEDDING_EVENT_STATE) == 2)
        score += 500;
    if (engine.VarGet(VAR_MARY_GRAY_RIVAL_MARRIAGE_STATE) == 2)
        score += 500;
    if (engine.VarGet(VAR_ELLI_DOCTOR_RIVAL_EVENT_1_STATE) == 2)
        score += 500;
    if (engine.VarGet(VAR_ELLI_DOCTOR_RIVAL_EVENT_2_STATE) == 2)
        score += 500;
    if (engine.VarGet(VAR_ELLI_DOCTOR_RIVAL_EVENT_3_STATE) == 2)
        score += 500;
    if (engine.VarGet(VAR_ELLI_DOCTOR_RIVAL_EVENT_4_STATE) == 2)
        score += 500;
    if (engine.VarGet(VAR_ELLI_DOCTOR_WEDDING_EVENT_STATE) == 2)
        score += 500;
    if (engine.VarGet(VAR_ELLI_DOCTOR_RIVAL_MARRIAGE_STATE) == 2)
        score += 500;
    if (engine.VarGet(VAR_KAREN_INTRODUCTION_EVENT_STATE) == 2)
        score += 500;
    if (engine.VarGet(VAR_POPURI_INTRODUCTION_EVENT_STATE) == 2)
        score += 500;
    if (engine.VarGet(VAR_ANN_INTRODUCTION_EVENT_STATE) == 2)
        score += 500;
    if (engine.VarGet(VAR_MARY_INTRODUCTION_EVENT_STATE) == 2)
        score += 500;
    if (engine.VarGet(VAR_ELLI_INTRODUCTION_EVENT_STATE) == 2)
        score += 500;

    if (engine.VarGet(VAR_TV_SHOPPING_REFRIGERATOR_DELIVERY_STATE) != TV_SHOPPING_DELIVERY_NOT_STARTED)
        score += 100;
    if (engine.VarGet(VAR_TV_SHOPPING_SHELF_DELIVERY_STATE) != TV_SHOPPING_DELIVERY_NOT_STARTED)
        score += 100;
    if (engine.VarGet(VAR_TV_SHOPPING_KITCHEN_DELIVERY_STATE) != TV_SHOPPING_DELIVERY_NOT_STARTED)
        score += 100;
    if (engine.VarGet(VAR_TV_SHOPPING_CARPET_DELIVERY_STATE) != TV_SHOPPING_DELIVERY_NOT_STARTED)
        score += 100;
    if (engine.VarGet(VAR_TV_SHOPPING_LARGE_BED_DELIVERY_STATE) != TV_SHOPPING_DELIVERY_NOT_STARTED)
        score += 100;
    if (engine.VarGet(VAR_TV_SHOPPING_KNIFE_DELIVERY_STATE) != TV_SHOPPING_DELIVERY_NOT_STARTED)
        score += 100;
    if (engine.VarGet(VAR_TV_SHOPPING_FRYING_PAN_DELIVERY_STATE) != TV_SHOPPING_DELIVERY_NOT_STARTED)
        score += 100;
    if (engine.VarGet(VAR_TV_SHOPPING_POT_DELIVERY_STATE) != TV_SHOPPING_DELIVERY_NOT_STARTED)
        score += 100;
    if (engine.VarGet(VAR_TV_SHOPPING_MIXER_DELIVERY_STATE) != TV_SHOPPING_DELIVERY_NOT_STARTED)
        score += 100;
    if (engine.VarGet(VAR_TV_SHOPPING_WHISK_DELIVERY_STATE) != TV_SHOPPING_DELIVERY_NOT_STARTED)
        score += 100;
    if (engine.VarGet(VAR_TV_SHOPPING_ROLLING_PIN_DELIVERY_STATE) != TV_SHOPPING_DELIVERY_NOT_STARTED)
        score += 100;
    if (engine.VarGet(VAR_TV_SHOPPING_OVEN_DELIVERY_STATE) != TV_SHOPPING_DELIVERY_NOT_STARTED)
        score += 100;
    if (engine.VarGet(VAR_TV_SHOPPING_SEASONING_SET_DELIVERY_STATE) != TV_SHOPPING_DELIVERY_NOT_STARTED)
        score += 100;
    if (engine.VarGet(VAR_TV_SHOPPING_POWER_BERRY_DELIVERY_STATE) != TV_SHOPPING_DELIVERY_NOT_STARTED)
        score += 100;
    if (engine.VarGet(VAR_TV_SHOPPING_MIRROR_DELIVERY_STATE) != TV_SHOPPING_DELIVERY_NOT_STARTED)
        score += 100;
    if (engine.VarGet(VAR_TV_SHOPPING_CLOCK_DELIVERY_STATE) != TV_SHOPPING_DELIVERY_NOT_STARTED)
        score += 100;
    if (engine.VarGet(VAR_BARLEY_FOAL_OFFER_EVENT_STATE) != 0)
        score += 100;
    if (engine.VarGet(VAR_BARLEY_REPLACEMENT_FOAL_EVENT_STATE) != 0)
        score += 100;
    if (engine.VarGet(VAR_RICK_AND_POPURI_RUSH_TO_SICK_LILLIA_EVENT_STATE) != 0)
        score += 100;
    if (engine.VarGet(VAR_LILLIA_READS_RODS_LETTER_EVENT_STATE) != 0)
        score += 100;
    if (engine.VarGet(VAR_RICK_CONFRONTS_KAI_ABOUT_POPURI_EVENT_STATE) != 0)
        score += 100;
    if (engine.VarGet(VAR_KAREN_COMFORTS_LONELY_RICK_EVENT_STATE) != 0)
        score += 100;
    if (engine.VarGet(VAR_POPURI_ASKS_KAI_FOR_NECKLACE_EVENT_STATE) != 0)
        score += 100;
    if (engine.VarGet(VAR_POPURI_PLANS_LILLIA_BIRTHDAY_GIFT_EVENT_STATE) != 0)
        score += 100;
    if (engine.VarGet(VAR_BARLEY_AND_DOUG_DISCUSS_JOANNAS_PHONE_CALL_EVENT_STATE) != 0)
        score += 100;
    if (engine.VarGet(VAR_EVENT_GUARD_STATE_003) != 0)
        score += 100;
    if (engine.VarGet(VAR_MAY_PHONE_CALL_WITH_JOANNA_EVENT_STATE) != 0)
        score += 100;
    if (engine.VarGet(VAR_SAIBARA_VISITS_ELLEN_EVENT_1_STATE) != 0)
        score += 100;
    if (engine.VarGet(VAR_SAIBARA_VISITS_ELLEN_EVENT_2_STATE) != 0)
        score += 100;
    if (engine.VarGet(VAR_GRAY_AND_KAI_FRIENDSHIP_EVENT_STATE) != 0)
        score += 100;
    if (engine.VarGet(VAR_EVENT_GUARD_STATE_005) != 0)
        score += 100;
    if (engine.VarGet(VAR_DUKE_GRAPE_HARVEST_INVITATION_EVENT_STATE) != 0)
        score += 100;
    if (engine.VarGet(VAR_CLIFF_PERMANENT_WINERY_JOB_EVENT_STATE) != 0)
        score += 100;
    if (engine.VarGet(VAR_CLIFF_WINERY_EMPLOYMENT_STATUS) != CLIFF_WINERY_NOT_EMPLOYED)
        score += 100;
    if (engine.VarGet(VAR_DUKE_AND_MANNA_SECRET_DRINKING_ARGUMENT_EVENT_STATE) != 0)
        score += 100;
    if (engine.VarGet(VAR_MANNA_FLATTERS_JEFF_EVENT_STATE) != 0)
        score += 100;
    if (engine.VarGet(VAR_BASIL_LETTER_ADVICE_EVENT_STATE) != 0)
        score += 100;
    if (engine.VarGet(VAR_BASIL_PUBLISHING_AWARD_EVENT_STATE) != 0)
        score += 100;
    if (engine.VarGet(VAR_ANNA_COOKING_LESSONS_INVITATION_EVENT_STATE) != 0)
        score += 100;
    if (engine.VarGet(VAR_ANNA_COOKING_LESSON_EVENT_STATE) != 0)
        score += 100;
    if (engine.VarGet(VAR_MARY_AND_GRAY_BOOK_AND_HEALTH_EVENT_STATE) != 0)
        score += 100;
    if (engine.VarGet(VAR_MARY_MARRIED_LIFE_AND_WRITING_EVENT_STATE) != 0)
        score += 100;
    if (engine.VarGet(VAR_FARM_INTRODUCTION_AND_SHIPPING_TUTORIAL_EVENT_STATE) != 0)
        score += 100;
    if (engine.VarGet(VAR_HARRIS_AJA_LETTER_ADVICE_EVENT_STATE) != 0)
        score += 100;
    if (engine.VarGet(VAR_HARRIS_AJA_LETTER_REJECTION_FOLLOWUP_EVENT_STATE) != 0)
        score += 100;
    if (engine.VarGet(VAR_ELLEN_WHITE_FLOWER_LEGEND_EVENT_STATE) != 0)
        score += 100;
    if (engine.VarGet(VAR_ELLEN_WHITE_FLOWER_DISCOVERY_EVENT_STATE) != 0)
        score += 100;
    if (engine.VarGet(VAR_ELLEN_GRANDFATHERS_HIDDEN_LETTER_EVENT_STATE) != 0)
        score += 100;
    if (engine.VarGet(VAR_ELLEN_KNITS_STOCKING_EVENT_STATE) != 0)
        score += 100;
    if (engine.VarGet(VAR_ELLI_AND_STU_PLAY_TOGETHER_EVENT_STATE) != 0)
        score += 100;
    if (engine.VarGet(VAR_WON_OFFERS_TO_BUY_JEFFS_PAINTING_EVENT_STATE) != 0)
        score += 100;
    if (engine.VarGet(VAR_JEFF_AND_SASHA_STORE_CREDIT_LESSON_EVENT_STATE) != 0)
        score += 100;
    if (engine.VarGet(VAR_MANNA_AJAS_DEPARTURE_ADVICE_FROM_FRIENDS_EVENT_STATE) != 0)
        score += 100;
    if (engine.VarGet(VAR_LILLIA_AND_SASHA_REMINISCE_ABOUT_JEFFS_MARRIAGE_EVENT_STATE) != 0)
        score += 100;
    if (engine.VarGet(VAR_KAREN_AND_DUKE_DRINKING_CONTEST_EVENT_STATE) != 0)
        score += 100;
    if (engine.VarGet(VAR_WON_AND_KAREN_FIRST_MEETING_AT_ZACKS_HOUSE_EVENT_STATE) != 0)
        score += 100;
    if (engine.VarGet(VAR_DOCTOR_REFLECTS_ON_PARENTS_AND_MEDICAL_CALLING_EVENT_STATE) != 0)
        score += 100;
    if (engine.VarGet(VAR_JEFF_BLOOD_TYPE_CORRECTION_EVENT_STATE) != 0)
        score += 100;
    if (engine.VarGet(VAR_ELLI_STUDIES_MEDICINE_FOR_ELLENS_LEGS_EVENT_STATE) != 0)
        score += 100;
    if (engine.VarGet(VAR_ELLI_TREATS_STUS_COLD_EVENT_STATE) != 0)
        score += 100;
    if (engine.VarGet(VAR_CARTER_CONFESSIONAL_DREAM_PREDICTS_GOOD_FORTUNE_EVENT_STATE) != 0)
        score += 100;
    if (engine.VarGet(VAR_CARTER_CHURCH_BACK_DOOR_MUSHROOM_SECRET_EVENT_STATE) != 0)
        score += 100;
    if (engine.VarGet(VAR_CLIFF_COLLAPSES_IN_SNOW_EVENT_STATE) != 0)
        score += 100;
    if (engine.VarGet(VAR_CLIFF_LEAVES_MINERAL_TOWN_EVENT_STATE) != 0)
        score += 100;
    if (engine.VarGet(VAR_DOUG_AND_DUKE_ARGUMENT_EVENT_STATE) != 0)
        score += 100;
    if (engine.VarGet(VAR_ANN_GIVES_DOUG_BIRTHDAY_PRESENT_EVENT_STATE) != 0)
        score += 100;
    if (engine.VarGet(VAR_ANN_AND_CLIFF_SIBLING_COMPARISON_ARGUMENT_EVENT_STATE) != 0)
        score += 100;
    if (engine.VarGet(VAR_POPURI_BRINGS_CUSTOMERS_TO_KAIS_BEACH_CAFE_EVENT_STATE) != 0)
        score += 100;
    if (engine.VarGet(VAR_KAI_RETURNS_FOR_SUMMER_EVENT_STATE) != 0)
        score += 100;
    if (engine.VarGet(VAR_GOTZ_LOSES_MOTIVATION_EVENT_STATE) != 0)
        score += 100;
    if (engine.VarGet(VAR_GOTZ_REGAINS_MOTIVATION_EVENT_STATE) != 0)
        score += 100;
    if (engine.VarGet(VAR_GOTZ_AND_HARRIS_PATROL_DISCUSSION_EVENT_STATE) != 0)
        score += 100;
    if (engine.VarGet(VAR_ZACK_VISITS_SICK_LILLIA_EVENT_STATE) != 0)
        score += 100;
    if (engine.VarGet(VAR_ZACK_GIVES_FISHING_ROD_EVENT_STATE) != 0)
        score += 100;
    if (engine.VarGet(VAR_ZACK_CONGRATULATES_CATCHING_EVERY_FISH_EVENT_STATE) != 0)
        score += 100;
    if (engine.VarGet(VAR_WON_INTRODUCTION_EVENT_STATE) != 0)
        score += 100;
    if (engine.VarGet(VAR_HARVEST_GODDESS_FIRST_OFFERING_EVENT_STATE) != 0)
        score += 100;
    if (engine.VarGet(VAR_HARVEST_GODDESS_MATCHMAKING_EVENT_STATE) != 0)
        score += 100;
    if (engine.VarGet(VAR_HARVEST_GODDESS_POWER_BERRY_EVENT_STATE) != 0)
        score += 100;
    if (engine.VarGet(VAR_KAPPA_FIRST_CUCUMBER_OFFERING_EVENT_STATE) != 0)
        score += 100;
    if (engine.VarGet(VAR_COLLECT_POWER_BERRY_EVENT_STATE) != 0)
        score += 100;
    if (engine.VarGet(VAR_KAPPA_MYSTIC_BERRY_REWARD_EVENT_STATE) != 0)
        score += 100;
    if (engine.VarGet(VAR_EVENT_GUARD_STATE_017) != 0)
        score += 100;
    if (engine.VarGet(VAR_HARVEST_GODDESS_JEWEL_EXCHANGE_EVENT_STATE) != 0)
        score += 100;
    if (engine.VarGet(VAR_KAPPA_JEWEL_EXCHANGE_EVENT_STATE) != 0)
        score += 100;
    if (engine.VarGet(VAR_JEWELS_OF_TRUTH_EXCHANGE_RETRY_STATE) != 0)
        score += 100;
    if (engine.VarGet(VAR_JEWELS_OF_TRUTH_REWARD_STATE) != 0)
        score += 100;
    if (engine.VarGet(VAR_ACHIEVEMENT_WALKED_10000_STEPS_STATE) != 0)
        score += 100;
    if (engine.VarGet(VAR_ACHIEVEMENT_WALKED_100000_STEPS_STATE) != 0)
        score += 100;
    if (engine.VarGet(VAR_ACHIEVEMENT_WALKED_1000000_STEPS_STATE) != 0)
        score += 100;
    if (engine.VarGet(VAR_ACHIEVEMENT_WALKED_10000000_STEPS_STATE) != 0)
        score += 100;
    if (engine.VarGet(VAR_ACHIEVEMENT_WALKED_100000000_STEPS_STATE) != 0)
        score += 100;
    if (engine.VarGet(VAR_ACHIEVEMENT_WALKED_1000000000_STEPS_STATE) != 0)
        score += 100;
    if (engine.VarGet(VAR_ACHIEVEMENT_SHIPPED_10000_ITEMS_STATE) != 0)
        score += 100;
    if (engine.VarGet(VAR_ACHIEVEMENT_SHIPPED_100000_ITEMS_STATE) != 0)
        score += 100;
    if (engine.VarGet(VAR_ACHIEVEMENT_SHIPPED_1000000_ITEMS_STATE) != 0)
        score += 100;
    if (engine.VarGet(VAR_ACHIEVEMENT_SHIPPED_10000000_ITEMS_STATE) != 0)
        score += 100;
    if (engine.VarGet(VAR_ACHIEVEMENT_SHIPPED_100000000_ITEMS_STATE) != 0)
        score += 100;
    if (engine.VarGet(VAR_ACHIEVEMENT_SHIPPED_1000000000_ITEMS_STATE) != 0)
        score += 100;
    if (engine.VarGet(VAR_ACHIEVEMENT_SHIPPED_EVERY_ITEM_KIND_STATE) != 0)
        score += 100;
    if (engine.VarGet(VAR_ACHIEVEMENT_CAUGHT_10000_FISH_STATE) != 0)
        score += 100;
    if (engine.VarGet(VAR_ACHIEVEMENT_CAUGHT_100000_FISH_STATE) != 0)
        score += 100;
    if (engine.VarGet(VAR_ACHIEVEMENT_CAUGHT_1000000_FISH_STATE) != 0)
        score += 100;
    if (engine.VarGet(VAR_ACHIEVEMENT_CAUGHT_10000000_FISH_STATE) != 0)
        score += 100;
    if (engine.VarGet(VAR_ACHIEVEMENT_CAUGHT_100000000_FISH_STATE) != 0)
        score += 100;
    if (engine.VarGet(VAR_ACHIEVEMENT_CAUGHT_1000000000_FISH_STATE) != 0)
        score += 100;
    if (engine.VarGet(VAR_ACHIEVEMENT_CAUGHT_EVERY_FISH_SPECIES_STATE) != 0)
        score += 100;
    if (engine.VarGet(VAR_ACHIEVEMENT_REACHED_SPRING_MINE_B100_STATE) != 0)
        score += 100;
    if (engine.VarGet(VAR_ACHIEVEMENT_REACHED_SPRING_MINE_B200_STATE) != 0)
        score += 100;
    if (engine.VarGet(VAR_ACHIEVEMENT_REACHED_SPRING_MINE_BOTTOM_STATE) != 0)
        score += 100;
    if (engine.VarGet(VAR_ACHIEVEMENT_COLLECTED_EVERY_SPRING_MINE_ITEM_STATE) != 0)
        score += 100;
    if (engine.VarGet(VAR_ACHIEVEMENT_COLLECTED_EVERY_LAKE_MINE_ITEM_STATE) != 0)
        score += 100;
    if (engine.VarGet(VAR_JEWEL_OF_TRUTH_FROM_REFRIGERATOR_COLLECTED) != 0)
        score += 100;
    if (engine.VarGet(VAR_JEWEL_OF_TRUTH_FROM_HORSE_RACE_PRIZE_EXCHANGE_COLLECTED) != 0)
        score += 100;
    if (engine.VarGet(VAR_JEWEL_OF_TRUTH_PURCHASED_FROM_WON) != 0)
        score += 100;
    if (engine.VarGet(VAR_JEWEL_OF_TRUTH_FROM_CALENDAR_COLLECTED) != 0)
        score += 100;
    if (engine.VarGet(VAR_JEWEL_OF_TRUTH_FROM_BOOKSHELF_COLLECTED) != 0)
        score += 100;
    if (engine.VarGet(VAR_JEWEL_OF_TRUTH_FROM_HARVEST_GODDESS_MATH_QUIZ_COLLECTED) != 0)
        score += 100;
    if (engine.VarGet(VAR_JEWEL_OF_TRUTH_FROM_DOG_HOUSE_COLLECTED) != 0)
        score += 100;
    if (engine.VarGet(VAR_JEWEL_OF_TRUTH_FROM_STREET_LAMP_COLLECTED) != 0)
        score += 100;
    if (engine.VarGet(VAR_JEWEL_OF_TRUTH_FROM_WATER_TANK_COLLECTED) != 0)
        score += 100;
    if (engine.VarGet(VAR_GAMECUBE_LINK_AWL_PLAYER_PROFILE_LEVEL) != 0)
        score += 100;
    if (engine.VarGet(VAR_GAMECUBE_LINK_AWL_CHILD_PROFILE_LEVEL) != 0)
        score += 100;
    if (engine.VarGet(VAR_GAMECUBE_LINK_AWL_TAKAKURA_PROFILE_LEVEL) != 0)
        score += 100;
    if (engine.VarGet(VAR_GAMECUBE_LINK_AWL_ROMANA_PROFILE_LEVEL) != 0)
        score += 100;
    if (engine.VarGet(VAR_GAMECUBE_LINK_AWL_LUMINA_PROFILE_LEVEL) != 0)
        score += 100;
    if (engine.VarGet(VAR_GAMECUBE_LINK_AWL_SEBASTIAN_PROFILE_LEVEL) != 0)
        score += 100;
    if (engine.VarGet(VAR_GAMECUBE_LINK_AWL_WALLY_PROFILE_LEVEL) != 0)
        score += 100;
    if (engine.VarGet(VAR_GAMECUBE_LINK_AWL_CHRIS_PROFILE_LEVEL) != 0)
        score += 100;
    if (engine.VarGet(VAR_GAMECUBE_LINK_AWL_HUGH_PROFILE_LEVEL) != 0)
        score += 100;
    if (engine.VarGet(VAR_GAMECUBE_LINK_AWL_GRANT_PROFILE_LEVEL) != 0)
        score += 100;
    if (engine.VarGet(VAR_GAMECUBE_LINK_AWL_SAMANTHA_PROFILE_LEVEL) != 0)
        score += 100;
    if (engine.VarGet(VAR_GAMECUBE_LINK_AWL_KATE_PROFILE_LEVEL) != 0)
        score += 100;
    if (engine.VarGet(VAR_GAMECUBE_LINK_AWL_GALEN_PROFILE_LEVEL) != 0)
        score += 100;
    if (engine.VarGet(VAR_GAMECUBE_LINK_AWL_NINA_PROFILE_LEVEL) != 0)
        score += 100;
    if (engine.VarGet(VAR_GAMECUBE_LINK_AWL_DARYL_PROFILE_LEVEL) != 0)
        score += 100;
    if (engine.VarGet(VAR_GAMECUBE_LINK_AWL_GUSTAFA_PROFILE_LEVEL) != 0)
        score += 100;
    if (engine.VarGet(VAR_GAMECUBE_LINK_AWL_CODY_PROFILE_LEVEL) != 0)
        score += 100;
    if (engine.VarGet(VAR_GAMECUBE_LINK_AWL_KASSEY_PROFILE_LEVEL) != 0)
        score += 100;
    if (engine.VarGet(VAR_GAMECUBE_LINK_AWL_PATRICK_PROFILE_LEVEL) != 0)
        score += 100;
    if (engine.VarGet(VAR_GAMECUBE_LINK_AWL_MURREY_PROFILE_LEVEL) != 0)
        score += 100;
    if (engine.VarGet(VAR_GAMECUBE_LINK_AWL_TIM_PROFILE_LEVEL) != 0)
        score += 100;
    if (engine.VarGet(VAR_GAMECUBE_LINK_AWL_LOU_OR_RUBY_PROFILE_LEVEL) != 0)
        score += 100;
    if (engine.VarGet(VAR_GAMECUBE_LINK_AWL_NAMI_PROFILE_LEVEL) != 0)
        score += 100;
    if (engine.VarGet(VAR_GAMECUBE_LINK_AWL_ROCK_PROFILE_LEVEL) != 0)
        score += 100;
    if (engine.VarGet(VAR_GAMECUBE_LINK_AWL_GRIFFIN_PROFILE_LEVEL) != 0)
        score += 100;
    if (engine.VarGet(VAR_GAMECUBE_LINK_AWL_MUFFY_PROFILE_LEVEL) != 0)
        score += 100;
    if (engine.VarGet(VAR_GAMECUBE_LINK_AWL_CARTER_PROFILE_LEVEL) != 0)
        score += 100;
    if (engine.VarGet(VAR_GAMECUBE_LINK_AWL_FLORA_PROFILE_LEVEL) != 0)
        score += 100;
    if (engine.VarGet(VAR_GAMECUBE_LINK_AWL_VESTA_PROFILE_LEVEL) != 0)
        score += 100;
    if (engine.VarGet(VAR_GAMECUBE_LINK_AWL_MARLIN_PROFILE_LEVEL) != 0)
        score += 100;
    if (engine.VarGet(VAR_GAMECUBE_LINK_AWL_CELIA_PROFILE_LEVEL) != 0)
        score += 100;
    if (engine.VarGet(VAR_GAMECUBE_LINK_AWL_HARDY_PROFILE_LEVEL) != 0)
        score += 100;
    if (engine.VarGet(VAR_GAMECUBE_LINK_AWL_VAN_PROFILE_LEVEL) != 0)
        score += 100;
    if (engine.VarGet(VAR_GAMECUBE_LINK_AWL_MOOKY_PROFILE_LEVEL) != 0)
        score += 100;
    if (engine.VarGet(VAR_GAMECUBE_LINK_AWL_NAK_PROFILE_LEVEL) != 0)
        score += 100;
    if (engine.VarGet(VAR_GAMECUBE_LINK_AWL_NIC_PROFILE_LEVEL) != 0)
        score += 100;
    if (engine.VarGet(VAR_GAMECUBE_LINK_AWL_FLAK_PROFILE_LEVEL) != 0)
        score += 100;
    if (engine.VarGet(VAR_HARVEST_GODDESS_ROCK_PAPER_SCISSORS_100_WIN_ACHIEVEMENT_RECORDED) != 0)
        score += 100;
    if (engine.VarGet(VAR_HARVEST_GODDESS_NUMBER_GUESSING_100_WIN_ACHIEVEMENT_RECORDED) != 0)
        score += 100;
    if (engine.VarGet(VAR_WON_PURPLE_HEART_APPLE_MIXUP_EVENT_COMPLETED) != 0)
        score += 100;
    if (engine.VarGet(VAR_WON_APPLE_SHUFFLE_GAME_INTRODUCED) != 0)
        score += 100;
    if (engine.VarGet(VAR_FARM_DEGREE_100_POINT_EVENT_RECORDED) != 0)
        score += 100;
    if (engine.VarGet(VAR_WON_ITEM_SELLING_SERVICE_UNLOCKED) != 0)
        score += 100;
    if (engine.VarGet(VAR_ALL_SEVEN_RINGS_OBTAINED) != 0)
        score += 100;
    if (engine.VarGet(VAR_TV_FAIRY_AND_ME_HIS_STORY_COMPLETED) != 0)
        score += 100;
    if (engine.VarGet(VAR_TV_CARD_COLLECTOR_CHISATO_COMPLETED) != 0)
        score += 100;
    if (engine.VarGet(VAR_TV_MY_DEAR_PRINCESS_COMPLETED) != 0)
        score += 100;
    if (engine.VarGet(VAR_TV_AARON_CHANGES_COMPLETED) != 0)
        score += 100;
    if (engine.VarGet(VAR_TV_MECHABOT_ULTROR_COMPLETED) != 0)
        score += 100;
    if (engine.VarGet(VAR_TV_MECHABOT_ULTROR_ZERO_COMPLETED) != 0)
        score += 100;
    if (engine.VarGet(VAR_TV_ST_EMERALD_ACADEMY_COMPLETED) != 0)
        score += 100;
    if (engine.VarGet(VAR_TV_STAR_LILY_BANDIT_GIRL_COMPLETED) != 0)
        score += 100;
    if (engine.VarGet(VAR_TV_FAIRY_AND_ME_HER_STORY_COMPLETED) != 0)
        score += 100;

    score /= 100;
    if (score > 1000)
        score = 1000;
    return score;
}

u32 GetFarmDegreeHeroineScore(FarmDegree const * degree)
{
    GameStateSaveImage const * game;
    // Keep the save pointer in r5 through the first berry lookup.
    do {
        game = degree->game;
    } while (0);
    u32 years = game->clock.calendar.GetYear(200);
    if (years > 200)
        years = 200;
    u32 score = years * 100;
    score += GetFarmerPowerBerryCount(degree->game->farmer) * 1000;
    if (HasFarmerMysticBerry(degree->game->farmer))
        score += 5000;

    GameEventState const & events = degree->game->event_state;
    if (events.rings.anniversary)
        score += 3000;
    if (events.rings.ten_million_steps)
        score += 3000;
    if (events.rings.birthday)
        score += 3000;
    if (events.rings.wedding)
        score += 3000;
    if (events.rings.mailbox)
        score += 3000;
    if (events.rings.starry_night)
        score += 3000;
    if (events.rings.winter_thanksgiving)
        score += 3000;

    u32 steps = degree->game->farmer.GetStepCount();
    if (steps > 10000)
        steps = 10000;
    score += steps;
    score += GetFarmerMoleHitCount(degree->game->farmer);
    score += GetDeepestMineFloor(degree->game->farmer) * 100;
    score /= 100;
    if (score > 1000)
        score = 1000;
    return score;
}

extern char const gCppRuntimeError_FarmDegree[] =
    "Error";

#include FOMT_TEXT_INCLUDE(farm_degree.cc)

char const * const gFarmDegreeLabels[] = {
    gText_FarmDegree_Shipment,
    gText_FarmDegree_Fishing,
    gText_FarmDegree_Animals,
    gText_FarmDegree_People,
    gText_FarmDegree_Cooking,
    gText_FarmDegree_Building,
    gText_FarmDegree_Tools,
    gText_FarmDegree_Letters,
    gText_FarmDegree_Events,
    gText_FarmDegree_Heroine,
    gText_FarmDegree_Total,
};
