FieldRenderRectDescriptor const gChurchBackDoorClosedPatch = {
    DOOR_CHURCH_BACK_SIZE,
    DOOR_CHURCH_BACK_LAYERS(gMapChurchBackDoorClosedTilemap),
    gMapChurchBackDoorClosedTerrainAttributes,
    gMapChurchBackDoorClosedTerrainGrid,
};

FieldRenderRectDescriptor const gChurchBackDoorOpenPatch = {
    DOOR_CHURCH_BACK_SIZE,
    DOOR_CHURCH_BACK_LAYERS(gMapChurchBackDoorOpenTilemap),
    DOOR_CHURCH_BACK_OPEN_TERRAIN,
};

FieldRenderRectDescriptor const gChurchConfessionalDoorClosedPatch = {
    DOOR_CHURCH_CONFESSIONAL_SIZE,
    DOOR_CHURCH_CONFESSIONAL_LAYERS(gMapChurchConfessionalDoorClosedTilemap),
    gMapChurchConfessionalDoorClosedTerrainAttributes,
    gMapChurchConfessionalDoorClosedTerrainGrid,
};

FieldRenderRectDescriptor const gChurchConfessionalDoorOpenPatch = {
    DOOR_CHURCH_CONFESSIONAL_SIZE,
    DOOR_CHURCH_CONFESSIONAL_LAYERS(gMapChurchConfessionalDoorOpenTilemap),
    DOOR_CHURCH_CONFESSIONAL_OPEN_TERRAIN,
};
