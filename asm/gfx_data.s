    .section .rodata
    .balign 4
.ifdef REGION_JP
    .incbin "baserom_jp.gba", 0x4C64B4, 0x61C47C - 0x4C64B4
    .global gMapMothersHillMiddleTilesLz
gMapMothersHillMiddleTilesLz:
    .incbin "baserom_jp.gba", 0x61C47C, 0x620FB8 - 0x61C47C
    .global gMapMothersHillMiddleDayPaletteLz
gMapMothersHillMiddleDayPaletteLz:
    .incbin "baserom_jp.gba", 0x620FB8, 0x6210B0 - 0x620FB8
    .global gMapMothersHillMiddleTilemapLayer0Lz
gMapMothersHillMiddleTilemapLayer0Lz:
    .incbin "baserom_jp.gba", 0x6210B0, 0x622DA4 - 0x6210B0
    .global gMapMothersHillMiddleTilemapLayer1Lz
gMapMothersHillMiddleTilemapLayer1Lz:
    .incbin "baserom_jp.gba", 0x622DA4, 0x623A10 - 0x622DA4
    .global gMapMothersHillMiddleTilemapLayer2Lz
gMapMothersHillMiddleTilemapLayer2Lz:
    .incbin "baserom_jp.gba", 0x623A10, 0x6241E8 - 0x623A10
    .global gMapMothersHillMiddleNightPaletteLz
gMapMothersHillMiddleNightPaletteLz:
    .incbin "baserom_jp.gba", 0x6241E8, 0x6242C0 - 0x6241E8
    .global gMapMothersHillMiddleWinterTilesLz
gMapMothersHillMiddleWinterTilesLz:
    .incbin "baserom_jp.gba", 0x6242C0, 0x6292C0 - 0x6242C0
    .global gMapMothersHillMiddleWinterDayPaletteLz
gMapMothersHillMiddleWinterDayPaletteLz:
    .incbin "baserom_jp.gba", 0x6292C0, 0x6293B8 - 0x6292C0
    .global gMapMothersHillMiddleWinterTilemapLayer0Lz
gMapMothersHillMiddleWinterTilemapLayer0Lz:
    .incbin "baserom_jp.gba", 0x6293B8, 0x62B138 - 0x6293B8
    .global gMapMothersHillMiddleWinterTilemapLayer1Lz
gMapMothersHillMiddleWinterTilemapLayer1Lz:
    .incbin "baserom_jp.gba", 0x62B138, 0x62BDA0 - 0x62B138
    .global gMapMothersHillMiddleWinterTilemapLayer2Lz
gMapMothersHillMiddleWinterTilemapLayer2Lz:
    .incbin "baserom_jp.gba", 0x62BDA0, 0x62C510 - 0x62BDA0
    .global gMapMothersHillMiddleWinterNightPaletteLz
gMapMothersHillMiddleWinterNightPaletteLz:
    .incbin "baserom_jp.gba", 0x62C510, 0x62C5E4 - 0x62C510
    .global gMapHorseStableTilemapLayer0Lz
gMapHorseStableTilemapLayer0Lz:
    .incbin "baserom_jp.gba", 0x62C5E4, 0x62C7F0 - 0x62C5E4
    .global gMapHorseStableTilemapLayer1Lz
gMapHorseStableTilemapLayer1Lz:
    .incbin "baserom_jp.gba", 0x62C7F0, 0x62C948 - 0x62C7F0
    .global gMapHorseStableTilemapLayer2Lz
gMapHorseStableTilemapLayer2Lz:
    .incbin "baserom_jp.gba", 0x62C948, 0x62C9D0 - 0x62C948
    .global gMapMineralBeachTilesLz
gMapMineralBeachTilesLz:
    .incbin "baserom_jp.gba", 0x62C9D0, 0x62FAA0 - 0x62C9D0
    .global gMapMineralBeachDayPaletteLz
gMapMineralBeachDayPaletteLz:
    .incbin "baserom_jp.gba", 0x62FAA0, 0x62FB80 - 0x62FAA0
    .global gMapMineralBeachTilemapLayer0Lz
gMapMineralBeachTilemapLayer0Lz:
    .incbin "baserom_jp.gba", 0x62FB80, 0x63029C - 0x62FB80
    .global gMapMineralBeachTilemapLayer1Lz
gMapMineralBeachTilemapLayer1Lz:
    .incbin "baserom_jp.gba", 0x63029C, 0x6304FC - 0x63029C
    .global gMapMineralBeachTilemapLayer2Lz
gMapMineralBeachTilemapLayer2Lz:
    .incbin "baserom_jp.gba", 0x6304FC, 0x630578 - 0x6304FC
    .global gMapMineralBeachNightPaletteLz
gMapMineralBeachNightPaletteLz:
    .incbin "baserom_jp.gba", 0x630578, 0x63065C - 0x630578
    .global gMapMineralBeachWinterTilesLz
gMapMineralBeachWinterTilesLz:
    .incbin "baserom_jp.gba", 0x63065C, 0x632C30 - 0x63065C
    .global gMapMineralBeachWinterDayPaletteLz
gMapMineralBeachWinterDayPaletteLz:
    .incbin "baserom_jp.gba", 0x632C30, 0x632D08 - 0x632C30
    .global gMapMineralBeachWinterTilemapLayer0Lz
gMapMineralBeachWinterTilemapLayer0Lz:
    .incbin "baserom_jp.gba", 0x632D08, 0x63340C - 0x632D08
    .global gMapMineralBeachWinterTilemapLayer1Lz
gMapMineralBeachWinterTilemapLayer1Lz:
    .incbin "baserom_jp.gba", 0x63340C, 0x633630 - 0x63340C
    .global gMapMineralBeachWinterTilemapLayer2Lz
gMapMineralBeachWinterTilemapLayer2Lz:
    .incbin "baserom_jp.gba", 0x633630, 0x63369C - 0x633630
    .global gMapMineralBeachWinterNightPaletteLz
gMapMineralBeachWinterNightPaletteLz:
    .incbin "baserom_jp.gba", 0x63369C, 0x633768 - 0x63369C
    .global gMapFarmAnimalBuildingsTilesLz
gMapFarmAnimalBuildingsTilesLz:
    .incbin "baserom_jp.gba", 0x633768, 0x635020 - 0x633768
    .global gMapFarmAnimalBuildingsPaletteLz
gMapFarmAnimalBuildingsPaletteLz:
    .incbin "baserom_jp.gba", 0x635020, 0x635144 - 0x635020
    .global gMapPoultryFarmHouse1FTilemapLayer0Lz
gMapPoultryFarmHouse1FTilemapLayer0Lz:
    .incbin "baserom_jp.gba", 0x635144, 0x635398 - 0x635144
    .global gMapPoultryFarmHouse1FTilemapLayer1Lz
gMapPoultryFarmHouse1FTilemapLayer1Lz:
    .incbin "baserom_jp.gba", 0x635398, 0x6354CC - 0x635398
    .global gMapPoultryFarmHouse1FTilemapLayer2Lz
gMapPoultryFarmHouse1FTilemapLayer2Lz:
    .incbin "baserom_jp.gba", 0x6354CC, 0x6355A0 - 0x6354CC
    .global gMapPoultryFarmHouse2FTilemapLayer0Lz
gMapPoultryFarmHouse2FTilemapLayer0Lz:
    .incbin "baserom_jp.gba", 0x6355A0, 0x6357C0 - 0x6355A0
    .global gMapPoultryFarmHouse2FTilemapLayer1Lz
gMapPoultryFarmHouse2FTilemapLayer1Lz:
    .incbin "baserom_jp.gba", 0x6357C0, 0x635934 - 0x6357C0
    .global gMapPoultryFarmHouse2FTilemapLayer2Lz
gMapPoultryFarmHouse2FTilemapLayer2Lz:
    .incbin "baserom_jp.gba", 0x635934, 0x6359C4 - 0x635934
    .global gMapPoultryFarmHouseTilesLz
gMapPoultryFarmHouseTilesLz:
    .incbin "baserom_jp.gba", 0x6359C4, 0x637F3C - 0x6359C4
    .global gMapPoultryFarmHousePaletteLz
gMapPoultryFarmHousePaletteLz:
    .incbin "baserom_jp.gba", 0x637F3C, 0x638044 - 0x637F3C
    .global gMapChurchTilemapLayer0Lz
gMapChurchTilemapLayer0Lz:
    .incbin "baserom_jp.gba", 0x638044, 0x638364 - 0x638044
    .global gMapChurchTilemapLayer1Lz
gMapChurchTilemapLayer1Lz:
    .incbin "baserom_jp.gba", 0x638364, 0x638468 - 0x638364
    .global gMapChurchTilemapLayer2Lz
gMapChurchTilemapLayer2Lz:
    .incbin "baserom_jp.gba", 0x638468, 0x638554 - 0x638468
    .global gMapCottagesTilesLz
gMapCottagesTilesLz:
    .incbin "baserom_jp.gba", 0x638554, 0x639B5C - 0x638554
    .global gMapCottagesPaletteLz
gMapCottagesPaletteLz:
    .incbin "baserom_jp.gba", 0x639B5C, 0x63AF14 - 0x639B5C
    .global gFieldPlotCabbageRenderVariants
gFieldPlotCabbageRenderVariants:
    .incbin "baserom_jp.gba", 0x63AF14, 0x63AF44 - 0x63AF14
    .global gFieldPlotCarrotRenderVariants
gFieldPlotCarrotRenderVariants:
    .incbin "baserom_jp.gba", 0x63AF44, 0x63AF5C - 0x63AF44
    .global gFieldPlotCornRenderVariants
gFieldPlotCornRenderVariants:
    .incbin "baserom_jp.gba", 0x63AF5C, 0x63AF98 - 0x63AF5C
    .global gFieldPlotCucumberRenderVariants
gFieldPlotCucumberRenderVariants:
    .incbin "baserom_jp.gba", 0x63AF98, 0x63AFC8 - 0x63AF98
    .global gFieldPlotEggplantRenderVariants
gFieldPlotEggplantRenderVariants:
    .incbin "baserom_jp.gba", 0x63AFC8, 0x63AFEC - 0x63AFC8
    .global gFieldPlotGreenPepperRenderVariants
gFieldPlotGreenPepperRenderVariants:
    .incbin "baserom_jp.gba", 0x63AFEC, 0x63B01C - 0x63AFEC
    .global gFieldPlotBlueMagicGrassRenderVariants
gFieldPlotBlueMagicGrassRenderVariants:
    .incbin "baserom_jp.gba", 0x63B01C, 0x63B04C - 0x63B01C
    .global gFieldPlotRedMagicGrassRenderVariants
gFieldPlotRedMagicGrassRenderVariants:
    .incbin "baserom_jp.gba", 0x63B04C, 0x63B07C - 0x63B04C
    .global gFieldPlotMoonDropRenderVariants
gFieldPlotMoonDropRenderVariants:
    .incbin "baserom_jp.gba", 0x63B07C, 0x63B0AC - 0x63B07C
    .global gFieldPlotOnionRenderVariants
gFieldPlotOnionRenderVariants:
    .incbin "baserom_jp.gba", 0x63B0AC, 0x63B0D0 - 0x63B0AC
    .global gFieldPlotPineappleRenderVariants
gFieldPlotPineappleRenderVariants:
    .incbin "baserom_jp.gba", 0x63B0D0, 0x63B10C - 0x63B0D0
    .global gFieldPlotPinkCatRenderVariants
gFieldPlotPinkCatRenderVariants:
    .incbin "baserom_jp.gba", 0x63B10C, 0x63B13C - 0x63B10C
    .global gFieldPlotPotatoRenderVariants
gFieldPlotPotatoRenderVariants:
    .incbin "baserom_jp.gba", 0x63B13C, 0x63B160 - 0x63B13C
    .global gFieldPlotPumpkinRenderVariants
gFieldPlotPumpkinRenderVariants:
    .incbin "baserom_jp.gba", 0x63B160, 0x63B190 - 0x63B160
    .global gFieldPlotSpinachRenderVariants
gFieldPlotSpinachRenderVariants:
    .incbin "baserom_jp.gba", 0x63B190, 0x63C408 - 0x63B190
    .global gFieldPlotStrawberryRenderVariants
gFieldPlotStrawberryRenderVariants:
    .incbin "baserom_jp.gba", 0x63C408, 0x63D698 - 0x63C408
    .global gFieldPlotSweetPotatoRenderVariants
gFieldPlotSweetPotatoRenderVariants:
    .incbin "baserom_jp.gba", 0x63D698, 0x63D6B0 - 0x63D698
    .global gFieldPlotTomatoRenderVariants
gFieldPlotTomatoRenderVariants:
    .incbin "baserom_jp.gba", 0x63D6B0, 0x63D6EC - 0x63D6B0
    .global gFieldPlotToyFlowerRenderVariants
gFieldPlotToyFlowerRenderVariants:
    .incbin "baserom_jp.gba", 0x63D6EC, 0x63D728 - 0x63D6EC
    .global gFieldPlotTurnipRenderVariants
gFieldPlotTurnipRenderVariants:
    .incbin "baserom_jp.gba", 0x63D728, 0x63D74C - 0x63D728
    .global gMapZackHouseTilemapLayer0Lz
gMapZackHouseTilemapLayer0Lz:
    .incbin "baserom_jp.gba", 0x63D74C, 0x63D8A0 - 0x63D74C
    .global gMapZackHouseTilemapLayer1Lz
gMapZackHouseTilemapLayer1Lz:
    .incbin "baserom_jp.gba", 0x63D8A0, 0x63D9F0 - 0x63D8A0
    .global gMapZackHouseTilemapLayer2Lz
gMapZackHouseTilemapLayer2Lz:
    .incbin "baserom_jp.gba", 0x63D9F0, 0x63DAC4 - 0x63D9F0
    .global gMapFarmAndTutorialTilesLz
gMapFarmAndTutorialTilesLz:
    .incbin "baserom_jp.gba", 0x63DAC4, 0x641674 - 0x63DAC4
    .global gMapFarmDayAndTutorialPaletteLz
gMapFarmDayAndTutorialPaletteLz:
    .incbin "baserom_jp.gba", 0x641674, 0x641768 - 0x641674
    .global gMapFarmTilemapLayer0Lz
gMapFarmTilemapLayer0Lz:
    .incbin "baserom_jp.gba", 0x641768, 0x641F14 - 0x641768
    .global gMapFarmTilemapLayer1Lz
gMapFarmTilemapLayer1Lz:
    .incbin "baserom_jp.gba", 0x641F14, 0x64239C - 0x641F14
    .global gMapFarmTilemapLayer2Lz
gMapFarmTilemapLayer2Lz:
    .incbin "baserom_jp.gba", 0x64239C, 0x64242C - 0x64239C
    .global gMapFarmNightPaletteLz
gMapFarmNightPaletteLz:
    .incbin "baserom_jp.gba", 0x64242C, 0x642520 - 0x64242C
    .global gMapFarmWinterTilesLz
gMapFarmWinterTilesLz:
    .incbin "baserom_jp.gba", 0x642520, 0x6462DC - 0x642520
    .global gMapFarmWinterDayPaletteLz
gMapFarmWinterDayPaletteLz:
    .incbin "baserom_jp.gba", 0x6462DC, 0x6463C0 - 0x6462DC
    .global gMapFarmWinterTilemapLayer0Lz
gMapFarmWinterTilemapLayer0Lz:
    .incbin "baserom_jp.gba", 0x6463C0, 0x646CE4 - 0x6463C0
    .global gMapFarmWinterTilemapLayer1Lz
gMapFarmWinterTilemapLayer1Lz:
    .incbin "baserom_jp.gba", 0x646CE4, 0x647198 - 0x646CE4
    .global gMapFarmWinterTilemapLayer2Lz
gMapFarmWinterTilemapLayer2Lz:
    .incbin "baserom_jp.gba", 0x647198, 0x64722C - 0x647198
    .global gMapFarmWinterNightPaletteLz
gMapFarmWinterNightPaletteLz:
    .incbin "baserom_jp.gba", 0x64722C, 0x647300 - 0x64722C
    .global gMapBehindChurchAndForestTilesLz
gMapBehindChurchAndForestTilesLz:
    .incbin "baserom_jp.gba", 0x647300, 0x64AC7C - 0x647300
    .global gMapBehindChurchAndForestDayPaletteLz
gMapBehindChurchAndForestDayPaletteLz:
    .incbin "baserom_jp.gba", 0x64AC7C, 0x64AD48 - 0x64AC7C
    .global gMapForestTilemapLayer0Lz
gMapForestTilemapLayer0Lz:
    .incbin "baserom_jp.gba", 0x64AD48, 0x64B7C8 - 0x64AD48
    .global gMapForestTilemapLayer1Lz
gMapForestTilemapLayer1Lz:
    .incbin "baserom_jp.gba", 0x64B7C8, 0x64BEC0 - 0x64B7C8
    .global gMapForestTilemapLayer2Lz
gMapForestTilemapLayer2Lz:
    .incbin "baserom_jp.gba", 0x64BEC0, 0x64C408 - 0x64BEC0
    .global gMapBehindChurchAndForestNightPaletteLz
