    .section .rodata
    .balign 4
.ifdef REGION_JP
    .global __vt_10ScrollMenu
__vt_10ScrollMenu:
    .incbin "baserom_jp.gba", 0xEFBC8, 0xEFBD8 - 0xEFBC8
    .global __vt_14ScrollMenuPage
__vt_14ScrollMenuPage:
    .incbin "baserom_jp.gba", 0xEFBD8, 0xEFBE8 - 0xEFBD8
    .global __vt_16StaffCreditsCore
__vt_16StaffCreditsCore:
    .incbin "baserom_jp.gba", 0xEFBE8, 0xEFBF4 - 0xEFBE8
    .global __vt_17StaffCreditsScene
__vt_17StaffCreditsScene:
    .incbin "baserom_jp.gba", 0xEFBF4, 0xF0660 - 0xEFBF4
.else
    .global __vt_10ScrollMenu
__vt_10ScrollMenu:
    .incbin "baserom_us.gba", 0xF00C8, 0xF00D8 - 0xF00C8
    .global __vt_14ScrollMenuPage
__vt_14ScrollMenuPage:
    .incbin "baserom_us.gba", 0xF00D8, 0xF00E8 - 0xF00D8
    .global __vt_16StaffCreditsCore
__vt_16StaffCreditsCore:
    .incbin "baserom_us.gba", 0xF00E8, 0xF00F4 - 0xF00E8
    .global __vt_17StaffCreditsScene
__vt_17StaffCreditsScene:
    .incbin "baserom_us.gba", 0xF00F4, 0xF0B60 - 0xF00F4
.endif
