    .section .rodata
.ifdef REGION_JP
    .incbin "baserom_jp.gba", 0xF8B1C, 0x10145C - 0xF8B1C
.else
    .incbin "baserom_us.gba", 0xF8B40, 0x1014BC - 0xF8B40
.endif
