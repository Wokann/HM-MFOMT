#ifndef COOKING_RECIPE_HH
#define COOKING_RECIPE_HH

#include "constants/food.h"
#include "prelude.h"
#ifdef __cplusplus
#include "item.hh"
#endif

enum {
    COOKING_INGREDIENT_SLOTS = 8,
    COOKING_SEASONING_FIRST_BIT = 7,
    COOKING_SEASONING_COUNT = 5,
    COOKING_UTENSIL_BITS = COOKING_SEASONING_FIRST_BIT + COOKING_SEASONING_COUNT,
    COOKING_ARTICLE_BASE = ITEM_FOOD_NONE + 1,
};

enum CookingUtensilMask
{
    COOKING_UTENSIL_KNIFE         = 0x001,
    COOKING_UTENSIL_FRYING_PAN    = 0x002,
    COOKING_UTENSIL_POT           = 0x004,
    COOKING_UTENSIL_MIXER         = 0x008,
    COOKING_UTENSIL_WHISK         = 0x010,
    COOKING_UTENSIL_ROLLING_PIN   = 0x020,
    COOKING_UTENSIL_OVEN          = 0x040,
    COOKING_UTENSIL_SUGAR         = 0x080,
    COOKING_UTENSIL_SALT          = 0x100,
    COOKING_UTENSIL_VINEGAR       = 0x200,
    COOKING_UTENSIL_SOY_SAUCE     = 0x400,
    COOKING_UTENSIL_MISO          = 0x800,
    COOKING_UTENSIL_SEASONING_SET = COOKING_UTENSIL_SUGAR | COOKING_UTENSIL_SALT
                                  | COOKING_UTENSIL_VINEGAR | COOKING_UTENSIL_SOY_SAUCE
                                  | COOKING_UTENSIL_MISO,
};

// This recipe flag requires exactly one of the frying pan and the oven.
#define COOKING_RECIPE_REQUIRE_FRYING_PAN_OR_OVEN 0x1000

// Required ingredient lists accept grade groups in addition to one-based item
// codes. The egg group spans Regular through X quality and excludes Spa-Boiled.
// OR_NEXT continues an alternative group with the following key.
#define COOKING_INGREDIENT_ANY_EGG        0x0200
#define COOKING_INGREDIENT_ANY_MILK       0x0201
#define COOKING_INGREDIENT_ANY_CHEESE     0x0202
#define COOKING_INGREDIENT_ANY_MAYONNAISE 0x0203
#define COOKING_INGREDIENT_ITEM_MASK      0x0FFF
#define COOKING_INGREDIENT_OR_NEXT        0x8000

// Bits 0..11 select utensils. Bit 12 records that this recipe has been learned.
// Preserve the other three bits when updating the record.
typedef struct CookingRecipeRecord
{
#ifdef __cplusplus
    CookingRecipeRecord();
#endif

    u16 recipe_id; // One-based food/article result ID, not an ItemFoodId.
    u16 ingredients[COOKING_INGREDIENT_SLOTS];
    u32 utensil_mask : COOKING_UTENSIL_BITS;
    u32 learned : 1;
    u32 : 3;
} CookingRecipeRecord;

#ifdef __cplusplus
inline CookingRecipeRecord::CookingRecipeRecord()
    : recipe_id(0), utensil_mask(0), learned(false)
{
    for (i32 i = 0; i < static_cast<i32>(ARRAY_COUNT(ingredients)); ++i)
        ingredients[i] = 0;
}
#endif

// The native evaluation result is copied as twenty bytes. It is not a saved
// CookingRecipeRecord: only its first eight bytes have identified fields.
typedef struct CookingRecipeEvaluation
{
    u16 recipe_id; // Food or article code; zero means no matching recipe.
    i16 stamina_bonus;
    i16 fatigue_bonus;
    u16 utensil_mask;
    u8 evaluation_unknown[12];

#ifdef __cplusplus
    Food ToFood() const
    {
        if (recipe_id != 0) {
            Food food(recipe_id - 1);
            food.AddBonuses(stamina_bonus, fatigue_bonus);
            return food;
        }
        return Food(ITEM_FOOD_BREAD);
    }
#endif
} CookingRecipeEvaluation;

