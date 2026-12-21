    .section .rodata
    .balign 4
.ifdef REGION_JP
    .incbin "baserom_jp.gba", 0xFA15C, 0xFA1B0 - 0xFA15C
.else
    .incbin "baserom_us.gba", 0xFA1BC, 0xFA210 - 0xFA1BC
.endif
