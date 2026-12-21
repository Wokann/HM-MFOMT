    .section .rodata
    .balign 4
.ifdef REGION_JP
    .incbin "baserom_jp.gba", 0xF9AE4, 0xFA144 - 0xF9AE4
.else
    .incbin "baserom_us.gba", 0xF9B38, 0xFA198 - 0xF9B38
.endif
