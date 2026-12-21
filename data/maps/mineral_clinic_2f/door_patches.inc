FieldRenderRectDescriptor const gClinicElliRoomDoorClosedPatch = {
    0x03, 0x05,
    { nullptr, gMapClinicElliRoomDoorClosedTilemap, nullptr },
    gMapClinicElliRoomDoorClosedTerrainAttributes,
    gMapClinicElliRoomDoorClosedTerrainGrid[0],
};

FieldRenderRectDescriptor const gClinicElliRoomDoorOpenPatch = {
    0x03, 0x05,
    { nullptr, gMapClinicElliRoomDoorOpenTilemap, nullptr },
    gFieldRenderClearTileAttributes,
    gFieldRenderClearPatchIndices[0],
};

FieldRenderRectDescriptor const gClinicDoctorRoomDoorClosedPatch = {
    0x03, 0x05,
    { nullptr, gMapClinicDoctorRoomDoorClosedTilemap, nullptr },
    gMapClinicDoctorRoomDoorClosedTerrainAttributes,
    gMapClinicDoctorRoomDoorClosedTerrainGrid[0],
};

FieldRenderRectDescriptor const gClinicDoctorRoomDoorOpenPatch = {
    0x03, 0x05,
    { nullptr, gMapClinicDoctorRoomDoorOpenTilemap, nullptr },
    gFieldRenderClearTileAttributes,
    gFieldRenderClearPatchIndices[0],
};
