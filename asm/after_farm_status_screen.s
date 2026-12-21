    .section .rodata
    .balign 4
.ifdef REGION_JP
    .incbin "baserom_jp.gba", 0x1045AC, 0x1045B8 - 0x1045AC
.else
    .incbin "baserom_us.gba", 0x104588, 0x104594 - 0x104588
.endif
