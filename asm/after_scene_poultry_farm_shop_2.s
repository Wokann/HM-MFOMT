    .section .rodata
    .balign 4
.ifdef REGION_JP
    .incbin "baserom_jp.gba", 0x106A38, 0x106AAC - 0x106A38
.else
    .incbin "baserom_us.gba", 0x106AF8, 0x106B6C - 0x106AF8
.endif
