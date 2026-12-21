    .section .rodata
.ifdef REGION_JP
    .incbin "baserom_jp.gba", 0x10D0E1, 0x10D100 - 0x10D0E1
.else
    .incbin "baserom_us.gba", 0x10CDE1, 0x10CE00 - 0x10CDE1
.endif
