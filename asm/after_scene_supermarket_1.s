    .section .rodata
    .balign 4
.ifdef REGION_JP
    .incbin "baserom_jp.gba", 0x106BEC, 0x106C2C - 0x106BEC
.else
    .incbin "baserom_us.gba", 0x106CD0, 0x106D10 - 0x106CD0
.endif
