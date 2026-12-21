    .section .rodata
    .balign 4
.ifdef REGION_JP
    .incbin "baserom_jp.gba", 0x6DAE78, 0x6F0B98 - 0x6DAE78
.else
    .incbin "baserom_us.gba", 0x6DE4F4, 0x6F4A48 - 0x6DE4F4
.endif
