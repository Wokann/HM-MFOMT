#ifndef COOKING_RECIPE_INVENTORY_HH
#define COOKING_RECIPE_INVENTORY_HH

#include "cooking_recipe.hh"

// The original constructor keeps one record per consecutive run of equal
// definition IDs. It assumes the list fits 128 records; it does not globally
// deduplicate IDs or perform a capacity check.
struct CookingRecipeInventory
{
    CookingRecipeInventory();
    void CopyRecipe(CookingRecipeRecord * output, u32 index) const;
    void LearnRecipe(CookingRecipeRecord const * recipe);
    u32 CountLearnedRecipes() const;
    // Result IDs are ITEM_FOOD_* + 1. A true return marks a first occurrence.
    // The caller queues a Lou or Ruby reward dialogue for a first occurrence.
    bool RecordFailedDish(u16 result_id);
    // One-based food results end at ITEM_FOOD_NONE; article results follow.
    u32 CountLearnedFoodRecipes() const;
    CookingRecipeEvaluation GetLearnedFoodRecipe(u32 ordinal) const;
    void RecordCookingAchievement();
    bool IsCookingAchievementRecorded() const;

    CookingRecipeRecord records[128];
    bool failed_dish;
    bool failed_drink;
    bool failed_pot_dish;
    bool failed_dessert;
    bool failed_bread;
    bool failed_noodles;
    bool cooking_achievement_recorded;
    u8 record_count;
};


#endif // COOKING_RECIPE_INVENTORY_HH
