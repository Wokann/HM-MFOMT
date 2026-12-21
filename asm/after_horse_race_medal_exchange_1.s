    .section .rodata
    .balign 4
.ifdef REGION_JP
    .incbin "baserom_jp.gba", 0x103D10, 0x103D28 - 0x103D10
.else
    .incbin "baserom_us.gba", 0x103D44, 0x103D5C - 0x103D44
.endif
