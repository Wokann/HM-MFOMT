    .section .rodata
    .balign 4
.ifdef REGION_JP
    .incbin "baserom_jp.gba", 0x103C2C, 0x103D28 - 0x103C2C
.else
    .incbin "baserom_us.gba", 0x103C64, 0x103D5C - 0x103C64
.endif
