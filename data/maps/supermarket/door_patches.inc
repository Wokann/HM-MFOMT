FieldRenderRectDescriptor const gSupermarketBackRoomDoorClosedPatch = {
    0x03, 0x05,
    { nullptr, gMapSupermarketBackRoomDoorClosedTilemap, nullptr },
    gMapSupermarketBackRoomDoorClosedTerrainAttributes,
    gMapSupermarketBackRoomDoorClosedTerrainGrid[0],
};

FieldRenderRectDescriptor const gSupermarketBackRoomDoorOpenPatch = {
    0x03, 0x05,
    { nullptr, gMapSupermarketBackRoomDoorOpenTilemap, nullptr },
    gFieldRenderClearTileAttributes,
    gFieldRenderClearPatchIndices[0],
};
