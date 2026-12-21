FieldRenderTileAttributes const gTownCottageExteriorTerrainAttributes[] = {
    { { false, false, 0x0000, 0x0000 } },
    { { true, false, 0x0000, 0x0000 } },
    { { true, false, 0x0000, EventScript_0518_LocationInteraction_InspectPlayerCottageSign } },
    { { true, false, 0x0000, EventScript_0538_LocationTransition_EnterTownCottage } },
};

u8 const gTownCottageExteriorTerrainGrid[][14] ALIGN(4) = {
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 3, 3, 3, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 3, 3, 3, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 3, 3, 3, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2, 2, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2, 2, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
};
