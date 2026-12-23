#ifndef FIELD_DATA_HH
#define FIELD_DATA_HH

#include "field.hh"

enum {
    FIELD_PLOT_TYPE_COUNT = FIELD_PLOT_HUGE_STONE_BOTTOM_RIGHT + 1,
    FIELD_CROP_COUNT = FIELD_PLOT_PASTURE_GRASS + 1,
    FIELD_GROWTH_DAY_COUNT = 21,
    FIELD_NO_HARVEST_ITEM = 0xFF,
};

// Each growth stage has four variants for adjoining grass above and below.
enum FieldGrassVariant {
    FIELD_GRASS_GROWING_2 = 0,
    FIELD_GRASS_GROWING_3 = 4,
    FIELD_GRASS_MATURE = 8,
    FIELD_GRASS_CUT = 12,
};

enum FieldGrassConnection {
    FIELD_GRASS_JOIN_ABOVE = 1,
    FIELD_GRASS_JOIN_BELOW = 2,
    FIELD_GRASS_JOIN_BOTH = 3,
};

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

extern FieldPlotWeatherRule const gFieldPlotOrdinaryWeatherRules[NUM_SEASONS][2];
extern FieldPlotWeatherRule const gFieldPlotTyphoonRules;
extern FieldPlotWeatherRule const gFieldPlotSnowstormRules;
extern u32 const gFieldPlotGrowthStageTransitions[FIELD_CROP_COUNT][FIELD_GROWTH_DAY_COUNT];
extern FieldPlotTypeDefinition const gFieldPlotTypeDefinitions[FIELD_PLOT_TYPE_COUNT];

#endif // FIELD_DATA_HH
