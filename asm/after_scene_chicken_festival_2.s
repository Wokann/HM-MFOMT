    .section .rodata
    .balign 4
.ifdef REGION_JP
    .incbin "baserom_jp.gba", 0x110DE4, 0x110EC0 - 0x110DE4
.else
    .incbin "baserom_us.gba", 0x110AEC, 0x110BC8 - 0x110AEC
.endif
