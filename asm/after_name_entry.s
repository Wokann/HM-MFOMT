    .section .rodata
    .balign 4
.ifdef REGION_JP
    .incbin "baserom_jp.gba", 0x10DE6C, 0x1106D4 - 0x10DE6C
.else
    .incbin "baserom_us.gba", 0x10DB1C, 0x110384 - 0x10DB1C
.endif
