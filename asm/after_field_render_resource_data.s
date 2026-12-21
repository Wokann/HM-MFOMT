    .section .rodata
    .balign 4
.ifdef REGION_JP
    .incbin "baserom_jp.gba", 0x11048C, 0x1106D4 - 0x11048C
.else
    .incbin "baserom_us.gba", 0x11013C, 0x110384 - 0x11013C
.endif
