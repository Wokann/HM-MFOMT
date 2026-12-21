    .section .rodata
    .balign 4
.ifdef REGION_JP
    .incbin "baserom_jp.gba", 0x10A108, 0x111434 - 0x10A108
.else
    .incbin "baserom_us.gba", 0x109DC0, 0x1110EC - 0x109DC0
.endif
