    .section .rodata
    .balign 4
.ifdef REGION_JP
    .incbin "baserom_jp.gba", 0x1065A8, 0x1065B4 - 0x1065A8
.else
    .incbin "baserom_us.gba", 0x106680, 0x10668C - 0x106680
.endif