// Optional ingredients compare the key directly with the selected item code.
// Optional utensils use a bit mask. Both lists end with a zero key.
typedef struct ALIGN(4) CookingRecipeBonusEntry
{
    u16 key;
    i8 stamina_bonus;
    i8 fatigue_bonus;
} CookingRecipeBonusEntry;

// A zero recipe_id terminates the table.
typedef struct CookingRecipeDefinition
{
    u16 recipe_id;
    u16 base_stamina;
    i16 base_fatigue;
    u16 utensil_requirements;
    u16 const * required_ingredients; // Zero-terminated list of item or grade-group keys.
    CookingRecipeBonusEntry const * optional_ingredients;
    CookingRecipeBonusEntry const * optional_utensils;
} CookingRecipeDefinition;

typedef struct CookingRecipeInventoryMaskEntry
{
    u16 required_mask;
    u16 selected_value;
} CookingRecipeInventoryMaskEntry;

// Ingredient and utensil lists follow gCookingRecipeDefinitions in ROM.
// Multiple recipes may reference the same list.
typedef struct ALIGN(4) CookingRecipeDefinitionPayload
{
    u16 recipe_000_required_ingredients[3];
    u16 recipe_001_required_ingredients[3];
    CookingRecipeBonusEntry recipe_001_optional_ingredients[2];
    u16 recipe_002_required_ingredients[3];
    CookingRecipeBonusEntry recipe_002_optional_ingredients[3];
    u16 recipe_003_required_ingredients[3];
    CookingRecipeBonusEntry recipe_003_optional_ingredients[4];
    u16 recipe_004_required_ingredients[3];
    CookingRecipeBonusEntry recipe_004_optional_ingredients[5];
    u16 recipe_005_required_ingredients[3];
    u16 recipe_006_required_ingredients[6];
    CookingRecipeBonusEntry recipe_005_optional_ingredients[6];
    u16 recipe_007_required_ingredients[6];
    u16 recipe_008_required_ingredients[6];
    u16 recipe_009_required_ingredients[6];
    u16 recipe_010_required_ingredients[4];
    u16 recipe_012_required_ingredients[5];
    CookingRecipeBonusEntry recipe_012_optional_ingredients[36];
    CookingRecipeBonusEntry recipe_012_optional_utensils[4];
    u16 recipe_013_required_ingredients[3];
    CookingRecipeBonusEntry recipe_013_optional_ingredients[57];
    CookingRecipeBonusEntry recipe_013_optional_utensils[6];
    u16 recipe_014_required_ingredients[3];
    CookingRecipeBonusEntry recipe_014_optional_ingredients[57];
    CookingRecipeBonusEntry recipe_014_optional_utensils[5];
    u16 recipe_015_required_ingredients[1];
    CookingRecipeBonusEntry recipe_015_optional_ingredients[30];
    CookingRecipeBonusEntry recipe_015_optional_utensils[6];
    u16 recipe_016_required_ingredients[3];
    CookingRecipeBonusEntry recipe_016_optional_ingredients[19];
    CookingRecipeBonusEntry recipe_016_optional_utensils[4];
    u16 recipe_017_required_ingredients[4];
    CookingRecipeBonusEntry recipe_017_optional_ingredients[39];
    CookingRecipeBonusEntry recipe_017_optional_utensils[5];
    u16 recipe_018_required_ingredients[5];
    CookingRecipeBonusEntry recipe_018_optional_ingredients[48];
    CookingRecipeBonusEntry recipe_018_optional_utensils[3];
    u16 recipe_019_required_ingredients[5];
    CookingRecipeBonusEntry recipe_019_optional_ingredients[42];
    CookingRecipeBonusEntry recipe_019_optional_utensils[3];
    u16 recipe_020_required_ingredients[6];
    CookingRecipeBonusEntry recipe_020_optional_ingredients[11];
    CookingRecipeBonusEntry recipe_020_optional_utensils[5];
    u16 recipe_021_required_ingredients[9];
    CookingRecipeBonusEntry recipe_021_optional_ingredients[18];
    CookingRecipeBonusEntry recipe_021_optional_utensils[5];
    u16 recipe_022_required_ingredients[4];
    CookingRecipeBonusEntry recipe_022_optional_ingredients[17];
    CookingRecipeBonusEntry recipe_022_optional_utensils[5];
    u16 recipe_023_required_ingredients[6];
    CookingRecipeBonusEntry recipe_023_optional_ingredients[24];
    CookingRecipeBonusEntry recipe_023_optional_utensils[5];
    u16 recipe_024_required_ingredients[11];
    u16 recipe_025_required_ingredients[3];
    CookingRecipeBonusEntry recipe_024_optional_ingredients[28];
    CookingRecipeBonusEntry recipe_024_optional_utensils[5];
    u16 recipe_026_required_ingredients[12];
    u16 recipe_027_required_ingredients[3];
    u16 recipe_028_required_ingredients[4];
    CookingRecipeBonusEntry recipe_026_optional_ingredients[36];
    CookingRecipeBonusEntry recipe_026_optional_utensils[5];
    u16 recipe_029_required_ingredients[2];
    CookingRecipeBonusEntry recipe_029_optional_utensils[4];
    u16 recipe_030_required_ingredients[3];
    CookingRecipeBonusEntry recipe_030_optional_ingredients[2];
    CookingRecipeBonusEntry recipe_030_optional_utensils[3];
    u16 recipe_011_required_ingredients[2];
    CookingRecipeBonusEntry recipe_011_optional_utensils[3];
    u16 recipe_031_required_ingredients[2];
    CookingRecipeBonusEntry recipe_031_optional_ingredients[3];
    CookingRecipeBonusEntry recipe_031_optional_utensils[3];
    u16 recipe_032_required_ingredients[3];
    CookingRecipeBonusEntry recipe_032_optional_ingredients[8];
    CookingRecipeBonusEntry recipe_032_optional_utensils[3];
    u16 recipe_033_required_ingredients[2];
    CookingRecipeBonusEntry recipe_033_optional_utensils[3];
    u16 recipe_034_required_ingredients[3];
    u16 recipe_035_required_ingredients[2];
    CookingRecipeBonusEntry recipe_035_optional_ingredients[2];
    CookingRecipeBonusEntry recipe_035_optional_utensils[3];
    u16 recipe_036_required_ingredients[2];
    CookingRecipeBonusEntry recipe_036_optional_ingredients[15];
    CookingRecipeBonusEntry recipe_036_optional_utensils[2];
    u16 recipe_037_required_ingredients[2];
    CookingRecipeBonusEntry recipe_037_optional_ingredients[3];
    CookingRecipeBonusEntry recipe_037_optional_utensils[4];
    u16 recipe_038_required_ingredients[2];
    CookingRecipeBonusEntry recipe_038_optional_ingredients[2];
    CookingRecipeBonusEntry recipe_038_optional_utensils[5];
    u16 recipe_039_required_ingredients[4];
    CookingRecipeBonusEntry recipe_039_optional_ingredients[15];
    CookingRecipeBonusEntry recipe_039_optional_utensils[2];
    u16 recipe_040_required_ingredients[2];
    CookingRecipeBonusEntry recipe_040_optional_ingredients[4];
    CookingRecipeBonusEntry recipe_040_optional_utensils[4];
    u16 recipe_041_required_ingredients[2];
    CookingRecipeBonusEntry recipe_041_optional_utensils[2];
    u16 recipe_042_required_ingredients[4];
    CookingRecipeBonusEntry recipe_042_optional_ingredients[7];
    u16 recipe_043_required_ingredients[2];
    CookingRecipeBonusEntry recipe_043_optional_ingredients[3];
    CookingRecipeBonusEntry recipe_043_optional_utensils[3];
    u16 recipe_044_required_ingredients[2];
    CookingRecipeBonusEntry recipe_044_optional_ingredients[2];
    CookingRecipeBonusEntry recipe_044_optional_utensils[3];
    u16 recipe_045_required_ingredients[3];
    CookingRecipeBonusEntry recipe_045_optional_ingredients[14];
    CookingRecipeBonusEntry recipe_045_optional_utensils[5];
    u16 recipe_046_required_ingredients[4];
    CookingRecipeBonusEntry recipe_046_optional_ingredients[42];
    CookingRecipeBonusEntry recipe_046_optional_utensils[6];
    u16 recipe_047_required_ingredients[5];
    CookingRecipeBonusEntry recipe_047_optional_ingredients[42];
    CookingRecipeBonusEntry recipe_047_optional_utensils[6];
    u16 recipe_048_required_ingredients[2];
    CookingRecipeBonusEntry recipe_048_optional_ingredients[13];
    CookingRecipeBonusEntry recipe_048_optional_utensils[2];
    u16 recipe_049_required_ingredients[3];
    CookingRecipeBonusEntry recipe_049_optional_ingredients[28];
    CookingRecipeBonusEntry recipe_049_optional_utensils[2];
    u16 recipe_050_required_ingredients[2];
    CookingRecipeBonusEntry recipe_050_optional_ingredients[7];
    CookingRecipeBonusEntry recipe_050_optional_utensils[2];
    u16 recipe_051_required_ingredients[2];
    CookingRecipeBonusEntry recipe_051_optional_ingredients[7];
    CookingRecipeBonusEntry recipe_051_optional_utensils[2];
    u16 recipe_052_required_ingredients[4];
    CookingRecipeBonusEntry recipe_052_optional_ingredients[25];
    CookingRecipeBonusEntry recipe_052_optional_utensils[2];
    u16 recipe_053_required_ingredients[3];
    CookingRecipeBonusEntry recipe_053_optional_ingredients[20];
    CookingRecipeBonusEntry recipe_053_optional_utensils[5];
    u16 recipe_054_required_ingredients[8];
    CookingRecipeBonusEntry recipe_054_optional_ingredients[15];
    u16 recipe_055_required_ingredients[5];
    CookingRecipeBonusEntry recipe_055_optional_ingredients[8];
    CookingRecipeBonusEntry recipe_055_optional_utensils[3];
    u16 recipe_056_required_ingredients[5];
    CookingRecipeBonusEntry recipe_056_optional_ingredients[3];
    CookingRecipeBonusEntry recipe_056_optional_utensils[3];
    u16 recipe_057_required_ingredients[3];
    CookingRecipeBonusEntry recipe_057_optional_utensils[5];
    u16 recipe_058_required_ingredients[2];
    CookingRecipeBonusEntry recipe_058_optional_ingredients[4];
    CookingRecipeBonusEntry recipe_058_optional_utensils[2];
    u16 recipe_059_required_ingredients[2];
    CookingRecipeBonusEntry recipe_059_optional_ingredients[2];
    CookingRecipeBonusEntry recipe_059_optional_utensils[5];
    u16 recipe_060_required_ingredients[3];
    CookingRecipeBonusEntry recipe_060_optional_utensils[5];
    u16 recipe_061_required_ingredients[3];
    CookingRecipeBonusEntry recipe_061_optional_utensils[5];
    u16 recipe_062_required_ingredients[3];
    CookingRecipeBonusEntry recipe_062_optional_ingredients[2];
    CookingRecipeBonusEntry recipe_062_optional_utensils[2];
    u16 recipe_063_required_ingredients[5];
    CookingRecipeBonusEntry recipe_063_optional_ingredients[5];
    CookingRecipeBonusEntry recipe_063_optional_utensils[3];
    u16 recipe_064_required_ingredients[3];
    CookingRecipeBonusEntry recipe_064_optional_ingredients[2];
    u16 recipe_065_required_ingredients[3];
    CookingRecipeBonusEntry recipe_065_optional_ingredients[3];
    u16 recipe_066_required_ingredients[4];
    CookingRecipeBonusEntry recipe_066_optional_ingredients[56];
    CookingRecipeBonusEntry recipe_066_optional_utensils[6];
    u16 recipe_067_required_ingredients[2];
    CookingRecipeBonusEntry recipe_067_optional_ingredients[6];
    CookingRecipeBonusEntry recipe_067_optional_utensils[3];
    u16 recipe_068_required_ingredients[4];
    CookingRecipeBonusEntry recipe_068_optional_ingredients[15];
    CookingRecipeBonusEntry recipe_068_optional_utensils[3];
    u16 recipe_069_required_ingredients[3];
    CookingRecipeBonusEntry recipe_069_optional_ingredients[3];
    CookingRecipeBonusEntry recipe_069_optional_utensils[2];
    u16 recipe_070_required_ingredients[2];
    CookingRecipeBonusEntry recipe_070_optional_ingredients[2];
    CookingRecipeBonusEntry recipe_070_optional_utensils[3];
    u16 recipe_071_required_ingredients[4];
    CookingRecipeBonusEntry recipe_071_optional_ingredients[9];
    CookingRecipeBonusEntry recipe_071_optional_utensils[2];
    u16 recipe_072_required_ingredients[4];
    CookingRecipeBonusEntry recipe_072_optional_ingredients[36];
    CookingRecipeBonusEntry recipe_072_optional_utensils[4];
    u16 recipe_073_required_ingredients[2];
    CookingRecipeBonusEntry recipe_073_optional_ingredients[25];
    CookingRecipeBonusEntry recipe_073_optional_utensils[6];
    u16 recipe_074_required_ingredients[3];
    u16 recipe_075_required_ingredients[3];
    CookingRecipeBonusEntry recipe_074_optional_ingredients[25];
    CookingRecipeBonusEntry recipe_074_optional_utensils[6];
    u16 recipe_076_required_ingredients[3];
    u16 recipe_077_required_ingredients[3];
    CookingRecipeBonusEntry recipe_076_optional_ingredients[24];
    CookingRecipeBonusEntry recipe_076_optional_utensils[6];
    u16 recipe_078_required_ingredients[3];
    CookingRecipeBonusEntry recipe_078_optional_ingredients[24];
    CookingRecipeBonusEntry recipe_078_optional_utensils[6];
    u16 recipe_079_required_ingredients[2];
    CookingRecipeBonusEntry recipe_079_optional_ingredients[24];
    CookingRecipeBonusEntry recipe_079_optional_utensils[6];
    u16 recipe_080_required_ingredients[3];
    u16 recipe_081_required_ingredients[3];
    CookingRecipeBonusEntry recipe_080_optional_ingredients[24];
    CookingRecipeBonusEntry recipe_080_optional_utensils[6];
    u16 recipe_082_required_ingredients[3];
    CookingRecipeBonusEntry recipe_082_optional_ingredients[24];
    CookingRecipeBonusEntry recipe_082_optional_utensils[6];
    u16 recipe_083_required_ingredients[2];
    CookingRecipeBonusEntry recipe_083_optional_utensils[4];
    u16 recipe_084_required_ingredients[4];
    CookingRecipeBonusEntry recipe_084_optional_ingredients[31];
    CookingRecipeBonusEntry recipe_084_optional_utensils[4];
    u16 recipe_085_required_ingredients[4];
    CookingRecipeBonusEntry recipe_085_optional_ingredients[9];
    u16 recipe_086_required_ingredients[2];
    u16 recipe_087_required_ingredients[2];
    CookingRecipeBonusEntry recipe_087_optional_ingredients[3];
    CookingRecipeBonusEntry recipe_087_optional_utensils[6];
    u16 recipe_088_required_ingredients[2];
    CookingRecipeBonusEntry recipe_088_optional_utensils[5];
    u16 recipe_089_required_ingredients[2];
    CookingRecipeBonusEntry recipe_089_optional_ingredients[10];
    u16 recipe_090_required_ingredients[3];
    CookingRecipeBonusEntry recipe_090_optional_utensils[4];
    u16 recipe_091_required_ingredients[3];
    CookingRecipeBonusEntry recipe_091_optional_utensils[4];
    u16 recipe_092_required_ingredients[3];
    CookingRecipeBonusEntry recipe_092_optional_utensils[3];
    u16 recipe_093_required_ingredients[6];
    CookingRecipeBonusEntry recipe_093_optional_utensils[2];
    u16 recipe_094_required_ingredients[3];
    u16 recipe_095_required_ingredients[4];
    CookingRecipeBonusEntry recipe_095_optional_ingredients[8];
    u16 recipe_096_required_ingredients[5];
    u16 recipe_097_required_ingredients[3];
    CookingRecipeBonusEntry recipe_096_optional_ingredients[8];
    CookingRecipeBonusEntry recipe_096_optional_utensils[2];
    u16 recipe_098_required_ingredients[3];
    CookingRecipeBonusEntry recipe_098_optional_ingredients[24];
    CookingRecipeBonusEntry recipe_098_optional_utensils[2];
    u16 recipe_099_required_ingredients[4];
    CookingRecipeBonusEntry recipe_099_optional_ingredients[20];
    CookingRecipeBonusEntry recipe_099_optional_utensils[2];
    u16 recipe_100_required_ingredients[5];
    CookingRecipeBonusEntry recipe_100_optional_ingredients[20];
    CookingRecipeBonusEntry recipe_100_optional_utensils[2];
    u16 recipe_101_required_ingredients[7];
    CookingRecipeBonusEntry recipe_101_optional_ingredients[6];
    CookingRecipeBonusEntry recipe_101_optional_utensils[3];
    u16 recipe_102_required_ingredients[2];
    CookingRecipeBonusEntry recipe_102_optional_ingredients[25];
    CookingRecipeBonusEntry recipe_102_optional_utensils[3];
    u16 recipe_103_required_ingredients[4];
    u16 recipe_104_required_ingredients[4];
    u16 recipe_105_required_ingredients[4];
    u16 recipe_106_required_ingredients[5];
    u16 recipe_107_required_ingredients[3];
    u16 recipe_108_required_ingredients[5];
    u16 recipe_109_required_ingredients[3];
    u16 recipe_110_required_ingredients[9];
    u16 recipe_111_required_ingredients[9];
    u16 recipe_112_required_ingredients[2];
    CookingRecipeBonusEntry recipe_111_optional_ingredients[10];
    u16 recipe_113_required_ingredients[6];
    u16 recipe_114_required_ingredients[6];
    u16 recipe_115_required_ingredients[7];
    u16 recipe_116_required_ingredients[8];
} CookingRecipeDefinitionPayload;

EXTERN_C

extern CookingRecipeInventoryMaskEntry const gCookingRecipeInventoryMaskEntries[9];
extern CookingRecipeDefinition const gCookingRecipeDefinitions[];
extern CookingRecipeDefinitionPayload const gCookingRecipeDefinitionPayload;

#ifdef __cplusplus
CookingRecipeEvaluation EvaluateCookingRecipe(CookingRecipeRecord const & recipe);
#else
CookingRecipeEvaluation EvaluateCookingRecipe(CookingRecipeRecord const * recipe);
#endif

EXTERN_C_END

#endif // COOKING_RECIPE_HH
