FieldRenderRectDescriptor const gFarmHouseClockMenuPatch = {
    0x04, 0x06,
    { nullptr, gFarmhouseClockMenuTilemapLayer1, gFarmhouseClockMenuTilemapLayer2 },
    gFarmhouseClockMenuTerrainAttributes,
    gFarmhouseClockMenuTerrainGrid[0],
};

FieldRenderRectDescriptor const gFarmHouseClockRestorePatch = {
    0x04, 0x06,
    { nullptr, gFarmhouseClockRestoreTilemapLayer1, gFarmhouseClockRestoreTilemapLayer2 },
    gFarmhouseClockRestoreTerrainAttributes,
    gFarmhouseClockRestoreTerrainGrid[0],
};

FieldRenderRectDescriptor const gFarmHouseCookingMenuPatch = {
    0x04, 0x06,
    { gFarmhouseCookingMenuTilemapLayer0, gFarmhouseCookingMenuTilemapLayer1, nullptr },
    gFarmhouseCookingMenuTerrainAttributes,
    gFarmhouseCookingMenuTerrainGrid[0],
};

FieldRenderRectDescriptor const gFarmHouseCookingRestorePatch = {
    0x04, 0x06,
    { gFarmhouseCookingRestoreTilemapLayer0, gFarmhouseCookingRestoreTilemapLayer1, nullptr },
    gFarmhouseCookingRestoreTerrainAttributes,
    gFarmhouseCookingRestoreTerrainGrid[0],
};

FieldRenderRectDescriptor const gFarmHouseRecipeMenuPatch = {
    0x04, 0x07,
    { gFarmhouseRecipeMenuTilemapLayer0, gFarmhouseRecipeMenuTilemapLayer1, nullptr },
    gFarmhouseRecipeMenuTerrainAttributes,
    gFarmhouseRecipeMenuTerrainGrid[0],
};

FieldRenderRectDescriptor const gFarmHouseRecipeRestorePatch = {
    0x04, 0x07,
    { gFarmhouseRecipeRestoreTilemapLayer0, gFarmhouseRecipeRestoreTilemapLayer1, nullptr },
    gFarmhouseRecipeRestoreTerrainAttributes,
    gFarmhouseRecipeRestoreTerrainGrid[0],
};

FieldRenderRectDescriptor const gFarmHouseRecordPlayerAbsentPatch = {
    0x04, 0x03,
    { nullptr, gFarmhouseRecordPlayerAbsentTilemapLayer1, gFarmhouseRecordPlayerAbsentTilemapLayer2 },
    gFarmhouseRecordPlayerAbsentTerrainAttributes,
    gFarmhouseRecordPlayerAbsentTerrainGrid[0],
};

FieldRenderRectDescriptor const gFarmHouseRecordPlayerWithAlbumPatch = {
    0x04, 0x03,
    { nullptr, gFarmhouseRecordPlayerWithAlbumTilemapLayer1, gFarmhouseRecordPlayerWithAlbumTilemapLayer2 },
    gFarmhouseRecordPlayerWithAlbumTerrainAttributes,
    gFarmhouseRecordPlayerWithAlbumTerrainGrid[0],
};

FieldRenderRectDescriptor const gFarmHouseRecordPlayerEmptyPatch = {
    0x04, 0x03,
    { nullptr, gFarmhouseRecordPlayerEmptyTilemapLayer1, gFarmhouseRecordPlayerEmptyTilemapLayer2 },
    gFarmhouseRecordPlayerEmptyTerrainAttributes,
    gFarmhouseRecordPlayerEmptyTerrainGrid[0],
};

FieldRenderRectDescriptor const gFarmHouseKitchenPatch = {
    0x0A, 0x0F,
    { gFarmhouseKitchenTilemapLayer0, gFarmhouseKitchenTilemapLayer1, nullptr },
    gFarmhouseKitchenTerrainAttributes,
    gFarmhouseKitchenTerrainGrid[0],
};

FieldRenderRectDescriptor const gFarmHouseFireplacePatch = {
    0x06, 0x08,
    { nullptr, gFarmhouseFireplaceTilemapLayer1, nullptr },
    gFarmhouseFireplaceTerrainAttributes,
    gFarmhouseFireplaceTerrainGrid[0],
};

FieldRenderRectDescriptor const gFarmHouseLargeBedPatch = {
    0x06, 0x08,
    { nullptr, gFarmhouseLargeBedTilemapLayer1, nullptr },
    gFarmhouseLargeBedTerrainAttributes,
    gFarmhouseLargeBedTerrainGrid[0],
};

FieldRenderRectDescriptor const gFarmHouseCarpetPatch = {
    0x0C, 0x0A,
    { gFarmhouseCarpetTilemapLayer0, nullptr, nullptr },
    nullptr,
    nullptr,
};

FieldRenderRectDescriptor const gFarmHouseVasePatch = {
    0x02, 0x03,
    { nullptr, gFarmhouseVaseTilemapLayer1, nullptr },
    gFarmhouseVaseTerrainAttributes,
    gFarmhouseVaseTerrainGrid[0],
};

FieldRenderRectDescriptor const gFarmHouseMirrorPatch = {
    0x03, 0x04,
    { gFarmhouseMirrorTilemapLayer0, nullptr, nullptr },
    gFarmhouseMirrorTerrainAttributes,
    gFarmhouseMirrorTerrainGrid[0],
};

FieldRenderRectDescriptor const gFarmHouseClockPatch = {
    0x03, 0x06,
    { nullptr, gFarmhouseClockTilemapLayer1, nullptr },
    gFarmhouseClockTerrainAttributes,
    gFarmhouseClockTerrainGrid[0],
};

FieldRenderRectDescriptor const gFarmHouseBathroomDoorOpenPatch = {
    DOOR_FARMHOUSE_BATHROOM_SIZE,
    DOOR_FARMHOUSE_BATHROOM_LAYERS(gMapFarmhouseBathroomDoorOpenTilemap),
    DOOR_FARMHOUSE_BATHROOM_OPEN_TERRAIN,
};

FieldRenderRectDescriptor const gFarmHouseBathroomDoorClosedPatch = {
    DOOR_FARMHOUSE_BATHROOM_SIZE,
    DOOR_FARMHOUSE_BATHROOM_LAYERS(gMapFarmhouseBathroomDoorClosedTilemap),
    gMapFarmhouseBathroomDoorClosedTerrainAttributes,
    gMapFarmhouseBathroomDoorClosedTerrainGrid,
};
