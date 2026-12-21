    .section .rodata
    .balign 4
.ifdef REGION_JP
    .incbin "baserom_jp.gba", 0x1052BC, 0x1052D4 - 0x1052BC
.else
    .incbin "baserom_us.gba", 0x105374, 0x10538C - 0x105374
.endif
