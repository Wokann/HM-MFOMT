    .section .rodata
    .balign 4
.ifdef REGION_JP
    .global gMountainCottageExteriorTerrainAttributes
gMountainCottageExteriorTerrainAttributes:
    .incbin "baserom_jp.gba", 0x123A14, 0x123A20 - 0x123A14
    .global gMountainCottageExteriorTerrainGrid
gMountainCottageExteriorTerrainGrid:
    .incbin "baserom_jp.gba", 0x123A20, 0x123B20 - 0x123A20
    .global gMapMothersHillMiddleTerrainAttributes
gMapMothersHillMiddleTerrainAttributes:
    .incbin "baserom_jp.gba", 0x123B20, 0x123B50 - 0x123B20
    .global gMapMothersHillMiddleTerrainGrid
gMapMothersHillMiddleTerrainGrid:
    .incbin "baserom_jp.gba", 0x123B50, 0x1275E8 - 0x123B50
    .global gMothersHillFrozenLakeTerrainAttributes
gMothersHillFrozenLakeTerrainAttributes:
    .incbin "baserom_jp.gba", 0x1275E8, 0x1275FC - 0x1275E8
    .global gMothersHillFrozenLakeTerrainGrid
gMothersHillFrozenLakeTerrainGrid:
    .incbin "baserom_jp.gba", 0x1275FC, 0x127C8C - 0x1275FC
    .global gMapHorseStableTerrainAttributes
gMapHorseStableTerrainAttributes:
    .incbin "baserom_jp.gba", 0x127C8C, 0x127CAC - 0x127C8C
    .global gMapHorseStableTerrainGrid
gMapHorseStableTerrainGrid:
    .incbin "baserom_jp.gba", 0x127CAC, 0x127FF4 - 0x127CAC
    .global gMapMineralBeachTerrainAttributes
gMapMineralBeachTerrainAttributes:
    .incbin "baserom_jp.gba", 0x127FF4, 0x128028 - 0x127FF4
    .global gMapMineralBeachTerrainGrid
gMapMineralBeachTerrainGrid:
    .incbin "baserom_jp.gba", 0x128028, 0x129428 - 0x128028
    .global gMineralBeachParasolsTerrainAttributes
gMineralBeachParasolsTerrainAttributes:
    .incbin "baserom_jp.gba", 0x129428, 0x129438 - 0x129428
    .global gMineralBeachParasolsTerrainGrid
gMineralBeachParasolsTerrainGrid:
    .incbin "baserom_jp.gba", 0x129438, 0x129750 - 0x129438
    .global gBeachCottageExteriorTerrainAttributes
gBeachCottageExteriorTerrainAttributes:
    .incbin "baserom_jp.gba", 0x129750, 0x129764 - 0x129750
    .global gBeachCottageExteriorTerrainGrid
gBeachCottageExteriorTerrainGrid:
    .incbin "baserom_jp.gba", 0x129764, 0x1298B8 - 0x129764
    .global gMineralBeachFrisbeeCounterTerrainAttributes
gMineralBeachFrisbeeCounterTerrainAttributes:
    .incbin "baserom_jp.gba", 0x1298B8, 0x1298C0 - 0x1298B8
    .global gMineralBeachFrisbeeCounterTerrainGrid
gMineralBeachFrisbeeCounterTerrainGrid:
    .incbin "baserom_jp.gba", 0x1298C0, 0x1298D8 - 0x1298C0
    .global gMapPoultryFarmHouse1FTerrainAttributes
gMapPoultryFarmHouse1FTerrainAttributes:
    .incbin "baserom_jp.gba", 0x1298D8, 0x12990C - 0x1298D8
    .global gMapPoultryFarmHouse1FTerrainGrid
gMapPoultryFarmHouse1FTerrainGrid:
    .incbin "baserom_jp.gba", 0x12990C, 0x129C54 - 0x12990C
    .global gMapPoultryFarmHouse2FTerrainAttributes
gMapPoultryFarmHouse2FTerrainAttributes:
    .incbin "baserom_jp.gba", 0x129C54, 0x129C84 - 0x129C54
    .global gMapPoultryFarmHouse2FTerrainGrid
gMapPoultryFarmHouse2FTerrainGrid:
    .incbin "baserom_jp.gba", 0x129C84, 0x129FCC - 0x129C84
    .global gMapChurchConfessionalDoorClosedTerrainAttributes
gMapChurchConfessionalDoorClosedTerrainAttributes:
    .incbin "baserom_jp.gba", 0x129FCC, 0x129FD0 - 0x129FCC
    .global gMapChurchConfessionalDoorClosedTerrainGrid
gMapChurchConfessionalDoorClosedTerrainGrid:
    .incbin "baserom_jp.gba", 0x129FD0, 0x129FE0 - 0x129FD0
    .global gMapChurchBackDoorClosedTerrainAttributes
gMapChurchBackDoorClosedTerrainAttributes:
    .incbin "baserom_jp.gba", 0x129FE0, 0x129FE4 - 0x129FE0
    .global gMapChurchBackDoorClosedTerrainGrid
gMapChurchBackDoorClosedTerrainGrid:
    .incbin "baserom_jp.gba", 0x129FE4, 0x129FF4 - 0x129FE4
    .global gMapChurchTerrainAttributes
gMapChurchTerrainAttributes:
    .incbin "baserom_jp.gba", 0x129FF4, 0x12A01C - 0x129FF4
    .global gMapChurchTerrainGrid
gMapChurchTerrainGrid:
    .incbin "baserom_jp.gba", 0x12A01C, 0x12A7A8 - 0x12A01C
    .global gMapZackHouseTerrainAttributes
gMapZackHouseTerrainAttributes:
    .incbin "baserom_jp.gba", 0x12A7A8, 0x12A7D8 - 0x12A7A8
    .global gMapZackHouseTerrainGrid
gMapZackHouseTerrainGrid:
    .incbin "baserom_jp.gba", 0x12A7D8, 0x12AB20 - 0x12A7D8
    .global gCoopLevel1PatchTerrainAttributes
gCoopLevel1PatchTerrainAttributes:
    .incbin "baserom_jp.gba", 0x12AB20, 0x12AB2C - 0x12AB20
    .global gCoopLevel1PatchTerrainGrid
gCoopLevel1PatchTerrainGrid:
    .incbin "baserom_jp.gba", 0x12AB2C, 0x12AC1C - 0x12AB2C
    .global gCoopLevel0PatchTerrainAttributes
gCoopLevel0PatchTerrainAttributes:
    .incbin "baserom_jp.gba", 0x12AC1C, 0x12AC28 - 0x12AC1C
    .global gCoopLevel0PatchTerrainGrid
gCoopLevel0PatchTerrainGrid:
    .incbin "baserom_jp.gba", 0x12AC28, 0x12ACA8 - 0x12AC28
    .global gMapFarmTerrainAttributes
gMapFarmTerrainAttributes:
    .incbin "baserom_jp.gba", 0x12ACA8, 0x12ACF4 - 0x12ACA8
    .global gMapFarmTerrainGrid
gMapFarmTerrainGrid:
    .incbin "baserom_jp.gba", 0x12ACF4, 0x12D8F4 - 0x12ACF4
    .global gFarmHouseLevel2PatchTerrainAttributes
gFarmHouseLevel2PatchTerrainAttributes:
    .incbin "baserom_jp.gba", 0x12D8F4, 0x12D900 - 0x12D8F4
    .global gFarmHouseLevel2PatchTerrainGrid
gFarmHouseLevel2PatchTerrainGrid:
    .incbin "baserom_jp.gba", 0x12D900, 0x12DA38 - 0x12D900
    .global gFarmHouseLevel1PatchTerrainAttributes
gFarmHouseLevel1PatchTerrainAttributes:
    .incbin "baserom_jp.gba", 0x12DA38, 0x12DA44 - 0x12DA38
    .global gFarmHouseLevel1PatchTerrainGrid
gFarmHouseLevel1PatchTerrainGrid:
    .incbin "baserom_jp.gba", 0x12DA44, 0x12DB14 - 0x12DA44
    .global gFarmHouseLevel0PatchTerrainAttributes
gFarmHouseLevel0PatchTerrainAttributes:
    .incbin "baserom_jp.gba", 0x12DB14, 0x12DB20 - 0x12DB14
    .global gFarmHouseLevel0PatchTerrainGrid
gFarmHouseLevel0PatchTerrainGrid:
    .incbin "baserom_jp.gba", 0x12DB20, 0x12DB88 - 0x12DB20
    .global gBarnLevel1PatchTerrainAttributes
gBarnLevel1PatchTerrainAttributes:
    .incbin "baserom_jp.gba", 0x12DB88, 0x12DB94 - 0x12DB88
    .global gBarnLevel1PatchTerrainGrid
gBarnLevel1PatchTerrainGrid:
    .incbin "baserom_jp.gba", 0x12DB94, 0x12DCC8 - 0x12DB94
    .global gBarnLevel0PatchTerrainAttributes
gBarnLevel0PatchTerrainAttributes:
    .incbin "baserom_jp.gba", 0x12DCC8, 0x12DCD4 - 0x12DCC8
    .global gBarnLevel0PatchTerrainGrid
gBarnLevel0PatchTerrainGrid:
    .incbin "baserom_jp.gba", 0x12DCD4, 0x12DD7C - 0x12DCD4
    .global gMapForestTerrainAttributes
gMapForestTerrainAttributes:
    .incbin "baserom_jp.gba", 0x12DD7C, 0x12DDA0 - 0x12DD7C
    .global gMapForestTerrainGrid
gMapForestTerrainGrid:
    .incbin "baserom_jp.gba", 0x12DDA0, 0x12FDA0 - 0x12DDA0
    .global gMapEllenHouseTerrainAttributes
gMapEllenHouseTerrainAttributes:
    .incbin "baserom_jp.gba", 0x12FDA0, 0x12FDD0 - 0x12FDA0
    .global gMapEllenHouseTerrainGrid
gMapEllenHouseTerrainGrid:
    .incbin "baserom_jp.gba", 0x12FDD0, 0x130118 - 0x12FDD0
    .global gMapSupermarketBackRoomTerrainAttributes
gMapSupermarketBackRoomTerrainAttributes:
    .incbin "baserom_jp.gba", 0x130118, 0x130158 - 0x130118
    .global gMapSupermarketBackRoomTerrainGrid
gMapSupermarketBackRoomTerrainGrid:
    .incbin "baserom_jp.gba", 0x130158, 0x130740 - 0x130158
    .global gSupermarketBlueFeatherDisplayTerrainAttributes
gSupermarketBlueFeatherDisplayTerrainAttributes:
    .incbin "baserom_jp.gba", 0x130740, 0x130744 - 0x130740
    .global gSupermarketBlueFeatherDisplayTerrainGrid
gSupermarketBlueFeatherDisplayTerrainGrid:
    .incbin "baserom_jp.gba", 0x130744, 0x13074C - 0x130744
    .global gMapSupermarketBackRoomDoorClosedTerrainAttributes
gMapSupermarketBackRoomDoorClosedTerrainAttributes:
    .incbin "baserom_jp.gba", 0x13074C, 0x130750 - 0x13074C
    .global gMapSupermarketBackRoomDoorClosedTerrainGrid
gMapSupermarketBackRoomDoorClosedTerrainGrid:
    .incbin "baserom_jp.gba", 0x130750, 0x130760 - 0x130750
    .global gMapSupermarketTerrainAttributes
