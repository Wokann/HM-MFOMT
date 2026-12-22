    .text
    .balign 4
    .global SubmitWorldSpriteRecords
SubmitWorldSpriteRecords:
.ifdef REGION_JP
    .incbin "baserom_jp.gba", 0x9E02B0, 0x9E072C - 0x9E02B0
    .global DispatchInterrupt
DispatchInterrupt:
    .incbin "baserom_jp.gba", 0x9E072C, 0x9E07F0 - 0x9E072C
    .global ApplyInterruptEnableMask
ApplyInterruptEnableMask:
    .incbin "baserom_jp.gba", 0x9E07F0, 0x9E0A00 - 0x9E07F0
    .global BlendRgb5PaletteBank
BlendRgb5PaletteBank:
    .incbin "baserom_jp.gba", 0x9E0A00, 0x9E0AAC - 0x9E0A00
.else
    .incbin "baserom_us.gba", 0x9D90C8, 0x9D9544 - 0x9D90C8
    .global DispatchInterrupt
DispatchInterrupt:
    .incbin "baserom_us.gba", 0x9D9544, 0x9D9608 - 0x9D9544
    .global ApplyInterruptEnableMask
ApplyInterruptEnableMask:
    .incbin "baserom_us.gba", 0x9D9608, 0x9D9818 - 0x9D9608
    .global BlendRgb5PaletteBank
BlendRgb5PaletteBank:
    .incbin "baserom_us.gba", 0x9D9818, 0x9D98C4 - 0x9D9818
.endif
