    .section .rodata
    .balign 4
.ifdef REGION_JP
    .incbin "baserom_jp.gba", 0x102B14, 0x102B64 - 0x102B14
.else
    .incbin "baserom_us.gba", 0x102B74, 0x102BC4 - 0x102B74
.endif
