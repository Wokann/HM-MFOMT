    .section .rodata
    .balign 4
.ifdef REGION_JP
    .incbin "baserom_jp.gba", 0x11098C, 0x110998 - 0x11098C
.else
    .incbin "baserom_us.gba", 0x110664, 0x110670 - 0x110664
.endif
