    .section .rodata
    .balign 4
.ifdef REGION_JP
    .incbin "baserom_jp.gba", 0x10A108, 0x10C678 - 0x10A108
.else
    .incbin "baserom_us.gba", 0x109DC0, 0x10C330 - 0x109DC0
.endif
