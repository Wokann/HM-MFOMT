    .section .rodata
    .balign 4
.ifdef REGION_JP
    .global __vt_17ReturnToGameScene
__vt_17ReturnToGameScene:
    .incbin "baserom_jp.gba", 0xEDEC4, 0xF0660 - 0xEDEC4
.else
    .global __vt_17ReturnToGameScene
__vt_17ReturnToGameScene:
    .incbin "baserom_us.gba", 0xEE3B4, 0xF0B60 - 0xEE3B4
.endif