gMapSupermarketTerrainAttributes:
    .incbin "baserom_jp.gba", 0x130760, 0x1307A8 - 0x130760
    .global gMapSupermarketTerrainGrid
gMapSupermarketTerrainGrid:
    .incbin "baserom_jp.gba", 0x1307A8, 0x130D90 - 0x1307A8
    .global gSupermarketRucksackDisplayTerrainAttributes
gSupermarketRucksackDisplayTerrainAttributes:
    .incbin "baserom_jp.gba", 0x130D90, 0x130D94 - 0x130D90
    .global gSupermarketRucksackDisplayTerrainGrid
gSupermarketRucksackDisplayTerrainGrid:
    .incbin "baserom_jp.gba", 0x130D94, 0x130D9C - 0x130D94
    .global gSupermarketFallDisplayTerrainAttributes
gSupermarketFallDisplayTerrainAttributes:
    .incbin "baserom_jp.gba", 0x130D9C, 0x130DA0 - 0x130D9C
    .global gSupermarketFallDisplayTerrainGrid
gSupermarketFallDisplayTerrainGrid:
    .incbin "baserom_jp.gba", 0x130DA0, 0x130DD0 - 0x130DA0
    .global gSupermarketSpringDisplayTerrainAttributes
gSupermarketSpringDisplayTerrainAttributes:
    .incbin "baserom_jp.gba", 0x130DD0, 0x130DD4 - 0x130DD0
    .global gSupermarketSpringDisplayTerrainGrid
gSupermarketSpringDisplayTerrainGrid:
    .incbin "baserom_jp.gba", 0x130DD4, 0x130E04 - 0x130DD4
    .global gSupermarketSummerDisplayTerrainAttributes
gSupermarketSummerDisplayTerrainAttributes:
    .incbin "baserom_jp.gba", 0x130E04, 0x130E08 - 0x130E04
    .global gSupermarketSummerDisplayTerrainGrid
gSupermarketSummerDisplayTerrainGrid:
    .incbin "baserom_jp.gba", 0x130E08, 0x130E38 - 0x130E08
    .global gCoopMayonnaiseMakerTerrainAttributes
gCoopMayonnaiseMakerTerrainAttributes:
    .incbin "baserom_jp.gba", 0x130E38, 0x130E40 - 0x130E38
    .global gCoopMayonnaiseMakerTerrainGrid
gCoopMayonnaiseMakerTerrainGrid:
    .incbin "baserom_jp.gba", 0x130E40, 0x130E50 - 0x130E40
    .global gMapChickenCoopUpgrade1TerrainAttributes
gMapChickenCoopUpgrade1TerrainAttributes:
    .incbin "baserom_jp.gba", 0x130E50, 0x130E94 - 0x130E50
    .global gMapChickenCoopUpgrade1TerrainGrid
gMapChickenCoopUpgrade1TerrainGrid:
    .incbin "baserom_jp.gba", 0x130E94, 0x13132C - 0x130E94
    .global gMapChickenCoopTerrainAttributes
gMapChickenCoopTerrainAttributes:
    .incbin "baserom_jp.gba", 0x13132C, 0x131358 - 0x13132C
    .global gMapChickenCoopTerrainGrid
gMapChickenCoopTerrainGrid:
    .incbin "baserom_jp.gba", 0x131358, 0x1316A0 - 0x131358
    .global gMapMountainCottageTerrainAttributes
gMapMountainCottageTerrainAttributes:
    .incbin "baserom_jp.gba", 0x1316A0, 0x1316C4 - 0x1316A0
    .global gMapMountainCottageTerrainGrid
gMapMountainCottageTerrainGrid:
    .incbin "baserom_jp.gba", 0x1316C4, 0x131A0C - 0x1316C4
    .global gMapMineralClinic1FTerrainAttributes
gMapMineralClinic1FTerrainAttributes:
    .incbin "baserom_jp.gba", 0x131A0C, 0x131A44 - 0x131A0C
    .global gMapMineralClinic1FTerrainGrid
gMapMineralClinic1FTerrainGrid:
    .incbin "baserom_jp.gba", 0x131A44, 0x1321D0 - 0x131A44
    .global gMapClinicDoctorRoomDoorClosedTerrainAttributes
gMapClinicDoctorRoomDoorClosedTerrainAttributes:
    .incbin "baserom_jp.gba", 0x1321D0, 0x1321D4 - 0x1321D0
    .global gMapClinicDoctorRoomDoorClosedTerrainGrid
gMapClinicDoctorRoomDoorClosedTerrainGrid:
    .incbin "baserom_jp.gba", 0x1321D4, 0x1321E4 - 0x1321D4
    .global gMapClinicElliRoomDoorClosedTerrainAttributes
gMapClinicElliRoomDoorClosedTerrainAttributes:
    .incbin "baserom_jp.gba", 0x1321E4, 0x1321E8 - 0x1321E4
    .global gMapClinicElliRoomDoorClosedTerrainGrid
gMapClinicElliRoomDoorClosedTerrainGrid:
    .incbin "baserom_jp.gba", 0x1321E8, 0x1321F8 - 0x1321E8
    .global gMapMineralClinic2FTerrainAttributes
gMapMineralClinic2FTerrainAttributes:
    .incbin "baserom_jp.gba", 0x1321F8, 0x132228 - 0x1321F8
    .global gMapMineralClinic2FTerrainGrid
gMapMineralClinic2FTerrainGrid:
    .incbin "baserom_jp.gba", 0x132228, 0x1329B4 - 0x132228
    .global gMapInnBackRoomDoorClosedTerrainAttributes
gMapInnBackRoomDoorClosedTerrainAttributes:
    .incbin "baserom_jp.gba", 0x1329B4, 0x1329B8 - 0x1329B4
    .global gMapInnBackRoomDoorClosedTerrainGrid
gMapInnBackRoomDoorClosedTerrainGrid:
    .incbin "baserom_jp.gba", 0x1329B8, 0x1329C8 - 0x1329B8
    .global gMapInn1FTerrainAttributes
gMapInn1FTerrainAttributes:
    .incbin "baserom_jp.gba", 0x1329C8, 0x1329F8 - 0x1329C8
    .global gMapInn1FTerrainGrid
gMapInn1FTerrainGrid:
    .incbin "baserom_jp.gba", 0x1329F8, 0x133184 - 0x1329F8
    .global gMapInnAnnRoomDoorClosedTerrainAttributes
gMapInnAnnRoomDoorClosedTerrainAttributes:
    .incbin "baserom_jp.gba", 0x133184, 0x133188 - 0x133184
    .global gMapInnAnnRoomDoorClosedTerrainGrid
gMapInnAnnRoomDoorClosedTerrainGrid:
    .incbin "baserom_jp.gba", 0x133188, 0x133198 - 0x133188
    .global gMapInnDougRoomDoorClosedTerrainAttributes
gMapInnDougRoomDoorClosedTerrainAttributes:
    .incbin "baserom_jp.gba", 0x133198, 0x13319C - 0x133198
    .global gMapInnDougRoomDoorClosedTerrainGrid
gMapInnDougRoomDoorClosedTerrainGrid:
    .incbin "baserom_jp.gba", 0x13319C, 0x1331AC - 0x13319C
    .global gMapInnBackRoomTerrainAttributes
gMapInnBackRoomTerrainAttributes:
    .incbin "baserom_jp.gba", 0x1331AC, 0x1331E8 - 0x1331AC
    .global gMapInnBackRoomTerrainGrid
gMapInnBackRoomTerrainGrid:
    .incbin "baserom_jp.gba", 0x1331E8, 0x133974 - 0x1331E8
    .global gInn2FVanCounterTerrainAttributes
gInn2FVanCounterTerrainAttributes:
    .incbin "baserom_jp.gba", 0x133974, 0x133978 - 0x133974
    .global gInn2FVanCounterTerrainGrid
gInn2FVanCounterTerrainGrid:
    .incbin "baserom_jp.gba", 0x133978, 0x133984 - 0x133978
    .global gMapInn2FWestDoorClosedTerrainAttributes
gMapInn2FWestDoorClosedTerrainAttributes:
    .incbin "baserom_jp.gba", 0x133984, 0x133988 - 0x133984
    .global gMapInn2FWestDoorClosedTerrainGrid
gMapInn2FWestDoorClosedTerrainGrid:
    .incbin "baserom_jp.gba", 0x133988, 0x133998 - 0x133988
    .global gMapInn2FEastDoorClosedTerrainAttributes
gMapInn2FEastDoorClosedTerrainAttributes:
    .incbin "baserom_jp.gba", 0x133998, 0x13399C - 0x133998
    .global gMapInn2FEastDoorClosedTerrainGrid
gMapInn2FEastDoorClosedTerrainGrid:
    .incbin "baserom_jp.gba", 0x13399C, 0x1339AC - 0x13399C
    .global gMapInn2FTerrainAttributes
gMapInn2FTerrainAttributes:
    .incbin "baserom_jp.gba", 0x1339AC, 0x1339D8 - 0x1339AC
    .global gMapInn2FTerrainGrid
gMapInn2FTerrainGrid:
    .incbin "baserom_jp.gba", 0x1339D8, 0x134164 - 0x1339D8
    .global gMapBasilHouse1FTerrainAttributes
gMapBasilHouse1FTerrainAttributes:
    .incbin "baserom_jp.gba", 0x134164, 0x13418C - 0x134164
    .global gMapBasilHouse1FTerrainGrid
gMapBasilHouse1FTerrainGrid:
    .incbin "baserom_jp.gba", 0x13418C, 0x1344D4 - 0x13418C
    .global gMapBasilHouse2FTerrainAttributes
gMapBasilHouse2FTerrainAttributes:
    .incbin "baserom_jp.gba", 0x1344D4, 0x1344FC - 0x1344D4
    .global gMapBasilHouse2FTerrainGrid
gMapBasilHouse2FTerrainGrid:
    .incbin "baserom_jp.gba", 0x1344FC, 0x134844 - 0x1344FC
    .global gMapLibrary1FTerrainAttributes
gMapLibrary1FTerrainAttributes:
    .incbin "baserom_jp.gba", 0x134844, 0x134878 - 0x134844
    .global gMapLibrary1FTerrainGrid
gMapLibrary1FTerrainGrid:
    .incbin "baserom_jp.gba", 0x134878, 0x134BC0 - 0x134878
    .global gMapLibrary2FTerrainAttributes
gMapLibrary2FTerrainAttributes:
    .incbin "baserom_jp.gba", 0x134BC0, 0x134BFC - 0x134BC0
    .global gMapLibrary2FTerrainGrid
gMapLibrary2FTerrainGrid:
    .incbin "baserom_jp.gba", 0x134BFC, 0x134F44 - 0x134BFC
    .global gMapHarvestSpritesHutTerrainAttributes
gMapHarvestSpritesHutTerrainAttributes:
    .incbin "baserom_jp.gba", 0x134F44, 0x134F6C - 0x134F44
    .global gMapHarvestSpritesHutTerrainGrid
gMapHarvestSpritesHutTerrainGrid:
    .incbin "baserom_jp.gba", 0x134F6C, 0x1352B4 - 0x134F6C
    .global gMapMayorHouseTerrainAttributes
gMapMayorHouseTerrainAttributes:
    .incbin "baserom_jp.gba", 0x1352B4, 0x1352E0 - 0x1352B4
    .global gMapMayorHouseTerrainGrid
gMapMayorHouseTerrainGrid:
    .incbin "baserom_jp.gba", 0x1352E0, 0x135628 - 0x1352E0
    .global gMapFarmhouseBathroomDoorClosedTerrainAttributes
