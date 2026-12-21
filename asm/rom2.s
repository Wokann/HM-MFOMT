    .section .rodata
    .balign 4
.ifdef REGION_JP
    .incbin "baserom_jp.gba", 0xEDC58, 0xF0660 - 0xEDC58
.else
    .incbin "baserom_us.gba", 0xEE148, 0xF0B60 - 0xEE148
.endif
