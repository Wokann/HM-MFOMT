#ifndef FIELD_DATA_HH
#define FIELD_DATA_HH

#include "types.h"

struct FieldPlotRenderData
{
    u16 tiles[3][2];
};

// Native variant arrays contain three rows of two tiles per record.
extern FieldPlotRenderData const gFieldPlotTurnipRenderVariants[];
extern FieldPlotRenderData const gFieldPlotPotatoRenderVariants[];
extern FieldPlotRenderData const gFieldPlotCucumberRenderVariants[];
extern FieldPlotRenderData const gFieldPlotStrawberryRenderVariants[];
extern FieldPlotRenderData const gFieldPlotCabbageRenderVariants[];
extern FieldPlotRenderData const gFieldPlotTomatoRenderVariants[];
extern FieldPlotRenderData const gFieldPlotCornRenderVariants[];
extern FieldPlotRenderData const gFieldPlotOnionRenderVariants[];
extern FieldPlotRenderData const gFieldPlotPumpkinRenderVariants[];
extern FieldPlotRenderData const gFieldPlotPineappleRenderVariants[];
extern FieldPlotRenderData const gFieldPlotEggplantRenderVariants[];
extern FieldPlotRenderData const gFieldPlotCarrotRenderVariants[];
extern FieldPlotRenderData const gFieldPlotSweetPotatoRenderVariants[];
extern FieldPlotRenderData const gFieldPlotSpinachRenderVariants[];
extern FieldPlotRenderData const gFieldPlotGreenPepperRenderVariants[];
extern FieldPlotRenderData const gFieldPlotMoonDropRenderVariants[];
extern FieldPlotRenderData const gFieldPlotPinkCatRenderVariants[];
extern FieldPlotRenderData const gFieldPlotBlueMagicGrassRenderVariants[];
extern FieldPlotRenderData const gFieldPlotRedMagicGrassRenderVariants[];
extern FieldPlotRenderData const gFieldPlotToyFlowerRenderVariants[];
extern FieldPlotRenderData const gFieldPlotPastureGrassRenderVariants[];
extern FieldPlotRenderData const gFieldPlotWeedRenderVariants[];
extern FieldPlotRenderData const gFieldPlotStoneRenderVariants[];
extern FieldPlotRenderData const gFieldPlotBranchRenderVariants[];
extern FieldPlotRenderData const gFieldPlotLumberRenderVariants[];
extern FieldPlotRenderData const gFieldPlotDecayedLumberRenderVariants[];
extern FieldPlotRenderData const gFieldPlotGoldenLumberRenderVariants[];
extern FieldPlotRenderData const gFieldPlotStumpTopLeftRenderVariants[];
extern FieldPlotRenderData const gFieldPlotStumpTopRightRenderVariants[];
extern FieldPlotRenderData const gFieldPlotStumpBottomLeftRenderVariants[];
extern FieldPlotRenderData const gFieldPlotStumpBottomRightRenderVariants[];
extern FieldPlotRenderData const gFieldPlotLargeStoneTopLeftRenderVariants[];
extern FieldPlotRenderData const gFieldPlotLargeStoneTopRightRenderVariants[];
extern FieldPlotRenderData const gFieldPlotLargeStoneBottomLeftRenderVariants[];
extern FieldPlotRenderData const gFieldPlotLargeStoneBottomRightRenderVariants[];
extern FieldPlotRenderData const gFieldPlotHugeStoneTopLeftRenderVariants[];
extern FieldPlotRenderData const gFieldPlotHugeStoneTopRightRenderVariants[];
extern FieldPlotRenderData const gFieldPlotHugeStoneBottomLeftRenderVariants[];
extern FieldPlotRenderData const gFieldPlotHugeStoneBottomRightRenderVariants[];

struct FieldPlotTypeDefinition
{
    /* +00 */ FieldPlotRenderData const * render_variants;
    /* +04 */ u8 state_2_variant_index;
    /* +05 */ u8 state_3_variant_index;
    /* +06 */ u8 state_4_variant_index;
    /* +07 */ u8 state_5_variant_index;
    /* +08 */ u8 state_6_variant_index;
    /* +09 */ u8 reserved_variant_index;
    /* +0A */ u16 result_item_id;
};

struct FieldPlotWeatherRule
{
    u8 lumber_decay_weight;
    u8 tilled_soil_revert_weight;
    u8 tilled_soil_weed_weight;
    u8 tilled_soil_stone_weight;
    u8 bare_soil_weed_weight;
    u8 bare_soil_stone_weight;
    u8 bare_soil_branch_weight;
    u8 seed_loss_weight;
};

extern FieldPlotWeatherRule const gFieldPlotOrdinaryWeatherRules[4][2];
extern FieldPlotWeatherRule const gFieldPlotTyphoonRules;
extern FieldPlotWeatherRule const gFieldPlotSnowstormRules;
extern u32 const gFieldPlotGrowthStageTransitions[21][21];
extern FieldPlotTypeDefinition const gFieldPlotTypeDefinitions[39];

#endif // FIELD_DATA_HH
