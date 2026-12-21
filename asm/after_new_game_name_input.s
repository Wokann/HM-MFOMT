    .section .rodata
    .balign 4
.ifdef REGION_JP
    .incbin "baserom_jp.gba", 0xF0D54, 0xF0D84 - 0xF0D54
.else
    .incbin "baserom_us.gba", 0xF11D8, 0xF1208 - 0xF11D8
.endif
