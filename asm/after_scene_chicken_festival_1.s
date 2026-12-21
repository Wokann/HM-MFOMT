    .section .rodata
    .balign 2
.ifdef REGION_JP
    .incbin "baserom_jp.gba", 0x110BCA, 0x110C00 - 0x110BCA
.else
    .incbin "baserom_us.gba", 0x110880, 0x1108B4 - 0x110880
.endif
