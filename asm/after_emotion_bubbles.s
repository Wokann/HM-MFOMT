    .section .rodata
    .balign 4
.ifdef REGION_JP
    .incbin "baserom_jp.gba", 0x6C0B48, 0x6DA4E4 - 0x6C0B48
.else
    .incbin "baserom_us.gba", 0x6C41C4, 0x6DDB60 - 0x6C41C4
.endif
