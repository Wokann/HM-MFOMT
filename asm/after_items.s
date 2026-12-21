    .section .rodata
    .balign 4
.ifdef REGION_JP
    .incbin "baserom_jp.gba", 0xF8B1C, 0xF8CB8 - 0xF8B1C
.else
    .incbin "baserom_us.gba", 0xF8B40, 0xF8CDC - 0xF8B40
.endif
