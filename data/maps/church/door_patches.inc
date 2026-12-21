FieldRenderRectDescriptor const gChurchBackDoorClosedPatch = {
    0x03, 0x05,
    { nullptr, gMapChurchBackDoorClosedTilemap, nullptr },
    gMapChurchBackDoorClosedTerrainAttributes,
    gMapChurchBackDoorClosedTerrainGrid[0],
};

FieldRenderRectDescriptor const gChurchBackDoorOpenPatch = {
    0x03, 0x05,
    { nullptr, gMapChurchBackDoorOpenTilemap, nullptr },
    gFieldRenderClearTileAttributes,
    gFieldRenderClearPatchIndices[0],
};

FieldRenderRectDescriptor const gChurchConfessionalDoorClosedPatch = {
    0x03, 0x05,
    { nullptr, gMapChurchConfessionalDoorClosedTilemap, nullptr },
    gMapChurchConfessionalDoorClosedTerrainAttributes,
    gMapChurchConfessionalDoorClosedTerrainGrid[0],
};

FieldRenderRectDescriptor const gChurchConfessionalDoorOpenPatch = {
    0x03, 0x05,
    { nullptr, gMapChurchConfessionalDoorOpenTilemap, nullptr },
    gFieldRenderClearTileAttributes,
    gFieldRenderClearPatchIndices[0],
};