gMapBehindChurchAndForestNightPaletteLz:
    .incbin "baserom_jp.gba", 0x64C408, 0x64C4C4 - 0x64C408
    .global gMapBehindChurchAndForestWinterTilesLz
gMapBehindChurchAndForestWinterTilesLz:
    .incbin "baserom_jp.gba", 0x64C4C4, 0x64FE1C - 0x64C4C4
    .global gMapBehindChurchAndForestWinterDayPaletteLz
gMapBehindChurchAndForestWinterDayPaletteLz:
    .incbin "baserom_jp.gba", 0x64FE1C, 0x64FEE4 - 0x64FE1C
    .global gMapForestWinterTilemapLayer0Lz
gMapForestWinterTilemapLayer0Lz:
    .incbin "baserom_jp.gba", 0x64FEE4, 0x650A70 - 0x64FEE4
    .global gMapForestWinterTilemapLayer1Lz
gMapForestWinterTilemapLayer1Lz:
    .incbin "baserom_jp.gba", 0x650A70, 0x6510D0 - 0x650A70
    .global gMapForestWinterTilemapLayer2Lz
gMapForestWinterTilemapLayer2Lz:
    .incbin "baserom_jp.gba", 0x6510D0, 0x651608 - 0x6510D0
    .global gMapBehindChurchAndForestWinterNightPaletteLz
gMapBehindChurchAndForestWinterNightPaletteLz:
    .incbin "baserom_jp.gba", 0x651608, 0x6516C0 - 0x651608
    .global gMapEllenHouseTilemapLayer0Lz
gMapEllenHouseTilemapLayer0Lz:
    .incbin "baserom_jp.gba", 0x6516C0, 0x6518B4 - 0x6516C0
    .global gMapEllenHouseTilemapLayer1Lz
gMapEllenHouseTilemapLayer1Lz:
    .incbin "baserom_jp.gba", 0x6518B4, 0x651A70 - 0x6518B4
    .global gMapEllenHouseTilemapLayer2Lz
gMapEllenHouseTilemapLayer2Lz:
    .incbin "baserom_jp.gba", 0x651A70, 0x651B3C - 0x651A70
    .global gMapSupermarketBackRoomTilemapLayer0Lz
gMapSupermarketBackRoomTilemapLayer0Lz:
    .incbin "baserom_jp.gba", 0x651B3C, 0x651D08 - 0x651B3C
    .global gMapSupermarketBackRoomTilemapLayer1Lz
gMapSupermarketBackRoomTilemapLayer1Lz:
    .incbin "baserom_jp.gba", 0x651D08, 0x651EC8 - 0x651D08
    .global gMapSupermarketBackRoomTilemapLayer2Lz
gMapSupermarketBackRoomTilemapLayer2Lz:
    .incbin "baserom_jp.gba", 0x651EC8, 0x651F9C - 0x651EC8
    .global gMapSupermarketTilesLz
gMapSupermarketTilesLz:
    .incbin "baserom_jp.gba", 0x651F9C, 0x6536A8 - 0x651F9C
    .global gMapSupermarketPaletteLz
gMapSupermarketPaletteLz:
    .incbin "baserom_jp.gba", 0x6536A8, 0x653860 - 0x6536A8
    .global gMapSupermarketTilemapLayer0Lz
gMapSupermarketTilemapLayer0Lz:
    .incbin "baserom_jp.gba", 0x653860, 0x653AC8 - 0x653860
    .global gMapSupermarketTilemapLayer1Lz
gMapSupermarketTilemapLayer1Lz:
    .incbin "baserom_jp.gba", 0x653AC8, 0x653CA8 - 0x653AC8
    .global gMapSupermarketTilemapLayer2Lz
gMapSupermarketTilemapLayer2Lz:
    .incbin "baserom_jp.gba", 0x653CA8, 0x653DBC - 0x653CA8
    .global gMapChickenCoopUpgrade1TilemapLayer0Lz
gMapChickenCoopUpgrade1TilemapLayer0Lz:
    .incbin "baserom_jp.gba", 0x653DBC, 0x6540A4 - 0x653DBC
    .global gMapChickenCoopUpgrade1TilemapLayer1Lz
gMapChickenCoopUpgrade1TilemapLayer1Lz:
    .incbin "baserom_jp.gba", 0x6540A4, 0x654158 - 0x6540A4
    .global gMapChickenCoopUpgrade1TilemapLayer2Lz
gMapChickenCoopUpgrade1TilemapLayer2Lz:
    .incbin "baserom_jp.gba", 0x654158, 0x6541F8 - 0x654158
    .global gMapChickenCoopTilemapLayer0Lz
gMapChickenCoopTilemapLayer0Lz:
    .incbin "baserom_jp.gba", 0x6541F8, 0x65446C - 0x6541F8
    .global gMapChickenCoopTilemapLayer1Lz
gMapChickenCoopTilemapLayer1Lz:
    .incbin "baserom_jp.gba", 0x65446C, 0x6544FC - 0x65446C
    .global gMapChickenCoopTilemapLayer2Lz
gMapChickenCoopTilemapLayer2Lz:
    .incbin "baserom_jp.gba", 0x6544FC, 0x654590 - 0x6544FC
    .global gMapMountainCottageTilemapLayer0Lz
gMapMountainCottageTilemapLayer0Lz:
    .incbin "baserom_jp.gba", 0x654590, 0x654714 - 0x654590
    .global gMapMountainCottageTilemapLayer1Lz
gMapMountainCottageTilemapLayer1Lz:
    .incbin "baserom_jp.gba", 0x654714, 0x654800 - 0x654714
    .global gMapMountainCottageTilemapLayer2Lz
gMapMountainCottageTilemapLayer2Lz:
    .incbin "baserom_jp.gba", 0x654800, 0x654884 - 0x654800
    .global gMapMineralClinic1FTilemapLayer0Lz
gMapMineralClinic1FTilemapLayer0Lz:
    .incbin "baserom_jp.gba", 0x654884, 0x654BD4 - 0x654884
    .global gMapMineralClinic1FTilemapLayer1Lz
gMapMineralClinic1FTilemapLayer1Lz:
    .incbin "baserom_jp.gba", 0x654BD4, 0x654DB8 - 0x654BD4
    .global gMapMineralClinic1FTilemapLayer2Lz
gMapMineralClinic1FTilemapLayer2Lz:
    .incbin "baserom_jp.gba", 0x654DB8, 0x654F30 - 0x654DB8
    .global gMapMineralClinic2FTilemapLayer0Lz
gMapMineralClinic2FTilemapLayer0Lz:
    .incbin "baserom_jp.gba", 0x654F30, 0x65517C - 0x654F30
    .global gMapMineralClinic2FTilemapLayer1Lz
gMapMineralClinic2FTilemapLayer1Lz:
    .incbin "baserom_jp.gba", 0x65517C, 0x6553C8 - 0x65517C
    .global gMapMineralClinic2FTilemapLayer2Lz
gMapMineralClinic2FTilemapLayer2Lz:
    .incbin "baserom_jp.gba", 0x6553C8, 0x655514 - 0x6553C8
    .global gMapClinicAndChurchTilesLz
gMapClinicAndChurchTilesLz:
    .incbin "baserom_jp.gba", 0x655514, 0x658D10 - 0x655514
    .global gMapClinicAndChurchPaletteLz
gMapClinicAndChurchPaletteLz:
    .incbin "baserom_jp.gba", 0x658D10, 0x658E88 - 0x658D10
    .global gMapInn1FTilemapLayer0Lz
gMapInn1FTilemapLayer0Lz:
    .incbin "baserom_jp.gba", 0x658E88, 0x659188 - 0x658E88
    .global gMapInn1FTilemapLayer1Lz
gMapInn1FTilemapLayer1Lz:
    .incbin "baserom_jp.gba", 0x659188, 0x659388 - 0x659188
    .global gMapInn1FTilemapLayer2Lz
gMapInn1FTilemapLayer2Lz:
    .incbin "baserom_jp.gba", 0x659388, 0x6594B4 - 0x659388
    .global gMapInnBackRoomTilemapLayer0Lz
gMapInnBackRoomTilemapLayer0Lz:
    .incbin "baserom_jp.gba", 0x6594B4, 0x6597BC - 0x6594B4
    .global gMapInnBackRoomTilemapLayer1Lz
gMapInnBackRoomTilemapLayer1Lz:
    .incbin "baserom_jp.gba", 0x6597BC, 0x659AC0 - 0x6597BC
    .global gMapInnBackRoomTilemapLayer2Lz
gMapInnBackRoomTilemapLayer2Lz:
    .incbin "baserom_jp.gba", 0x659AC0, 0x659BEC - 0x659AC0
    .global gMapInn2FTilemapLayer0Lz
gMapInn2FTilemapLayer0Lz:
    .incbin "baserom_jp.gba", 0x659BEC, 0x659EE8 - 0x659BEC
    .global gMapInn2FTilemapLayer1Lz
gMapInn2FTilemapLayer1Lz:
    .incbin "baserom_jp.gba", 0x659EE8, 0x65A11C - 0x659EE8
    .global gMapInn2FTilemapLayer2Lz
gMapInn2FTilemapLayer2Lz:
    .incbin "baserom_jp.gba", 0x65A11C, 0x65A210 - 0x65A11C
    .global gMapInnTilesLz
gMapInnTilesLz:
    .incbin "baserom_jp.gba", 0x65A210, 0x65D7D4 - 0x65A210
    .global gMapInnPaletteLz
gMapInnPaletteLz:
    .incbin "baserom_jp.gba", 0x65D7D4, 0x65D930 - 0x65D7D4
    .global gMapMayorAndEllenHousesTilesLz
gMapMayorAndEllenHousesTilesLz:
    .incbin "baserom_jp.gba", 0x65D930, 0x65F390 - 0x65D930
    .global gMapMayorAndEllenHousesPaletteLz
gMapMayorAndEllenHousesPaletteLz:
    .incbin "baserom_jp.gba", 0x65F390, 0x65F4A4 - 0x65F390
    .global gMapBasilHouse1FTilemapLayer0Lz
gMapBasilHouse1FTilemapLayer0Lz:
    .incbin "baserom_jp.gba", 0x65F4A4, 0x65F65C - 0x65F4A4
    .global gMapBasilHouse1FTilemapLayer1Lz
gMapBasilHouse1FTilemapLayer1Lz:
    .incbin "baserom_jp.gba", 0x65F65C, 0x65F75C - 0x65F65C
    .global gMapBasilHouse1FTilemapLayer2Lz
gMapBasilHouse1FTilemapLayer2Lz:
    .incbin "baserom_jp.gba", 0x65F75C, 0x65F87C - 0x65F75C
    .global gMapBasilHouse2FTilemapLayer0Lz
gMapBasilHouse2FTilemapLayer0Lz:
    .incbin "baserom_jp.gba", 0x65F87C, 0x65FA14 - 0x65F87C
    .global gMapBasilHouse2FTilemapLayer1Lz
gMapBasilHouse2FTilemapLayer1Lz:
    .incbin "baserom_jp.gba", 0x65FA14, 0x65FB2C - 0x65FA14
    .global gMapBasilHouse2FTilemapLayer2Lz
gMapBasilHouse2FTilemapLayer2Lz:
    .incbin "baserom_jp.gba", 0x65FB2C, 0x65FBD4 - 0x65FB2C
    .global gMapLibrary1FTilemapLayer0Lz
gMapLibrary1FTilemapLayer0Lz:
    .incbin "baserom_jp.gba", 0x65FBD4, 0x65FD50 - 0x65FBD4
    .global gMapLibrary1FTilemapLayer1Lz
gMapLibrary1FTilemapLayer1Lz:
    .incbin "baserom_jp.gba", 0x65FD50, 0x65FE40 - 0x65FD50
    .global gMapLibrary1FTilemapLayer2Lz
gMapLibrary1FTilemapLayer2Lz:
    .incbin "baserom_jp.gba", 0x65FE40, 0x65FF20 - 0x65FE40
    .global gMapLibrary2FTilemapLayer0Lz
gMapLibrary2FTilemapLayer0Lz:
    .incbin "baserom_jp.gba", 0x65FF20, 0x660014 - 0x65FF20
    .global gMapLibrary2FTilemapLayer1Lz
gMapLibrary2FTilemapLayer1Lz:
    .incbin "baserom_jp.gba", 0x660014, 0x660114 - 0x660014
    .global gMapLibrary2FTilemapLayer2Lz
gMapLibrary2FTilemapLayer2Lz:
    .incbin "baserom_jp.gba", 0x660114, 0x660198 - 0x660114
    .global gMapLibraryAndBasilHouseTilesLz
gMapLibraryAndBasilHouseTilesLz:
    .incbin "baserom_jp.gba", 0x660198, 0x662E70 - 0x660198
    .global gMapLibraryAndBasilHousePaletteLz
gMapLibraryAndBasilHousePaletteLz:
    .incbin "baserom_jp.gba", 0x662E70, 0x662FDC - 0x662E70
    .global gMapHarvestSpritesHutTilesLz
gMapHarvestSpritesHutTilesLz:
    .incbin "baserom_jp.gba", 0x662FDC, 0x6640D8 - 0x662FDC
    .global gMapHarvestSpritesHutPaletteLz
gMapHarvestSpritesHutPaletteLz:
    .incbin "baserom_jp.gba", 0x6640D8, 0x6641DC - 0x6640D8
    .global gMapHarvestSpritesHutTilemapLayer0Lz
gMapHarvestSpritesHutTilemapLayer0Lz:
    .incbin "baserom_jp.gba", 0x6641DC, 0x664384 - 0x6641DC
    .global gMapHarvestSpritesHutTilemapLayer1Lz
gMapHarvestSpritesHutTilemapLayer1Lz:
    .incbin "baserom_jp.gba", 0x664384, 0x6644EC - 0x664384
    .global gMapHarvestSpritesHutTilemapLayer2Lz
gMapHarvestSpritesHutTilemapLayer2Lz:
    .incbin "baserom_jp.gba", 0x6644EC, 0x6645E4 - 0x6644EC
    .global gMapMayorHouseTilemapLayer0Lz
gMapMayorHouseTilemapLayer0Lz:
    .incbin "baserom_jp.gba", 0x6645E4, 0x6647A8 - 0x6645E4
    .global gMapMayorHouseTilemapLayer1Lz
gMapMayorHouseTilemapLayer1Lz:
    .incbin "baserom_jp.gba", 0x6647A8, 0x66490C - 0x6647A8
    .global gMapMayorHouseTilemapLayer2Lz
gMapMayorHouseTilemapLayer2Lz:
    .incbin "baserom_jp.gba", 0x66490C, 0x6649C4 - 0x66490C
    .global gMapFarmhouseTilesLz
gMapFarmhouseTilesLz:
    .incbin "baserom_jp.gba", 0x6649C4, 0x6670FC - 0x6649C4
    .global gMapFarmhousePaletteLz
gMapFarmhousePaletteLz:
    .incbin "baserom_jp.gba", 0x6670FC, 0x667204 - 0x6670FC
    .global gMapFarmhouseUpgrade2TilemapLayer0Lz
gMapFarmhouseUpgrade2TilemapLayer0Lz:
    .incbin "baserom_jp.gba", 0x667204, 0x667388 - 0x667204
    .global gMapFarmhouseUpgrade2TilemapLayer1Lz
gMapFarmhouseUpgrade2TilemapLayer1Lz:
    .incbin "baserom_jp.gba", 0x667388, 0x66748C - 0x667388
    .global gMapFarmhouseUpgrade2TilemapLayer2Lz
gMapFarmhouseUpgrade2TilemapLayer2Lz:
    .incbin "baserom_jp.gba", 0x66748C, 0x667558 - 0x66748C
    .global gMapFarmhouseUpgrade1TilemapLayer0Lz
gMapFarmhouseUpgrade1TilemapLayer0Lz:
    .incbin "baserom_jp.gba", 0x667558, 0x6676B8 - 0x667558
    .global gMapFarmhouseUpgrade1TilemapLayer1Lz
gMapFarmhouseUpgrade1TilemapLayer1Lz:
    .incbin "baserom_jp.gba", 0x6676B8, 0x6677B8 - 0x6676B8
    .global gMapFarmhouseUpgrade1TilemapLayer2Lz
gMapFarmhouseUpgrade1TilemapLayer2Lz:
    .incbin "baserom_jp.gba", 0x6677B8, 0x667878 - 0x6677B8
    .global gMapFarmhouseTilemapLayer0Lz
gMapFarmhouseTilemapLayer0Lz:
    .incbin "baserom_jp.gba", 0x667878, 0x6679C4 - 0x667878
    .global gMapFarmhouseTilemapLayer1Lz
gMapFarmhouseTilemapLayer1Lz:
    .incbin "baserom_jp.gba", 0x6679C4, 0x667AAC - 0x6679C4
    .global gMapFarmhouseTilemapLayer2Lz
gMapFarmhouseTilemapLayer2Lz:
    .incbin "baserom_jp.gba", 0x667AAC, 0x667B54 - 0x667AAC
    .global gMapBehindChurchTilemapLayer0Lz
