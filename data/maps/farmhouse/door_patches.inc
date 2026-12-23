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
