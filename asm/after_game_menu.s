    .section .rodata
    .balign 4
.ifdef REGION_JP
    .incbin "baserom_jp.gba", 0x1239F0, 0x6FBC50 - 0x1239F0
.else
    .incbin "baserom_us.gba", 0x121EE4, 0x701694 - 0x121EE4
.endif
