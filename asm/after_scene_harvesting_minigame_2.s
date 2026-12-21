    .section .rodata
    .balign 4
.ifdef REGION_JP
    .incbin "baserom_jp.gba", 0x1110B0, 0x1110FC - 0x1110B0
.else
    .incbin "baserom_us.gba", 0x110DAC, 0x110DF8 - 0x110DAC
.endif
