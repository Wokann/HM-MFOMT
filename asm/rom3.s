    .section .rodata
.ifdef REGION_JP
    .incbin "baserom_jp.gba", 0x102A7C, 0x6FBC50 - 0x102A7C
.else
    .incbin "baserom_us.gba", 0x102ADC, 0x701694 - 0x102ADC
.endif
