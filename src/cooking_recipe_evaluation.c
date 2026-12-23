#include "cooking_recipe.hh"

static inline i16 CountRemainingIngredients(u16 const * ingredients)
{
    i16 count = 0;
    i32 slot;
    u16 const * ingredient = ingredients;

    for (slot = 0; slot < COOKING_INGREDIENT_SLOTS; ++slot)
    {
        if (*ingredient != 0)
        {
            i16 const next = count + 1;
            count = next;
        }
        ++ingredient;
    }

    return count;
}

CookingRecipeEvaluation EvaluateCookingRecipe(CookingRecipeRecord const * recipe)
{
    u16 ingredients[COOKING_INGREDIENT_SLOTS];
    CookingRecipeEvaluation result;
    CookingRecipeDefinition const * definition = gCookingRecipeDefinitions;
    u16 const * recipe_ingredients;

    result.recipe_id = 0;
    result.utensil_mask = recipe->utensil_mask;
    if (definition->recipe_id != 0)
        recipe_ingredients = recipe->ingredients;

    for (; definition->recipe_id != 0; ++definition)
    {
        u16 const * required;
        u32 requirements;
        u32 mask;
        u32 rejected;
        u32 utensils;
        u16 * ingredient;

        result.stamina_bonus = 0;
        result.fatigue_bonus = 0;
        utensils = recipe->utensil_mask;

        // Each rule consumes its own copy of the selected ingredients.
        {
            i32 slot;
            for (slot = 0; slot < COOKING_INGREDIENT_SLOTS; ++slot)
                ingredients[slot] = recipe_ingredients[slot];
        }

        rejected = 0;
        requirements = definition->utensil_requirements;
        if (requirements & COOKING_RECIPE_REQUIRE_FRYING_PAN_OR_OVEN)
        {
            u32 const alternatives = COOKING_UTENSIL_FRYING_PAN | COOKING_UTENSIL_OVEN;
            mask = utensils & alternatives;
            if (mask != COOKING_UTENSIL_FRYING_PAN)
                rejected = (mask != COOKING_UTENSIL_OVEN);
            utensils &= (u16)~alternatives;
        }

        {
            i32 index;

            for (index = 0; index < COOKING_UTENSIL_BITS; ++index)
            {
                mask = (1u << index) & definition->utensil_requirements;
                if (mask != 0)
                {
                    if (utensils & mask)
                        utensils ^= mask;
                    else
                    {
                        rejected = 1;
                        break;
                    }
                }
            }
        }

        if (utensils != 0 && definition->optional_utensils != NULL)
        {
            CookingRecipeBonusEntry const * utensil_bonus = definition->optional_utensils;
            u32 optional_mask = utensil_bonus->key;
            while (optional_mask != 0)
            {
                if (utensils & optional_mask)
                {
                    utensils ^= optional_mask;
                    result.stamina_bonus += utensil_bonus->stamina_bonus;
                    result.fatigue_bonus = utensil_bonus->fatigue_bonus + result.fatigue_bonus;
                }
                ++utensil_bonus;
                optional_mask = utensil_bonus->key;
            }
        }
        if (utensils != 0)
            rejected = 1;

        for (required = definition->required_ingredients; *required != 0; ++required)
        {
            i16 matched_slot = -1;
            switch (*required)
            {
            case COOKING_INGREDIENT_ANY_EGG: {
                i32 slot;
                for (slot = 0; slot < COOKING_INGREDIENT_SLOTS; ++slot)
                {
                    if ((u16)(ingredients[slot] - (ITEM_FOOD_REGULAR_QUALITY_EGG + 1))
                        <= ITEM_FOOD_X_EGG - ITEM_FOOD_REGULAR_QUALITY_EGG)
                    {
                        matched_slot = slot;
                        break;
                    }
                }
                break;
            }
            case COOKING_INGREDIENT_ANY_MILK: {
                i32 slot;
                for (slot = 0; slot < COOKING_INGREDIENT_SLOTS; ++slot)
                {
                    if ((u16)(ingredients[slot] - (ITEM_FOOD_MILK_S + 1))
                        <= ITEM_FOOD_MILK_X - ITEM_FOOD_MILK_S)
                    {
                        matched_slot = slot;
                        break;
                    }
                }
                break;
            }
            case COOKING_INGREDIENT_ANY_CHEESE: {
                i32 slot;
                for (slot = 0; slot < COOKING_INGREDIENT_SLOTS; ++slot)
                {
                    if ((u16)(ingredients[slot] - (ITEM_FOOD_CHEESE_S + 1))
                        <= ITEM_FOOD_CHEESE_X - ITEM_FOOD_CHEESE_S)
                    {
                        matched_slot = slot;
                        break;
                    }
                }
                break;
            }
            case COOKING_INGREDIENT_ANY_MAYONNAISE: {
                i32 slot;
                for (slot = 0; slot < COOKING_INGREDIENT_SLOTS; ++slot)
                {
                    if ((u16)(ingredients[slot] - (ITEM_FOOD_MAYONNAISE_S + 1))
                        <= ITEM_FOOD_MAYONNAISE_X - ITEM_FOOD_MAYONNAISE_S)
                    {
                        matched_slot = slot;
                        break;
                    }
                }
                break;
            }
            default: {
                i32 slot = 0;
                u16 item_code = *required & COOKING_INGREDIENT_ITEM_MASK;
                u16 more_alternatives = *required & COOKING_INGREDIENT_OR_NEXT;

                ingredient = ingredients;
                do
                {
                    if (*ingredient == item_code)
                    {
                        matched_slot = slot;
                        // Consume this choice and skip the rest of its alternatives.
                        while (more_alternatives != 0)
                            more_alternatives = *++required & COOKING_INGREDIENT_OR_NEXT;
                        break;
                    }
                    ++ingredient;
                    ++slot;
                } while (slot < COOKING_INGREDIENT_SLOTS);
                break;
            }
            }

            if (matched_slot == -1)
            {
                if (!(*required & COOKING_INGREDIENT_OR_NEXT))
                {
                    rejected = 1;
                    break;
                }
            }
            else
                ingredients[matched_slot] = 0;
        }

        if (CountRemainingIngredients(ingredients) != 0 && definition->optional_ingredients != NULL)
        {
            CookingRecipeBonusEntry const * ingredient_bonus;

            for (ingredient_bonus = definition->optional_ingredients;
                ingredient_bonus->key != 0; ++ingredient_bonus)
            {
                i32 bonus_slot;

                for (bonus_slot = 0; bonus_slot < COOKING_INGREDIENT_SLOTS; ++bonus_slot)
                {
                    ingredient = &ingredients[bonus_slot];
                    if (*ingredient == ingredient_bonus->key)
                    {
                        *ingredient = 0;
                        result.stamina_bonus += ingredient_bonus->stamina_bonus;
                        result.fatigue_bonus = ingredient_bonus->fatigue_bonus + result.fatigue_bonus;
                        break;
                    }
                }
            }
        }

        if (CountRemainingIngredients(ingredients) != 0)
            rejected = 1;

        if (rejected == 0)
        {
            result.recipe_id = definition->recipe_id;
            break;
        }
    }

    return result;
}
