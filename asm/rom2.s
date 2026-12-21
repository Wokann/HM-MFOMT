    .section .rodata
.ifdef REGION_JP
    .incbin "baserom_jp.gba", 0xEDA1C, 0x10145C - 0xEDA1C
.else
    .incbin "baserom_us.gba", 0xEDF0C, 0x1014BC - 0xEDF0C
.endif
