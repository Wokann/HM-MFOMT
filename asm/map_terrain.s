    .section .rodata
    .balign 4
.ifdef REGION_JP
    .incbin "baserom_jp.gba", 0x123A14, 0x123B20 - 0x123A14
    .global gMapMothersHillMiddleTerrainAttributes
gMapMothersHillMiddleTerrainAttributes:
    .incbin "baserom_jp.gba", 0x123B20, 0x123B50 - 0x123B20
    .global gMapMothersHillMiddleTerrainGrid
gMapMothersHillMiddleTerrainGrid:
    .incbin "baserom_jp.gba", 0x123B50, 0x127C8C - 0x123B50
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
    .incbin "baserom_jp.gba", 0x128028, 0x1298D8 - 0x128028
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
    .incbin "baserom_jp.gba", 0x129C84, 0x129FF4 - 0x129C84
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
    .incbin "baserom_jp.gba", 0x12A7D8, 0x12ACA8 - 0x12A7D8
    .global gMapFarmTerrainAttributes
gMapFarmTerrainAttributes:
    .incbin "baserom_jp.gba", 0x12ACA8, 0x12ACF4 - 0x12ACA8
    .global gMapFarmTerrainGrid
gMapFarmTerrainGrid:
    .incbin "baserom_jp.gba", 0x12ACF4, 0x12DD7C - 0x12ACF4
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
    .incbin "baserom_jp.gba", 0x130158, 0x130760 - 0x130158
    .global gMapSupermarketTerrainAttributes
gMapSupermarketTerrainAttributes:
    .incbin "baserom_jp.gba", 0x130760, 0x1307A8 - 0x130760
    .global gMapSupermarketTerrainGrid
gMapSupermarketTerrainGrid:
    .incbin "baserom_jp.gba", 0x1307A8, 0x130E50 - 0x1307A8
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
    .incbin "baserom_jp.gba", 0x131A44, 0x1321F8 - 0x131A44
    .global gMapMineralClinic2FTerrainAttributes
gMapMineralClinic2FTerrainAttributes:
    .incbin "baserom_jp.gba", 0x1321F8, 0x132228 - 0x1321F8
    .global gMapMineralClinic2FTerrainGrid
gMapMineralClinic2FTerrainGrid:
    .incbin "baserom_jp.gba", 0x132228, 0x1329C8 - 0x132228
    .global gMapInn1FTerrainAttributes
gMapInn1FTerrainAttributes:
    .incbin "baserom_jp.gba", 0x1329C8, 0x1329F8 - 0x1329C8
    .global gMapInn1FTerrainGrid
gMapInn1FTerrainGrid:
    .incbin "baserom_jp.gba", 0x1329F8, 0x1331AC - 0x1329F8
    .global gMapInnBackRoomTerrainAttributes
gMapInnBackRoomTerrainAttributes:
    .incbin "baserom_jp.gba", 0x1331AC, 0x1331E8 - 0x1331AC
    .global gMapInnBackRoomTerrainGrid
gMapInnBackRoomTerrainGrid:
    .incbin "baserom_jp.gba", 0x1331E8, 0x1339AC - 0x1331E8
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
    .incbin "baserom_jp.gba", 0x1352E0, 0x135738 - 0x1352E0
    .global gMapFarmhouseUpgrade2TerrainAttributes
gMapFarmhouseUpgrade2TerrainAttributes:
    .incbin "baserom_jp.gba", 0x135738, 0x13576C - 0x135738
    .global gMapFarmhouseUpgrade2TerrainGrid
gMapFarmhouseUpgrade2TerrainGrid:
    .incbin "baserom_jp.gba", 0x13576C, 0x135DF0 - 0x13576C
    .global gMapFarmhouseUpgrade1TerrainAttributes
gMapFarmhouseUpgrade1TerrainAttributes:
    .incbin "baserom_jp.gba", 0x135DF0, 0x135E24 - 0x135DF0
    .global gMapFarmhouseUpgrade1TerrainGrid
gMapFarmhouseUpgrade1TerrainGrid:
    .incbin "baserom_jp.gba", 0x135E24, 0x13640C - 0x135E24
    .global gMapFarmhouseTerrainAttributes
gMapFarmhouseTerrainAttributes:
    .incbin "baserom_jp.gba", 0x13640C, 0x13643C - 0x13640C
    .global gMapFarmhouseTerrainGrid
gMapFarmhouseTerrainGrid:
    .incbin "baserom_jp.gba", 0x13643C, 0x1367D0 - 0x13643C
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
    .incbin "baserom_jp.gba", 0x13B11C, 0x13B478 - 0x13B11C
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
    .incbin "baserom_jp.gba", 0x13D5EC, 0x13D918 - 0x13D5EC
    .global gMapRoseSquareTerrainAttributes
gMapRoseSquareTerrainAttributes:
    .incbin "baserom_jp.gba", 0x13D918, 0x13D940 - 0x13D918
    .global gMapRoseSquareTerrainGrid
gMapRoseSquareTerrainGrid:
    .incbin "baserom_jp.gba", 0x13D940, 0x13EABC - 0x13D940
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
    .incbin "baserom_jp.gba", 0x13F528, 0x13F888 - 0x13F528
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
    .incbin "baserom_jp.gba", 0x1403D8, 0x140A7C - 0x1403D8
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
    .incbin "baserom_jp.gba", 0x140E40, 0x143A70 - 0x140E40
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
    .incbin "baserom_us.gba", 0x121FA4, 0x1220B0 - 0x121FA4
    .global gMapMothersHillMiddleTerrainAttributes
