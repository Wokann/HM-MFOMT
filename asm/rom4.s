    .section .rodata
    .balign 4
.ifdef REGION_JP
    .incbin "baserom_jp.gba", 0x9AC704
.else
    .incbin "baserom_us.gba", 0x9AB014
.endif
