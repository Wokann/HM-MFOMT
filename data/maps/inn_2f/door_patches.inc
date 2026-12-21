FieldRenderRectDescriptor const gInn2FEastDoorClosedPatch = {
    0x03, 0x05,
    { nullptr, gMapInn2FEastDoorClosedTilemap, nullptr },
    gMapInn2FEastDoorClosedTerrainAttributes,
    gMapInn2FEastDoorClosedTerrainGrid[0],
};

FieldRenderRectDescriptor const gInn2FEastDoorOpenPatch = {
    0x03, 0x05,
    { nullptr, gMapInn2FEastDoorOpenTilemap, nullptr },
    gFieldRenderClearTileAttributes,
    gFieldRenderClearPatchIndices[0],
};

FieldRenderRectDescriptor const gInn2FWestDoorClosedPatch = {
    0x03, 0x05,
    { nullptr, gMapInn2FWestDoorClosedTilemap, nullptr },
    gMapInn2FWestDoorClosedTerrainAttributes,
    gMapInn2FWestDoorClosedTerrainGrid[0],
};

FieldRenderRectDescriptor const gInn2FWestDoorOpenPatch = {
    0x03, 0x05,
    { nullptr, gMapInn2FWestDoorOpenTilemap, nullptr },
    gFieldRenderClearTileAttributes,
    gFieldRenderClearPatchIndices[0],
};
