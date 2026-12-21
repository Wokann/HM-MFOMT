    .section .rodata
    .balign 4
.ifdef REGION_JP
    .incbin "baserom_jp.gba", 0x106CE8, 0x106D14 - 0x106CE8
.else
    .incbin "baserom_us.gba", 0x106D70, 0x106D9C - 0x106D70
.endif
