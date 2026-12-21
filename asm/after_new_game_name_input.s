    .section .rodata
    .balign 4
.ifdef REGION_JP
    .incbin "baserom_jp.gba", 0xF0D0C, 0xF16E8 - 0xF0D0C
.else
    .incbin "baserom_us.gba", 0xF1190, 0xF1B6C - 0xF1190
.endif
