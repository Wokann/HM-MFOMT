FieldRenderRectDescriptor const gBarnYarnMakerPatch = {
    0x03, 0x05,
    { gBarnYarnMakerTilemapLayer0, gBarnYarnMakerTilemapLayer1, nullptr },
    gBarnYarnMakerTerrainAttributes,
    gBarnYarnMakerTerrainGrid[0],
};

FieldRenderRectDescriptor const gBarnCheeseMakerPatch = {
    0x03, 0x05,
    { gBarnCheeseMakerTilemapLayer0, gBarnCheeseMakerTilemapLayer1, nullptr },
    gBarnCheeseMakerTerrainAttributes,
    gBarnCheeseMakerTerrainGrid[0],
};

FieldRenderRectDescriptor const gBarnFeedTroughPatch = {
    0x02, 0x02,
    { nullptr, gBarnFeedTroughTilemapLayer1, nullptr },
    nullptr,
    nullptr,
};
