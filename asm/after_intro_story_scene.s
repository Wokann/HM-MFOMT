    .section .rodata
    .balign 4
.ifdef REGION_JP
    .incbin "baserom_jp.gba", 0x104498, 0x1044A4 - 0x104498
.else
    .incbin "baserom_us.gba", 0x104450, 0x10445C - 0x104450
.endif
