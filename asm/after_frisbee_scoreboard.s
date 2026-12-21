    .section .rodata
    .balign 4
.ifdef REGION_JP
    .incbin "baserom_jp.gba", 0x102D34, 0x102F5C - 0x102D34
.else
    .incbin "baserom_us.gba", 0x102DB8, 0x102FE0 - 0x102DB8
.endif
