    .section .rodata
    .balign 4
.ifdef REGION_JP
    .incbin "baserom_jp.gba", 0x123A14, 0x1458CC - 0x123A14
.else
    .incbin "baserom_us.gba", 0x121FA4, 0x143E5C - 0x121FA4
.endif
