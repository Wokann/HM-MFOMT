    .section .rodata
    .balign 4
.ifdef REGION_JP
    .incbin "baserom_jp.gba", 0xFA218, 0x10145C - 0xFA218
.else
    .incbin "baserom_us.gba", 0xFA278, 0x1014BC - 0xFA278
.endif
