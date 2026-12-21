    .section .rodata
    .balign 4
.ifdef REGION_JP
    .incbin "baserom_jp.gba", 0xF8EB4, 0xFA144 - 0xF8EB4
.else
    .incbin "baserom_us.gba", 0xF8F08, 0xFA198 - 0xF8F08
.endif
