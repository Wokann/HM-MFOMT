    .section .rodata
    .balign 4
.ifdef REGION_JP
    .incbin "baserom_jp.gba", 0xEE2D4, 0xF0660 - 0xEE2D4
.else
    .incbin "baserom_us.gba", 0xEE7C4, 0xF0B60 - 0xEE7C4
.endif
