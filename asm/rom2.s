    .section .rodata
.ifdef REGION_JP
    .incbin "baserom_jp.gba", 0xEDA1C, 0xF16E8 - 0xEDA1C
.else
    .incbin "baserom_us.gba", 0xEDF0C, 0xF1B6C - 0xEDF0C
.endif
