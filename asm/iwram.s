    .text
    .balign 4
.ifdef REGION_JP
    .incbin "baserom_jp.gba", 0x9E0264, 0x9E0AAC - 0x9E0264
.else
    .incbin "baserom_us.gba", 0x9D907C, 0x9D98C4 - 0x9D907C
.endif