gMapBehindChurchTilemapLayer0Lz:
    .incbin "baserom_jp.gba", 0x667B54, 0x668014 - 0x667B54
    .global gMapBehindChurchTilemapLayer1Lz
gMapBehindChurchTilemapLayer1Lz:
    .incbin "baserom_jp.gba", 0x668014, 0x668248 - 0x668014
    .global gMapBehindChurchTilemapLayer2Lz
gMapBehindChurchTilemapLayer2Lz:
    .incbin "baserom_jp.gba", 0x668248, 0x668420 - 0x668248
    .global gMapBehindChurchWinterTilemapLayer0Lz
gMapBehindChurchWinterTilemapLayer0Lz:
    .incbin "baserom_jp.gba", 0x668420, 0x6688D4 - 0x668420
    .global gMapBehindChurchWinterTilemapLayer1Lz
gMapBehindChurchWinterTilemapLayer1Lz:
    .incbin "baserom_jp.gba", 0x6688D4, 0x668AF4 - 0x6688D4
    .global gMapBehindChurchWinterTilemapLayer2Lz
gMapBehindChurchWinterTilemapLayer2Lz:
    .incbin "baserom_jp.gba", 0x668AF4, 0x668CB4 - 0x668AF4
    .global gMapNorthSideTownTilesLz
gMapNorthSideTownTilesLz:
    .incbin "baserom_jp.gba", 0x668CB4, 0x66D9C0 - 0x668CB4
    .global gMapNorthSideTownDayPaletteLz
gMapNorthSideTownDayPaletteLz:
    .incbin "baserom_jp.gba", 0x66D9C0, 0x66DAF4 - 0x66D9C0
    .global gMapNorthSideTownTilemapLayer0Lz
gMapNorthSideTownTilemapLayer0Lz:
    .incbin "baserom_jp.gba", 0x66DAF4, 0x66EB74 - 0x66DAF4
    .global gMapNorthSideTownTilemapLayer1Lz
gMapNorthSideTownTilemapLayer1Lz:
    .incbin "baserom_jp.gba", 0x66EB74, 0x66FC0C - 0x66EB74
    .global gMapNorthSideTownTilemapLayer2Lz
gMapNorthSideTownTilemapLayer2Lz:
    .incbin "baserom_jp.gba", 0x66FC0C, 0x67024C - 0x66FC0C
    .global gMapNorthSideTownNightPaletteLz
gMapNorthSideTownNightPaletteLz:
    .incbin "baserom_jp.gba", 0x67024C, 0x670380 - 0x67024C
    .global gMapNorthSideTownWinterTilesLz
gMapNorthSideTownWinterTilesLz:
    .incbin "baserom_jp.gba", 0x670380, 0x67522C - 0x670380
    .global gMapNorthSideTownWinterDayPaletteLz
gMapNorthSideTownWinterDayPaletteLz:
    .incbin "baserom_jp.gba", 0x67522C, 0x675328 - 0x67522C
    .global gMapNorthSideTownWinterTilemapLayer0Lz
gMapNorthSideTownWinterTilemapLayer0Lz:
    .incbin "baserom_jp.gba", 0x675328, 0x676250 - 0x675328
    .global gMapNorthSideTownWinterTilemapLayer1Lz
gMapNorthSideTownWinterTilemapLayer1Lz:
    .incbin "baserom_jp.gba", 0x676250, 0x677268 - 0x676250
    .global gMapNorthSideTownWinterTilemapLayer2Lz
gMapNorthSideTownWinterTilemapLayer2Lz:
    .incbin "baserom_jp.gba", 0x677268, 0x6777BC - 0x677268
    .global gMapNorthSideTownWinterNightPaletteLz
gMapNorthSideTownWinterNightPaletteLz:
    .incbin "baserom_jp.gba", 0x6777BC, 0x67875C - 0x6777BC
    .global gFieldPlotLargeStoneBottomLeftRenderVariants
gFieldPlotLargeStoneBottomLeftRenderVariants:
    .incbin "baserom_jp.gba", 0x67875C, 0x678774 - 0x67875C
    .global gFieldPlotLargeStoneTopLeftRenderVariants
gFieldPlotLargeStoneTopLeftRenderVariants:
    .incbin "baserom_jp.gba", 0x678774, 0x67878C - 0x678774
    .global gFieldPlotLargeStoneBottomRightRenderVariants
gFieldPlotLargeStoneBottomRightRenderVariants:
    .incbin "baserom_jp.gba", 0x67878C, 0x6787A4 - 0x67878C
    .global gFieldPlotLargeStoneTopRightRenderVariants
gFieldPlotLargeStoneTopRightRenderVariants:
    .incbin "baserom_jp.gba", 0x6787A4, 0x6787BC - 0x6787A4
    .global gFieldPlotBranchRenderVariants
gFieldPlotBranchRenderVariants:
    .incbin "baserom_jp.gba", 0x6787BC, 0x6787D4 - 0x6787BC
    .global gFieldPlotDecayedLumberRenderVariants
gFieldPlotDecayedLumberRenderVariants:
    .incbin "baserom_jp.gba", 0x6787D4, 0x6787F8 - 0x6787D4
    .global gFieldPlotGoldenLumberRenderVariants
gFieldPlotGoldenLumberRenderVariants:
    .incbin "baserom_jp.gba", 0x6787F8, 0x678810 - 0x6787F8
    .global gFieldPlotPastureGrassRenderVariants
gFieldPlotPastureGrassRenderVariants:
    .incbin "baserom_jp.gba", 0x678810, 0x6788C4 - 0x678810
    .global gFieldPlotLumberRenderVariants
gFieldPlotLumberRenderVariants:
    .incbin "baserom_jp.gba", 0x6788C4, 0x67893C - 0x6788C4
    .global gFieldPlotHugeStoneBottomLeftRenderVariants
gFieldPlotHugeStoneBottomLeftRenderVariants:
    .incbin "baserom_jp.gba", 0x67893C, 0x678954 - 0x67893C
    .global gFieldPlotHugeStoneTopLeftRenderVariants
gFieldPlotHugeStoneTopLeftRenderVariants:
    .incbin "baserom_jp.gba", 0x678954, 0x67896C - 0x678954
    .global gFieldPlotHugeStoneBottomRightRenderVariants
gFieldPlotHugeStoneBottomRightRenderVariants:
    .incbin "baserom_jp.gba", 0x67896C, 0x678984 - 0x67896C
    .global gFieldPlotHugeStoneTopRightRenderVariants
gFieldPlotHugeStoneTopRightRenderVariants:
    .incbin "baserom_jp.gba", 0x678984, 0x6789A8 - 0x678984
    .global gFieldPlotStoneRenderVariants
gFieldPlotStoneRenderVariants:
    .incbin "baserom_jp.gba", 0x6789A8, 0x6789C0 - 0x6789A8
    .global gFieldPlotStumpBottomLeftRenderVariants
gFieldPlotStumpBottomLeftRenderVariants:
    .incbin "baserom_jp.gba", 0x6789C0, 0x6789D8 - 0x6789C0
    .global gFieldPlotStumpTopLeftRenderVariants
gFieldPlotStumpTopLeftRenderVariants:
    .incbin "baserom_jp.gba", 0x6789D8, 0x6789F0 - 0x6789D8
    .global gFieldPlotStumpBottomRightRenderVariants
gFieldPlotStumpBottomRightRenderVariants:
    .incbin "baserom_jp.gba", 0x6789F0, 0x678A08 - 0x6789F0
    .global gFieldPlotStumpTopRightRenderVariants
gFieldPlotStumpTopRightRenderVariants:
    .incbin "baserom_jp.gba", 0x678A08, 0x678A20 - 0x678A08
    .global gFieldPlotWeedRenderVariants
gFieldPlotWeedRenderVariants:
    .incbin "baserom_jp.gba", 0x678A20, 0x6798EC - 0x678A20
    .global gMapAjaWinery1FTilemapLayer0Lz
gMapAjaWinery1FTilemapLayer0Lz:
    .incbin "baserom_jp.gba", 0x6798EC, 0x679AC8 - 0x6798EC
    .global gMapAjaWinery1FTilemapLayer1Lz
gMapAjaWinery1FTilemapLayer1Lz:
    .incbin "baserom_jp.gba", 0x679AC8, 0x679C34 - 0x679AC8
    .global gMapAjaWinery1FTilemapLayer2Lz
gMapAjaWinery1FTilemapLayer2Lz:
    .incbin "baserom_jp.gba", 0x679C34, 0x679D1C - 0x679C34
    .global gMapAjaWinery2FTilemapLayer0Lz
gMapAjaWinery2FTilemapLayer0Lz:
    .incbin "baserom_jp.gba", 0x679D1C, 0x679EF4 - 0x679D1C
    .global gMapAjaWinery2FTilemapLayer1Lz
gMapAjaWinery2FTilemapLayer1Lz:
    .incbin "baserom_jp.gba", 0x679EF4, 0x67A020 - 0x679EF4
    .global gMapAjaWinery2FTilemapLayer2Lz
gMapAjaWinery2FTilemapLayer2Lz:
    .incbin "baserom_jp.gba", 0x67A020, 0x67A11C - 0x67A020
    .global gMapAjaWineryTilesLz
gMapAjaWineryTilesLz:
    .incbin "baserom_jp.gba", 0x67A11C, 0x67D23C - 0x67A11C
    .global gMapAjaWineryPaletteLz
gMapAjaWineryPaletteLz:
    .incbin "baserom_jp.gba", 0x67D23C, 0x67D360 - 0x67D23C
    .global gMapMineFloorsTilesLz
gMapMineFloorsTilesLz:
    .incbin "baserom_jp.gba", 0x67D360, 0x67E118 - 0x67D360
    .global gMapMineFloorsPaletteLz
gMapMineFloorsPaletteLz:
    .incbin "baserom_jp.gba", 0x67E118, 0x67E1B8 - 0x67E118
    .global gMapMineStartingFloorTilemapLayer0Lz
gMapMineStartingFloorTilemapLayer0Lz:
    .incbin "baserom_jp.gba", 0x67E1B8, 0x67E250 - 0x67E1B8
    .global gMapMineStartingFloorTilemapLayer1Lz
gMapMineStartingFloorTilemapLayer1Lz:
    .incbin "baserom_jp.gba", 0x67E250, 0x67E25C - 0x67E250
    .global gMapMineStartingFloorTilemapLayer2Lz
gMapMineStartingFloorTilemapLayer2Lz:
    .incbin "baserom_jp.gba", 0x67E25C, 0x67E308 - 0x67E25C
    .global gMapMineFloorMultipleOfFiveTilemapLayer0Lz
gMapMineFloorMultipleOfFiveTilemapLayer0Lz:
    .incbin "baserom_jp.gba", 0x67E308, 0x67E384 - 0x67E308
    .global gMapMineFloorMultipleOfFiveTilemapLayer1Lz
gMapMineFloorMultipleOfFiveTilemapLayer1Lz:
    .incbin "baserom_jp.gba", 0x67E384, 0x67E390 - 0x67E384
    .global gMapMineFloorMultipleOfFiveTilemapLayer2Lz
gMapMineFloorMultipleOfFiveTilemapLayer2Lz:
    .incbin "baserom_jp.gba", 0x67E390, 0x67E3EC - 0x67E390
    .global gMapMineFloorMultipleOfThreeTilemapLayer0Lz
gMapMineFloorMultipleOfThreeTilemapLayer0Lz:
    .incbin "baserom_jp.gba", 0x67E3EC, 0x67E478 - 0x67E3EC
    .global gMapMineFloorMultipleOfThreeTilemapLayer1Lz
gMapMineFloorMultipleOfThreeTilemapLayer1Lz:
    .incbin "baserom_jp.gba", 0x67E478, 0x67E484 - 0x67E478
    .global gMapMineFloorMultipleOfThreeTilemapLayer2Lz
gMapMineFloorMultipleOfThreeTilemapLayer2Lz:
    .incbin "baserom_jp.gba", 0x67E484, 0x67E4E4 - 0x67E484
    .global gMapMineStandardFloorTilemapLayer0Lz
gMapMineStandardFloorTilemapLayer0Lz:
    .incbin "baserom_jp.gba", 0x67E4E4, 0x67E564 - 0x67E4E4
    .global gMapMineStandardFloorTilemapLayer1Lz
gMapMineStandardFloorTilemapLayer1Lz:
    .incbin "baserom_jp.gba", 0x67E564, 0x67E570 - 0x67E564
    .global gMapMineStandardFloorTilemapLayer2Lz
gMapMineStandardFloorTilemapLayer2Lz:
    .incbin "baserom_jp.gba", 0x67E570, 0x67E5CC - 0x67E570
    .global gMapLakeMineEntranceTilemapLayer0Lz
gMapLakeMineEntranceTilemapLayer0Lz:
    .incbin "baserom_jp.gba", 0x67E5CC, 0x67E680 - 0x67E5CC
    .global gMapLakeMineEntranceTilemapLayer1Lz
gMapLakeMineEntranceTilemapLayer1Lz:
    .incbin "baserom_jp.gba", 0x67E680, 0x67E6AC - 0x67E680
    .global gMapLakeMineEntranceTilemapLayer2Lz
gMapLakeMineEntranceTilemapLayer2Lz:
    .incbin "baserom_jp.gba", 0x67E6AC, 0x67E794 - 0x67E6AC
    .global gMapLakeMineUndergroundLakeTilemapLayer0Lz
gMapLakeMineUndergroundLakeTilemapLayer0Lz:
    .incbin "baserom_jp.gba", 0x67E794, 0x67E858 - 0x67E794
    .global gMapLakeMineUndergroundLakeTilemapLayer1Lz
gMapLakeMineUndergroundLakeTilemapLayer1Lz:
    .incbin "baserom_jp.gba", 0x67E858, 0x67E864 - 0x67E858
    .global gMapLakeMineUndergroundLakeTilemapLayer2Lz
gMapLakeMineUndergroundLakeTilemapLayer2Lz:
    .incbin "baserom_jp.gba", 0x67E864, 0x69D398 - 0x67E864
    .global gMapRoseSquareTilesLz
gMapRoseSquareTilesLz:
    .incbin "baserom_jp.gba", 0x69D398, 0x69F530 - 0x69D398
    .global gMapRoseSquareDayPaletteLz
gMapRoseSquareDayPaletteLz:
    .incbin "baserom_jp.gba", 0x69F530, 0x69F5D4 - 0x69F530
    .global gMapRoseSquareTilemapLayer0Lz
gMapRoseSquareTilemapLayer0Lz:
    .incbin "baserom_jp.gba", 0x69F5D4, 0x69FB64 - 0x69F5D4
    .global gMapRoseSquareTilemapLayer1Lz
gMapRoseSquareTilemapLayer1Lz:
    .incbin "baserom_jp.gba", 0x69FB64, 0x69FD88 - 0x69FB64
    .global gMapRoseSquareTilemapLayer2Lz
gMapRoseSquareTilemapLayer2Lz:
    .incbin "baserom_jp.gba", 0x69FD88, 0x69FE20 - 0x69FD88
    .global gMapRoseSquareNightPaletteLz
gMapRoseSquareNightPaletteLz:
    .incbin "baserom_jp.gba", 0x69FE20, 0x69FEC0 - 0x69FE20
    .global gMapRoseSquareWinterTilesLz
gMapRoseSquareWinterTilesLz:
    .incbin "baserom_jp.gba", 0x69FEC0, 0x6A1E18 - 0x69FEC0
    .global gMapRoseSquareWinterDayPaletteLz
gMapRoseSquareWinterDayPaletteLz:
    .incbin "baserom_jp.gba", 0x6A1E18, 0x6A1EB8 - 0x6A1E18
    .global gMapRoseSquareWinterTilemapLayer0Lz
gMapRoseSquareWinterTilemapLayer0Lz:
    .incbin "baserom_jp.gba", 0x6A1EB8, 0x6A2444 - 0x6A1EB8
    .global gMapRoseSquareWinterTilemapLayer1Lz
gMapRoseSquareWinterTilemapLayer1Lz:
    .incbin "baserom_jp.gba", 0x6A2444, 0x6A2660 - 0x6A2444
    .global gMapRoseSquareWinterTilemapLayer2Lz
gMapRoseSquareWinterTilemapLayer2Lz:
    .incbin "baserom_jp.gba", 0x6A2660, 0x6A2708 - 0x6A2660
    .global gMapRoseSquareWinterNightPaletteLz
gMapRoseSquareWinterNightPaletteLz:
    .incbin "baserom_jp.gba", 0x6A2708, 0x6A279C - 0x6A2708
    .global gMapAjaWineryStorage1FTilemapLayer0Lz
gMapAjaWineryStorage1FTilemapLayer0Lz:
    .incbin "baserom_jp.gba", 0x6A279C, 0x6A2974 - 0x6A279C
    .global gMapAjaWineryStorage1FTilemapLayer1Lz
