    .section .rodata
    .balign 4
.ifdef REGION_JP
    .incbin "baserom_jp.gba", 0x1049F8, 0x104AEC - 0x1049F8
.else
    .incbin "baserom_us.gba", 0x1049BC, 0x104AB0 - 0x1049BC
.endif
