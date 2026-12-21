    .section .rodata
    .balign 4
.ifdef REGION_JP
    .incbin "baserom_jp.gba", 0x1236D0, 0x1236F0 - 0x1236D0
.else
    .incbin "baserom_us.gba", 0x121BC4, 0x121BE4 - 0x121BC4
.endif