gMapAjaWineryStorage1FTilemapLayer1Lz:
    .incbin "baserom_jp.gba", 0x6A2974, 0x6A2A78 - 0x6A2974
    .global gMapAjaWineryStorage1FTilemapLayer2Lz
gMapAjaWineryStorage1FTilemapLayer2Lz:
    .incbin "baserom_jp.gba", 0x6A2A78, 0x6A2B48 - 0x6A2A78
    .global gMapAjaWineryStorageB1FTilemapLayer0Lz
gMapAjaWineryStorageB1FTilemapLayer0Lz:
    .incbin "baserom_jp.gba", 0x6A2B48, 0x6A2D48 - 0x6A2B48
    .global gMapAjaWineryStorageB1FTilemapLayer1Lz
gMapAjaWineryStorageB1FTilemapLayer1Lz:
    .incbin "baserom_jp.gba", 0x6A2D48, 0x6A2E00 - 0x6A2D48
    .global gMapAjaWineryStorageB1FTilemapLayer2Lz
gMapAjaWineryStorageB1FTilemapLayer2Lz:
    .incbin "baserom_jp.gba", 0x6A2E00, 0x6A2E74 - 0x6A2E00
    .global gMapBeachHouseTilemapLayer0Lz
gMapBeachHouseTilemapLayer0Lz:
    .incbin "baserom_jp.gba", 0x6A2E74, 0x6A3000 - 0x6A2E74
    .global gMapBeachHouseTilemapLayer1Lz
gMapBeachHouseTilemapLayer1Lz:
    .incbin "baserom_jp.gba", 0x6A3000, 0x6A3118 - 0x6A3000
    .global gMapBeachHouseTilemapLayer2Lz
gMapBeachHouseTilemapLayer2Lz:
    .incbin "baserom_jp.gba", 0x6A3118, 0x6A31A4 - 0x6A3118
    .global gMapSupermarketBackRoomKaiRestaurantAndZackHouseTilesLz
gMapSupermarketBackRoomKaiRestaurantAndZackHouseTilesLz:
    .incbin "baserom_jp.gba", 0x6A31A4, 0x6A5C68 - 0x6A31A4
    .global gMapSupermarketBackRoomKaiRestaurantAndZackHousePaletteLz
gMapSupermarketBackRoomKaiRestaurantAndZackHousePaletteLz:
    .incbin "baserom_jp.gba", 0x6A5C68, 0x6A5DA8 - 0x6A5C68
    .global gMapKaiRestaurantTilemapLayer0Lz
gMapKaiRestaurantTilemapLayer0Lz:
    .incbin "baserom_jp.gba", 0x6A5DA8, 0x6A5EF4 - 0x6A5DA8
    .global gMapKaiRestaurantTilemapLayer1Lz
gMapKaiRestaurantTilemapLayer1Lz:
    .incbin "baserom_jp.gba", 0x6A5EF4, 0x6A6004 - 0x6A5EF4
    .global gMapKaiRestaurantTilemapLayer2Lz
gMapKaiRestaurantTilemapLayer2Lz:
    .incbin "baserom_jp.gba", 0x6A6004, 0x6A60DC - 0x6A6004
    .global gMapBarnUpgrade1TilemapLayer0Lz
gMapBarnUpgrade1TilemapLayer0Lz:
    .incbin "baserom_jp.gba", 0x6A60DC, 0x6A65A0 - 0x6A60DC
    .global gMapBarnUpgrade1TilemapLayer1Lz
gMapBarnUpgrade1TilemapLayer1Lz:
    .incbin "baserom_jp.gba", 0x6A65A0, 0x6A66BC - 0x6A65A0
    .global gMapBarnUpgrade1TilemapLayer2Lz
gMapBarnUpgrade1TilemapLayer2Lz:
    .incbin "baserom_jp.gba", 0x6A66BC, 0x6A67B8 - 0x6A66BC
    .global gMapBarnTilemapLayer0Lz
gMapBarnTilemapLayer0Lz:
    .incbin "baserom_jp.gba", 0x6A67B8, 0x6A6B50 - 0x6A67B8
    .global gMapBarnTilemapLayer1Lz
gMapBarnTilemapLayer1Lz:
    .incbin "baserom_jp.gba", 0x6A6B50, 0x6A6C2C - 0x6A6B50
    .global gMapBarnTilemapLayer2Lz
gMapBarnTilemapLayer2Lz:
    .incbin "baserom_jp.gba", 0x6A6C2C, 0x6A6D0C - 0x6A6C2C
    .global gMapBlacksmithTilemapLayer0Lz
gMapBlacksmithTilemapLayer0Lz:
    .incbin "baserom_jp.gba", 0x6A6D0C, 0x6A6F00 - 0x6A6D0C
    .global gMapBlacksmithTilemapLayer1Lz
gMapBlacksmithTilemapLayer1Lz:
    .incbin "baserom_jp.gba", 0x6A6F00, 0x6A6FE8 - 0x6A6F00
    .global gMapBlacksmithTilemapLayer2Lz
gMapBlacksmithTilemapLayer2Lz:
    .incbin "baserom_jp.gba", 0x6A6FE8, 0x6A70C4 - 0x6A6FE8
    .global gMapSouthSideTownTilesLz
gMapSouthSideTownTilesLz:
    .incbin "baserom_jp.gba", 0x6A70C4, 0x6ABF3C - 0x6A70C4
    .global gMapSouthSideTownDayPaletteLz
gMapSouthSideTownDayPaletteLz:
    .incbin "baserom_jp.gba", 0x6ABF3C, 0x6AC0C8 - 0x6ABF3C
    .global gMapSouthSideTownTilemapLayer0Lz
gMapSouthSideTownTilemapLayer0Lz:
    .incbin "baserom_jp.gba", 0x6AC0C8, 0x6ACC3C - 0x6AC0C8
    .global gMapSouthSideTownTilemapLayer1Lz
gMapSouthSideTownTilemapLayer1Lz:
    .incbin "baserom_jp.gba", 0x6ACC3C, 0x6AD5B4 - 0x6ACC3C
    .global gMapSouthSideTownTilemapLayer2Lz
gMapSouthSideTownTilemapLayer2Lz:
    .incbin "baserom_jp.gba", 0x6AD5B4, 0x6ADA3C - 0x6AD5B4
    .global gMapSouthSideTownNightPaletteLz
gMapSouthSideTownNightPaletteLz:
    .incbin "baserom_jp.gba", 0x6ADA3C, 0x6ADBB0 - 0x6ADA3C
    .global gMapSouthSideTownWinterTilesLz
gMapSouthSideTownWinterTilesLz:
    .incbin "baserom_jp.gba", 0x6ADBB0, 0x6B2848 - 0x6ADBB0
    .global gMapSouthSideTownWinterDayPaletteLz
gMapSouthSideTownWinterDayPaletteLz:
    .incbin "baserom_jp.gba", 0x6B2848, 0x6B2970 - 0x6B2848
    .global gMapSouthSideTownWinterTilemapLayer0Lz
gMapSouthSideTownWinterTilemapLayer0Lz:
    .incbin "baserom_jp.gba", 0x6B2970, 0x6B3244 - 0x6B2970
    .global gMapSouthSideTownWinterTilemapLayer1Lz
gMapSouthSideTownWinterTilemapLayer1Lz:
    .incbin "baserom_jp.gba", 0x6B3244, 0x6B3BAC - 0x6B3244
    .global gMapSouthSideTownWinterTilemapLayer2Lz
gMapSouthSideTownWinterTilemapLayer2Lz:
    .incbin "baserom_jp.gba", 0x6B3BAC, 0x6B4024 - 0x6B3BAC
    .global gMapSouthSideTownWinterNightPaletteLz
gMapSouthSideTownWinterNightPaletteLz:
    .incbin "baserom_jp.gba", 0x6B4024, 0x6B4134 - 0x6B4024
    .global gMapMothersHillSummitTilesLz
gMapMothersHillSummitTilesLz:
    .incbin "baserom_jp.gba", 0x6B4134, 0x6B6914 - 0x6B4134
    .global gMapMothersHillSummitDayPaletteLz
gMapMothersHillSummitDayPaletteLz:
    .incbin "baserom_jp.gba", 0x6B6914, 0x6B69A4 - 0x6B6914
    .global gMapMothersHillSummitTilemapLayer0Lz
gMapMothersHillSummitTilemapLayer0Lz:
    .incbin "baserom_jp.gba", 0x6B69A4, 0x6B6B64 - 0x6B69A4
    .global gMapMothersHillSummitTilemapLayer1Lz
gMapMothersHillSummitTilemapLayer1Lz:
    .incbin "baserom_jp.gba", 0x6B6B64, 0x6B6D14 - 0x6B6B64
    .global gMapMothersHillSummitTilemapLayer2Lz
gMapMothersHillSummitTilemapLayer2Lz:
    .incbin "baserom_jp.gba", 0x6B6D14, 0x6B6E64 - 0x6B6D14
    .global gMapMothersHillSummitNightPaletteLz
gMapMothersHillSummitNightPaletteLz:
    .incbin "baserom_jp.gba", 0x6B6E64, 0x6B7018 - 0x6B6E64
    .global gMapMothersHillSummitWinterTilesLz
gMapMothersHillSummitWinterTilesLz:
    .incbin "baserom_jp.gba", 0x6B7018, 0x6B8ECC - 0x6B7018
    .global gMapMothersHillSummitWinterDayPaletteLz
gMapMothersHillSummitWinterDayPaletteLz:
    .incbin "baserom_jp.gba", 0x6B8ECC, 0x6B8F54 - 0x6B8ECC
    .global gMapMothersHillSummitWinterTilemapLayer0Lz
gMapMothersHillSummitWinterTilemapLayer0Lz:
    .incbin "baserom_jp.gba", 0x6B8F54, 0x6B90B8 - 0x6B8F54
    .global gMapMothersHillSummitWinterTilemapLayer1Lz
gMapMothersHillSummitWinterTilemapLayer1Lz:
    .incbin "baserom_jp.gba", 0x6B90B8, 0x6B9260 - 0x6B90B8
    .global gMapMothersHillSummitWinterTilemapLayer2Lz
gMapMothersHillSummitWinterTilemapLayer2Lz:
    .incbin "baserom_jp.gba", 0x6B9260, 0x6B93AC - 0x6B9260
    .global gMapMothersHillSummitWinterNightPaletteLz
gMapMothersHillSummitWinterNightPaletteLz:
    .incbin "baserom_jp.gba", 0x6B93AC, 0x6B94E0 - 0x6B93AC
    .global gMapTownCottageTilemapLayer0Lz
gMapTownCottageTilemapLayer0Lz:
    .incbin "baserom_jp.gba", 0x6B94E0, 0x6B9698 - 0x6B94E0
    .global gMapTownCottageTilemapLayer1Lz
gMapTownCottageTilemapLayer1Lz:
    .incbin "baserom_jp.gba", 0x6B9698, 0x6B97C8 - 0x6B9698
    .global gMapTownCottageTilemapLayer2Lz
gMapTownCottageTilemapLayer2Lz:
    .incbin "baserom_jp.gba", 0x6B97C8, 0x6B9868 - 0x6B97C8
    .global gMapTutorialCropFieldTilemapLayer0Lz
gMapTutorialCropFieldTilemapLayer0Lz:
    .incbin "baserom_jp.gba", 0x6B9868, 0x6B98FC - 0x6B9868
    .global gMapTutorialCropFieldTilemapLayer1Lz
gMapTutorialCropFieldTilemapLayer1Lz:
    .incbin "baserom_jp.gba", 0x6B98FC, 0x6B9944 - 0x6B98FC
    .global gMapTutorialPastureTilemapLayer0Lz
gMapTutorialPastureTilemapLayer0Lz:
    .incbin "baserom_jp.gba", 0x6B9944, 0x6B9A50 - 0x6B9944
    .global gMapTutorialPastureTilemapLayer1Lz
gMapTutorialPastureTilemapLayer1Lz:
    .incbin "baserom_jp.gba", 0x6B9A50, 0x6B9AC4 - 0x6B9A50
    .global gMapTutorialChickenCoopTilemapLayer0Lz
gMapTutorialChickenCoopTilemapLayer0Lz:
    .incbin "baserom_jp.gba", 0x6B9AC4, 0x6B9CE8 - 0x6B9AC4
    .global gMapTutorialChickenCoopTilemapLayer1Lz
gMapTutorialChickenCoopTilemapLayer1Lz:
    .incbin "baserom_jp.gba", 0x6B9CE8, 0x6B9DD4 - 0x6B9CE8
    .global gMapTutorialBarnTilemapLayer0Lz
gMapTutorialBarnTilemapLayer0Lz:
    .incbin "baserom_jp.gba", 0x6B9DD4, 0x6B9FB8 - 0x6B9DD4
    .global gMapTutorialBarnTilemapLayer1Lz
gMapTutorialBarnTilemapLayer1Lz:
    .incbin "baserom_jp.gba", 0x6B9FB8, 0x6BA084 - 0x6B9FB8
    .global gMapGotzHouseTilemapLayer0Lz
gMapGotzHouseTilemapLayer0Lz:
    .incbin "baserom_jp.gba", 0x6BA084, 0x6BA1F8 - 0x6BA084
    .global gMapGotzHouseTilemapLayer1Lz
gMapGotzHouseTilemapLayer1Lz:
    .incbin "baserom_jp.gba", 0x6BA1F8, 0x6BA39C - 0x6BA1F8
    .global gMapGotzHouseTilemapLayer2Lz
gMapGotzHouseTilemapLayer2Lz:
    .incbin "baserom_jp.gba", 0x6BA39C, 0x6BA474 - 0x6BA39C
    .global gMapBlacksmithAndGotzHouseTilesLz
gMapBlacksmithAndGotzHouseTilesLz:
    .incbin "baserom_jp.gba", 0x6BA474, 0x6BCE6C - 0x6BA474
    .global gMapBlacksmithAndGotzHousePaletteLz
gMapBlacksmithAndGotzHousePaletteLz:
    .incbin "baserom_jp.gba", 0x6BCE6C, 0x6BCF5C - 0x6BCE6C
    .global gMapYodelRanchHouse1FTilemapLayer0Lz
gMapYodelRanchHouse1FTilemapLayer0Lz:
    .incbin "baserom_jp.gba", 0x6BCF5C, 0x6BD1C0 - 0x6BCF5C
    .global gMapYodelRanchHouse1FTilemapLayer1Lz
gMapYodelRanchHouse1FTilemapLayer1Lz:
    .incbin "baserom_jp.gba", 0x6BD1C0, 0x6BD318 - 0x6BD1C0
    .global gMapYodelRanchHouse1FTilemapLayer2Lz
gMapYodelRanchHouse1FTilemapLayer2Lz:
    .incbin "baserom_jp.gba", 0x6BD318, 0x6BD41C - 0x6BD318
    .global gMapYodelRanchHouse2FTilemapLayer0Lz
gMapYodelRanchHouse2FTilemapLayer0Lz:
    .incbin "baserom_jp.gba", 0x6BD41C, 0x6BD640 - 0x6BD41C
    .global gMapYodelRanchHouse2FTilemapLayer1Lz
gMapYodelRanchHouse2FTilemapLayer1Lz:
    .incbin "baserom_jp.gba", 0x6BD640, 0x6BD768 - 0x6BD640
    .global gMapYodelRanchHouse2FTilemapLayer2Lz
gMapYodelRanchHouse2FTilemapLayer2Lz:
    .incbin "baserom_jp.gba", 0x6BD768, 0x6BD808 - 0x6BD768
    .global gMapYodelRanchHouseTilesLz
gMapYodelRanchHouseTilesLz:
    .incbin "baserom_jp.gba", 0x6BD808, 0x6BF788 - 0x6BD808
    .global gMapYodelRanchHousePaletteLz
gMapYodelRanchHousePaletteLz:
    .incbin "baserom_jp.gba", 0x6BF788, 0x6BF8B0 - 0x6BF788
.else
    .incbin "baserom_us.gba", 0x4C4A44, 0x61AB6C - 0x4C4A44
    .global gMapMothersHillMiddleTilesLz
gMapMothersHillMiddleTilesLz:
    .incbin "baserom_us.gba", 0x61AB6C, 0x61F6A8 - 0x61AB6C
    .global gMapMothersHillMiddleDayPaletteLz
gMapMothersHillMiddleDayPaletteLz:
    .incbin "baserom_us.gba", 0x61F6A8, 0x61F7A0 - 0x61F6A8
    .global gMapMothersHillMiddleTilemapLayer0Lz
gMapMothersHillMiddleTilemapLayer0Lz:
    .incbin "baserom_us.gba", 0x61F7A0, 0x621494 - 0x61F7A0
    .global gMapMothersHillMiddleTilemapLayer1Lz
gMapMothersHillMiddleTilemapLayer1Lz:
    .incbin "baserom_us.gba", 0x621494, 0x622100 - 0x621494
    .global gMapMothersHillMiddleTilemapLayer2Lz
gMapMothersHillMiddleTilemapLayer2Lz:
    .incbin "baserom_us.gba", 0x622100, 0x6228D8 - 0x622100
    .global gMapMothersHillMiddleNightPaletteLz
