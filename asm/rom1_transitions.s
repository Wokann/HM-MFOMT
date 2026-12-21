    .text
    .thumb
.ifdef REGION_JP
    .incbin "baserom_jp.gba", 0xDB808, 0xDB8B8 - 0xDB808
    .global __18GameStateSaveImageRC18GameStateSaveImage
    .thumb_func
__18GameStateSaveImageRC18GameStateSaveImage:
    .incbin "baserom_jp.gba", 0xDB8B8, 0xDBBC4 - 0xDB8B8
    .global _._18GameStateSaveImage
    .thumb_func
_._18GameStateSaveImage:
    .incbin "baserom_jp.gba", 0xDBBC4, 0xDE750 - 0xDBBC4
    .global __6AnimalRC6Animal
    .thumb_func
__6AnimalRC6Animal:
    .incbin "baserom_jp.gba", 0xDE750, 0xDEBA4 - 0xDE750
    .global CreateScene__26NewGameFreshSaveTransition
    .thumb_func
CreateScene__26NewGameFreshSaveTransition:
    .incbin "baserom_jp.gba", 0xDEBA4, 0xDECD8 - 0xDEBA4
.else
    .incbin "baserom_us.gba", 0xDBCF4, 0xDBDA4 - 0xDBCF4
    .global __18GameStateSaveImageRC18GameStateSaveImage
    .thumb_func
__18GameStateSaveImageRC18GameStateSaveImage:
    .incbin "baserom_us.gba", 0xDBDA4, 0xDC0B0 - 0xDBDA4
    .global _._18GameStateSaveImage
    .thumb_func
_._18GameStateSaveImage:
    .incbin "baserom_us.gba", 0xDC0B0, 0xDEC3C - 0xDC0B0
    .global __6AnimalRC6Animal
    .thumb_func
__6AnimalRC6Animal:
    .incbin "baserom_us.gba", 0xDEC3C, 0xDF090 - 0xDEC3C
    .global CreateScene__26NewGameFreshSaveTransition
    .thumb_func
CreateScene__26NewGameFreshSaveTransition:
    .incbin "baserom_us.gba", 0xDF090, 0xDF1C4 - 0xDF090
.endif