gMapFarmhouseBathroomDoorClosedTerrainAttributes:
    .incbin "baserom_jp.gba", 0x135628, 0x13562C - 0x135628
    .global gMapFarmhouseBathroomDoorClosedTerrainGrid
gMapFarmhouseBathroomDoorClosedTerrainGrid:
    .incbin "baserom_jp.gba", 0x13562C, 0x13563C - 0x13562C
    .global gFarmhouseLargeBedTerrainAttributes
gFarmhouseLargeBedTerrainAttributes:
    .incbin "baserom_jp.gba", 0x13563C, 0x135644 - 0x13563C
    .global gFarmhouseLargeBedTerrainGrid
gFarmhouseLargeBedTerrainGrid:
    .incbin "baserom_jp.gba", 0x135644, 0x135674 - 0x135644
    .global gFarmhouseClockTerrainAttributes
gFarmhouseClockTerrainAttributes:
    .incbin "baserom_jp.gba", 0x135674, 0x135680 - 0x135674
    .global gFarmhouseClockTerrainGrid
gFarmhouseClockTerrainGrid:
    .incbin "baserom_jp.gba", 0x135680, 0x135694 - 0x135680
    .global gFarmhouseKitchenTerrainAttributes
gFarmhouseKitchenTerrainAttributes:
    .incbin "baserom_jp.gba", 0x135694, 0x1356A0 - 0x135694
    .global gFarmhouseKitchenTerrainGrid
gFarmhouseKitchenTerrainGrid:
    .incbin "baserom_jp.gba", 0x1356A0, 0x135738 - 0x1356A0
    .global gMapFarmhouseUpgrade2TerrainAttributes
gMapFarmhouseUpgrade2TerrainAttributes:
    .incbin "baserom_jp.gba", 0x135738, 0x13576C - 0x135738
    .global gMapFarmhouseUpgrade2TerrainGrid
gMapFarmhouseUpgrade2TerrainGrid:
    .incbin "baserom_jp.gba", 0x13576C, 0x135DE0 - 0x13576C
    .global gFarmhouseMirrorTerrainAttributes
gFarmhouseMirrorTerrainAttributes:
    .incbin "baserom_jp.gba", 0x135DE0, 0x135DE4 - 0x135DE0
    .global gFarmhouseMirrorTerrainGrid
gFarmhouseMirrorTerrainGrid:
    .incbin "baserom_jp.gba", 0x135DE4, 0x135DF0 - 0x135DE4
    .global gMapFarmhouseUpgrade1TerrainAttributes
gMapFarmhouseUpgrade1TerrainAttributes:
    .incbin "baserom_jp.gba", 0x135DF0, 0x135E24 - 0x135DF0
    .global gMapFarmhouseUpgrade1TerrainGrid
gMapFarmhouseUpgrade1TerrainGrid:
    .incbin "baserom_jp.gba", 0x135E24, 0x136310 - 0x135E24
    .global gFarmhouseRecordPlayerAbsentTerrainAttributes
gFarmhouseRecordPlayerAbsentTerrainAttributes:
    .incbin "baserom_jp.gba", 0x136310, 0x136318 - 0x136310
    .global gFarmhouseRecordPlayerAbsentTerrainGrid
gFarmhouseRecordPlayerAbsentTerrainGrid:
    .incbin "baserom_jp.gba", 0x136318, 0x136324 - 0x136318
    .global gFarmhouseRecordPlayerEmptyTerrainAttributes
gFarmhouseRecordPlayerEmptyTerrainAttributes:
    .incbin "baserom_jp.gba", 0x136324, 0x13632C - 0x136324
    .global gFarmhouseRecordPlayerEmptyTerrainGrid
gFarmhouseRecordPlayerEmptyTerrainGrid:
    .incbin "baserom_jp.gba", 0x13632C, 0x136338 - 0x13632C
    .global gFarmhouseRecordPlayerWithAlbumTerrainAttributes
gFarmhouseRecordPlayerWithAlbumTerrainAttributes:
    .incbin "baserom_jp.gba", 0x136338, 0x136340 - 0x136338
    .global gFarmhouseRecordPlayerWithAlbumTerrainGrid
gFarmhouseRecordPlayerWithAlbumTerrainGrid:
    .incbin "baserom_jp.gba", 0x136340, 0x13634C - 0x136340
    .global gFarmhouseCookingRestoreTerrainAttributes
gFarmhouseCookingRestoreTerrainAttributes:
    .incbin "baserom_jp.gba", 0x13634C, 0x136354 - 0x13634C
    .global gFarmhouseCookingRestoreTerrainGrid
gFarmhouseCookingRestoreTerrainGrid:
    .incbin "baserom_jp.gba", 0x136354, 0x13636C - 0x136354
    .global gFarmhouseCookingMenuTerrainAttributes
gFarmhouseCookingMenuTerrainAttributes:
    .incbin "baserom_jp.gba", 0x13636C, 0x136374 - 0x13636C
    .global gFarmhouseCookingMenuTerrainGrid
gFarmhouseCookingMenuTerrainGrid:
    .incbin "baserom_jp.gba", 0x136374, 0x13638C - 0x136374
    .global gFarmhouseRecipeRestoreTerrainAttributes
gFarmhouseRecipeRestoreTerrainAttributes:
    .incbin "baserom_jp.gba", 0x13638C, 0x136394 - 0x13638C
    .global gFarmhouseRecipeRestoreTerrainGrid
gFarmhouseRecipeRestoreTerrainGrid:
    .incbin "baserom_jp.gba", 0x136394, 0x1363B0 - 0x136394
    .global gFarmhouseRecipeMenuTerrainAttributes
gFarmhouseRecipeMenuTerrainAttributes:
    .incbin "baserom_jp.gba", 0x1363B0, 0x1363B4 - 0x1363B0
    .global gFarmhouseRecipeMenuTerrainGrid
gFarmhouseRecipeMenuTerrainGrid:
    .incbin "baserom_jp.gba", 0x1363B4, 0x1363D0 - 0x1363B4
    .global gFarmhouseFireplaceTerrainAttributes
gFarmhouseFireplaceTerrainAttributes:
    .incbin "baserom_jp.gba", 0x1363D0, 0x1363DC - 0x1363D0
    .global gFarmhouseFireplaceTerrainGrid
gFarmhouseFireplaceTerrainGrid:
    .incbin "baserom_jp.gba", 0x1363DC, 0x13640C - 0x1363DC
    .global gMapFarmhouseTerrainAttributes
gMapFarmhouseTerrainAttributes:
    .incbin "baserom_jp.gba", 0x13640C, 0x13643C - 0x13640C
    .global gMapFarmhouseTerrainGrid
gMapFarmhouseTerrainGrid:
    .incbin "baserom_jp.gba", 0x13643C, 0x136784 - 0x13643C
    .global gFarmhouseClockRestoreTerrainAttributes
gFarmhouseClockRestoreTerrainAttributes:
    .incbin "baserom_jp.gba", 0x136784, 0x13678C - 0x136784
    .global gFarmhouseClockRestoreTerrainGrid
gFarmhouseClockRestoreTerrainGrid:
    .incbin "baserom_jp.gba", 0x13678C, 0x1367A4 - 0x13678C
    .global gFarmhouseClockMenuTerrainAttributes
gFarmhouseClockMenuTerrainAttributes:
    .incbin "baserom_jp.gba", 0x1367A4, 0x1367AC - 0x1367A4
    .global gFarmhouseClockMenuTerrainGrid
gFarmhouseClockMenuTerrainGrid:
    .incbin "baserom_jp.gba", 0x1367AC, 0x1367C4 - 0x1367AC
    .global gFarmhouseVaseTerrainAttributes
gFarmhouseVaseTerrainAttributes:
    .incbin "baserom_jp.gba", 0x1367C4, 0x1367C8 - 0x1367C4
    .global gFarmhouseVaseTerrainGrid
gFarmhouseVaseTerrainGrid:
    .incbin "baserom_jp.gba", 0x1367C8, 0x1367D0 - 0x1367C8
    .global gMapBehindChurchTerrainAttributes
gMapBehindChurchTerrainAttributes:
    .incbin "baserom_jp.gba", 0x1367D0, 0x1367E4 - 0x1367D0
    .global gMapBehindChurchTerrainGrid
gMapBehindChurchTerrainGrid:
    .incbin "baserom_jp.gba", 0x1367E4, 0x1373E4 - 0x1367E4
    .global gMapNorthSideTownTerrainAttributes
gMapNorthSideTownTerrainAttributes:
    .incbin "baserom_jp.gba", 0x1373E4, 0x137468 - 0x1373E4
    .global gMapNorthSideTownTerrainGrid
gMapNorthSideTownTerrainGrid:
    .incbin "baserom_jp.gba", 0x137468, 0x13B0E8 - 0x137468
    .global gMapAjaWinery1FTerrainAttributes
gMapAjaWinery1FTerrainAttributes:
    .incbin "baserom_jp.gba", 0x13B0E8, 0x13B11C - 0x13B0E8
    .global gMapAjaWinery1FTerrainGrid
gMapAjaWinery1FTerrainGrid:
    .incbin "baserom_jp.gba", 0x13B11C, 0x13B464 - 0x13B11C
    .global gMapAjaWineryMannaRoomDoorClosedTerrainAttributes
gMapAjaWineryMannaRoomDoorClosedTerrainAttributes:
    .incbin "baserom_jp.gba", 0x13B464, 0x13B468 - 0x13B464
    .global gMapAjaWineryMannaRoomDoorClosedTerrainGrid
gMapAjaWineryMannaRoomDoorClosedTerrainGrid:
    .incbin "baserom_jp.gba", 0x13B468, 0x13B478 - 0x13B468
    .global gMapAjaWinery2FTerrainAttributes
gMapAjaWinery2FTerrainAttributes:
    .incbin "baserom_jp.gba", 0x13B478, 0x13B4A0 - 0x13B478
    .global gMapAjaWinery2FTerrainGrid
gMapAjaWinery2FTerrainGrid:
    .incbin "baserom_jp.gba", 0x13B4A0, 0x13B7E8 - 0x13B4A0
    .global gMapMineStartingFloorTerrainAttributes
gMapMineStartingFloorTerrainAttributes:
    .incbin "baserom_jp.gba", 0x13B7E8, 0x13B7F4 - 0x13B7E8
    .global gMapMineStartingFloorTerrainGrid
gMapMineStartingFloorTerrainGrid:
    .incbin "baserom_jp.gba", 0x13B7F4, 0x13BB00 - 0x13B7F4
    .global gMapMineFloorMultipleOfFiveTerrainAttributes
gMapMineFloorMultipleOfFiveTerrainAttributes:
    .incbin "baserom_jp.gba", 0x13BB00, 0x13BB08 - 0x13BB00
    .global gMapMineFloorMultipleOfFiveTerrainGrid
gMapMineFloorMultipleOfFiveTerrainGrid:
    .incbin "baserom_jp.gba", 0x13BB08, 0x13CB70 - 0x13BB08
    .global gMapMineFloorMultipleOfThreeTerrainAttributes
gMapMineFloorMultipleOfThreeTerrainAttributes:
    .incbin "baserom_jp.gba", 0x13CB70, 0x13CB78 - 0x13CB70
    .global gMapMineFloorMultipleOfThreeTerrainGrid
gMapMineFloorMultipleOfThreeTerrainGrid:
    .incbin "baserom_jp.gba", 0x13CB78, 0x13D064 - 0x13CB78
    .global gMapMineStandardFloorTerrainAttributes