gMapMothersHillMiddleNightPaletteLz:
    .incbin "baserom_us.gba", 0x6228D8, 0x6229B0 - 0x6228D8
    .global gMapMothersHillMiddleWinterTilesLz
gMapMothersHillMiddleWinterTilesLz:
    .incbin "baserom_us.gba", 0x6229B0, 0x6279B0 - 0x6229B0
    .global gMapMothersHillMiddleWinterDayPaletteLz
gMapMothersHillMiddleWinterDayPaletteLz:
    .incbin "baserom_us.gba", 0x6279B0, 0x627AA8 - 0x6279B0
    .global gMapMothersHillMiddleWinterTilemapLayer0Lz
gMapMothersHillMiddleWinterTilemapLayer0Lz:
    .incbin "baserom_us.gba", 0x627AA8, 0x629828 - 0x627AA8
    .global gMapMothersHillMiddleWinterTilemapLayer1Lz
gMapMothersHillMiddleWinterTilemapLayer1Lz:
    .incbin "baserom_us.gba", 0x629828, 0x62A490 - 0x629828
    .global gMapMothersHillMiddleWinterTilemapLayer2Lz
gMapMothersHillMiddleWinterTilemapLayer2Lz:
    .incbin "baserom_us.gba", 0x62A490, 0x62AC00 - 0x62A490
    .global gMapMothersHillMiddleWinterNightPaletteLz
gMapMothersHillMiddleWinterNightPaletteLz:
    .incbin "baserom_us.gba", 0x62AC00, 0x62ACD4 - 0x62AC00
    .global gMapHorseStableTilemapLayer0Lz
gMapHorseStableTilemapLayer0Lz:
    .incbin "baserom_us.gba", 0x62ACD4, 0x62AEE0 - 0x62ACD4
    .global gMapHorseStableTilemapLayer1Lz
gMapHorseStableTilemapLayer1Lz:
    .incbin "baserom_us.gba", 0x62AEE0, 0x62B038 - 0x62AEE0
    .global gMapHorseStableTilemapLayer2Lz
gMapHorseStableTilemapLayer2Lz:
    .incbin "baserom_us.gba", 0x62B038, 0x62B0C0 - 0x62B038
    .global gMapMineralBeachTilesLz
gMapMineralBeachTilesLz:
    .incbin "baserom_us.gba", 0x62B0C0, 0x62E190 - 0x62B0C0
    .global gMapMineralBeachDayPaletteLz
gMapMineralBeachDayPaletteLz:
    .incbin "baserom_us.gba", 0x62E190, 0x62E270 - 0x62E190
    .global gMapMineralBeachTilemapLayer0Lz
gMapMineralBeachTilemapLayer0Lz:
    .incbin "baserom_us.gba", 0x62E270, 0x62E98C - 0x62E270
    .global gMapMineralBeachTilemapLayer1Lz
gMapMineralBeachTilemapLayer1Lz:
    .incbin "baserom_us.gba", 0x62E98C, 0x62EBEC - 0x62E98C
    .global gMapMineralBeachTilemapLayer2Lz
gMapMineralBeachTilemapLayer2Lz:
    .incbin "baserom_us.gba", 0x62EBEC, 0x62EC68 - 0x62EBEC
    .global gMapMineralBeachNightPaletteLz
gMapMineralBeachNightPaletteLz:
    .incbin "baserom_us.gba", 0x62EC68, 0x62ED4C - 0x62EC68
    .global gMapMineralBeachWinterTilesLz
gMapMineralBeachWinterTilesLz:
    .incbin "baserom_us.gba", 0x62ED4C, 0x631320 - 0x62ED4C
    .global gMapMineralBeachWinterDayPaletteLz
gMapMineralBeachWinterDayPaletteLz:
    .incbin "baserom_us.gba", 0x631320, 0x6313F8 - 0x631320
    .global gMapMineralBeachWinterTilemapLayer0Lz
gMapMineralBeachWinterTilemapLayer0Lz:
    .incbin "baserom_us.gba", 0x6313F8, 0x631AFC - 0x6313F8
    .global gMapMineralBeachWinterTilemapLayer1Lz
gMapMineralBeachWinterTilemapLayer1Lz:
    .incbin "baserom_us.gba", 0x631AFC, 0x631D20 - 0x631AFC
    .global gMapMineralBeachWinterTilemapLayer2Lz
gMapMineralBeachWinterTilemapLayer2Lz:
    .incbin "baserom_us.gba", 0x631D20, 0x631D8C - 0x631D20
    .global gMapMineralBeachWinterNightPaletteLz
gMapMineralBeachWinterNightPaletteLz:
    .incbin "baserom_us.gba", 0x631D8C, 0x631E58 - 0x631D8C
    .global gMapFarmAnimalBuildingsTilesLz
gMapFarmAnimalBuildingsTilesLz:
    .incbin "baserom_us.gba", 0x631E58, 0x633710 - 0x631E58
    .global gMapFarmAnimalBuildingsPaletteLz
gMapFarmAnimalBuildingsPaletteLz:
    .incbin "baserom_us.gba", 0x633710, 0x633834 - 0x633710
    .global gMapPoultryFarmHouse1FTilemapLayer0Lz
gMapPoultryFarmHouse1FTilemapLayer0Lz:
    .incbin "baserom_us.gba", 0x633834, 0x633A88 - 0x633834
    .global gMapPoultryFarmHouse1FTilemapLayer1Lz
gMapPoultryFarmHouse1FTilemapLayer1Lz:
    .incbin "baserom_us.gba", 0x633A88, 0x633BBC - 0x633A88
    .global gMapPoultryFarmHouse1FTilemapLayer2Lz
gMapPoultryFarmHouse1FTilemapLayer2Lz:
    .incbin "baserom_us.gba", 0x633BBC, 0x633C90 - 0x633BBC
    .global gMapPoultryFarmHouse2FTilemapLayer0Lz
gMapPoultryFarmHouse2FTilemapLayer0Lz:
    .incbin "baserom_us.gba", 0x633C90, 0x633EB0 - 0x633C90
    .global gMapPoultryFarmHouse2FTilemapLayer1Lz
gMapPoultryFarmHouse2FTilemapLayer1Lz:
    .incbin "baserom_us.gba", 0x633EB0, 0x634024 - 0x633EB0
    .global gMapPoultryFarmHouse2FTilemapLayer2Lz
gMapPoultryFarmHouse2FTilemapLayer2Lz:
    .incbin "baserom_us.gba", 0x634024, 0x6340B4 - 0x634024
    .global gMapPoultryFarmHouseTilesLz
gMapPoultryFarmHouseTilesLz:
    .incbin "baserom_us.gba", 0x6340B4, 0x63662C - 0x6340B4
    .global gMapPoultryFarmHousePaletteLz
gMapPoultryFarmHousePaletteLz:
    .incbin "baserom_us.gba", 0x63662C, 0x636734 - 0x63662C
    .global gMapChurchTilemapLayer0Lz
gMapChurchTilemapLayer0Lz:
    .incbin "baserom_us.gba", 0x636734, 0x636A54 - 0x636734
    .global gMapChurchTilemapLayer1Lz
gMapChurchTilemapLayer1Lz:
    .incbin "baserom_us.gba", 0x636A54, 0x636B58 - 0x636A54
    .global gMapChurchTilemapLayer2Lz
gMapChurchTilemapLayer2Lz:
    .incbin "baserom_us.gba", 0x636B58, 0x636C44 - 0x636B58
    .global gMapCottagesTilesLz
gMapCottagesTilesLz:
    .incbin "baserom_us.gba", 0x636C44, 0x63824C - 0x636C44
    .global gMapCottagesPaletteLz
gMapCottagesPaletteLz:
    .incbin "baserom_us.gba", 0x63824C, 0x639604 - 0x63824C
    .global gFieldPlotCabbageRenderVariants
gFieldPlotCabbageRenderVariants:
    .incbin "baserom_us.gba", 0x639604, 0x639634 - 0x639604
    .global gFieldPlotCarrotRenderVariants
gFieldPlotCarrotRenderVariants:
    .incbin "baserom_us.gba", 0x639634, 0x63964C - 0x639634
    .global gFieldPlotCornRenderVariants
gFieldPlotCornRenderVariants:
    .incbin "baserom_us.gba", 0x63964C, 0x639688 - 0x63964C
    .global gFieldPlotCucumberRenderVariants
gFieldPlotCucumberRenderVariants:
    .incbin "baserom_us.gba", 0x639688, 0x6396B8 - 0x639688
    .global gFieldPlotEggplantRenderVariants
gFieldPlotEggplantRenderVariants:
    .incbin "baserom_us.gba", 0x6396B8, 0x6396DC - 0x6396B8
    .global gFieldPlotGreenPepperRenderVariants
gFieldPlotGreenPepperRenderVariants:
    .incbin "baserom_us.gba", 0x6396DC, 0x63970C - 0x6396DC
    .global gFieldPlotBlueMagicGrassRenderVariants
gFieldPlotBlueMagicGrassRenderVariants:
    .incbin "baserom_us.gba", 0x63970C, 0x63973C - 0x63970C
    .global gFieldPlotRedMagicGrassRenderVariants
gFieldPlotRedMagicGrassRenderVariants:
    .incbin "baserom_us.gba", 0x63973C, 0x63976C - 0x63973C
    .global gFieldPlotMoonDropRenderVariants
gFieldPlotMoonDropRenderVariants:
    .incbin "baserom_us.gba", 0x63976C, 0x63979C - 0x63976C
    .global gFieldPlotOnionRenderVariants
gFieldPlotOnionRenderVariants:
    .incbin "baserom_us.gba", 0x63979C, 0x6397C0 - 0x63979C
    .global gFieldPlotPineappleRenderVariants
gFieldPlotPineappleRenderVariants:
    .incbin "baserom_us.gba", 0x6397C0, 0x6397FC - 0x6397C0
    .global gFieldPlotPinkCatRenderVariants
gFieldPlotPinkCatRenderVariants:
    .incbin "baserom_us.gba", 0x6397FC, 0x63982C - 0x6397FC
    .global gFieldPlotPotatoRenderVariants
gFieldPlotPotatoRenderVariants:
    .incbin "baserom_us.gba", 0x63982C, 0x639850 - 0x63982C
    .global gFieldPlotPumpkinRenderVariants
gFieldPlotPumpkinRenderVariants:
    .incbin "baserom_us.gba", 0x639850, 0x639880 - 0x639850
    .global gFieldPlotSpinachRenderVariants
gFieldPlotSpinachRenderVariants:
    .incbin "baserom_us.gba", 0x639880, 0x63AAF8 - 0x639880
    .global gFieldPlotStrawberryRenderVariants
gFieldPlotStrawberryRenderVariants:
    .incbin "baserom_us.gba", 0x63AAF8, 0x63BD88 - 0x63AAF8
    .global gFieldPlotSweetPotatoRenderVariants
gFieldPlotSweetPotatoRenderVariants:
    .incbin "baserom_us.gba", 0x63BD88, 0x63BDA0 - 0x63BD88
    .global gFieldPlotTomatoRenderVariants
gFieldPlotTomatoRenderVariants:
    .incbin "baserom_us.gba", 0x63BDA0, 0x63BDDC - 0x63BDA0
    .global gFieldPlotToyFlowerRenderVariants
gFieldPlotToyFlowerRenderVariants:
    .incbin "baserom_us.gba", 0x63BDDC, 0x63BE18 - 0x63BDDC
    .global gFieldPlotTurnipRenderVariants
gFieldPlotTurnipRenderVariants:
    .incbin "baserom_us.gba", 0x63BE18, 0x63BE3C - 0x63BE18
    .global gMapZackHouseTilemapLayer0Lz
gMapZackHouseTilemapLayer0Lz:
    .incbin "baserom_us.gba", 0x63BE3C, 0x63BF90 - 0x63BE3C
    .global gMapZackHouseTilemapLayer1Lz
gMapZackHouseTilemapLayer1Lz:
    .incbin "baserom_us.gba", 0x63BF90, 0x63C0E0 - 0x63BF90
    .global gMapZackHouseTilemapLayer2Lz
gMapZackHouseTilemapLayer2Lz:
    .incbin "baserom_us.gba", 0x63C0E0, 0x63C1B4 - 0x63C0E0
    .global gMapFarmAndTutorialTilesLz
gMapFarmAndTutorialTilesLz:
    .incbin "baserom_us.gba", 0x63C1B4, 0x63FD64 - 0x63C1B4
    .global gMapFarmDayAndTutorialPaletteLz
gMapFarmDayAndTutorialPaletteLz:
    .incbin "baserom_us.gba", 0x63FD64, 0x63FE58 - 0x63FD64
    .global gMapFarmTilemapLayer0Lz
gMapFarmTilemapLayer0Lz:
    .incbin "baserom_us.gba", 0x63FE58, 0x640604 - 0x63FE58
    .global gMapFarmTilemapLayer1Lz
gMapFarmTilemapLayer1Lz:
    .incbin "baserom_us.gba", 0x640604, 0x640A8C - 0x640604
    .global gMapFarmTilemapLayer2Lz
gMapFarmTilemapLayer2Lz:
    .incbin "baserom_us.gba", 0x640A8C, 0x640B1C - 0x640A8C
    .global gMapFarmNightPaletteLz
gMapFarmNightPaletteLz:
    .incbin "baserom_us.gba", 0x640B1C, 0x640C10 - 0x640B1C
    .global gMapFarmWinterTilesLz
gMapFarmWinterTilesLz:
    .incbin "baserom_us.gba", 0x640C10, 0x6449CC - 0x640C10
    .global gMapFarmWinterDayPaletteLz
gMapFarmWinterDayPaletteLz:
    .incbin "baserom_us.gba", 0x6449CC, 0x644AB0 - 0x6449CC
    .global gMapFarmWinterTilemapLayer0Lz
gMapFarmWinterTilemapLayer0Lz:
    .incbin "baserom_us.gba", 0x644AB0, 0x6453D4 - 0x644AB0
    .global gMapFarmWinterTilemapLayer1Lz
gMapFarmWinterTilemapLayer1Lz:
    .incbin "baserom_us.gba", 0x6453D4, 0x645888 - 0x6453D4
    .global gMapFarmWinterTilemapLayer2Lz
gMapFarmWinterTilemapLayer2Lz:
    .incbin "baserom_us.gba", 0x645888, 0x64591C - 0x645888
    .global gMapFarmWinterNightPaletteLz
gMapFarmWinterNightPaletteLz:
    .incbin "baserom_us.gba", 0x64591C, 0x6459F0 - 0x64591C
    .global gMapBehindChurchAndForestTilesLz
gMapBehindChurchAndForestTilesLz:
    .incbin "baserom_us.gba", 0x6459F0, 0x64936C - 0x6459F0
    .global gMapBehindChurchAndForestDayPaletteLz
gMapBehindChurchAndForestDayPaletteLz:
    .incbin "baserom_us.gba", 0x64936C, 0x649438 - 0x64936C
    .global gMapForestTilemapLayer0Lz
gMapForestTilemapLayer0Lz:
    .incbin "baserom_us.gba", 0x649438, 0x649EB8 - 0x649438
    .global gMapForestTilemapLayer1Lz
gMapForestTilemapLayer1Lz:
    .incbin "baserom_us.gba", 0x649EB8, 0x64A5B0 - 0x649EB8
    .global gMapForestTilemapLayer2Lz
gMapForestTilemapLayer2Lz:
    .incbin "baserom_us.gba", 0x64A5B0, 0x64AAF8 - 0x64A5B0
    .global gMapBehindChurchAndForestNightPaletteLz
gMapBehindChurchAndForestNightPaletteLz:
    .incbin "baserom_us.gba", 0x64AAF8, 0x64ABB4 - 0x64AAF8
    .global gMapBehindChurchAndForestWinterTilesLz
gMapBehindChurchAndForestWinterTilesLz:
    .incbin "baserom_us.gba", 0x64ABB4, 0x64E50C - 0x64ABB4
    .global gMapBehindChurchAndForestWinterDayPaletteLz
gMapBehindChurchAndForestWinterDayPaletteLz:
    .incbin "baserom_us.gba", 0x64E50C, 0x64E5D4 - 0x64E50C
    .global gMapForestWinterTilemapLayer0Lz
gMapForestWinterTilemapLayer0Lz:
    .incbin "baserom_us.gba", 0x64E5D4, 0x64F160 - 0x64E5D4
    .global gMapForestWinterTilemapLayer1Lz
gMapForestWinterTilemapLayer1Lz:
    .incbin "baserom_us.gba", 0x64F160, 0x64F7C0 - 0x64F160
    .global gMapForestWinterTilemapLayer2Lz
gMapForestWinterTilemapLayer2Lz:
    .incbin "baserom_us.gba", 0x64F7C0, 0x64FCF8 - 0x64F7C0
    .global gMapBehindChurchAndForestWinterNightPaletteLz
gMapBehindChurchAndForestWinterNightPaletteLz:
    .incbin "baserom_us.gba", 0x64FCF8, 0x64FDB0 - 0x64FCF8
    .global gMapEllenHouseTilemapLayer0Lz
