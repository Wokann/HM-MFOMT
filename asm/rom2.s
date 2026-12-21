    .section .rodata
    .balign 4
.ifdef REGION_JP
    .incbin "baserom_jp.gba", 0xEDA3C, 0xF0660 - 0xEDA3C
.else
    .incbin "baserom_us.gba", 0xEDF2C, 0xF0B60 - 0xEDF2C
.endif
