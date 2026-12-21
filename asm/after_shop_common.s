    .section .rodata
    .balign 4
.ifdef REGION_JP
    .incbin "baserom_jp.gba", 0x123710, 0x123890 - 0x123710
.else
    .incbin "baserom_us.gba", 0x121C04, 0x121D84 - 0x121C04
.endif
