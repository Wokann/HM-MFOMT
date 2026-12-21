    .section .rodata
    .balign 4
.ifdef REGION_JP
    .incbin "baserom_jp.gba", 0x6F3508, 0x6FB35C - 0x6F3508
.else
    .incbin "baserom_us.gba", 0x6F7B08, 0x70017C - 0x6F7B08
.endif
