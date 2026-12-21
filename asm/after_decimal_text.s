    .section .rodata
    .balign 4
.ifdef REGION_JP
    .incbin "baserom_jp.gba", 0x102B14, 0x102B54 - 0x102B14
    .word gUiSharedTileData
    .incbin "baserom_jp.gba", 0x102B58, 0x102B5C - 0x102B58
    .word gUiSharedPaletteData
    .incbin "baserom_jp.gba", 0x102B60, 0x102B64 - 0x102B60
.else
    .incbin "baserom_us.gba", 0x102B74, 0x102BB4 - 0x102B74
    .word gUiSharedTileData
    .incbin "baserom_us.gba", 0x102BB8, 0x102BBC - 0x102BB8
    .word gUiSharedPaletteData
    .incbin "baserom_us.gba", 0x102BC0, 0x102BC4 - 0x102BC0
.endif
