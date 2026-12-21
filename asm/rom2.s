    .section .rodata
    .balign 4
.ifdef REGION_JP
    .incbin "baserom_jp.gba", 0xEDEC4, 0xF0660 - 0xEDEC4
.else
    .incbin "baserom_us.gba", 0xEE3B4, 0xF0B60 - 0xEE3B4
.endif
