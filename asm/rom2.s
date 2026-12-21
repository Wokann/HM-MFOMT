    .section .rodata
    .balign 4
.ifdef REGION_JP
    .incbin "baserom_jp.gba", 0xEDA1C, 0xF06E8 - 0xEDA1C
.else
    .incbin "baserom_us.gba", 0xEDF0C, 0xF0BE8 - 0xEDF0C
.endif
