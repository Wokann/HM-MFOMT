    .section .rodata
    .balign 4
.ifdef REGION_JP
    .incbin "baserom_jp.gba", 0xF8CE8, 0xF8D00 - 0xF8CE8
.else
    .incbin "baserom_us.gba", 0xF8D2C, 0xF8D44 - 0xF8D2C
.endif