gMapMineStandardFloorTerrainAttributes:
    .incbin "baserom_jp.gba", 0x13D064, 0x13D06C - 0x13D064
    .global gMapMineStandardFloorTerrainGrid
gMapMineStandardFloorTerrainGrid:
    .incbin "baserom_jp.gba", 0x13D06C, 0x13D378 - 0x13D06C
    .global gMapLakeMineEntranceTerrainAttributes
gMapLakeMineEntranceTerrainAttributes:
    .incbin "baserom_jp.gba", 0x13D378, 0x13D388 - 0x13D378
    .global gMapLakeMineEntranceTerrainGrid
gMapLakeMineEntranceTerrainGrid:
    .incbin "baserom_jp.gba", 0x13D388, 0x13D5E0 - 0x13D388
    .global gMapLakeMineUndergroundLakeTerrainAttributes
gMapLakeMineUndergroundLakeTerrainAttributes:
    .incbin "baserom_jp.gba", 0x13D5E0, 0x13D5EC - 0x13D5E0
    .global gMapLakeMineUndergroundLakeTerrainGrid
gMapLakeMineUndergroundLakeTerrainGrid:
    .incbin "baserom_jp.gba", 0x13D5EC, 0x13D8F8 - 0x13D5EC
    .global gRoseSquareContestReceptionTerrainAttributes
gRoseSquareContestReceptionTerrainAttributes:
    .incbin "baserom_jp.gba", 0x13D8F8, 0x13D900 - 0x13D8F8
    .global gRoseSquareContestReceptionTerrainGrid
gRoseSquareContestReceptionTerrainGrid:
    .incbin "baserom_jp.gba", 0x13D900, 0x13D918 - 0x13D900
    .global gMapRoseSquareTerrainAttributes
gMapRoseSquareTerrainAttributes:
    .incbin "baserom_jp.gba", 0x13D918, 0x13D940 - 0x13D918
    .global gMapRoseSquareTerrainGrid
gMapRoseSquareTerrainGrid:
    .incbin "baserom_jp.gba", 0x13D940, 0x13E660 - 0x13D940
    .global gRoseSquareFestivalCounterTerrainAttributes
gRoseSquareFestivalCounterTerrainAttributes:
    .incbin "baserom_jp.gba", 0x13E660, 0x13E668 - 0x13E660
    .global gRoseSquareFestivalCounterTerrainGrid
gRoseSquareFestivalCounterTerrainGrid:
    .incbin "baserom_jp.gba", 0x13E668, 0x13E6D4 - 0x13E668
    .global gRoseSquareRiceCakeFestivalTerrainAttributes
gRoseSquareRiceCakeFestivalTerrainAttributes:
    .incbin "baserom_jp.gba", 0x13E6D4, 0x13E6DC - 0x13E6D4
    .global gRoseSquareRiceCakeFestivalTerrainGrid
gRoseSquareRiceCakeFestivalTerrainGrid:
    .incbin "baserom_jp.gba", 0x13E6DC, 0x13E6F0 - 0x13E6DC
    .global gRoseSquareHarvestFestivalTerrainAttributes
gRoseSquareHarvestFestivalTerrainAttributes:
    .incbin "baserom_jp.gba", 0x13E6F0, 0x13E6F8 - 0x13E6F0
    .global gRoseSquareHarvestFestivalTerrainGrid
gRoseSquareHarvestFestivalTerrainGrid:
    .incbin "baserom_jp.gba", 0x13E6F8, 0x13E788 - 0x13E6F8
    .global gRoseSquareChickenFestivalTerrainAttributes
gRoseSquareChickenFestivalTerrainAttributes:
    .incbin "baserom_jp.gba", 0x13E788, 0x13E790 - 0x13E788
    .global gRoseSquareChickenFestivalTerrainGrid
gRoseSquareChickenFestivalTerrainGrid:
    .incbin "baserom_jp.gba", 0x13E790, 0x13E82C - 0x13E790
    .global gRoseSquareHorseRaceTerrainAttributes
gRoseSquareHorseRaceTerrainAttributes:
    .incbin "baserom_jp.gba", 0x13E82C, 0x13E834 - 0x13E82C
    .global gRoseSquareHorseRaceTerrainGrid
gRoseSquareHorseRaceTerrainGrid:
    .incbin "baserom_jp.gba", 0x13E834, 0x13EABC - 0x13E834
    .global gMapAjaWineryStorage1FTerrainAttributes
gMapAjaWineryStorage1FTerrainAttributes:
    .incbin "baserom_jp.gba", 0x13EABC, 0x13EADC - 0x13EABC
    .global gMapAjaWineryStorage1FTerrainGrid
gMapAjaWineryStorage1FTerrainGrid:
    .incbin "baserom_jp.gba", 0x13EADC, 0x13EE24 - 0x13EADC
    .global gMapAjaWineryStorageB1FTerrainAttributes
gMapAjaWineryStorageB1FTerrainAttributes:
    .incbin "baserom_jp.gba", 0x13EE24, 0x13EE40 - 0x13EE24
    .global gMapAjaWineryStorageB1FTerrainGrid
gMapAjaWineryStorageB1FTerrainGrid:
    .incbin "baserom_jp.gba", 0x13EE40, 0x13F188 - 0x13EE40
    .global gMapBeachHouseTerrainAttributes
gMapBeachHouseTerrainAttributes:
    .incbin "baserom_jp.gba", 0x13F188, 0x13F1B0 - 0x13F188
    .global gMapBeachHouseTerrainGrid
gMapBeachHouseTerrainGrid:
    .incbin "baserom_jp.gba", 0x13F1B0, 0x13F4F8 - 0x13F1B0
    .global gMapKaiRestaurantTerrainAttributes
gMapKaiRestaurantTerrainAttributes:
    .incbin "baserom_jp.gba", 0x13F4F8, 0x13F528 - 0x13F4F8
    .global gMapKaiRestaurantTerrainGrid
gMapKaiRestaurantTerrainGrid:
    .incbin "baserom_jp.gba", 0x13F528, 0x13F870 - 0x13F528
    .global gBarnCheeseMakerTerrainAttributes
gBarnCheeseMakerTerrainAttributes:
    .incbin "baserom_jp.gba", 0x13F870, 0x13F878 - 0x13F870
    .global gBarnCheeseMakerTerrainGrid
gBarnCheeseMakerTerrainGrid:
    .incbin "baserom_jp.gba", 0x13F878, 0x13F888 - 0x13F878
    .global gMapBarnUpgrade1TerrainAttributes
gMapBarnUpgrade1TerrainAttributes:
    .incbin "baserom_jp.gba", 0x13F888, 0x13F8EC - 0x13F888
    .global gMapBarnUpgrade1TerrainGrid
gMapBarnUpgrade1TerrainGrid:
    .incbin "baserom_jp.gba", 0x13F8EC, 0x14039C - 0x13F8EC
    .global gMapBarnTerrainAttributes
gMapBarnTerrainAttributes:
    .incbin "baserom_jp.gba", 0x14039C, 0x1403D8 - 0x14039C
    .global gMapBarnTerrainGrid
gMapBarnTerrainGrid:
    .incbin "baserom_jp.gba", 0x1403D8, 0x140A50 - 0x1403D8
    .global gBarnYarnMakerTerrainAttributes
gBarnYarnMakerTerrainAttributes:
    .incbin "baserom_jp.gba", 0x140A50, 0x140A58 - 0x140A50
    .global gBarnYarnMakerTerrainGrid
gBarnYarnMakerTerrainGrid:
    .incbin "baserom_jp.gba", 0x140A58, 0x140A68 - 0x140A58
    .global gMapSaibaraPrivateRoomDoorClosedTerrainAttributes
gMapSaibaraPrivateRoomDoorClosedTerrainAttributes:
    .incbin "baserom_jp.gba", 0x140A68, 0x140A6C - 0x140A68
    .global gMapSaibaraPrivateRoomDoorClosedTerrainGrid
gMapSaibaraPrivateRoomDoorClosedTerrainGrid:
    .incbin "baserom_jp.gba", 0x140A6C, 0x140A7C - 0x140A6C
    .global gMapBlacksmithTerrainAttributes
gMapBlacksmithTerrainAttributes:
    .incbin "baserom_jp.gba", 0x140A7C, 0x140AAC - 0x140A7C
    .global gMapBlacksmithTerrainGrid
gMapBlacksmithTerrainGrid:
    .incbin "baserom_jp.gba", 0x140AAC, 0x140DF4 - 0x140AAC
    .global gMapSouthSideTownTerrainAttributes
gMapSouthSideTownTerrainAttributes:
    .incbin "baserom_jp.gba", 0x140DF4, 0x140E40 - 0x140DF4
    .global gMapSouthSideTownTerrainGrid
gMapSouthSideTownTerrainGrid:
    .incbin "baserom_jp.gba", 0x140E40, 0x143980 - 0x140E40
    .global gTownCottageExteriorTerrainAttributes
gTownCottageExteriorTerrainAttributes:
    .incbin "baserom_jp.gba", 0x143980, 0x143990 - 0x143980
    .global gTownCottageExteriorTerrainGrid
gTownCottageExteriorTerrainGrid:
    .incbin "baserom_jp.gba", 0x143990, 0x143A70 - 0x143990
    .global gMapMothersHillSummitTerrainAttributes
gMapMothersHillSummitTerrainAttributes:
    .incbin "baserom_jp.gba", 0x143A70, 0x143A80 - 0x143A70
    .global gMapMothersHillSummitTerrainGrid
gMapMothersHillSummitTerrainGrid:
    .incbin "baserom_jp.gba", 0x143A80, 0x144890 - 0x143A80
    .global gMapTownCottageTerrainAttributes
gMapTownCottageTerrainAttributes:
    .incbin "baserom_jp.gba", 0x144890, 0x1448C0 - 0x144890
    .global gMapTownCottageTerrainGrid
gMapTownCottageTerrainGrid:
    .incbin "baserom_jp.gba", 0x1448C0, 0x144C08 - 0x1448C0
    .global gMapTutorialCropFieldTerrainAttributes
gMapTutorialCropFieldTerrainAttributes:
    .incbin "baserom_jp.gba", 0x144C08, 0x144C10 - 0x144C08
    .global gMapTutorialCropFieldTerrainGrid
gMapTutorialCropFieldTerrainGrid:
    .incbin "baserom_jp.gba", 0x144C10, 0x144E68 - 0x144C10
    .global gMapGotzHouseTerrainAttributes
gMapGotzHouseTerrainAttributes:
    .incbin "baserom_jp.gba", 0x144E68, 0x144E98 - 0x144E68
    .global gMapGotzHouseTerrainGrid
gMapGotzHouseTerrainGrid:
    .incbin "baserom_jp.gba", 0x144E98, 0x1451E0 - 0x144E98
    .global gMapYodelRanchHouse1FTerrainAttributes
gMapYodelRanchHouse1FTerrainAttributes:
    .incbin "baserom_jp.gba", 0x1451E0, 0x145218 - 0x1451E0
    .global gMapYodelRanchHouse1FTerrainGrid
gMapYodelRanchHouse1FTerrainGrid:
    .incbin "baserom_jp.gba", 0x145218, 0x145560 - 0x145218
    .global gMapYodelRanchHouse2FTerrainAttributes
gMapYodelRanchHouse2FTerrainAttributes:
    .incbin "baserom_jp.gba", 0x145560, 0x145584 - 0x145560
    .global gMapYodelRanchHouse2FTerrainGrid
