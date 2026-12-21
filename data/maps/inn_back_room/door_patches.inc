FieldRenderRectDescriptor const gInnDougRoomDoorClosedPatch = {
    0x03, 0x05,
    { nullptr, gMapInnDougRoomDoorClosedTilemap, nullptr },
    gMapInnDougRoomDoorClosedTerrainAttributes,
    gMapInnDougRoomDoorClosedTerrainGrid[0],
};

FieldRenderRectDescriptor const gInnDougRoomDoorOpenPatch = {
    0x03, 0x05,
    { nullptr, gMapInnDougRoomDoorOpenTilemap, nullptr },
    gFieldRenderClearTileAttributes,
    gFieldRenderClearPatchIndices[0],
};

FieldRenderRectDescriptor const gInnAnnRoomDoorClosedPatch = {
    0x03, 0x05,
    { nullptr, gMapInnAnnRoomDoorClosedTilemap, nullptr },
    gMapInnAnnRoomDoorClosedTerrainAttributes,
    gMapInnAnnRoomDoorClosedTerrainGrid[0],
};

FieldRenderRectDescriptor const gInnAnnRoomDoorOpenPatch = {
    0x03, 0x05,
    { nullptr, gMapInnAnnRoomDoorOpenTilemap, nullptr },
    gFieldRenderClearTileAttributes,
    gFieldRenderClearPatchIndices[0],
};
