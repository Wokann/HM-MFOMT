#ifndef SCENE_COOKING_HH
#define SCENE_COOKING_HH

#include "prelude.h"

extern char const gText_Cooking_Recipe_PageBreak[];
extern u16 const gCookingRecipeUtensilIconIds[8];
extern char const gText_StaminaRecoveryStatus[9][29];
extern char const gText_FatigueRecoveryStatus[18][29];
extern char const gText_Cooking_SeasoningSet[];
extern char const gText_Cooking_CompleteUtensilSelection[];
extern char const gText_Cooking_WrappedGiftDescription[];
extern char const gText_Cooking_WrappedGiftDescription_2[];
extern char const gText_Cooking_FollowRecipe[];
extern char const gText_Cooking_ImproviseRecipe[];
extern char const gText_Cooking_MakeAnotherRecipe[];
extern char const gText_Cooking_NotEnoughIngredients[];
extern char const gText_Cooking_UseTheseIngredients[];
extern char const gText_Cooking_RestartIngredients[];
extern char const gText_Cooking_RestartUtensils[];
extern char const gText_Cooking_Recipe_MakeThis[];
extern char const gText_Cooking_Recipe_ViewCurrent[];
extern char const gText_Cooking_Recipe_Rewrite[];
extern char const gText_Cooking_Recipe_ViewNew[];
extern char const gText_Cooking_Recipe_ListTitle[];
extern char const gText_Cooking_Recipe_Utensils[];
extern char const gText_Cooking_Recipe_Ingredients[];
extern char const gText_Cooking_Recipe_UseIngredients[];
extern char const gText_Cooking_Recipe_IngredientsRequired[];
extern char const gText_Cooking_Recipe_Empty[];
#if defined(REGION_JP)
extern char const gText_Cooking_Recipe_StorageHeader[];
extern char const gText_Cooking_Recipe_SelectionNames[13][11];
#elif defined(REGION_US)
extern char const gText_Cooking_Recipe_StorageFridge[13];
extern char const gText_Cooking_Recipe_SelectionNames[13][12];
#endif
extern char const gText_Cooking_ResultFailure[];
extern char const gText_Cooking_ResultSuccessNewRecipe[];
extern char const gText_Cooking_ResultSuccess[];
extern char const gText_Cooking_ResultComparison[];
extern char const gText_Cooking_Recipe_LeaveAsIs[];
extern char const gText_Cooking_Recipe_LeaveAsIs_2[];

#endif // SCENE_COOKING_HH
