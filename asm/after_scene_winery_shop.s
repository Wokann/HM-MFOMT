    .section .rodata
    .balign 4
.ifdef REGION_JP
    .incbin "baserom_jp.gba", 0x10765C, 0x1076E0 - 0x10765C
.else
    .incbin "baserom_us.gba", 0x10761C, 0x1076A0 - 0x10761C
.endif
