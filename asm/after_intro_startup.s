    .section .rodata
    .balign 4
.ifdef REGION_JP
    .incbin "baserom_jp.gba", 0x6EC5F8, 0x6F0B98 - 0x6EC5F8
.else
    .incbin "baserom_us.gba", 0x6F008C, 0x6F4A48 - 0x6F008C
.endif
