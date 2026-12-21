    .section .rodata
    .balign 4
.ifdef REGION_JP
    .incbin "baserom_jp.gba", 0x1061D8, 0x106594 - 0x1061D8
.else
    .incbin "baserom_us.gba", 0x1062AC, 0x106668 - 0x1062AC
.endif
