    .section .rodata
    .balign 4
.ifdef REGION_JP
    .incbin "baserom_jp.gba", 0x1032D8, 0x103354 - 0x1032D8
.else
    .incbin "baserom_us.gba", 0x103344, 0x1033C0 - 0x103344
.endif
