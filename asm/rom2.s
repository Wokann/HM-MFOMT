    .section .rodata
    .balign 4
.ifdef REGION_JP
    .incbin "baserom_jp.gba", 0xEDA1C, 0xF0660 - 0xEDA1C
.else
    .incbin "baserom_us.gba", 0xEDF0C, 0xF0B60 - 0xEDF0C
.endif
