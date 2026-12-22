    .section .rodata
    .balign 4
.ifdef REGION_JP
    .incbin "baserom_jp.gba", 0x1105DC, 0x110600 - 0x1105DC
.else
    .incbin "baserom_us.gba", 0x11028C, 0x1102B0 - 0x11028C
.endif
