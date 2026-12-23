#include "config.h"
#include "scene_cooking.hh"

char const gText_StaminaRecoveryStatus[9][29] = {
    "SR: Greatly down",
    "SR: Fairly down",
    "SR: Somewhat down",
    "SR: Slightly down",
    "SR: No change",
    "SR: Slightly up",
    "SR: Somewhat up",
    "SR: Fairly up",
    "SR: Greatly up",
};

char const gText_FatigueRecoveryStatus[18][29] = {
    "FR: Also greatly down",
    "FR: Greatly down",
    "FR: Also fairly down",
    "FR: Fairly down",
    "FR: Also somewhat down",
    "FR: Somewhat down",
    "FR: Also slightly down",
    "FR: Slightly down",
    "FR: Also no change",
    "FR: No change",
    "FR: Also slightly up",
    "FR: Slightly up",
    "FR: Also somewhat up",
    "FR: Somewhat up",
    "FR: Also fairly up",
    "FR: Fairly up",
    "FR: Also greatly up",
    "FR: Greatly up",
};

char const gText_Cooking_SeasoningSet[] =
    "Seasoning Set";

char const gText_Cooking_CompleteUtensilSelection[] =
    "Tool selection done.\r\n"
    "Next ingredients.";

#ifndef UNIFY_REGIONS
char const gText_Cooking_WrappedGiftPrefix[] =
    "A wrapped";
#endif

char const gText_Cooking_WrappedGiftDescription[] =
    "\r\n"
#ifdef BUGFIX
    "wrapped for a gift.\r\n";
#else
    "wrapped for a gift.r\n";
#endif

char const gText_Cooking_FollowRecipe[] =
    "Follow the recipe.";

char const gText_Cooking_ImproviseRecipe[] =
    "Improvise.";

char const gText_Cooking_MakeAnotherRecipe[] =
    "Make another recipe.";

char const gText_Cooking_NotEnoughIngredients[] =
    "Not enough ingredients.";

char const gText_Cooking_UseTheseIngredients[] =
    "Ready to cook.";

char const gText_Cooking_RestartIngredients[] =
    "Change ingredients.";

char const gText_Cooking_RestartUtensils[] =
    "Change tools.";

char const gText_Cooking_ResultFailure[] =
    "It didn't work...{Press}";

char const gText_Cooking_ResultSuccessNewRecipe[] =
    "The \xFF \r\n"
    "is done!\r\n"
    "Keep the recipe!{Press}";

char const gText_Cooking_ResultSuccess[] =
    "The \xFF is\r\n"
    "done!{Press}";

char const gText_Cooking_ResultComparison[] =
    "Compare to the previous one:\r\n"
    "\xF0\r\n"
    "\xF1{Press}";

char const gText_Cooking_Recipe_MakeThis[] =
    "Make this the recipe.";

char const gText_Cooking_Recipe_LeaveAsIs[] =
    "Leave recipe as is.";

char const gText_Cooking_Recipe_ViewCurrent[] =
    "View current recipe.";

char const gText_Cooking_Recipe_IngredientsRequired[] =
    "Select ingredients to\r\n"
    "start cooking.{Press}";

char const gText_Cooking_Recipe_ListTitle[23] =
    "Recipe List";

char const gText_Cooking_Recipe_Utensils[] =
    "Tools";

char const gText_Cooking_Recipe_Ingredients[] =
    "Items";

#ifdef UNIFY_REGIONS
char const gText_Cooking_Recipe_Rewrite[] =
    "Rewrite recipe.";

char const gText_Cooking_Recipe_LeaveAsIs_2[] =
    "Leave recipe as is.";

char const gText_Cooking_Recipe_ViewNew[] =
    "View new recipe.";

char const gText_Cooking_Recipe_UseIngredients[] =
    "Items";
#endif

char const gText_Cooking_Recipe_Empty[] =
    "";

#ifdef UNIFY_REGIONS
char const gText_Cooking_Recipe_StorageItems[] =
    "Item";

char const gText_Cooking_Recipe_StorageFridge[] =
    "Fridge";

char const gText_Cooking_Recipe_SelectionNames[13][12] = {
    "　　　　　",
    "Knife     ",
    "Frying Pan",
    "Pot       ",
    "Mixer     ",
    "Whisk     ",
    "Rolling Pin",
    "Oven      ",
    "Sugar     ",
    "Salt      ",
    "Vinegar   ",
    "Soy Sauce ",
    "Miso      ",
};
#else
CookingRecipeStorageLabels const gText_Cooking_Recipe_StorageHeader = {
    "Fridge",
    {
        "　　　　　",
        "Knife     ",
        "Frying Pan",
        "Pot       ",
        "Mixer     ",
        "Whisk     ",
        "Rolling Pin",
        "Oven      ",
        "Sugar     ",
        "Salt      ",
        "Vinegar   ",
        "Soy Sauce ",
        "Miso      ",
    },
};
#endif
