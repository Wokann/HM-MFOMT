    .section .rodata
    .balign 4
.ifdef REGION_JP
    .global gMapOpeningPlayerHomeTilemapLayer0Lz
gMapOpeningPlayerHomeTilemapLayer0Lz:
    .incbin "baserom_jp.gba", 0x9DB18C, 0x9DB1F4 - 0x9DB18C
    .global gMapOpeningPlayerHomeTilemapLayer1Lz
gMapOpeningPlayerHomeTilemapLayer1Lz:
    .incbin "baserom_jp.gba", 0x9DB1F4, 0x9DB224 - 0x9DB1F4
    .global gMapOpeningAdvertisementMontage1TilemapLayer0Lz
gMapOpeningAdvertisementMontage1TilemapLayer0Lz:
    .incbin "baserom_jp.gba", 0x9DB224, 0x9DB300 - 0x9DB224
    .global gMapOpeningAdvertisementMontage1TilemapLayer1Lz
gMapOpeningAdvertisementMontage1TilemapLayer1Lz:
    .incbin "baserom_jp.gba", 0x9DB300, 0x9DB37C - 0x9DB300
    .global gMapOpeningAdvertisementMontage2TilemapLayer0Lz
gMapOpeningAdvertisementMontage2TilemapLayer0Lz:
    .incbin "baserom_jp.gba", 0x9DB37C, 0x9DB450 - 0x9DB37C
    .global gMapOpeningAdvertisementMontage2TilemapLayer1Lz
gMapOpeningAdvertisementMontage2TilemapLayer1Lz:
    .incbin "baserom_jp.gba", 0x9DB450, 0x9DB4D4 - 0x9DB450
    .global gMapOpeningAdvertisementMontage3TilemapLayer0Lz
gMapOpeningAdvertisementMontage3TilemapLayer0Lz:
    .incbin "baserom_jp.gba", 0x9DB4D4, 0x9DB5A4 - 0x9DB4D4
    .global gMapOpeningAdvertisementMontage3TilemapLayer1Lz
gMapOpeningAdvertisementMontage3TilemapLayer1Lz:
    .incbin "baserom_jp.gba", 0x9DB5A4, 0x9DB610 - 0x9DB5A4
    .global gMapOpeningAdvertisementMontage4TilemapLayer0Lz
gMapOpeningAdvertisementMontage4TilemapLayer0Lz:
    .incbin "baserom_jp.gba", 0x9DB610, 0x9DB790 - 0x9DB610
    .global gMapOpeningAdvertisementMontage4TilemapLayer1Lz
gMapOpeningAdvertisementMontage4TilemapLayer1Lz:
    .incbin "baserom_jp.gba", 0x9DB790, 0x9DB7C0 - 0x9DB790
    .global gMapOpeningPhoneCallSceneTilemapLayer0Lz
gMapOpeningPhoneCallSceneTilemapLayer0Lz:
    .incbin "baserom_jp.gba", 0x9DB7C0, 0x9DB830 - 0x9DB7C0
    .global gMapOpeningPhoneCallSceneTilemapLayer1Lz
gMapOpeningPhoneCallSceneTilemapLayer1Lz:
    .incbin "baserom_jp.gba", 0x9DB830, 0x9DB870 - 0x9DB830
    .global gMapOpeningTilesLz
gMapOpeningTilesLz:
    .incbin "baserom_jp.gba", 0x9DB870, 0x9DFF60 - 0x9DB870
    .global gMapOpeningPaletteLz
gMapOpeningPaletteLz:
    .incbin "baserom_jp.gba", 0x9DFF60, 0x9E01C4 - 0x9DFF60
.else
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
.endif
