    .section .rodata
    .balign 4
.ifdef REGION_JP
    .incbin "baserom_jp.gba", 0x6F19BC, 0x6FB35C - 0x6F19BC
.else
    .incbin "baserom_us.gba", 0x6F5DDC, 0x70017C - 0x6F5DDC
.endif