gMapYodelRanchHouse2FTerrainGrid:
    .incbin "baserom_jp.gba", 0x145584, 0x1458CC - 0x145584
.else
    .global gMountainCottageExteriorTerrainAttributes
gMountainCottageExteriorTerrainAttributes:
    .incbin "baserom_us.gba", 0x121FA4, 0x121FB0 - 0x121FA4
    .global gMountainCottageExteriorTerrainGrid
gMountainCottageExteriorTerrainGrid:
    .incbin "baserom_us.gba", 0x121FB0, 0x1220B0 - 0x121FB0
    .global gMapMothersHillMiddleTerrainAttributes
gMapMothersHillMiddleTerrainAttributes:
    .incbin "baserom_us.gba", 0x1220B0, 0x1220E0 - 0x1220B0
    .global gMapMothersHillMiddleTerrainGrid
gMapMothersHillMiddleTerrainGrid:
    .incbin "baserom_us.gba", 0x1220E0, 0x125B78 - 0x1220E0
    .global gMothersHillFrozenLakeTerrainAttributes
gMothersHillFrozenLakeTerrainAttributes:
    .incbin "baserom_us.gba", 0x125B78, 0x125B8C - 0x125B78
    .global gMothersHillFrozenLakeTerrainGrid
gMothersHillFrozenLakeTerrainGrid:
    .incbin "baserom_us.gba", 0x125B8C, 0x12621C - 0x125B8C
    .global gMapHorseStableTerrainAttributes
gMapHorseStableTerrainAttributes:
    .incbin "baserom_us.gba", 0x12621C, 0x12623C - 0x12621C
    .global gMapHorseStableTerrainGrid
gMapHorseStableTerrainGrid:
    .incbin "baserom_us.gba", 0x12623C, 0x126584 - 0x12623C
    .global gMapMineralBeachTerrainAttributes
gMapMineralBeachTerrainAttributes:
    .incbin "baserom_us.gba", 0x126584, 0x1265B8 - 0x126584
    .global gMapMineralBeachTerrainGrid
gMapMineralBeachTerrainGrid:
    .incbin "baserom_us.gba", 0x1265B8, 0x1279B8 - 0x1265B8
    .global gMineralBeachParasolsTerrainAttributes
gMineralBeachParasolsTerrainAttributes:
    .incbin "baserom_us.gba", 0x1279B8, 0x1279C8 - 0x1279B8
    .global gMineralBeachParasolsTerrainGrid
gMineralBeachParasolsTerrainGrid:
    .incbin "baserom_us.gba", 0x1279C8, 0x127CE0 - 0x1279C8
    .global gBeachCottageExteriorTerrainAttributes
gBeachCottageExteriorTerrainAttributes:
    .incbin "baserom_us.gba", 0x127CE0, 0x127CF4 - 0x127CE0
    .global gBeachCottageExteriorTerrainGrid
gBeachCottageExteriorTerrainGrid:
    .incbin "baserom_us.gba", 0x127CF4, 0x127E48 - 0x127CF4
    .global gMineralBeachFrisbeeCounterTerrainAttributes
gMineralBeachFrisbeeCounterTerrainAttributes:
    .incbin "baserom_us.gba", 0x127E48, 0x127E50 - 0x127E48
    .global gMineralBeachFrisbeeCounterTerrainGrid
gMineralBeachFrisbeeCounterTerrainGrid:
    .incbin "baserom_us.gba", 0x127E50, 0x127E68 - 0x127E50
    .global gMapPoultryFarmHouse1FTerrainAttributes
gMapPoultryFarmHouse1FTerrainAttributes:
    .incbin "baserom_us.gba", 0x127E68, 0x127E9C - 0x127E68
    .global gMapPoultryFarmHouse1FTerrainGrid
gMapPoultryFarmHouse1FTerrainGrid:
    .incbin "baserom_us.gba", 0x127E9C, 0x1281E4 - 0x127E9C
    .global gMapPoultryFarmHouse2FTerrainAttributes
gMapPoultryFarmHouse2FTerrainAttributes:
    .incbin "baserom_us.gba", 0x1281E4, 0x128214 - 0x1281E4
    .global gMapPoultryFarmHouse2FTerrainGrid
gMapPoultryFarmHouse2FTerrainGrid:
    .incbin "baserom_us.gba", 0x128214, 0x12855C - 0x128214
    .global gMapChurchConfessionalDoorClosedTerrainAttributes
gMapChurchConfessionalDoorClosedTerrainAttributes:
    .incbin "baserom_us.gba", 0x12855C, 0x128560 - 0x12855C
    .global gMapChurchConfessionalDoorClosedTerrainGrid
gMapChurchConfessionalDoorClosedTerrainGrid:
    .incbin "baserom_us.gba", 0x128560, 0x128570 - 0x128560
    .global gMapChurchBackDoorClosedTerrainAttributes
gMapChurchBackDoorClosedTerrainAttributes:
    .incbin "baserom_us.gba", 0x128570, 0x128574 - 0x128570
    .global gMapChurchBackDoorClosedTerrainGrid
gMapChurchBackDoorClosedTerrainGrid:
    .incbin "baserom_us.gba", 0x128574, 0x128584 - 0x128574
    .global gMapChurchTerrainAttributes
gMapChurchTerrainAttributes:
    .incbin "baserom_us.gba", 0x128584, 0x1285AC - 0x128584
    .global gMapChurchTerrainGrid
gMapChurchTerrainGrid:
    .incbin "baserom_us.gba", 0x1285AC, 0x128D38 - 0x1285AC
    .global gMapZackHouseTerrainAttributes
gMapZackHouseTerrainAttributes:
    .incbin "baserom_us.gba", 0x128D38, 0x128D68 - 0x128D38
    .global gMapZackHouseTerrainGrid
gMapZackHouseTerrainGrid:
    .incbin "baserom_us.gba", 0x128D68, 0x1290B0 - 0x128D68
    .global gCoopLevel1PatchTerrainAttributes
gCoopLevel1PatchTerrainAttributes:
    .incbin "baserom_us.gba", 0x1290B0, 0x1290BC - 0x1290B0
    .global gCoopLevel1PatchTerrainGrid
gCoopLevel1PatchTerrainGrid:
    .incbin "baserom_us.gba", 0x1290BC, 0x1291AC - 0x1290BC
    .global gCoopLevel0PatchTerrainAttributes
gCoopLevel0PatchTerrainAttributes:
    .incbin "baserom_us.gba", 0x1291AC, 0x1291B8 - 0x1291AC
    .global gCoopLevel0PatchTerrainGrid
gCoopLevel0PatchTerrainGrid:
    .incbin "baserom_us.gba", 0x1291B8, 0x129238 - 0x1291B8
    .global gMapFarmTerrainAttributes
gMapFarmTerrainAttributes:
    .incbin "baserom_us.gba", 0x129238, 0x129284 - 0x129238
    .global gMapFarmTerrainGrid
gMapFarmTerrainGrid:
    .incbin "baserom_us.gba", 0x129284, 0x12BE84 - 0x129284
    .global gFarmHouseLevel2PatchTerrainAttributes
gFarmHouseLevel2PatchTerrainAttributes:
    .incbin "baserom_us.gba", 0x12BE84, 0x12BE90 - 0x12BE84
    .global gFarmHouseLevel2PatchTerrainGrid
gFarmHouseLevel2PatchTerrainGrid:
    .incbin "baserom_us.gba", 0x12BE90, 0x12BFC8 - 0x12BE90
    .global gFarmHouseLevel1PatchTerrainAttributes
gFarmHouseLevel1PatchTerrainAttributes:
    .incbin "baserom_us.gba", 0x12BFC8, 0x12BFD4 - 0x12BFC8
    .global gFarmHouseLevel1PatchTerrainGrid
gFarmHouseLevel1PatchTerrainGrid:
    .incbin "baserom_us.gba", 0x12BFD4, 0x12C0A4 - 0x12BFD4
    .global gFarmHouseLevel0PatchTerrainAttributes
gFarmHouseLevel0PatchTerrainAttributes:
    .incbin "baserom_us.gba", 0x12C0A4, 0x12C0B0 - 0x12C0A4
    .global gFarmHouseLevel0PatchTerrainGrid
gFarmHouseLevel0PatchTerrainGrid:
    .incbin "baserom_us.gba", 0x12C0B0, 0x12C118 - 0x12C0B0
    .global gBarnLevel1PatchTerrainAttributes
gBarnLevel1PatchTerrainAttributes:
    .incbin "baserom_us.gba", 0x12C118, 0x12C124 - 0x12C118
    .global gBarnLevel1PatchTerrainGrid
gBarnLevel1PatchTerrainGrid:
    .incbin "baserom_us.gba", 0x12C124, 0x12C258 - 0x12C124
    .global gBarnLevel0PatchTerrainAttributes
gBarnLevel0PatchTerrainAttributes:
    .incbin "baserom_us.gba", 0x12C258, 0x12C264 - 0x12C258
    .global gBarnLevel0PatchTerrainGrid
gBarnLevel0PatchTerrainGrid:
    .incbin "baserom_us.gba", 0x12C264, 0x12C30C - 0x12C264
    .global gMapForestTerrainAttributes
gMapForestTerrainAttributes:
    .incbin "baserom_us.gba", 0x12C30C, 0x12C330 - 0x12C30C
    .global gMapForestTerrainGrid
gMapForestTerrainGrid:
    .incbin "baserom_us.gba", 0x12C330, 0x12E330 - 0x12C330
    .global gMapEllenHouseTerrainAttributes
gMapEllenHouseTerrainAttributes:
    .incbin "baserom_us.gba", 0x12E330, 0x12E360 - 0x12E330
    .global gMapEllenHouseTerrainGrid
gMapEllenHouseTerrainGrid:
    .incbin "baserom_us.gba", 0x12E360, 0x12E6A8 - 0x12E360
    .global gMapSupermarketBackRoomTerrainAttributes
gMapSupermarketBackRoomTerrainAttributes:
    .incbin "baserom_us.gba", 0x12E6A8, 0x12E6E8 - 0x12E6A8
    .global gMapSupermarketBackRoomTerrainGrid
gMapSupermarketBackRoomTerrainGrid:
    .incbin "baserom_us.gba", 0x12E6E8, 0x12ECD0 - 0x12E6E8
    .global gSupermarketBlueFeatherDisplayTerrainAttributes
gSupermarketBlueFeatherDisplayTerrainAttributes:
    .incbin "baserom_us.gba", 0x12ECD0, 0x12ECD4 - 0x12ECD0
    .global gSupermarketBlueFeatherDisplayTerrainGrid
gSupermarketBlueFeatherDisplayTerrainGrid:
    .incbin "baserom_us.gba", 0x12ECD4, 0x12ECDC - 0x12ECD4
    .global gMapSupermarketBackRoomDoorClosedTerrainAttributes
gMapSupermarketBackRoomDoorClosedTerrainAttributes:
    .incbin "baserom_us.gba", 0x12ECDC, 0x12ECE0 - 0x12ECDC
    .global gMapSupermarketBackRoomDoorClosedTerrainGrid
gMapSupermarketBackRoomDoorClosedTerrainGrid:
    .incbin "baserom_us.gba", 0x12ECE0, 0x12ECF0 - 0x12ECE0
    .global gMapSupermarketTerrainAttributes
