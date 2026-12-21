    .section .rodata
    .balign 4
.ifdef REGION_JP
    .incbin "baserom_jp.gba", 0x9E01C4, 0x9E0264 - 0x9E01C4
.else
    .incbin "baserom_us.gba", 0x9D8FDC, 0x9D907C - 0x9D8FDC
.endif
