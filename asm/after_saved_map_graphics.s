    .section .rodata
    .balign 4
.ifdef REGION_JP
    .incbin "baserom_jp.gba", 0x1105C4, 0x110600 - 0x1105C4
.else
    .incbin "baserom_us.gba", 0x110274, 0x1102B0 - 0x110274
.endif
