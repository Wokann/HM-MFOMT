#ifndef COOKING_RECIPE_INVENTORY_HH
#define COOKING_RECIPE_INVENTORY_HH

#include "cooking_recipe_types.hh"

#include <algorithm>

inline CookingRecipeRecord::CookingRecipeRecord()
    : recipe_id(0), utensil_mask(0), learned(false)
{
    for (i32 i = 0; i < static_cast<i32>(ARRAY_COUNT(ingredients)); ++i)
        ingredients[i] = 0;
}

#endif // COOKING_RECIPE_INVENTORY_HH
