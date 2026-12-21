    .section .rodata
    .balign 4
.ifdef REGION_JP
    .incbin "baserom_jp.gba", 0x6F19BC, 0x6F30A8 - 0x6F19BC
.else
    .incbin "baserom_us.gba", 0x6F5DDC, 0x6F76A8 - 0x6F5DDC
.endif
