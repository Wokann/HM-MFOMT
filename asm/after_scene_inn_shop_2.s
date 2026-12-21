    .section .rodata
    .balign 4
.ifdef REGION_JP
    .incbin "baserom_jp.gba", 0x1070C8, 0x107124 - 0x1070C8
.else
    .incbin "baserom_us.gba", 0x1071A4, 0x107200 - 0x1071A4
.endif
