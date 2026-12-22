    .section .rodata
    .balign 4
.ifdef REGION_JP
    .global __vt_22EntityVisualController
__vt_22EntityVisualController:
    .incbin "baserom_jp.gba", 0xEE630, 0xEE6A8 - 0xEE630
    .global __vt_11PlayerActor
__vt_11PlayerActor:
    .incbin "baserom_jp.gba", 0xEE6A8, 0xF0660 - 0xEE6A8
.else
    .global __vt_22EntityVisualController
__vt_22EntityVisualController:
    .incbin "baserom_us.gba", 0xEEB20, 0xEEB98 - 0xEEB20
    .global __vt_11PlayerActor
__vt_11PlayerActor:
    .incbin "baserom_us.gba", 0xEEB98, 0xF0B60 - 0xEEB98
.endif
