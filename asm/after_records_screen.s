    .section .rodata
    .balign 4
.ifdef REGION_JP
    .incbin "baserom_jp.gba", 0x104C54, 0x104CD4 - 0x104C54
.else
    .incbin "baserom_us.gba", 0x104C6C, 0x104CEC - 0x104C6C
.endif