gMapEllenHouseTilemapLayer0Lz:
    .incbin "baserom_us.gba", 0x64FDB0, 0x64FFA4 - 0x64FDB0
    .global gMapEllenHouseTilemapLayer1Lz
gMapEllenHouseTilemapLayer1Lz:
    .incbin "baserom_us.gba", 0x64FFA4, 0x650160 - 0x64FFA4
    .global gMapEllenHouseTilemapLayer2Lz
gMapEllenHouseTilemapLayer2Lz:
    .incbin "baserom_us.gba", 0x650160, 0x65022C - 0x650160
    .global gMapSupermarketBackRoomTilemapLayer0Lz
gMapSupermarketBackRoomTilemapLayer0Lz:
    .incbin "baserom_us.gba", 0x65022C, 0x6503F8 - 0x65022C
    .global gMapSupermarketBackRoomTilemapLayer1Lz
gMapSupermarketBackRoomTilemapLayer1Lz:
    .incbin "baserom_us.gba", 0x6503F8, 0x6505B8 - 0x6503F8
    .global gMapSupermarketBackRoomTilemapLayer2Lz
gMapSupermarketBackRoomTilemapLayer2Lz:
    .incbin "baserom_us.gba", 0x6505B8, 0x65068C - 0x6505B8
    .global gMapSupermarketTilesLz
gMapSupermarketTilesLz:
    .incbin "baserom_us.gba", 0x65068C, 0x651D98 - 0x65068C
    .global gMapSupermarketPaletteLz
gMapSupermarketPaletteLz:
    .incbin "baserom_us.gba", 0x651D98, 0x651F50 - 0x651D98
    .global gMapSupermarketTilemapLayer0Lz
gMapSupermarketTilemapLayer0Lz:
    .incbin "baserom_us.gba", 0x651F50, 0x6521B8 - 0x651F50
    .global gMapSupermarketTilemapLayer1Lz
gMapSupermarketTilemapLayer1Lz:
    .incbin "baserom_us.gba", 0x6521B8, 0x652398 - 0x6521B8
    .global gMapSupermarketTilemapLayer2Lz
gMapSupermarketTilemapLayer2Lz:
    .incbin "baserom_us.gba", 0x652398, 0x6524AC - 0x652398
    .global gMapChickenCoopUpgrade1TilemapLayer0Lz
gMapChickenCoopUpgrade1TilemapLayer0Lz:
    .incbin "baserom_us.gba", 0x6524AC, 0x652794 - 0x6524AC
    .global gMapChickenCoopUpgrade1TilemapLayer1Lz
gMapChickenCoopUpgrade1TilemapLayer1Lz:
    .incbin "baserom_us.gba", 0x652794, 0x652848 - 0x652794
    .global gMapChickenCoopUpgrade1TilemapLayer2Lz
gMapChickenCoopUpgrade1TilemapLayer2Lz:
    .incbin "baserom_us.gba", 0x652848, 0x6528E8 - 0x652848
    .global gMapChickenCoopTilemapLayer0Lz
gMapChickenCoopTilemapLayer0Lz:
    .incbin "baserom_us.gba", 0x6528E8, 0x652B5C - 0x6528E8
    .global gMapChickenCoopTilemapLayer1Lz
gMapChickenCoopTilemapLayer1Lz:
    .incbin "baserom_us.gba", 0x652B5C, 0x652BEC - 0x652B5C
    .global gMapChickenCoopTilemapLayer2Lz
gMapChickenCoopTilemapLayer2Lz:
    .incbin "baserom_us.gba", 0x652BEC, 0x652C80 - 0x652BEC
    .global gMapMountainCottageTilemapLayer0Lz
gMapMountainCottageTilemapLayer0Lz:
    .incbin "baserom_us.gba", 0x652C80, 0x652E04 - 0x652C80
    .global gMapMountainCottageTilemapLayer1Lz
gMapMountainCottageTilemapLayer1Lz:
    .incbin "baserom_us.gba", 0x652E04, 0x652EF0 - 0x652E04
    .global gMapMountainCottageTilemapLayer2Lz
gMapMountainCottageTilemapLayer2Lz:
    .incbin "baserom_us.gba", 0x652EF0, 0x652F74 - 0x652EF0
    .global gMapMineralClinic1FTilemapLayer0Lz
gMapMineralClinic1FTilemapLayer0Lz:
    .incbin "baserom_us.gba", 0x652F74, 0x6532C4 - 0x652F74
    .global gMapMineralClinic1FTilemapLayer1Lz
gMapMineralClinic1FTilemapLayer1Lz:
    .incbin "baserom_us.gba", 0x6532C4, 0x6534A8 - 0x6532C4
    .global gMapMineralClinic1FTilemapLayer2Lz
gMapMineralClinic1FTilemapLayer2Lz:
    .incbin "baserom_us.gba", 0x6534A8, 0x653620 - 0x6534A8
    .global gMapMineralClinic2FTilemapLayer0Lz
gMapMineralClinic2FTilemapLayer0Lz:
    .incbin "baserom_us.gba", 0x653620, 0x65386C - 0x653620
    .global gMapMineralClinic2FTilemapLayer1Lz
gMapMineralClinic2FTilemapLayer1Lz:
    .incbin "baserom_us.gba", 0x65386C, 0x653AB8 - 0x65386C
    .global gMapMineralClinic2FTilemapLayer2Lz
gMapMineralClinic2FTilemapLayer2Lz:
    .incbin "baserom_us.gba", 0x653AB8, 0x653C04 - 0x653AB8
    .global gMapClinicAndChurchTilesLz
gMapClinicAndChurchTilesLz:
    .incbin "baserom_us.gba", 0x653C04, 0x657400 - 0x653C04
    .global gMapClinicAndChurchPaletteLz
gMapClinicAndChurchPaletteLz:
    .incbin "baserom_us.gba", 0x657400, 0x657578 - 0x657400
    .global gMapInn1FTilemapLayer0Lz
gMapInn1FTilemapLayer0Lz:
    .incbin "baserom_us.gba", 0x657578, 0x657878 - 0x657578
    .global gMapInn1FTilemapLayer1Lz
gMapInn1FTilemapLayer1Lz:
    .incbin "baserom_us.gba", 0x657878, 0x657A78 - 0x657878
    .global gMapInn1FTilemapLayer2Lz
gMapInn1FTilemapLayer2Lz:
    .incbin "baserom_us.gba", 0x657A78, 0x657BA4 - 0x657A78
    .global gMapInnBackRoomTilemapLayer0Lz
gMapInnBackRoomTilemapLayer0Lz:
    .incbin "baserom_us.gba", 0x657BA4, 0x657EAC - 0x657BA4
    .global gMapInnBackRoomTilemapLayer1Lz
gMapInnBackRoomTilemapLayer1Lz:
    .incbin "baserom_us.gba", 0x657EAC, 0x6581B0 - 0x657EAC
    .global gMapInnBackRoomTilemapLayer2Lz
gMapInnBackRoomTilemapLayer2Lz:
    .incbin "baserom_us.gba", 0x6581B0, 0x6582DC - 0x6581B0
    .global gMapInn2FTilemapLayer0Lz
gMapInn2FTilemapLayer0Lz:
    .incbin "baserom_us.gba", 0x6582DC, 0x6585D8 - 0x6582DC
    .global gMapInn2FTilemapLayer1Lz
gMapInn2FTilemapLayer1Lz:
    .incbin "baserom_us.gba", 0x6585D8, 0x65880C - 0x6585D8
    .global gMapInn2FTilemapLayer2Lz
gMapInn2FTilemapLayer2Lz:
    .incbin "baserom_us.gba", 0x65880C, 0x658900 - 0x65880C
    .global gMapInnTilesLz
gMapInnTilesLz:
    .incbin "baserom_us.gba", 0x658900, 0x65BEC4 - 0x658900
    .global gMapInnPaletteLz
gMapInnPaletteLz:
    .incbin "baserom_us.gba", 0x65BEC4, 0x65C020 - 0x65BEC4
    .global gMapMayorAndEllenHousesTilesLz
gMapMayorAndEllenHousesTilesLz:
    .incbin "baserom_us.gba", 0x65C020, 0x65DA80 - 0x65C020
    .global gMapMayorAndEllenHousesPaletteLz
gMapMayorAndEllenHousesPaletteLz:
    .incbin "baserom_us.gba", 0x65DA80, 0x65DB94 - 0x65DA80
    .global gMapBasilHouse1FTilemapLayer0Lz
gMapBasilHouse1FTilemapLayer0Lz:
    .incbin "baserom_us.gba", 0x65DB94, 0x65DD4C - 0x65DB94
    .global gMapBasilHouse1FTilemapLayer1Lz
gMapBasilHouse1FTilemapLayer1Lz:
    .incbin "baserom_us.gba", 0x65DD4C, 0x65DE4C - 0x65DD4C
    .global gMapBasilHouse1FTilemapLayer2Lz
gMapBasilHouse1FTilemapLayer2Lz:
    .incbin "baserom_us.gba", 0x65DE4C, 0x65DF6C - 0x65DE4C
    .global gMapBasilHouse2FTilemapLayer0Lz
gMapBasilHouse2FTilemapLayer0Lz:
    .incbin "baserom_us.gba", 0x65DF6C, 0x65E104 - 0x65DF6C
    .global gMapBasilHouse2FTilemapLayer1Lz
gMapBasilHouse2FTilemapLayer1Lz:
    .incbin "baserom_us.gba", 0x65E104, 0x65E21C - 0x65E104
    .global gMapBasilHouse2FTilemapLayer2Lz
gMapBasilHouse2FTilemapLayer2Lz:
    .incbin "baserom_us.gba", 0x65E21C, 0x65E2C4 - 0x65E21C
    .global gMapLibrary1FTilemapLayer0Lz
gMapLibrary1FTilemapLayer0Lz:
    .incbin "baserom_us.gba", 0x65E2C4, 0x65E440 - 0x65E2C4
    .global gMapLibrary1FTilemapLayer1Lz
gMapLibrary1FTilemapLayer1Lz:
    .incbin "baserom_us.gba", 0x65E440, 0x65E530 - 0x65E440
    .global gMapLibrary1FTilemapLayer2Lz
gMapLibrary1FTilemapLayer2Lz:
    .incbin "baserom_us.gba", 0x65E530, 0x65E610 - 0x65E530
    .global gMapLibrary2FTilemapLayer0Lz
gMapLibrary2FTilemapLayer0Lz:
    .incbin "baserom_us.gba", 0x65E610, 0x65E704 - 0x65E610
    .global gMapLibrary2FTilemapLayer1Lz
gMapLibrary2FTilemapLayer1Lz:
    .incbin "baserom_us.gba", 0x65E704, 0x65E804 - 0x65E704
    .global gMapLibrary2FTilemapLayer2Lz
gMapLibrary2FTilemapLayer2Lz:
    .incbin "baserom_us.gba", 0x65E804, 0x65E888 - 0x65E804
    .global gMapLibraryAndBasilHouseTilesLz
gMapLibraryAndBasilHouseTilesLz:
    .incbin "baserom_us.gba", 0x65E888, 0x661560 - 0x65E888
    .global gMapLibraryAndBasilHousePaletteLz
gMapLibraryAndBasilHousePaletteLz:
    .incbin "baserom_us.gba", 0x661560, 0x6616CC - 0x661560
    .global gMapHarvestSpritesHutTilesLz
gMapHarvestSpritesHutTilesLz:
    .incbin "baserom_us.gba", 0x6616CC, 0x6627C8 - 0x6616CC
    .global gMapHarvestSpritesHutPaletteLz
gMapHarvestSpritesHutPaletteLz:
    .incbin "baserom_us.gba", 0x6627C8, 0x6628CC - 0x6627C8
    .global gMapHarvestSpritesHutTilemapLayer0Lz
gMapHarvestSpritesHutTilemapLayer0Lz:
    .incbin "baserom_us.gba", 0x6628CC, 0x662A74 - 0x6628CC
    .global gMapHarvestSpritesHutTilemapLayer1Lz
gMapHarvestSpritesHutTilemapLayer1Lz:
    .incbin "baserom_us.gba", 0x662A74, 0x662BDC - 0x662A74
    .global gMapHarvestSpritesHutTilemapLayer2Lz
gMapHarvestSpritesHutTilemapLayer2Lz:
    .incbin "baserom_us.gba", 0x662BDC, 0x662CD4 - 0x662BDC
    .global gMapMayorHouseTilemapLayer0Lz
gMapMayorHouseTilemapLayer0Lz:
    .incbin "baserom_us.gba", 0x662CD4, 0x662E98 - 0x662CD4
    .global gMapMayorHouseTilemapLayer1Lz
gMapMayorHouseTilemapLayer1Lz:
    .incbin "baserom_us.gba", 0x662E98, 0x662FFC - 0x662E98
    .global gMapMayorHouseTilemapLayer2Lz
gMapMayorHouseTilemapLayer2Lz:
    .incbin "baserom_us.gba", 0x662FFC, 0x6630B4 - 0x662FFC
    .global gMapFarmhouseTilesLz
gMapFarmhouseTilesLz:
    .incbin "baserom_us.gba", 0x6630B4, 0x6657EC - 0x6630B4
    .global gMapFarmhousePaletteLz
gMapFarmhousePaletteLz:
    .incbin "baserom_us.gba", 0x6657EC, 0x6658F4 - 0x6657EC
    .global gMapFarmhouseUpgrade2TilemapLayer0Lz
gMapFarmhouseUpgrade2TilemapLayer0Lz:
    .incbin "baserom_us.gba", 0x6658F4, 0x665A78 - 0x6658F4
    .global gMapFarmhouseUpgrade2TilemapLayer1Lz
gMapFarmhouseUpgrade2TilemapLayer1Lz:
    .incbin "baserom_us.gba", 0x665A78, 0x665B7C - 0x665A78
    .global gMapFarmhouseUpgrade2TilemapLayer2Lz
gMapFarmhouseUpgrade2TilemapLayer2Lz:
    .incbin "baserom_us.gba", 0x665B7C, 0x665C48 - 0x665B7C
    .global gMapFarmhouseUpgrade1TilemapLayer0Lz
gMapFarmhouseUpgrade1TilemapLayer0Lz:
    .incbin "baserom_us.gba", 0x665C48, 0x665DA8 - 0x665C48
    .global gMapFarmhouseUpgrade1TilemapLayer1Lz
gMapFarmhouseUpgrade1TilemapLayer1Lz:
    .incbin "baserom_us.gba", 0x665DA8, 0x665EA8 - 0x665DA8
    .global gMapFarmhouseUpgrade1TilemapLayer2Lz
gMapFarmhouseUpgrade1TilemapLayer2Lz:
    .incbin "baserom_us.gba", 0x665EA8, 0x665F68 - 0x665EA8
    .global gMapFarmhouseTilemapLayer0Lz
gMapFarmhouseTilemapLayer0Lz:
    .incbin "baserom_us.gba", 0x665F68, 0x6660B4 - 0x665F68
    .global gMapFarmhouseTilemapLayer1Lz
gMapFarmhouseTilemapLayer1Lz:
    .incbin "baserom_us.gba", 0x6660B4, 0x66619C - 0x6660B4
    .global gMapFarmhouseTilemapLayer2Lz
gMapFarmhouseTilemapLayer2Lz:
    .incbin "baserom_us.gba", 0x66619C, 0x666244 - 0x66619C
    .global gMapBehindChurchTilemapLayer0Lz
gMapBehindChurchTilemapLayer0Lz:
    .incbin "baserom_us.gba", 0x666244, 0x666704 - 0x666244
    .global gMapBehindChurchTilemapLayer1Lz
gMapBehindChurchTilemapLayer1Lz:
    .incbin "baserom_us.gba", 0x666704, 0x666938 - 0x666704
    .global gMapBehindChurchTilemapLayer2Lz
gMapBehindChurchTilemapLayer2Lz:
    .incbin "baserom_us.gba", 0x666938, 0x666B10 - 0x666938
    .global gMapBehindChurchWinterTilemapLayer0Lz
gMapBehindChurchWinterTilemapLayer0Lz:
    .incbin "baserom_us.gba", 0x666B10, 0x666FC4 - 0x666B10
    .global gMapBehindChurchWinterTilemapLayer1Lz
gMapBehindChurchWinterTilemapLayer1Lz:
    .incbin "baserom_us.gba", 0x666FC4, 0x6671E4 - 0x666FC4
    .global gMapBehindChurchWinterTilemapLayer2Lz
gMapBehindChurchWinterTilemapLayer2Lz:
    .incbin "baserom_us.gba", 0x6671E4, 0x6673A4 - 0x6671E4
    .global gMapNorthSideTownTilesLz
gMapNorthSideTownTilesLz:
    .incbin "baserom_us.gba", 0x6673A4, 0x66C0B0 - 0x6673A4
    .global gMapNorthSideTownDayPaletteLz
gMapNorthSideTownDayPaletteLz:
    .incbin "baserom_us.gba", 0x66C0B0, 0x66C1E4 - 0x66C0B0
    .global gMapNorthSideTownTilemapLayer0Lz
