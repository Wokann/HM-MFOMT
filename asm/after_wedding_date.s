    .section .rodata
    .balign 4
.ifdef REGION_JP
    .incbin "baserom_jp.gba", 0x110638, 0x110644 - 0x110638
.else
    .incbin "baserom_us.gba", 0x1102E8, 0x1102F4 - 0x1102E8
.endif
