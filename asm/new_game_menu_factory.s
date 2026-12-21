    .text
    .thumb
.ifdef REGION_JP
    .global CreateScene__27NewGameLoadedSaveTransition
    .thumb_func
CreateScene__27NewGameLoadedSaveTransition:
    .incbin "baserom_jp.gba", 0xDB630, 0xDB740 - 0xDB630
    .global CreateScene__19MenuIntroTransition
    .thumb_func
CreateScene__19MenuIntroTransition:
    .incbin "baserom_jp.gba", 0xDB740, 0xDB77C - 0xDB740
.else
    .global CreateScene__27NewGameLoadedSaveTransition
    .thumb_func
CreateScene__27NewGameLoadedSaveTransition:
    .incbin "baserom_us.gba", 0xDBB1C, 0xDBC2C - 0xDBB1C
    .global CreateScene__19MenuIntroTransition
    .thumb_func
CreateScene__19MenuIntroTransition:
    .incbin "baserom_us.gba", 0xDBC2C, 0xDBC68 - 0xDBC2C
.endif