gMapNorthSideTownTilemapLayer0Lz:
    .incbin "baserom_us.gba", 0x66C1E4, 0x66D264 - 0x66C1E4
    .global gMapNorthSideTownTilemapLayer1Lz
gMapNorthSideTownTilemapLayer1Lz:
    .incbin "baserom_us.gba", 0x66D264, 0x66E2FC - 0x66D264
    .global gMapNorthSideTownTilemapLayer2Lz
gMapNorthSideTownTilemapLayer2Lz:
    .incbin "baserom_us.gba", 0x66E2FC, 0x66E93C - 0x66E2FC
    .global gMapNorthSideTownNightPaletteLz
gMapNorthSideTownNightPaletteLz:
    .incbin "baserom_us.gba", 0x66E93C, 0x66EA70 - 0x66E93C
    .global gMapNorthSideTownWinterTilesLz
gMapNorthSideTownWinterTilesLz:
    .incbin "baserom_us.gba", 0x66EA70, 0x67391C - 0x66EA70
    .global gMapNorthSideTownWinterDayPaletteLz
gMapNorthSideTownWinterDayPaletteLz:
    .incbin "baserom_us.gba", 0x67391C, 0x673A18 - 0x67391C
    .global gMapNorthSideTownWinterTilemapLayer0Lz
gMapNorthSideTownWinterTilemapLayer0Lz:
    .incbin "baserom_us.gba", 0x673A18, 0x674940 - 0x673A18
    .global gMapNorthSideTownWinterTilemapLayer1Lz
gMapNorthSideTownWinterTilemapLayer1Lz:
    .incbin "baserom_us.gba", 0x674940, 0x675958 - 0x674940
    .global gMapNorthSideTownWinterTilemapLayer2Lz
gMapNorthSideTownWinterTilemapLayer2Lz:
    .incbin "baserom_us.gba", 0x675958, 0x675EAC - 0x675958
    .global gMapNorthSideTownWinterNightPaletteLz
gMapNorthSideTownWinterNightPaletteLz:
    .incbin "baserom_us.gba", 0x675EAC, 0x676E4C - 0x675EAC
    .global gFieldPlotLargeStoneBottomLeftRenderVariants
gFieldPlotLargeStoneBottomLeftRenderVariants:
    .incbin "baserom_us.gba", 0x676E4C, 0x676E64 - 0x676E4C
    .global gFieldPlotLargeStoneTopLeftRenderVariants
gFieldPlotLargeStoneTopLeftRenderVariants:
    .incbin "baserom_us.gba", 0x676E64, 0x676E7C - 0x676E64
    .global gFieldPlotLargeStoneBottomRightRenderVariants
gFieldPlotLargeStoneBottomRightRenderVariants:
    .incbin "baserom_us.gba", 0x676E7C, 0x676E94 - 0x676E7C
    .global gFieldPlotLargeStoneTopRightRenderVariants
gFieldPlotLargeStoneTopRightRenderVariants:
    .incbin "baserom_us.gba", 0x676E94, 0x676EAC - 0x676E94
    .global gFieldPlotBranchRenderVariants
gFieldPlotBranchRenderVariants:
    .incbin "baserom_us.gba", 0x676EAC, 0x676EC4 - 0x676EAC
    .global gFieldPlotDecayedLumberRenderVariants
gFieldPlotDecayedLumberRenderVariants:
    .incbin "baserom_us.gba", 0x676EC4, 0x676EE8 - 0x676EC4
    .global gFieldPlotGoldenLumberRenderVariants
gFieldPlotGoldenLumberRenderVariants:
    .incbin "baserom_us.gba", 0x676EE8, 0x676F00 - 0x676EE8
    .global gFieldPlotPastureGrassRenderVariants
gFieldPlotPastureGrassRenderVariants:
    .incbin "baserom_us.gba", 0x676F00, 0x676FB4 - 0x676F00
    .global gFieldPlotLumberRenderVariants
gFieldPlotLumberRenderVariants:
    .incbin "baserom_us.gba", 0x676FB4, 0x67702C - 0x676FB4
    .global gFieldPlotHugeStoneBottomLeftRenderVariants
gFieldPlotHugeStoneBottomLeftRenderVariants:
    .incbin "baserom_us.gba", 0x67702C, 0x677044 - 0x67702C
    .global gFieldPlotHugeStoneTopLeftRenderVariants
gFieldPlotHugeStoneTopLeftRenderVariants:
    .incbin "baserom_us.gba", 0x677044, 0x67705C - 0x677044
    .global gFieldPlotHugeStoneBottomRightRenderVariants
gFieldPlotHugeStoneBottomRightRenderVariants:
    .incbin "baserom_us.gba", 0x67705C, 0x677074 - 0x67705C
    .global gFieldPlotHugeStoneTopRightRenderVariants
gFieldPlotHugeStoneTopRightRenderVariants:
    .incbin "baserom_us.gba", 0x677074, 0x677098 - 0x677074
    .global gFieldPlotStoneRenderVariants
gFieldPlotStoneRenderVariants:
    .incbin "baserom_us.gba", 0x677098, 0x6770B0 - 0x677098
    .global gFieldPlotStumpBottomLeftRenderVariants
gFieldPlotStumpBottomLeftRenderVariants:
    .incbin "baserom_us.gba", 0x6770B0, 0x6770C8 - 0x6770B0
    .global gFieldPlotStumpTopLeftRenderVariants
gFieldPlotStumpTopLeftRenderVariants:
    .incbin "baserom_us.gba", 0x6770C8, 0x6770E0 - 0x6770C8
    .global gFieldPlotStumpBottomRightRenderVariants
gFieldPlotStumpBottomRightRenderVariants:
    .incbin "baserom_us.gba", 0x6770E0, 0x6770F8 - 0x6770E0
    .global gFieldPlotStumpTopRightRenderVariants
gFieldPlotStumpTopRightRenderVariants:
    .incbin "baserom_us.gba", 0x6770F8, 0x677110 - 0x6770F8
    .global gFieldPlotWeedRenderVariants
gFieldPlotWeedRenderVariants:
    .incbin "baserom_us.gba", 0x677110, 0x677FDC - 0x677110
    .global gMapOpeningPlayerHomeTilemapLayer0Lz
gMapOpeningPlayerHomeTilemapLayer0Lz:
    .incbin "baserom_us.gba", 0x677FDC, 0x678044 - 0x677FDC
    .global gMapOpeningPlayerHomeTilemapLayer1Lz
gMapOpeningPlayerHomeTilemapLayer1Lz:
    .incbin "baserom_us.gba", 0x678044, 0x678074 - 0x678044
    .global gMapOpeningAdvertisementMontage1TilemapLayer0Lz
gMapOpeningAdvertisementMontage1TilemapLayer0Lz:
    .incbin "baserom_us.gba", 0x678074, 0x678150 - 0x678074
    .global gMapOpeningAdvertisementMontage1TilemapLayer1Lz
gMapOpeningAdvertisementMontage1TilemapLayer1Lz:
    .incbin "baserom_us.gba", 0x678150, 0x6781CC - 0x678150
    .global gMapOpeningAdvertisementMontage2TilemapLayer0Lz
gMapOpeningAdvertisementMontage2TilemapLayer0Lz:
    .incbin "baserom_us.gba", 0x6781CC, 0x6782A0 - 0x6781CC
    .global gMapOpeningAdvertisementMontage2TilemapLayer1Lz
gMapOpeningAdvertisementMontage2TilemapLayer1Lz:
    .incbin "baserom_us.gba", 0x6782A0, 0x678324 - 0x6782A0
    .global gMapOpeningAdvertisementMontage3TilemapLayer0Lz
gMapOpeningAdvertisementMontage3TilemapLayer0Lz:
    .incbin "baserom_us.gba", 0x678324, 0x6783F4 - 0x678324
    .global gMapOpeningAdvertisementMontage3TilemapLayer1Lz
gMapOpeningAdvertisementMontage3TilemapLayer1Lz:
    .incbin "baserom_us.gba", 0x6783F4, 0x678460 - 0x6783F4
    .global gMapOpeningAdvertisementMontage4TilemapLayer0Lz
gMapOpeningAdvertisementMontage4TilemapLayer0Lz:
    .incbin "baserom_us.gba", 0x678460, 0x6785E0 - 0x678460
    .global gMapOpeningAdvertisementMontage4TilemapLayer1Lz
gMapOpeningAdvertisementMontage4TilemapLayer1Lz:
    .incbin "baserom_us.gba", 0x6785E0, 0x678610 - 0x6785E0
    .global gMapOpeningPhoneCallSceneTilemapLayer0Lz
gMapOpeningPhoneCallSceneTilemapLayer0Lz:
    .incbin "baserom_us.gba", 0x678610, 0x678680 - 0x678610
    .global gMapOpeningPhoneCallSceneTilemapLayer1Lz
gMapOpeningPhoneCallSceneTilemapLayer1Lz:
    .incbin "baserom_us.gba", 0x678680, 0x6786C0 - 0x678680
    .global gMapOpeningTilesLz
gMapOpeningTilesLz:
    .incbin "baserom_us.gba", 0x6786C0, 0x67CDB0 - 0x6786C0
    .global gMapOpeningPaletteLz
gMapOpeningPaletteLz:
    .incbin "baserom_us.gba", 0x67CDB0, 0x67CF74 - 0x67CDB0
    .global gMapAjaWinery1FTilemapLayer0Lz
gMapAjaWinery1FTilemapLayer0Lz:
    .incbin "baserom_us.gba", 0x67CF74, 0x67D150 - 0x67CF74
    .global gMapAjaWinery1FTilemapLayer1Lz
gMapAjaWinery1FTilemapLayer1Lz:
    .incbin "baserom_us.gba", 0x67D150, 0x67D2BC - 0x67D150
    .global gMapAjaWinery1FTilemapLayer2Lz
gMapAjaWinery1FTilemapLayer2Lz:
    .incbin "baserom_us.gba", 0x67D2BC, 0x67D3A4 - 0x67D2BC
    .global gMapAjaWinery2FTilemapLayer0Lz
gMapAjaWinery2FTilemapLayer0Lz:
    .incbin "baserom_us.gba", 0x67D3A4, 0x67D57C - 0x67D3A4
    .global gMapAjaWinery2FTilemapLayer1Lz
gMapAjaWinery2FTilemapLayer1Lz:
    .incbin "baserom_us.gba", 0x67D57C, 0x67D6A8 - 0x67D57C
    .global gMapAjaWinery2FTilemapLayer2Lz
gMapAjaWinery2FTilemapLayer2Lz:
    .incbin "baserom_us.gba", 0x67D6A8, 0x67D7A4 - 0x67D6A8
    .global gMapAjaWineryTilesLz
gMapAjaWineryTilesLz:
    .incbin "baserom_us.gba", 0x67D7A4, 0x6808C4 - 0x67D7A4
    .global gMapAjaWineryPaletteLz
gMapAjaWineryPaletteLz:
    .incbin "baserom_us.gba", 0x6808C4, 0x6809E8 - 0x6808C4
    .global gMapMineFloorsTilesLz
gMapMineFloorsTilesLz:
    .incbin "baserom_us.gba", 0x6809E8, 0x6817A0 - 0x6809E8
    .global gMapMineFloorsPaletteLz
gMapMineFloorsPaletteLz:
    .incbin "baserom_us.gba", 0x6817A0, 0x681840 - 0x6817A0
    .global gMapMineStartingFloorTilemapLayer0Lz
gMapMineStartingFloorTilemapLayer0Lz:
    .incbin "baserom_us.gba", 0x681840, 0x6818D8 - 0x681840
    .global gMapMineStartingFloorTilemapLayer1Lz
gMapMineStartingFloorTilemapLayer1Lz:
    .incbin "baserom_us.gba", 0x6818D8, 0x6818E4 - 0x6818D8
    .global gMapMineStartingFloorTilemapLayer2Lz
gMapMineStartingFloorTilemapLayer2Lz:
    .incbin "baserom_us.gba", 0x6818E4, 0x681990 - 0x6818E4
    .global gMapMineFloorMultipleOfFiveTilemapLayer0Lz
gMapMineFloorMultipleOfFiveTilemapLayer0Lz:
    .incbin "baserom_us.gba", 0x681990, 0x681A0C - 0x681990
    .global gMapMineFloorMultipleOfFiveTilemapLayer1Lz
gMapMineFloorMultipleOfFiveTilemapLayer1Lz:
    .incbin "baserom_us.gba", 0x681A0C, 0x681A18 - 0x681A0C
    .global gMapMineFloorMultipleOfFiveTilemapLayer2Lz
gMapMineFloorMultipleOfFiveTilemapLayer2Lz:
    .incbin "baserom_us.gba", 0x681A18, 0x681A74 - 0x681A18
    .global gMapMineFloorMultipleOfThreeTilemapLayer0Lz
gMapMineFloorMultipleOfThreeTilemapLayer0Lz:
    .incbin "baserom_us.gba", 0x681A74, 0x681B00 - 0x681A74
    .global gMapMineFloorMultipleOfThreeTilemapLayer1Lz
gMapMineFloorMultipleOfThreeTilemapLayer1Lz:
    .incbin "baserom_us.gba", 0x681B00, 0x681B0C - 0x681B00
    .global gMapMineFloorMultipleOfThreeTilemapLayer2Lz
gMapMineFloorMultipleOfThreeTilemapLayer2Lz:
    .incbin "baserom_us.gba", 0x681B0C, 0x681B6C - 0x681B0C
    .global gMapMineStandardFloorTilemapLayer0Lz
gMapMineStandardFloorTilemapLayer0Lz:
    .incbin "baserom_us.gba", 0x681B6C, 0x681BEC - 0x681B6C
    .global gMapMineStandardFloorTilemapLayer1Lz
gMapMineStandardFloorTilemapLayer1Lz:
    .incbin "baserom_us.gba", 0x681BEC, 0x681BF8 - 0x681BEC
    .global gMapMineStandardFloorTilemapLayer2Lz
gMapMineStandardFloorTilemapLayer2Lz:
    .incbin "baserom_us.gba", 0x681BF8, 0x681C54 - 0x681BF8
    .global gMapLakeMineEntranceTilemapLayer0Lz
gMapLakeMineEntranceTilemapLayer0Lz:
    .incbin "baserom_us.gba", 0x681C54, 0x681D08 - 0x681C54
    .global gMapLakeMineEntranceTilemapLayer1Lz
gMapLakeMineEntranceTilemapLayer1Lz:
    .incbin "baserom_us.gba", 0x681D08, 0x681D34 - 0x681D08
    .global gMapLakeMineEntranceTilemapLayer2Lz
gMapLakeMineEntranceTilemapLayer2Lz:
    .incbin "baserom_us.gba", 0x681D34, 0x681E1C - 0x681D34
    .global gMapLakeMineUndergroundLakeTilemapLayer0Lz
gMapLakeMineUndergroundLakeTilemapLayer0Lz:
    .incbin "baserom_us.gba", 0x681E1C, 0x681EE0 - 0x681E1C
    .global gMapLakeMineUndergroundLakeTilemapLayer1Lz
gMapLakeMineUndergroundLakeTilemapLayer1Lz:
    .incbin "baserom_us.gba", 0x681EE0, 0x681EEC - 0x681EE0
    .global gMapLakeMineUndergroundLakeTilemapLayer2Lz
gMapLakeMineUndergroundLakeTilemapLayer2Lz:
    .incbin "baserom_us.gba", 0x681EEC, 0x6A0A20 - 0x681EEC
    .global gMapRoseSquareTilesLz
gMapRoseSquareTilesLz:
    .incbin "baserom_us.gba", 0x6A0A20, 0x6A2BB8 - 0x6A0A20
    .global gMapRoseSquareDayPaletteLz
gMapRoseSquareDayPaletteLz:
    .incbin "baserom_us.gba", 0x6A2BB8, 0x6A2C5C - 0x6A2BB8
    .global gMapRoseSquareTilemapLayer0Lz
gMapRoseSquareTilemapLayer0Lz:
    .incbin "baserom_us.gba", 0x6A2C5C, 0x6A31EC - 0x6A2C5C
    .global gMapRoseSquareTilemapLayer1Lz
gMapRoseSquareTilemapLayer1Lz:
    .incbin "baserom_us.gba", 0x6A31EC, 0x6A3410 - 0x6A31EC
    .global gMapRoseSquareTilemapLayer2Lz
gMapRoseSquareTilemapLayer2Lz:
    .incbin "baserom_us.gba", 0x6A3410, 0x6A34A8 - 0x6A3410
    .global gMapRoseSquareNightPaletteLz
gMapRoseSquareNightPaletteLz:
    .incbin "baserom_us.gba", 0x6A34A8, 0x6A3548 - 0x6A34A8
    .global gMapRoseSquareWinterTilesLz
gMapRoseSquareWinterTilesLz:
    .incbin "baserom_us.gba", 0x6A3548, 0x6A54A0 - 0x6A3548
    .global gMapRoseSquareWinterDayPaletteLz
