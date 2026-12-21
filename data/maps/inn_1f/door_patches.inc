FieldRenderRectDescriptor const gInnBackRoomDoorClosedPatch = {
    0x03, 0x05,
    { nullptr, gMapInnBackRoomDoorClosedTilemap, nullptr },
    gMapInnBackRoomDoorClosedTerrainAttributes,
    gMapInnBackRoomDoorClosedTerrainGrid[0],
};

FieldRenderRectDescriptor const gInnBackRoomDoorOpenPatch = {
    0x03, 0x05,
    { nullptr, gMapInnBackRoomDoorOpenTilemap, nullptr },
    gFieldRenderClearTileAttributes,
    gFieldRenderClearPatchIndices[0],
};
