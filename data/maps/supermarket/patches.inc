FieldRenderRectDescriptor const gSupermarketRucksackDisplayPatch = {
    0x02, 0x03,
    { nullptr, gSupermarketRucksackDisplayTilemapLayer1, nullptr },
    gSupermarketRucksackDisplayTerrainAttributes,
    gSupermarketRucksackDisplayTerrainGrid[0],
};

FieldRenderRectDescriptor const gSupermarketBlueFeatherDisplayPatch = {
    0x02, 0x03,
    { nullptr, gSupermarketBlueFeatherDisplayTilemapLayer1, nullptr },
    gSupermarketBlueFeatherDisplayTerrainAttributes,
    gSupermarketBlueFeatherDisplayTerrainGrid[0],
};

FieldRenderRectDescriptor const gSupermarketEmptyItemDisplayPatch = {
    0x02, 0x03,
    { nullptr, gSupermarketEmptyItemDisplayTilemap, nullptr },
    gFieldRenderBlockedTileAttributes,
    gFieldRenderBlockedPatchIndices[0],
};

FieldRenderRectDescriptor const gSupermarketSpringDisplayPatch = {
    0x09, 0x05,
    { nullptr, gSupermarketSpringDisplayTilemapLayer1, nullptr },
    gSupermarketSpringDisplayTerrainAttributes,
    gSupermarketSpringDisplayTerrainGrid[0],
};

FieldRenderRectDescriptor const gSupermarketSummerDisplayPatch = {
    0x09, 0x05,
    { nullptr, gSupermarketSummerDisplayTilemapLayer1, nullptr },
    gSupermarketSummerDisplayTerrainAttributes,
    gSupermarketSummerDisplayTerrainGrid[0],
};

FieldRenderRectDescriptor const gSupermarketFallDisplayPatch = {
    0x09, 0x05,
    { nullptr, gSupermarketFallDisplayTilemapLayer1, nullptr },
    gSupermarketFallDisplayTerrainAttributes,
    gSupermarketFallDisplayTerrainGrid[0],
};
