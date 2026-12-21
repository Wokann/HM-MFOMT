    .section .rodata
    .balign 4
.ifdef REGION_JP
    .incbin "baserom_jp.gba", 0xF168C, 0xF16E8 - 0xF168C
.else
    .incbin "baserom_us.gba", 0xF1B10, 0xF1B6C - 0xF1B10
.endif
