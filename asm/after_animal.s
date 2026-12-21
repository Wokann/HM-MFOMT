    .section .rodata
    .balign 4
.ifdef REGION_JP
    .incbin "baserom_jp.gba", 0x10C680, 0x10C7A8 - 0x10C680
.else
    .incbin "baserom_us.gba", 0x10C338, 0x10C460 - 0x10C338
.endif
