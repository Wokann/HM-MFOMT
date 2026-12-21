    .section .rodata
    .balign 4
.ifdef REGION_JP
    .incbin "baserom_jp.gba", 0xF963C, 0xFA144 - 0xF963C
.else
    .incbin "baserom_us.gba", 0xF9690, 0xFA198 - 0xF9690
.endif
