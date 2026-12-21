    .section .rodata
    .balign 4
.ifdef REGION_JP
    .incbin "baserom_jp.gba", 0x103DE8, 0x103E44 - 0x103DE8
.else
    .incbin "baserom_us.gba", 0x103E10, 0x103E6C - 0x103E10
.endif
