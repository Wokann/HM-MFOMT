    .section .rodata
    .balign 4
.ifdef REGION_JP
    .incbin "baserom_jp.gba", 0x102A7C, 0x111434 - 0x102A7C
.else
    .incbin "baserom_us.gba", 0x102ADC, 0x1110EC - 0x102ADC
.endif
