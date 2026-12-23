#ifndef FIELD_GRAPHICS_H
#define FIELD_GRAPHICS_H

#include "prelude.h"

// Two tiles per row: upper overlay, plot top, and plot bottom.
struct FieldPlotRenderData
{
    u16 tiles[3][2];
};

extern const u16 gFieldPlotUntilledGroundTiles[4];
extern const u16 gFieldPlotTilledGroundTiles[4];
extern const u16 gFieldPlotWateredGroundTiles[4];

extern const struct FieldPlotRenderData gFieldPlotEmptyOverlayTiles;
extern const struct FieldPlotRenderData gFieldPlotSeededOverlayTiles;

extern const struct FieldPlotRenderData gFieldPlotTurnipRenderVariants[];
extern const struct FieldPlotRenderData gFieldPlotPotatoRenderVariants[];
extern const struct FieldPlotRenderData gFieldPlotCucumberRenderVariants[];
extern const struct FieldPlotRenderData gFieldPlotStrawberryRenderVariants[];
extern const struct FieldPlotRenderData gFieldPlotCabbageRenderVariants[];
extern const struct FieldPlotRenderData gFieldPlotTomatoRenderVariants[];
extern const struct FieldPlotRenderData gFieldPlotCornRenderVariants[];
extern const struct FieldPlotRenderData gFieldPlotOnionRenderVariants[];
extern const struct FieldPlotRenderData gFieldPlotPumpkinRenderVariants[];
extern const struct FieldPlotRenderData gFieldPlotPineappleRenderVariants[];
extern const struct FieldPlotRenderData gFieldPlotEggplantRenderVariants[];
extern const struct FieldPlotRenderData gFieldPlotCarrotRenderVariants[];
extern const struct FieldPlotRenderData gFieldPlotSweetPotatoRenderVariants[];
extern const struct FieldPlotRenderData gFieldPlotSpinachRenderVariants[];
extern const struct FieldPlotRenderData gFieldPlotGreenPepperRenderVariants[];
extern const struct FieldPlotRenderData gFieldPlotMoonDropRenderVariants[];
extern const struct FieldPlotRenderData gFieldPlotPinkCatRenderVariants[];
extern const struct FieldPlotRenderData gFieldPlotBlueMagicGrassRenderVariants[];
extern const struct FieldPlotRenderData gFieldPlotRedMagicGrassRenderVariants[];
extern const struct FieldPlotRenderData gFieldPlotToyFlowerRenderVariants[];
extern const struct FieldPlotRenderData gFieldPlotPastureGrassRenderVariants[];
extern const struct FieldPlotRenderData gFieldPlotWeedRenderVariants[];
extern const struct FieldPlotRenderData gFieldPlotStoneRenderVariants[];
extern const struct FieldPlotRenderData gFieldPlotBranchRenderVariants[];
extern const struct FieldPlotRenderData gFieldPlotLumberRenderVariants[];
extern const struct FieldPlotRenderData gFieldPlotDecayedLumberRenderVariants[];
extern const struct FieldPlotRenderData gFieldPlotGoldenLumberRenderVariants[];
extern const struct FieldPlotRenderData gFieldPlotStumpTopLeftRenderVariants[];
extern const struct FieldPlotRenderData gFieldPlotStumpTopRightRenderVariants[];
extern const struct FieldPlotRenderData gFieldPlotStumpBottomLeftRenderVariants[];
extern const struct FieldPlotRenderData gFieldPlotStumpBottomRightRenderVariants[];
extern const struct FieldPlotRenderData gFieldPlotLargeStoneTopLeftRenderVariants[];
extern const struct FieldPlotRenderData gFieldPlotLargeStoneTopRightRenderVariants[];
extern const struct FieldPlotRenderData gFieldPlotLargeStoneBottomLeftRenderVariants[];
extern const struct FieldPlotRenderData gFieldPlotLargeStoneBottomRightRenderVariants[];
extern const struct FieldPlotRenderData gFieldPlotHugeStoneTopLeftRenderVariants[];
extern const struct FieldPlotRenderData gFieldPlotHugeStoneTopRightRenderVariants[];
extern const struct FieldPlotRenderData gFieldPlotHugeStoneBottomLeftRenderVariants[];
extern const struct FieldPlotRenderData gFieldPlotHugeStoneBottomRightRenderVariants[];

#endif // FIELD_GRAPHICS_H
