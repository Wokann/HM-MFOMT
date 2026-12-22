    .section .rodata
    .balign 4
.ifdef REGION_JP
    .incbin "baserom_jp.gba", 0xEF8B8, 0xF0660 - 0xEF8B8
.else
    .incbin "baserom_us.gba", 0xEFDB8, 0xF0B60 - 0xEFDB8
.endif
