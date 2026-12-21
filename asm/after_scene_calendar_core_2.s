    .section .rodata
    .balign 4
.ifdef REGION_JP
    .incbin "baserom_jp.gba", 0x10DE1C, 0x10DE3C - 0x10DE1C
.else
    .incbin "baserom_us.gba", 0x10DAC8, 0x10DAE8 - 0x10DAC8
.endif
