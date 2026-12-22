    .section .rodata
    .balign 4
.ifdef REGION_JP
    .incbin "baserom_jp.gba", 0x1105F4, 0x110600 - 0x1105F4
.else
    .incbin "baserom_us.gba", 0x1102A4, 0x1102B0 - 0x1102A4
.endif
