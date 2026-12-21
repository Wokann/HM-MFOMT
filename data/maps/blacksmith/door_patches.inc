FieldRenderRectDescriptor const gSaibaraPrivateRoomDoorClosedPatch = {
    0x03, 0x05,
    { nullptr, gMapSaibaraPrivateRoomDoorClosedTilemap, nullptr },
    gMapSaibaraPrivateRoomDoorClosedTerrainAttributes,
    gMapSaibaraPrivateRoomDoorClosedTerrainGrid[0],
};

FieldRenderRectDescriptor const gSaibaraPrivateRoomDoorOpenPatch = {
    0x03, 0x05,
    { nullptr, gMapSaibaraPrivateRoomDoorOpenTilemap, nullptr },
    gFieldRenderClearTileAttributes,
    gFieldRenderClearPatchIndices[0],
};
