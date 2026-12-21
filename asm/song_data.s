    .section .rodata
    .balign 4
.ifdef REGION_JP
    .incbin "baserom_jp.gba", 0x2A8BB0, 0x2B7F24 - 0x2A8BB0
.else
    .incbin "baserom_us.gba", 0x4ACBB0, 0x4BE154 - 0x4ACBB0
.endif
