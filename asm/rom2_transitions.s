    .section .rodata
    .balign 4
.ifdef REGION_JP
    .incbin "baserom_jp.gba", 0xEDC64, 0xEDEB4 - 0xEDC64
.else
    .incbin "baserom_us.gba", 0xEE154, 0xEE3A4 - 0xEE154
.endif