gMapSupermarketTerrainAttributes:
    .incbin "baserom_us.gba", 0x12ECF0, 0x12ED38 - 0x12ECF0
    .global gMapSupermarketTerrainGrid
gMapSupermarketTerrainGrid:
    .incbin "baserom_us.gba", 0x12ED38, 0x12F320 - 0x12ED38
    .global gSupermarketRucksackDisplayTerrainAttributes
gSupermarketRucksackDisplayTerrainAttributes:
    .incbin "baserom_us.gba", 0x12F320, 0x12F324 - 0x12F320
    .global gSupermarketRucksackDisplayTerrainGrid
gSupermarketRucksackDisplayTerrainGrid:
    .incbin "baserom_us.gba", 0x12F324, 0x12F32C - 0x12F324
    .global gSupermarketFallDisplayTerrainAttributes
gSupermarketFallDisplayTerrainAttributes:
    .incbin "baserom_us.gba", 0x12F32C, 0x12F330 - 0x12F32C
    .global gSupermarketFallDisplayTerrainGrid
gSupermarketFallDisplayTerrainGrid:
    .incbin "baserom_us.gba", 0x12F330, 0x12F360 - 0x12F330
    .global gSupermarketSpringDisplayTerrainAttributes
gSupermarketSpringDisplayTerrainAttributes:
    .incbin "baserom_us.gba", 0x12F360, 0x12F364 - 0x12F360
    .global gSupermarketSpringDisplayTerrainGrid
gSupermarketSpringDisplayTerrainGrid:
    .incbin "baserom_us.gba", 0x12F364, 0x12F394 - 0x12F364
    .global gSupermarketSummerDisplayTerrainAttributes
gSupermarketSummerDisplayTerrainAttributes:
    .incbin "baserom_us.gba", 0x12F394, 0x12F398 - 0x12F394
    .global gSupermarketSummerDisplayTerrainGrid
gSupermarketSummerDisplayTerrainGrid:
    .incbin "baserom_us.gba", 0x12F398, 0x12F3C8 - 0x12F398
    .global gCoopMayonnaiseMakerTerrainAttributes
gCoopMayonnaiseMakerTerrainAttributes:
    .incbin "baserom_us.gba", 0x12F3C8, 0x12F3D0 - 0x12F3C8
    .global gCoopMayonnaiseMakerTerrainGrid
gCoopMayonnaiseMakerTerrainGrid:
    .incbin "baserom_us.gba", 0x12F3D0, 0x12F3E0 - 0x12F3D0
    .global gMapChickenCoopUpgrade1TerrainAttributes
gMapChickenCoopUpgrade1TerrainAttributes:
    .incbin "baserom_us.gba", 0x12F3E0, 0x12F424 - 0x12F3E0
    .global gMapChickenCoopUpgrade1TerrainGrid
gMapChickenCoopUpgrade1TerrainGrid:
    .incbin "baserom_us.gba", 0x12F424, 0x12F8BC - 0x12F424
    .global gMapChickenCoopTerrainAttributes
gMapChickenCoopTerrainAttributes:
    .incbin "baserom_us.gba", 0x12F8BC, 0x12F8E8 - 0x12F8BC
    .global gMapChickenCoopTerrainGrid
gMapChickenCoopTerrainGrid:
    .incbin "baserom_us.gba", 0x12F8E8, 0x12FC30 - 0x12F8E8
    .global gMapMountainCottageTerrainAttributes
gMapMountainCottageTerrainAttributes:
    .incbin "baserom_us.gba", 0x12FC30, 0x12FC54 - 0x12FC30
    .global gMapMountainCottageTerrainGrid
gMapMountainCottageTerrainGrid:
    .incbin "baserom_us.gba", 0x12FC54, 0x12FF9C - 0x12FC54
    .global gMapMineralClinic1FTerrainAttributes
gMapMineralClinic1FTerrainAttributes:
    .incbin "baserom_us.gba", 0x12FF9C, 0x12FFD4 - 0x12FF9C
    .global gMapMineralClinic1FTerrainGrid
gMapMineralClinic1FTerrainGrid:
    .incbin "baserom_us.gba", 0x12FFD4, 0x130760 - 0x12FFD4
    .global gMapClinicDoctorRoomDoorClosedTerrainAttributes
gMapClinicDoctorRoomDoorClosedTerrainAttributes:
    .incbin "baserom_us.gba", 0x130760, 0x130764 - 0x130760
    .global gMapClinicDoctorRoomDoorClosedTerrainGrid
gMapClinicDoctorRoomDoorClosedTerrainGrid:
    .incbin "baserom_us.gba", 0x130764, 0x130774 - 0x130764
    .global gMapClinicElliRoomDoorClosedTerrainAttributes
gMapClinicElliRoomDoorClosedTerrainAttributes:
    .incbin "baserom_us.gba", 0x130774, 0x130778 - 0x130774
    .global gMapClinicElliRoomDoorClosedTerrainGrid
gMapClinicElliRoomDoorClosedTerrainGrid:
    .incbin "baserom_us.gba", 0x130778, 0x130788 - 0x130778
    .global gMapMineralClinic2FTerrainAttributes
gMapMineralClinic2FTerrainAttributes:
    .incbin "baserom_us.gba", 0x130788, 0x1307B8 - 0x130788
    .global gMapMineralClinic2FTerrainGrid
gMapMineralClinic2FTerrainGrid:
    .incbin "baserom_us.gba", 0x1307B8, 0x130F44 - 0x1307B8
    .global gMapInnBackRoomDoorClosedTerrainAttributes
gMapInnBackRoomDoorClosedTerrainAttributes:
    .incbin "baserom_us.gba", 0x130F44, 0x130F48 - 0x130F44
    .global gMapInnBackRoomDoorClosedTerrainGrid
gMapInnBackRoomDoorClosedTerrainGrid:
    .incbin "baserom_us.gba", 0x130F48, 0x130F58 - 0x130F48
    .global gMapInn1FTerrainAttributes
gMapInn1FTerrainAttributes:
    .incbin "baserom_us.gba", 0x130F58, 0x130F88 - 0x130F58
    .global gMapInn1FTerrainGrid
gMapInn1FTerrainGrid:
    .incbin "baserom_us.gba", 0x130F88, 0x131714 - 0x130F88
    .global gMapInnAnnRoomDoorClosedTerrainAttributes
gMapInnAnnRoomDoorClosedTerrainAttributes:
    .incbin "baserom_us.gba", 0x131714, 0x131718 - 0x131714
    .global gMapInnAnnRoomDoorClosedTerrainGrid
gMapInnAnnRoomDoorClosedTerrainGrid:
    .incbin "baserom_us.gba", 0x131718, 0x131728 - 0x131718
    .global gMapInnDougRoomDoorClosedTerrainAttributes
gMapInnDougRoomDoorClosedTerrainAttributes:
    .incbin "baserom_us.gba", 0x131728, 0x13172C - 0x131728
    .global gMapInnDougRoomDoorClosedTerrainGrid
gMapInnDougRoomDoorClosedTerrainGrid:
    .incbin "baserom_us.gba", 0x13172C, 0x13173C - 0x13172C
    .global gMapInnBackRoomTerrainAttributes
gMapInnBackRoomTerrainAttributes:
    .incbin "baserom_us.gba", 0x13173C, 0x131778 - 0x13173C
    .global gMapInnBackRoomTerrainGrid
gMapInnBackRoomTerrainGrid:
    .incbin "baserom_us.gba", 0x131778, 0x131F04 - 0x131778
    .global gInn2FVanCounterTerrainAttributes
gInn2FVanCounterTerrainAttributes:
    .incbin "baserom_us.gba", 0x131F04, 0x131F08 - 0x131F04
    .global gInn2FVanCounterTerrainGrid
gInn2FVanCounterTerrainGrid:
    .incbin "baserom_us.gba", 0x131F08, 0x131F14 - 0x131F08
    .global gMapInn2FWestDoorClosedTerrainAttributes
gMapInn2FWestDoorClosedTerrainAttributes:
    .incbin "baserom_us.gba", 0x131F14, 0x131F18 - 0x131F14
    .global gMapInn2FWestDoorClosedTerrainGrid
gMapInn2FWestDoorClosedTerrainGrid:
    .incbin "baserom_us.gba", 0x131F18, 0x131F28 - 0x131F18
    .global gMapInn2FEastDoorClosedTerrainAttributes
gMapInn2FEastDoorClosedTerrainAttributes:
    .incbin "baserom_us.gba", 0x131F28, 0x131F2C - 0x131F28
    .global gMapInn2FEastDoorClosedTerrainGrid
gMapInn2FEastDoorClosedTerrainGrid:
    .incbin "baserom_us.gba", 0x131F2C, 0x131F3C - 0x131F2C
    .global gMapInn2FTerrainAttributes
gMapInn2FTerrainAttributes:
    .incbin "baserom_us.gba", 0x131F3C, 0x131F68 - 0x131F3C
    .global gMapInn2FTerrainGrid
gMapInn2FTerrainGrid:
    .incbin "baserom_us.gba", 0x131F68, 0x1326F4 - 0x131F68
    .global gMapBasilHouse1FTerrainAttributes
gMapBasilHouse1FTerrainAttributes:
    .incbin "baserom_us.gba", 0x1326F4, 0x13271C - 0x1326F4
    .global gMapBasilHouse1FTerrainGrid
gMapBasilHouse1FTerrainGrid:
    .incbin "baserom_us.gba", 0x13271C, 0x132A64 - 0x13271C
    .global gMapBasilHouse2FTerrainAttributes
gMapBasilHouse2FTerrainAttributes:
    .incbin "baserom_us.gba", 0x132A64, 0x132A8C - 0x132A64
    .global gMapBasilHouse2FTerrainGrid
gMapBasilHouse2FTerrainGrid:
    .incbin "baserom_us.gba", 0x132A8C, 0x132DD4 - 0x132A8C
    .global gMapLibrary1FTerrainAttributes
gMapLibrary1FTerrainAttributes:
    .incbin "baserom_us.gba", 0x132DD4, 0x132E08 - 0x132DD4
    .global gMapLibrary1FTerrainGrid
gMapLibrary1FTerrainGrid:
    .incbin "baserom_us.gba", 0x132E08, 0x133150 - 0x132E08
    .global gMapLibrary2FTerrainAttributes
gMapLibrary2FTerrainAttributes:
    .incbin "baserom_us.gba", 0x133150, 0x13318C - 0x133150
    .global gMapLibrary2FTerrainGrid
gMapLibrary2FTerrainGrid:
    .incbin "baserom_us.gba", 0x13318C, 0x1334D4 - 0x13318C
    .global gMapHarvestSpritesHutTerrainAttributes
gMapHarvestSpritesHutTerrainAttributes:
    .incbin "baserom_us.gba", 0x1334D4, 0x1334FC - 0x1334D4
    .global gMapHarvestSpritesHutTerrainGrid
gMapHarvestSpritesHutTerrainGrid:
    .incbin "baserom_us.gba", 0x1334FC, 0x133844 - 0x1334FC
    .global gMapMayorHouseTerrainAttributes
gMapMayorHouseTerrainAttributes:
    .incbin "baserom_us.gba", 0x133844, 0x133870 - 0x133844
    .global gMapMayorHouseTerrainGrid
gMapMayorHouseTerrainGrid:
    .incbin "baserom_us.gba", 0x133870, 0x133BB8 - 0x133870
    .global gMapFarmhouseBathroomDoorClosedTerrainAttributes