gMapMothersHillMiddleTerrainAttributes:
    .incbin "baserom_us.gba", 0x1220B0, 0x1220E0 - 0x1220B0
    .global gMapMothersHillMiddleTerrainGrid
gMapMothersHillMiddleTerrainGrid:
    .incbin "baserom_us.gba", 0x1220E0, 0x12621C - 0x1220E0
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
    .incbin "baserom_us.gba", 0x1265B8, 0x127E68 - 0x1265B8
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
    .incbin "baserom_us.gba", 0x128214, 0x128584 - 0x128214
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
    .incbin "baserom_us.gba", 0x128D68, 0x129238 - 0x128D68
    .global gMapFarmTerrainAttributes
gMapFarmTerrainAttributes:
    .incbin "baserom_us.gba", 0x129238, 0x129284 - 0x129238
    .global gMapFarmTerrainGrid
gMapFarmTerrainGrid:
    .incbin "baserom_us.gba", 0x129284, 0x12C30C - 0x129284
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
    .incbin "baserom_us.gba", 0x12E6E8, 0x12ECF0 - 0x12E6E8
    .global gMapSupermarketTerrainAttributes
gMapSupermarketTerrainAttributes:
    .incbin "baserom_us.gba", 0x12ECF0, 0x12ED38 - 0x12ECF0
    .global gMapSupermarketTerrainGrid
gMapSupermarketTerrainGrid:
    .incbin "baserom_us.gba", 0x12ED38, 0x12F3E0 - 0x12ED38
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
    .incbin "baserom_us.gba", 0x12FFD4, 0x130788 - 0x12FFD4
    .global gMapMineralClinic2FTerrainAttributes
gMapMineralClinic2FTerrainAttributes:
    .incbin "baserom_us.gba", 0x130788, 0x1307B8 - 0x130788
    .global gMapMineralClinic2FTerrainGrid
gMapMineralClinic2FTerrainGrid:
    .incbin "baserom_us.gba", 0x1307B8, 0x130F58 - 0x1307B8
    .global gMapInn1FTerrainAttributes
gMapInn1FTerrainAttributes:
    .incbin "baserom_us.gba", 0x130F58, 0x130F88 - 0x130F58
    .global gMapInn1FTerrainGrid
gMapInn1FTerrainGrid:
    .incbin "baserom_us.gba", 0x130F88, 0x13173C - 0x130F88
    .global gMapInnBackRoomTerrainAttributes
gMapInnBackRoomTerrainAttributes:
    .incbin "baserom_us.gba", 0x13173C, 0x131778 - 0x13173C
    .global gMapInnBackRoomTerrainGrid
gMapInnBackRoomTerrainGrid:
    .incbin "baserom_us.gba", 0x131778, 0x131F3C - 0x131778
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
    .incbin "baserom_us.gba", 0x133870, 0x133CC8 - 0x133870
    .global gMapFarmhouseUpgrade2TerrainAttributes
gMapFarmhouseUpgrade2TerrainAttributes:
    .incbin "baserom_us.gba", 0x133CC8, 0x133CFC - 0x133CC8
    .global gMapFarmhouseUpgrade2TerrainGrid
gMapFarmhouseUpgrade2TerrainGrid:
    .incbin "baserom_us.gba", 0x133CFC, 0x134380 - 0x133CFC
    .global gMapFarmhouseUpgrade1TerrainAttributes
gMapFarmhouseUpgrade1TerrainAttributes:
    .incbin "baserom_us.gba", 0x134380, 0x1343B4 - 0x134380
    .global gMapFarmhouseUpgrade1TerrainGrid
gMapFarmhouseUpgrade1TerrainGrid:
    .incbin "baserom_us.gba", 0x1343B4, 0x13499C - 0x1343B4
    .global gMapFarmhouseTerrainAttributes
gMapFarmhouseTerrainAttributes:
    .incbin "baserom_us.gba", 0x13499C, 0x1349CC - 0x13499C
    .global gMapFarmhouseTerrainGrid
gMapFarmhouseTerrainGrid:
    .incbin "baserom_us.gba", 0x1349CC, 0x134D60 - 0x1349CC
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
    .incbin "baserom_us.gba", 0x1396AC, 0x139A08 - 0x1396AC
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
    .incbin "baserom_us.gba", 0x13BB7C, 0x13BEA8 - 0x13BB7C
    .global gMapRoseSquareTerrainAttributes
gMapRoseSquareTerrainAttributes:
    .incbin "baserom_us.gba", 0x13BEA8, 0x13BED0 - 0x13BEA8
    .global gMapRoseSquareTerrainGrid
gMapRoseSquareTerrainGrid:
    .incbin "baserom_us.gba", 0x13BED0, 0x13D04C - 0x13BED0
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
    .incbin "baserom_us.gba", 0x13DAB8, 0x13DE18 - 0x13DAB8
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
    .incbin "baserom_us.gba", 0x13E968, 0x13F00C - 0x13E968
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
    .incbin "baserom_us.gba", 0x13F3D0, 0x142000 - 0x13F3D0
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
