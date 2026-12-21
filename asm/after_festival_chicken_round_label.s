    .section .rodata
    .balign 4
.ifdef REGION_JP
    .incbin "baserom_jp.gba", 0x6DAE78, 0x6E3D94 - 0x6DAE78
.else
    .incbin "baserom_us.gba", 0x6DE4F4, 0x6E7410 - 0x6DE4F4
.endif