gMapRoseSquareWinterDayPaletteLz:
    .incbin "baserom_us.gba", 0x6A54A0, 0x6A5540 - 0x6A54A0
    .global gMapRoseSquareWinterTilemapLayer0Lz
gMapRoseSquareWinterTilemapLayer0Lz:
    .incbin "baserom_us.gba", 0x6A5540, 0x6A5ACC - 0x6A5540
    .global gMapRoseSquareWinterTilemapLayer1Lz
gMapRoseSquareWinterTilemapLayer1Lz:
    .incbin "baserom_us.gba", 0x6A5ACC, 0x6A5CE8 - 0x6A5ACC
    .global gMapRoseSquareWinterTilemapLayer2Lz
gMapRoseSquareWinterTilemapLayer2Lz:
    .incbin "baserom_us.gba", 0x6A5CE8, 0x6A5D90 - 0x6A5CE8
    .global gMapRoseSquareWinterNightPaletteLz
gMapRoseSquareWinterNightPaletteLz:
    .incbin "baserom_us.gba", 0x6A5D90, 0x6A5E24 - 0x6A5D90
    .global gMapAjaWineryStorage1FTilemapLayer0Lz
gMapAjaWineryStorage1FTilemapLayer0Lz:
    .incbin "baserom_us.gba", 0x6A5E24, 0x6A5FFC - 0x6A5E24
    .global gMapAjaWineryStorage1FTilemapLayer1Lz
gMapAjaWineryStorage1FTilemapLayer1Lz:
    .incbin "baserom_us.gba", 0x6A5FFC, 0x6A6100 - 0x6A5FFC
    .global gMapAjaWineryStorage1FTilemapLayer2Lz
gMapAjaWineryStorage1FTilemapLayer2Lz:
    .incbin "baserom_us.gba", 0x6A6100, 0x6A61D0 - 0x6A6100
    .global gMapAjaWineryStorageB1FTilemapLayer0Lz
gMapAjaWineryStorageB1FTilemapLayer0Lz:
    .incbin "baserom_us.gba", 0x6A61D0, 0x6A63D0 - 0x6A61D0
    .global gMapAjaWineryStorageB1FTilemapLayer1Lz
gMapAjaWineryStorageB1FTilemapLayer1Lz:
    .incbin "baserom_us.gba", 0x6A63D0, 0x6A6488 - 0x6A63D0
    .global gMapAjaWineryStorageB1FTilemapLayer2Lz
gMapAjaWineryStorageB1FTilemapLayer2Lz:
    .incbin "baserom_us.gba", 0x6A6488, 0x6A64FC - 0x6A6488
    .global gMapBeachHouseTilemapLayer0Lz
gMapBeachHouseTilemapLayer0Lz:
    .incbin "baserom_us.gba", 0x6A64FC, 0x6A6688 - 0x6A64FC
    .global gMapBeachHouseTilemapLayer1Lz
gMapBeachHouseTilemapLayer1Lz:
    .incbin "baserom_us.gba", 0x6A6688, 0x6A67A0 - 0x6A6688
    .global gMapBeachHouseTilemapLayer2Lz
gMapBeachHouseTilemapLayer2Lz:
    .incbin "baserom_us.gba", 0x6A67A0, 0x6A682C - 0x6A67A0
    .global gMapSupermarketBackRoomKaiRestaurantAndZackHouseTilesLz
gMapSupermarketBackRoomKaiRestaurantAndZackHouseTilesLz:
    .incbin "baserom_us.gba", 0x6A682C, 0x6A92F0 - 0x6A682C
    .global gMapSupermarketBackRoomKaiRestaurantAndZackHousePaletteLz
gMapSupermarketBackRoomKaiRestaurantAndZackHousePaletteLz:
    .incbin "baserom_us.gba", 0x6A92F0, 0x6A9430 - 0x6A92F0
    .global gMapKaiRestaurantTilemapLayer0Lz
gMapKaiRestaurantTilemapLayer0Lz:
    .incbin "baserom_us.gba", 0x6A9430, 0x6A957C - 0x6A9430
    .global gMapKaiRestaurantTilemapLayer1Lz
gMapKaiRestaurantTilemapLayer1Lz:
    .incbin "baserom_us.gba", 0x6A957C, 0x6A968C - 0x6A957C
    .global gMapKaiRestaurantTilemapLayer2Lz
gMapKaiRestaurantTilemapLayer2Lz:
    .incbin "baserom_us.gba", 0x6A968C, 0x6A9764 - 0x6A968C
    .global gMapBarnUpgrade1TilemapLayer0Lz
gMapBarnUpgrade1TilemapLayer0Lz:
    .incbin "baserom_us.gba", 0x6A9764, 0x6A9C28 - 0x6A9764
    .global gMapBarnUpgrade1TilemapLayer1Lz
gMapBarnUpgrade1TilemapLayer1Lz:
    .incbin "baserom_us.gba", 0x6A9C28, 0x6A9D44 - 0x6A9C28
    .global gMapBarnUpgrade1TilemapLayer2Lz
gMapBarnUpgrade1TilemapLayer2Lz:
    .incbin "baserom_us.gba", 0x6A9D44, 0x6A9E40 - 0x6A9D44
    .global gMapBarnTilemapLayer0Lz
gMapBarnTilemapLayer0Lz:
    .incbin "baserom_us.gba", 0x6A9E40, 0x6AA1D8 - 0x6A9E40
    .global gMapBarnTilemapLayer1Lz
gMapBarnTilemapLayer1Lz:
    .incbin "baserom_us.gba", 0x6AA1D8, 0x6AA2B4 - 0x6AA1D8
    .global gMapBarnTilemapLayer2Lz
gMapBarnTilemapLayer2Lz:
    .incbin "baserom_us.gba", 0x6AA2B4, 0x6AA394 - 0x6AA2B4
    .global gMapBlacksmithTilemapLayer0Lz
gMapBlacksmithTilemapLayer0Lz:
    .incbin "baserom_us.gba", 0x6AA394, 0x6AA588 - 0x6AA394
    .global gMapBlacksmithTilemapLayer1Lz
gMapBlacksmithTilemapLayer1Lz:
    .incbin "baserom_us.gba", 0x6AA588, 0x6AA670 - 0x6AA588
    .global gMapBlacksmithTilemapLayer2Lz
gMapBlacksmithTilemapLayer2Lz:
    .incbin "baserom_us.gba", 0x6AA670, 0x6AA74C - 0x6AA670
    .global gMapSouthSideTownTilesLz
gMapSouthSideTownTilesLz:
    .incbin "baserom_us.gba", 0x6AA74C, 0x6AF5C4 - 0x6AA74C
    .global gMapSouthSideTownDayPaletteLz
gMapSouthSideTownDayPaletteLz:
    .incbin "baserom_us.gba", 0x6AF5C4, 0x6AF750 - 0x6AF5C4
    .global gMapSouthSideTownTilemapLayer0Lz
gMapSouthSideTownTilemapLayer0Lz:
    .incbin "baserom_us.gba", 0x6AF750, 0x6B02C4 - 0x6AF750
    .global gMapSouthSideTownTilemapLayer1Lz
gMapSouthSideTownTilemapLayer1Lz:
    .incbin "baserom_us.gba", 0x6B02C4, 0x6B0C3C - 0x6B02C4
    .global gMapSouthSideTownTilemapLayer2Lz
gMapSouthSideTownTilemapLayer2Lz:
    .incbin "baserom_us.gba", 0x6B0C3C, 0x6B10C4 - 0x6B0C3C
    .global gMapSouthSideTownNightPaletteLz
gMapSouthSideTownNightPaletteLz:
    .incbin "baserom_us.gba", 0x6B10C4, 0x6B1238 - 0x6B10C4
    .global gMapSouthSideTownWinterTilesLz
gMapSouthSideTownWinterTilesLz:
    .incbin "baserom_us.gba", 0x6B1238, 0x6B5ED0 - 0x6B1238
    .global gMapSouthSideTownWinterDayPaletteLz
gMapSouthSideTownWinterDayPaletteLz:
    .incbin "baserom_us.gba", 0x6B5ED0, 0x6B5FF8 - 0x6B5ED0
    .global gMapSouthSideTownWinterTilemapLayer0Lz
gMapSouthSideTownWinterTilemapLayer0Lz:
    .incbin "baserom_us.gba", 0x6B5FF8, 0x6B68CC - 0x6B5FF8
    .global gMapSouthSideTownWinterTilemapLayer1Lz
gMapSouthSideTownWinterTilemapLayer1Lz:
    .incbin "baserom_us.gba", 0x6B68CC, 0x6B7234 - 0x6B68CC
    .global gMapSouthSideTownWinterTilemapLayer2Lz
gMapSouthSideTownWinterTilemapLayer2Lz:
    .incbin "baserom_us.gba", 0x6B7234, 0x6B76AC - 0x6B7234
    .global gMapSouthSideTownWinterNightPaletteLz
gMapSouthSideTownWinterNightPaletteLz:
    .incbin "baserom_us.gba", 0x6B76AC, 0x6B77BC - 0x6B76AC
    .global gMapMothersHillSummitTilesLz
gMapMothersHillSummitTilesLz:
    .incbin "baserom_us.gba", 0x6B77BC, 0x6B9F9C - 0x6B77BC
    .global gMapMothersHillSummitDayPaletteLz
gMapMothersHillSummitDayPaletteLz:
    .incbin "baserom_us.gba", 0x6B9F9C, 0x6BA02C - 0x6B9F9C
    .global gMapMothersHillSummitTilemapLayer0Lz
gMapMothersHillSummitTilemapLayer0Lz:
    .incbin "baserom_us.gba", 0x6BA02C, 0x6BA1EC - 0x6BA02C
    .global gMapMothersHillSummitTilemapLayer1Lz
gMapMothersHillSummitTilemapLayer1Lz:
    .incbin "baserom_us.gba", 0x6BA1EC, 0x6BA39C - 0x6BA1EC
    .global gMapMothersHillSummitTilemapLayer2Lz
gMapMothersHillSummitTilemapLayer2Lz:
    .incbin "baserom_us.gba", 0x6BA39C, 0x6BA4EC - 0x6BA39C
    .global gMapMothersHillSummitNightPaletteLz
gMapMothersHillSummitNightPaletteLz:
    .incbin "baserom_us.gba", 0x6BA4EC, 0x6BA6A0 - 0x6BA4EC
    .global gMapMothersHillSummitWinterTilesLz
gMapMothersHillSummitWinterTilesLz:
    .incbin "baserom_us.gba", 0x6BA6A0, 0x6BC554 - 0x6BA6A0
    .global gMapMothersHillSummitWinterDayPaletteLz
gMapMothersHillSummitWinterDayPaletteLz:
    .incbin "baserom_us.gba", 0x6BC554, 0x6BC5DC - 0x6BC554
    .global gMapMothersHillSummitWinterTilemapLayer0Lz
gMapMothersHillSummitWinterTilemapLayer0Lz:
    .incbin "baserom_us.gba", 0x6BC5DC, 0x6BC740 - 0x6BC5DC
    .global gMapMothersHillSummitWinterTilemapLayer1Lz
gMapMothersHillSummitWinterTilemapLayer1Lz:
    .incbin "baserom_us.gba", 0x6BC740, 0x6BC8E8 - 0x6BC740
    .global gMapMothersHillSummitWinterTilemapLayer2Lz
gMapMothersHillSummitWinterTilemapLayer2Lz:
    .incbin "baserom_us.gba", 0x6BC8E8, 0x6BCA34 - 0x6BC8E8
    .global gMapMothersHillSummitWinterNightPaletteLz
gMapMothersHillSummitWinterNightPaletteLz:
    .incbin "baserom_us.gba", 0x6BCA34, 0x6BCB68 - 0x6BCA34
    .global gMapTownCottageTilemapLayer0Lz
gMapTownCottageTilemapLayer0Lz:
    .incbin "baserom_us.gba", 0x6BCB68, 0x6BCD20 - 0x6BCB68
    .global gMapTownCottageTilemapLayer1Lz
gMapTownCottageTilemapLayer1Lz:
    .incbin "baserom_us.gba", 0x6BCD20, 0x6BCE50 - 0x6BCD20
    .global gMapTownCottageTilemapLayer2Lz
gMapTownCottageTilemapLayer2Lz:
    .incbin "baserom_us.gba", 0x6BCE50, 0x6BCEF0 - 0x6BCE50
    .global gMapTutorialCropFieldTilemapLayer0Lz
gMapTutorialCropFieldTilemapLayer0Lz:
    .incbin "baserom_us.gba", 0x6BCEF0, 0x6BCF84 - 0x6BCEF0
    .global gMapTutorialCropFieldTilemapLayer1Lz
gMapTutorialCropFieldTilemapLayer1Lz:
    .incbin "baserom_us.gba", 0x6BCF84, 0x6BCFCC - 0x6BCF84
    .global gMapTutorialPastureTilemapLayer0Lz
gMapTutorialPastureTilemapLayer0Lz:
    .incbin "baserom_us.gba", 0x6BCFCC, 0x6BD0D8 - 0x6BCFCC
    .global gMapTutorialPastureTilemapLayer1Lz
gMapTutorialPastureTilemapLayer1Lz:
    .incbin "baserom_us.gba", 0x6BD0D8, 0x6BD14C - 0x6BD0D8
    .global gMapTutorialChickenCoopTilemapLayer0Lz
gMapTutorialChickenCoopTilemapLayer0Lz:
    .incbin "baserom_us.gba", 0x6BD14C, 0x6BD370 - 0x6BD14C
    .global gMapTutorialChickenCoopTilemapLayer1Lz
gMapTutorialChickenCoopTilemapLayer1Lz:
    .incbin "baserom_us.gba", 0x6BD370, 0x6BD45C - 0x6BD370
    .global gMapTutorialBarnTilemapLayer0Lz
gMapTutorialBarnTilemapLayer0Lz:
    .incbin "baserom_us.gba", 0x6BD45C, 0x6BD640 - 0x6BD45C
    .global gMapTutorialBarnTilemapLayer1Lz
gMapTutorialBarnTilemapLayer1Lz:
    .incbin "baserom_us.gba", 0x6BD640, 0x6BD70C - 0x6BD640
    .global gMapGotzHouseTilemapLayer0Lz
gMapGotzHouseTilemapLayer0Lz:
    .incbin "baserom_us.gba", 0x6BD70C, 0x6BD880 - 0x6BD70C
    .global gMapGotzHouseTilemapLayer1Lz
gMapGotzHouseTilemapLayer1Lz:
    .incbin "baserom_us.gba", 0x6BD880, 0x6BDA24 - 0x6BD880
    .global gMapGotzHouseTilemapLayer2Lz
gMapGotzHouseTilemapLayer2Lz:
    .incbin "baserom_us.gba", 0x6BDA24, 0x6BDAFC - 0x6BDA24
    .global gMapBlacksmithAndGotzHouseTilesLz
gMapBlacksmithAndGotzHouseTilesLz:
    .incbin "baserom_us.gba", 0x6BDAFC, 0x6C04F4 - 0x6BDAFC
    .global gMapBlacksmithAndGotzHousePaletteLz
gMapBlacksmithAndGotzHousePaletteLz:
    .incbin "baserom_us.gba", 0x6C04F4, 0x6C05E4 - 0x6C04F4
    .global gMapYodelRanchHouse1FTilemapLayer0Lz
gMapYodelRanchHouse1FTilemapLayer0Lz:
    .incbin "baserom_us.gba", 0x6C05E4, 0x6C0848 - 0x6C05E4
    .global gMapYodelRanchHouse1FTilemapLayer1Lz
gMapYodelRanchHouse1FTilemapLayer1Lz:
    .incbin "baserom_us.gba", 0x6C0848, 0x6C09A0 - 0x6C0848
    .global gMapYodelRanchHouse1FTilemapLayer2Lz
gMapYodelRanchHouse1FTilemapLayer2Lz:
    .incbin "baserom_us.gba", 0x6C09A0, 0x6C0AA4 - 0x6C09A0
    .global gMapYodelRanchHouse2FTilemapLayer0Lz
gMapYodelRanchHouse2FTilemapLayer0Lz:
    .incbin "baserom_us.gba", 0x6C0AA4, 0x6C0CC8 - 0x6C0AA4
    .global gMapYodelRanchHouse2FTilemapLayer1Lz
gMapYodelRanchHouse2FTilemapLayer1Lz:
    .incbin "baserom_us.gba", 0x6C0CC8, 0x6C0DF0 - 0x6C0CC8
    .global gMapYodelRanchHouse2FTilemapLayer2Lz
gMapYodelRanchHouse2FTilemapLayer2Lz:
    .incbin "baserom_us.gba", 0x6C0DF0, 0x6C0E90 - 0x6C0DF0
    .global gMapYodelRanchHouseTilesLz
gMapYodelRanchHouseTilesLz:
    .incbin "baserom_us.gba", 0x6C0E90, 0x6C2E10 - 0x6C0E90
    .global gMapYodelRanchHousePaletteLz
gMapYodelRanchHousePaletteLz:
    .incbin "baserom_us.gba", 0x6C2E10, 0x6C2F38 - 0x6C2E10
.endif
