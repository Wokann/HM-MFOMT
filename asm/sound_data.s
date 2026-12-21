    .section .rodata
    .balign 4
.ifdef REGION_JP
    .incbin "baserom_jp.gba", 0x145BA4, 0x2A8BB0 - 0x145BA4
.else
    .incbin "baserom_us.gba", 0x144134, 0x4ACBB0 - 0x144134
.endif
