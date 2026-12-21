    .section .rodata
    .balign 4
.ifdef REGION_JP
    .incbin "baserom_jp.gba", 0x4C64B4, 0x63AF14 - 0x4C64B4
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
    .incbin "baserom_jp.gba", 0x63D728, 0x67875C - 0x63D728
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
    .incbin "baserom_jp.gba", 0x678A20, 0x6BF8B0 - 0x678A20
.else
    .incbin "baserom_us.gba", 0x4C4A44, 0x639604 - 0x4C4A44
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
    .incbin "baserom_us.gba", 0x63BE18, 0x676E4C - 0x63BE18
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
    .incbin "baserom_us.gba", 0x677110, 0x6C2F38 - 0x677110
.endif
