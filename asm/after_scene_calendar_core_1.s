    .section .rodata
    .balign 4
.ifdef REGION_JP
    .incbin "baserom_jp.gba", 0x10D970, 0x10D994 - 0x10D970
.else
    .incbin "baserom_us.gba", 0x10D634, 0x10D658 - 0x10D634
.endif
