    .section .rodata
    .balign 4
.ifdef REGION_JP
    .incbin "baserom_jp.gba", 0xEDC48, 0xF0660 - 0xEDC48
.else
    .incbin "baserom_us.gba", 0xEE138, 0xF0B60 - 0xEE138
.endif