gMapFarmhouseBathroomDoorClosedTerrainAttributes:
    .incbin "baserom_us.gba", 0x133BB8, 0x133BBC - 0x133BB8
    .global gMapFarmhouseBathroomDoorClosedTerrainGrid
gMapFarmhouseBathroomDoorClosedTerrainGrid:
    .incbin "baserom_us.gba", 0x133BBC, 0x133BCC - 0x133BBC
    .global gFarmhouseLargeBedTerrainAttributes
gFarmhouseLargeBedTerrainAttributes:
    .incbin "baserom_us.gba", 0x133BCC, 0x133BD4 - 0x133BCC
    .global gFarmhouseLargeBedTerrainGrid
gFarmhouseLargeBedTerrainGrid:
    .incbin "baserom_us.gba", 0x133BD4, 0x133C04 - 0x133BD4
    .global gFarmhouseClockTerrainAttributes
gFarmhouseClockTerrainAttributes:
    .incbin "baserom_us.gba", 0x133C04, 0x133C10 - 0x133C04
    .global gFarmhouseClockTerrainGrid
gFarmhouseClockTerrainGrid:
    .incbin "baserom_us.gba", 0x133C10, 0x133C24 - 0x133C10
    .global gFarmhouseKitchenTerrainAttributes
gFarmhouseKitchenTerrainAttributes:
    .incbin "baserom_us.gba", 0x133C24, 0x133C30 - 0x133C24
    .global gFarmhouseKitchenTerrainGrid
gFarmhouseKitchenTerrainGrid:
    .incbin "baserom_us.gba", 0x133C30, 0x133CC8 - 0x133C30
    .global gMapFarmhouseUpgrade2TerrainAttributes
gMapFarmhouseUpgrade2TerrainAttributes:
    .incbin "baserom_us.gba", 0x133CC8, 0x133CFC - 0x133CC8
    .global gMapFarmhouseUpgrade2TerrainGrid
gMapFarmhouseUpgrade2TerrainGrid:
    .incbin "baserom_us.gba", 0x133CFC, 0x134370 - 0x133CFC
    .global gFarmhouseMirrorTerrainAttributes
gFarmhouseMirrorTerrainAttributes:
    .incbin "baserom_us.gba", 0x134370, 0x134374 - 0x134370
    .global gFarmhouseMirrorTerrainGrid
gFarmhouseMirrorTerrainGrid:
    .incbin "baserom_us.gba", 0x134374, 0x134380 - 0x134374
    .global gMapFarmhouseUpgrade1TerrainAttributes
gMapFarmhouseUpgrade1TerrainAttributes:
    .incbin "baserom_us.gba", 0x134380, 0x1343B4 - 0x134380
    .global gMapFarmhouseUpgrade1TerrainGrid
gMapFarmhouseUpgrade1TerrainGrid:
    .incbin "baserom_us.gba", 0x1343B4, 0x1348A0 - 0x1343B4
    .global gFarmhouseRecordPlayerAbsentTerrainAttributes
gFarmhouseRecordPlayerAbsentTerrainAttributes:
    .incbin "baserom_us.gba", 0x1348A0, 0x1348A8 - 0x1348A0
    .global gFarmhouseRecordPlayerAbsentTerrainGrid
gFarmhouseRecordPlayerAbsentTerrainGrid:
    .incbin "baserom_us.gba", 0x1348A8, 0x1348B4 - 0x1348A8
    .global gFarmhouseRecordPlayerEmptyTerrainAttributes
gFarmhouseRecordPlayerEmptyTerrainAttributes:
    .incbin "baserom_us.gba", 0x1348B4, 0x1348BC - 0x1348B4
    .global gFarmhouseRecordPlayerEmptyTerrainGrid
gFarmhouseRecordPlayerEmptyTerrainGrid:
    .incbin "baserom_us.gba", 0x1348BC, 0x1348C8 - 0x1348BC
    .global gFarmhouseRecordPlayerWithAlbumTerrainAttributes
gFarmhouseRecordPlayerWithAlbumTerrainAttributes:
    .incbin "baserom_us.gba", 0x1348C8, 0x1348D0 - 0x1348C8
    .global gFarmhouseRecordPlayerWithAlbumTerrainGrid
gFarmhouseRecordPlayerWithAlbumTerrainGrid:
    .incbin "baserom_us.gba", 0x1348D0, 0x1348DC - 0x1348D0
    .global gFarmhouseCookingRestoreTerrainAttributes
gFarmhouseCookingRestoreTerrainAttributes:
    .incbin "baserom_us.gba", 0x1348DC, 0x1348E4 - 0x1348DC
    .global gFarmhouseCookingRestoreTerrainGrid
gFarmhouseCookingRestoreTerrainGrid:
    .incbin "baserom_us.gba", 0x1348E4, 0x1348FC - 0x1348E4
    .global gFarmhouseCookingMenuTerrainAttributes
gFarmhouseCookingMenuTerrainAttributes:
    .incbin "baserom_us.gba", 0x1348FC, 0x134904 - 0x1348FC
    .global gFarmhouseCookingMenuTerrainGrid
gFarmhouseCookingMenuTerrainGrid:
    .incbin "baserom_us.gba", 0x134904, 0x13491C - 0x134904
    .global gFarmhouseRecipeRestoreTerrainAttributes
gFarmhouseRecipeRestoreTerrainAttributes:
    .incbin "baserom_us.gba", 0x13491C, 0x134924 - 0x13491C
    .global gFarmhouseRecipeRestoreTerrainGrid
gFarmhouseRecipeRestoreTerrainGrid:
    .incbin "baserom_us.gba", 0x134924, 0x134940 - 0x134924
    .global gFarmhouseRecipeMenuTerrainAttributes
gFarmhouseRecipeMenuTerrainAttributes:
    .incbin "baserom_us.gba", 0x134940, 0x134944 - 0x134940
    .global gFarmhouseRecipeMenuTerrainGrid
gFarmhouseRecipeMenuTerrainGrid:
    .incbin "baserom_us.gba", 0x134944, 0x134960 - 0x134944
    .global gFarmhouseFireplaceTerrainAttributes
gFarmhouseFireplaceTerrainAttributes:
    .incbin "baserom_us.gba", 0x134960, 0x13496C - 0x134960
    .global gFarmhouseFireplaceTerrainGrid
gFarmhouseFireplaceTerrainGrid:
    .incbin "baserom_us.gba", 0x13496C, 0x13499C - 0x13496C
    .global gMapFarmhouseTerrainAttributes
gMapFarmhouseTerrainAttributes:
    .incbin "baserom_us.gba", 0x13499C, 0x1349CC - 0x13499C
    .global gMapFarmhouseTerrainGrid
gMapFarmhouseTerrainGrid:
    .incbin "baserom_us.gba", 0x1349CC, 0x134D14 - 0x1349CC
    .global gFarmhouseClockRestoreTerrainAttributes
gFarmhouseClockRestoreTerrainAttributes:
    .incbin "baserom_us.gba", 0x134D14, 0x134D1C - 0x134D14
    .global gFarmhouseClockRestoreTerrainGrid
gFarmhouseClockRestoreTerrainGrid:
    .incbin "baserom_us.gba", 0x134D1C, 0x134D34 - 0x134D1C
    .global gFarmhouseClockMenuTerrainAttributes
gFarmhouseClockMenuTerrainAttributes:
    .incbin "baserom_us.gba", 0x134D34, 0x134D3C - 0x134D34
    .global gFarmhouseClockMenuTerrainGrid
gFarmhouseClockMenuTerrainGrid:
    .incbin "baserom_us.gba", 0x134D3C, 0x134D54 - 0x134D3C
    .global gFarmhouseVaseTerrainAttributes
gFarmhouseVaseTerrainAttributes:
    .incbin "baserom_us.gba", 0x134D54, 0x134D58 - 0x134D54
    .global gFarmhouseVaseTerrainGrid
gFarmhouseVaseTerrainGrid:
    .incbin "baserom_us.gba", 0x134D58, 0x134D60 - 0x134D58
    .global gMapBehindChurchTerrainAttributes
gMapBehindChurchTerrainAttributes:
    .incbin "baserom_us.gba", 0x134D60, 0x134D74 - 0x134D60
    .global gMapBehindChurchTerrainGrid
gMapBehindChurchTerrainGrid:
    .incbin "baserom_us.gba", 0x134D74, 0x135974 - 0x134D74
    .global gMapNorthSideTownTerrainAttributes
gMapNorthSideTownTerrainAttributes:
    .incbin "baserom_us.gba", 0x135974, 0x1359F8 - 0x135974
    .global gMapNorthSideTownTerrainGrid
gMapNorthSideTownTerrainGrid:
    .incbin "baserom_us.gba", 0x1359F8, 0x139678 - 0x1359F8
    .global gMapAjaWinery1FTerrainAttributes
gMapAjaWinery1FTerrainAttributes:
    .incbin "baserom_us.gba", 0x139678, 0x1396AC - 0x139678
    .global gMapAjaWinery1FTerrainGrid
gMapAjaWinery1FTerrainGrid:
    .incbin "baserom_us.gba", 0x1396AC, 0x1399F4 - 0x1396AC
    .global gMapAjaWineryMannaRoomDoorClosedTerrainAttributes
gMapAjaWineryMannaRoomDoorClosedTerrainAttributes:
    .incbin "baserom_us.gba", 0x1399F4, 0x1399F8 - 0x1399F4
    .global gMapAjaWineryMannaRoomDoorClosedTerrainGrid
gMapAjaWineryMannaRoomDoorClosedTerrainGrid:
    .incbin "baserom_us.gba", 0x1399F8, 0x139A08 - 0x1399F8
    .global gMapAjaWinery2FTerrainAttributes
gMapAjaWinery2FTerrainAttributes:
    .incbin "baserom_us.gba", 0x139A08, 0x139A30 - 0x139A08
    .global gMapAjaWinery2FTerrainGrid
gMapAjaWinery2FTerrainGrid:
    .incbin "baserom_us.gba", 0x139A30, 0x139D78 - 0x139A30
    .global gMapMineStartingFloorTerrainAttributes
gMapMineStartingFloorTerrainAttributes:
    .incbin "baserom_us.gba", 0x139D78, 0x139D84 - 0x139D78
    .global gMapMineStartingFloorTerrainGrid
gMapMineStartingFloorTerrainGrid:
    .incbin "baserom_us.gba", 0x139D84, 0x13A090 - 0x139D84
    .global gMapMineFloorMultipleOfFiveTerrainAttributes
gMapMineFloorMultipleOfFiveTerrainAttributes:
    .incbin "baserom_us.gba", 0x13A090, 0x13A098 - 0x13A090
    .global gMapMineFloorMultipleOfFiveTerrainGrid
gMapMineFloorMultipleOfFiveTerrainGrid:
    .incbin "baserom_us.gba", 0x13A098, 0x13B100 - 0x13A098
    .global gMapMineFloorMultipleOfThreeTerrainAttributes
gMapMineFloorMultipleOfThreeTerrainAttributes:
    .incbin "baserom_us.gba", 0x13B100, 0x13B108 - 0x13B100
    .global gMapMineFloorMultipleOfThreeTerrainGrid
gMapMineFloorMultipleOfThreeTerrainGrid:
    .incbin "baserom_us.gba", 0x13B108, 0x13B5F4 - 0x13B108
    .global gMapMineStandardFloorTerrainAttributes
gMapMineStandardFloorTerrainAttributes:
    .incbin "baserom_us.gba", 0x13B5F4, 0x13B5FC - 0x13B5F4
    .global gMapMineStandardFloorTerrainGrid
