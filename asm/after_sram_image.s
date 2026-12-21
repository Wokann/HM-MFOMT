    .section .rodata
    .balign 4
.ifdef REGION_JP
    .incbin "baserom_jp.gba", 0xF069C, 0xF06C4 - 0xF069C
.else
    .incbin "baserom_us.gba", 0xF0B9C, 0xF0BC4 - 0xF0B9C
.endif

    .global gIntroSceneStartupBgTilemaps
gIntroSceneStartupBgTilemaps:
    .word gIntroSceneStartupBg0Tilemap
    .word gIntroSceneStartupBg1Tilemap
    .word gIntroSceneStartupBg2Tilemap
    .word gIntroSceneStartupBg3Tilemap

.ifdef REGION_JP
    .incbin "baserom_jp.gba", 0xF06D4, 0xF06E8 - 0xF06D4
.else
    .incbin "baserom_us.gba", 0xF0BD4, 0xF0BE8 - 0xF0BD4
.endif
