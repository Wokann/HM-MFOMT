    .section .rodata
    .balign 4
.ifdef REGION_JP
    .incbin "baserom_jp.gba", 0x4BFBC4, 0x6BF8B0 - 0x4BFBC4
.else
    .incbin "baserom_us.gba", 0x4BE154, 0x6C2F38 - 0x4BE154
.endif
