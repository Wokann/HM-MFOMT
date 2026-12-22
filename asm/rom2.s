    .section .rodata
    .balign 4
.ifdef REGION_JP
    .global __vt_10ScrollMenu
__vt_10ScrollMenu:
    .incbin "baserom_jp.gba", 0xEFBC8, 0xEFBD8 - 0xEFBC8
    .global __vt_14ScrollMenuPage
__vt_14ScrollMenuPage:
    .incbin "baserom_jp.gba", 0xEFBD8, 0xF0660 - 0xEFBD8
.else
    .global __vt_10ScrollMenu
__vt_10ScrollMenu:
    .incbin "baserom_us.gba", 0xF00C8, 0xF00D8 - 0xF00C8
    .global __vt_14ScrollMenuPage
__vt_14ScrollMenuPage:
    .incbin "baserom_us.gba", 0xF00D8, 0xF0B60 - 0xF00D8
.endif
