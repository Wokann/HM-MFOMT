    .section .rodata
    .balign 4
.ifdef REGION_JP
    .incbin "baserom_jp.gba", 0xF09A0, 0xF09B4 - 0xF09A0
.else
    .incbin "baserom_us.gba", 0xF0E68, 0xF0E7C - 0xF0E68
.endif
