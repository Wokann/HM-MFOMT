    .section .rodata
    .balign 4
.ifdef REGION_JP
    .incbin "baserom_jp.gba", 0x109614, 0x109ACE - 0x109614
.else
    .incbin "baserom_us.gba", 0x1094F4, 0x10981A - 0x1094F4
.endif