gMapMineStandardFloorTerrainGrid:
    .incbin "baserom_us.gba", 0x13B5FC, 0x13B908 - 0x13B5FC
    .global gMapLakeMineEntranceTerrainAttributes
gMapLakeMineEntranceTerrainAttributes:
    .incbin "baserom_us.gba", 0x13B908, 0x13B918 - 0x13B908
    .global gMapLakeMineEntranceTerrainGrid
gMapLakeMineEntranceTerrainGrid:
    .incbin "baserom_us.gba", 0x13B918, 0x13BB70 - 0x13B918
    .global gMapLakeMineUndergroundLakeTerrainAttributes
gMapLakeMineUndergroundLakeTerrainAttributes:
    .incbin "baserom_us.gba", 0x13BB70, 0x13BB7C - 0x13BB70
    .global gMapLakeMineUndergroundLakeTerrainGrid
gMapLakeMineUndergroundLakeTerrainGrid:
    .incbin "baserom_us.gba", 0x13BB7C, 0x13BE88 - 0x13BB7C
    .global gRoseSquareContestReceptionTerrainAttributes
gRoseSquareContestReceptionTerrainAttributes:
    .incbin "baserom_us.gba", 0x13BE88, 0x13BE90 - 0x13BE88
    .global gRoseSquareContestReceptionTerrainGrid
gRoseSquareContestReceptionTerrainGrid:
    .incbin "baserom_us.gba", 0x13BE90, 0x13BEA8 - 0x13BE90
    .global gMapRoseSquareTerrainAttributes
gMapRoseSquareTerrainAttributes:
    .incbin "baserom_us.gba", 0x13BEA8, 0x13BED0 - 0x13BEA8
    .global gMapRoseSquareTerrainGrid
gMapRoseSquareTerrainGrid:
    .incbin "baserom_us.gba", 0x13BED0, 0x13CBF0 - 0x13BED0
    .global gRoseSquareFestivalCounterTerrainAttributes
gRoseSquareFestivalCounterTerrainAttributes:
    .incbin "baserom_us.gba", 0x13CBF0, 0x13CBF8 - 0x13CBF0
    .global gRoseSquareFestivalCounterTerrainGrid
gRoseSquareFestivalCounterTerrainGrid:
    .incbin "baserom_us.gba", 0x13CBF8, 0x13CC64 - 0x13CBF8
    .global gRoseSquareRiceCakeFestivalTerrainAttributes
gRoseSquareRiceCakeFestivalTerrainAttributes:
    .incbin "baserom_us.gba", 0x13CC64, 0x13CC6C - 0x13CC64
    .global gRoseSquareRiceCakeFestivalTerrainGrid
gRoseSquareRiceCakeFestivalTerrainGrid:
    .incbin "baserom_us.gba", 0x13CC6C, 0x13CC80 - 0x13CC6C
    .global gRoseSquareHarvestFestivalTerrainAttributes
gRoseSquareHarvestFestivalTerrainAttributes:
    .incbin "baserom_us.gba", 0x13CC80, 0x13CC88 - 0x13CC80
    .global gRoseSquareHarvestFestivalTerrainGrid
gRoseSquareHarvestFestivalTerrainGrid:
    .incbin "baserom_us.gba", 0x13CC88, 0x13CD18 - 0x13CC88
    .global gRoseSquareChickenFestivalTerrainAttributes
gRoseSquareChickenFestivalTerrainAttributes:
    .incbin "baserom_us.gba", 0x13CD18, 0x13CD20 - 0x13CD18
    .global gRoseSquareChickenFestivalTerrainGrid
gRoseSquareChickenFestivalTerrainGrid:
    .incbin "baserom_us.gba", 0x13CD20, 0x13CDBC - 0x13CD20
    .global gRoseSquareHorseRaceTerrainAttributes
gRoseSquareHorseRaceTerrainAttributes:
    .incbin "baserom_us.gba", 0x13CDBC, 0x13CDC4 - 0x13CDBC
    .global gRoseSquareHorseRaceTerrainGrid
gRoseSquareHorseRaceTerrainGrid:
    .incbin "baserom_us.gba", 0x13CDC4, 0x13D04C - 0x13CDC4
    .global gMapAjaWineryStorage1FTerrainAttributes
gMapAjaWineryStorage1FTerrainAttributes:
    .incbin "baserom_us.gba", 0x13D04C, 0x13D06C - 0x13D04C
    .global gMapAjaWineryStorage1FTerrainGrid
gMapAjaWineryStorage1FTerrainGrid:
    .incbin "baserom_us.gba", 0x13D06C, 0x13D3B4 - 0x13D06C
    .global gMapAjaWineryStorageB1FTerrainAttributes
gMapAjaWineryStorageB1FTerrainAttributes:
    .incbin "baserom_us.gba", 0x13D3B4, 0x13D3D0 - 0x13D3B4
    .global gMapAjaWineryStorageB1FTerrainGrid
gMapAjaWineryStorageB1FTerrainGrid:
    .incbin "baserom_us.gba", 0x13D3D0, 0x13D718 - 0x13D3D0
    .global gMapBeachHouseTerrainAttributes
gMapBeachHouseTerrainAttributes:
    .incbin "baserom_us.gba", 0x13D718, 0x13D740 - 0x13D718
    .global gMapBeachHouseTerrainGrid
gMapBeachHouseTerrainGrid:
    .incbin "baserom_us.gba", 0x13D740, 0x13DA88 - 0x13D740
    .global gMapKaiRestaurantTerrainAttributes
gMapKaiRestaurantTerrainAttributes:
    .incbin "baserom_us.gba", 0x13DA88, 0x13DAB8 - 0x13DA88
    .global gMapKaiRestaurantTerrainGrid
gMapKaiRestaurantTerrainGrid:
    .incbin "baserom_us.gba", 0x13DAB8, 0x13DE00 - 0x13DAB8
    .global gBarnCheeseMakerTerrainAttributes
gBarnCheeseMakerTerrainAttributes:
    .incbin "baserom_us.gba", 0x13DE00, 0x13DE08 - 0x13DE00
    .global gBarnCheeseMakerTerrainGrid
gBarnCheeseMakerTerrainGrid:
    .incbin "baserom_us.gba", 0x13DE08, 0x13DE18 - 0x13DE08
    .global gMapBarnUpgrade1TerrainAttributes
gMapBarnUpgrade1TerrainAttributes:
    .incbin "baserom_us.gba", 0x13DE18, 0x13DE7C - 0x13DE18
    .global gMapBarnUpgrade1TerrainGrid
gMapBarnUpgrade1TerrainGrid:
    .incbin "baserom_us.gba", 0x13DE7C, 0x13E92C - 0x13DE7C
    .global gMapBarnTerrainAttributes
gMapBarnTerrainAttributes:
    .incbin "baserom_us.gba", 0x13E92C, 0x13E968 - 0x13E92C
    .global gMapBarnTerrainGrid
gMapBarnTerrainGrid:
    .incbin "baserom_us.gba", 0x13E968, 0x13EFE0 - 0x13E968
    .global gBarnYarnMakerTerrainAttributes
gBarnYarnMakerTerrainAttributes:
    .incbin "baserom_us.gba", 0x13EFE0, 0x13EFE8 - 0x13EFE0
    .global gBarnYarnMakerTerrainGrid
gBarnYarnMakerTerrainGrid:
    .incbin "baserom_us.gba", 0x13EFE8, 0x13EFF8 - 0x13EFE8
    .global gMapSaibaraPrivateRoomDoorClosedTerrainAttributes
gMapSaibaraPrivateRoomDoorClosedTerrainAttributes:
    .incbin "baserom_us.gba", 0x13EFF8, 0x13EFFC - 0x13EFF8
    .global gMapSaibaraPrivateRoomDoorClosedTerrainGrid
gMapSaibaraPrivateRoomDoorClosedTerrainGrid:
    .incbin "baserom_us.gba", 0x13EFFC, 0x13F00C - 0x13EFFC
    .global gMapBlacksmithTerrainAttributes
gMapBlacksmithTerrainAttributes:
    .incbin "baserom_us.gba", 0x13F00C, 0x13F03C - 0x13F00C
    .global gMapBlacksmithTerrainGrid
gMapBlacksmithTerrainGrid:
    .incbin "baserom_us.gba", 0x13F03C, 0x13F384 - 0x13F03C
    .global gMapSouthSideTownTerrainAttributes
gMapSouthSideTownTerrainAttributes:
    .incbin "baserom_us.gba", 0x13F384, 0x13F3D0 - 0x13F384
    .global gMapSouthSideTownTerrainGrid
gMapSouthSideTownTerrainGrid:
    .incbin "baserom_us.gba", 0x13F3D0, 0x141F10 - 0x13F3D0
    .global gTownCottageExteriorTerrainAttributes
gTownCottageExteriorTerrainAttributes:
    .incbin "baserom_us.gba", 0x141F10, 0x141F20 - 0x141F10
    .global gTownCottageExteriorTerrainGrid
gTownCottageExteriorTerrainGrid:
    .incbin "baserom_us.gba", 0x141F20, 0x142000 - 0x141F20
    .global gMapMothersHillSummitTerrainAttributes
gMapMothersHillSummitTerrainAttributes:
    .incbin "baserom_us.gba", 0x142000, 0x142010 - 0x142000
    .global gMapMothersHillSummitTerrainGrid
gMapMothersHillSummitTerrainGrid:
    .incbin "baserom_us.gba", 0x142010, 0x142E20 - 0x142010
    .global gMapTownCottageTerrainAttributes
gMapTownCottageTerrainAttributes:
    .incbin "baserom_us.gba", 0x142E20, 0x142E50 - 0x142E20
    .global gMapTownCottageTerrainGrid
gMapTownCottageTerrainGrid:
    .incbin "baserom_us.gba", 0x142E50, 0x143198 - 0x142E50
    .global gMapTutorialCropFieldTerrainAttributes
gMapTutorialCropFieldTerrainAttributes:
    .incbin "baserom_us.gba", 0x143198, 0x1431A0 - 0x143198
    .global gMapTutorialCropFieldTerrainGrid
gMapTutorialCropFieldTerrainGrid:
    .incbin "baserom_us.gba", 0x1431A0, 0x1433F8 - 0x1431A0
    .global gMapGotzHouseTerrainAttributes
gMapGotzHouseTerrainAttributes:
    .incbin "baserom_us.gba", 0x1433F8, 0x143428 - 0x1433F8
    .global gMapGotzHouseTerrainGrid
gMapGotzHouseTerrainGrid:
    .incbin "baserom_us.gba", 0x143428, 0x143770 - 0x143428
    .global gMapYodelRanchHouse1FTerrainAttributes
gMapYodelRanchHouse1FTerrainAttributes:
    .incbin "baserom_us.gba", 0x143770, 0x1437A8 - 0x143770
    .global gMapYodelRanchHouse1FTerrainGrid
gMapYodelRanchHouse1FTerrainGrid:
    .incbin "baserom_us.gba", 0x1437A8, 0x143AF0 - 0x1437A8
    .global gMapYodelRanchHouse2FTerrainAttributes
gMapYodelRanchHouse2FTerrainAttributes:
    .incbin "baserom_us.gba", 0x143AF0, 0x143B14 - 0x143AF0
    .global gMapYodelRanchHouse2FTerrainGrid
gMapYodelRanchHouse2FTerrainGrid:
    .incbin "baserom_us.gba", 0x143B14, 0x143E5C - 0x143B14
.endif
