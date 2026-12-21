    .section .rodata
    .balign 4
.ifdef REGION_JP
    .incbin "baserom_jp.gba", 0x1458CC, 0x145BA4 - 0x1458CC
.else
    .incbin "baserom_us.gba", 0x143E5C, 0x144134 - 0x143E5C
.endif
