    .section .rodata
    .balign 4
.ifdef REGION_JP
    .incbin "baserom_jp.gba", 0xF8D94, 0xF8E14 - 0xF8D94
.else
    .incbin "baserom_us.gba", 0xF8DCC, 0xF8E4C - 0xF8DCC
.endif
