    .section .rodata
    .balign 4
.ifdef REGION_JP
    .incbin "baserom_jp.gba", 0x6DAE78, 0x6E9838 - 0x6DAE78
.else
    .incbin "baserom_us.gba", 0x6DE4F4, 0x6ECEB4 - 0x6DE4F4
.endif

    .global gIntroSceneIndexedArchiveCompressed
gIntroSceneIndexedArchiveCompressed:
    .incbin "graphics/archives/intro_title_screen/archive.bin.lz"
    .balign 4
.ifdef REGION_JP
    .incbin "baserom_jp.gba", 0x6EBE10, 0x6F0B98 - 0x6EBE10
.else
    .incbin "baserom_us.gba", 0x6EF8A4, 0x6F4A48 - 0x6EF8A4
.endif
