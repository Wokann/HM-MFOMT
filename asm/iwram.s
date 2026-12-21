    .text
    .balign 4
.ifdef REGION_JP
    .incbin "baserom_jp.gba", 0x9E0294, 0x9E0AAC - 0x9E0294
.else
    .incbin "baserom_us.gba", 0x9D90AC, 0x9D98C4 - 0x9D90AC
.endif
