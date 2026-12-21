    .section .rodata
    .balign 2
.ifdef REGION_JP
    .incbin "baserom_jp.gba", 0x103566, 0x103608 - 0x103566
.else
    .incbin "baserom_us.gba", 0x1035D2, 0x103674 - 0x1035D2
.endif
