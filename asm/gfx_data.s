    .section .rodata
    .balign 4
.ifdef REGION_JP
    .incbin "baserom_jp.gba", 0x4BFBC4, 0x6FB35C - 0x4BFBC4
.else
    .incbin "baserom_us.gba", 0x4BE154, 0x70017C - 0x4BE154
.endif
