    .section .rodata
    .balign 4
.ifdef REGION_JP
    .incbin "baserom_jp.gba", 0xEFBC8, 0xF0660 - 0xEFBC8
.else
    .incbin "baserom_us.gba", 0xF00C8, 0xF0B60 - 0xF00C8
.endif
