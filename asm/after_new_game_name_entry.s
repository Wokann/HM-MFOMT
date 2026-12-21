    .section .rodata
    .balign 4
.ifdef REGION_JP
    .incbin "baserom_jp.gba", 0xF09CC, 0xF09D8 - 0xF09CC
.else
    .incbin "baserom_us.gba", 0xF0E94, 0xF0EA0 - 0xF0E94
.endif
