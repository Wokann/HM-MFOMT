    .section .rodata
    .balign 4
.ifdef REGION_JP
    .incbin "baserom_jp.gba", 0x1049A0, 0x1049AC - 0x1049A0
.else
    .incbin "baserom_us.gba", 0x104940, 0x10494C - 0x104940
.endif
