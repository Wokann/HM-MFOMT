    .section .rodata
    .balign 4
.ifdef REGION_JP
    .incbin "baserom_jp.gba", 0x107474, 0x107490 - 0x107474
.else
    .incbin "baserom_us.gba", 0x107460, 0x10747C - 0x107460
.endif
