#ifndef FIELD_DATA_HH
#define FIELD_DATA_HH

#include "field.hh"

struct FieldPlotTypeDefinition
{
    /* +00 */ FieldPlotRenderData const * render_variants;
    /* +04 */ u8 growing_1_variant_index;
    /* +05 */ u8 growing_2_variant_index;
    /* +06 */ u8 growing_3_variant_index;
    /* +07 */ u8 mature_variant_index;
    /* +08 */ u8 withered_variant_index;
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
