    .section .rodata
    .balign 4
.ifdef REGION_JP
    .incbin "baserom_jp.gba", 0xEFA1C, 0xF0660 - 0xEFA1C
.else
    .incbin "baserom_us.gba", 0xEFF1C, 0xF0B60 - 0xEFF1C
.endif
