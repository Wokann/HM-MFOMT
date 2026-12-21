    .section .rodata
    .balign 4
.ifdef REGION_JP
    .incbin "baserom_jp.gba", 0x110E94, 0x110EA4 - 0x110E94
.else
    .incbin "baserom_us.gba", 0x110B9C, 0x110BAC - 0x110B9C
.endif
