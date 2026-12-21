    .section .rodata
    .balign 4
.ifdef REGION_JP
    .incbin "baserom_jp.gba", 0xF0D78, 0xF0D84 - 0xF0D78
.else
    .incbin "baserom_us.gba", 0xF11FC, 0xF1208 - 0xF11FC
.endif
