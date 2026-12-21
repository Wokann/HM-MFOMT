    .section .rodata
    .balign 4
.ifdef REGION_JP
    .incbin "baserom_jp.gba", 0xF8CE8, 0xF8D40 - 0xF8CE8
.else
    .incbin "baserom_us.gba", 0xF8D2C, 0xF8D84 - 0xF8D2C
.endif
