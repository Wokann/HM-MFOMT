    .section .rodata
    .balign 4
.ifdef REGION_JP
    .incbin "baserom_jp.gba", 0x11138C, 0x1113A0 - 0x11138C
.else
    .incbin "baserom_us.gba", 0x11104C, 0x111060 - 0x11104C
.endif
